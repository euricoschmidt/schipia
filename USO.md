# Guia de Uso — SchipIA 0.21.1

## 1. CLI `schipia-qwen`

### Importação e preparação de modelos

```sh
# Importar de GGUF v3 (4=Q4, 5=Q4P, 8=Q8, 16=BF16)
schipia-qwen import-gguf modelo.gguf modelo.qw 5

# Importar de diretório Safetensors
schipia-qwen import ./diretorio-hf modelo.qw 8

# Importar vocabulário (tokenizer.json)
schipia-qwen vocab tokenizer.json vocab.qw

# Empacotar em formato de árvore indexada e verificar integridade
schipia-qwen pack-tree modelo.qw modelo-tree
schipia-qwen verify-tree modelo-tree
```

### Quantização

Aceita origem em `BF16`, `FP32` ou `Q8`:

```sh
schipia-qwen quantize-q4     modelo.qw modelo-q4
schipia-qwen quantize-q4p    modelo.qw modelo-q4p       # recomendado para CPU
schipia-qwen quantize-q4p-hq modelo.qw modelo-q4p-hq    # maior qualidade (camadas críticas em Q8)
schipia-qwen quantize-mxfp4  modelo.qw modelo-mxfp4     # OCP Microscaling FP4 (4,25 bits/peso)
```

### Inferência, JSON estruturado, Speculative Decoding e Embeddings

```sh
# Geração de texto
schipia-qwen generate modelo-q4p vocab.qw "Explique o algoritmo de Dijkstra:" 128

# Geração restrita a JSON válido (RFC 8259)
schipia-qwen generate-json modelo-q4p vocab.qw "Retorne um JSON com 3 capitais:" 128

# Speculative Decoding sem modelo extra (prompt-lookup / n-gram)
schipia-qwen spec-ngram modelo-q4p vocab.qw "Refatore esta função C..." 128 4

# Speculative Decoding com modelo draft dedicado
schipia-qwen spec modelo-7b-q4p modelo-1.5b-q4p vocab.qw "Prompt..." 128 4

# Perplexidade em arquivo de texto
schipia-qwen ppl modelo-q4p vocab.qw texto.txt 512

# Embeddings e tokenização
schipia-qwen embed modelo-embed vocab.qw "Texto para vetorização"
schipia-qwen tokenize vocab.qw "Olá mundo"
```

---

## 2. Servidor OpenAI (`schipia-qwen-server`)

### Inicialização

```sh
schipia-qwen-server MODELO VOCAB \
  --host 127.0.0.1 \
  --port 8080 \
  --threads 4 \
  --context 8192 \
  --family qwen3 \
  --name meu-modelo \
  --slots 4 \
  --reasoning-parser auto \
  --kv-cache-dir /var/lib/schipia-qwen/kv-cache
```

### Opções disponíveis

| Flag | Padrão | Descrição |
|---|---|---|
| `--host ADDR` | `127.0.0.1` | Endereço de escuta HTTP |
| `--port PORT` | `8080` | Porta HTTP |
| `--threads N` | automático | Número de threads de inferência |
| `--context N` | `8192` | Comprimento máximo de contexto por slot (até `131072`) |
| `--family qwen3\|qwen2.5` | `qwen3` | Template de chat e formato de ferramentas |
| `--name NAME` | `schipia-qwen` | Identificador retornado em `/v1/models` e nas respostas |
| `--slots N` | `4` | Número de slots concorrentes (`1` a `32`; `>1` ativa Continuous Batching + Paged KV) |
| `--draft MODELO` | desligado | Modelo draft para Speculative Decoding exato |
| `--k-draft K` | `4` | Tokens propostos por passo no Speculative Decoding |
| `--spec-ngram K` | desligado | Speculative Decoding prompt-lookup / n-gram sem modelo extra |
| `--reasoning-parser MODE` | `auto` | `auto`, `qwen3`, `ergo` ou `none` (separa `<think>...</think>` em `reasoning_content`) |
| `--kv-cache-dir DIR` | desligado | Diretório persistente (`libschiptree`) para páginas Paged KV entre reinícios |
| `--swa WINDOW[:PATTERN]` | desligado | Atenção Híbrida Sliding Window + NoPE (ex.: `512:4` = 3 SWA + 1 global NoPE) |

### Endpoints HTTP

- `GET /health` — retorna `{"status": "ok"}`.
- `GET /v1/models` — lista o modelo carregado no formato OpenAI.
- `POST /v1/chat/completions` — compatível com clientes OpenAI (streaming SSE, `tools`, `tool_choice`, `parallel_tool_calls`, `response_format` com `json_object` / `json_schema`, `temperature`, `top_p`, `top_k`, `seed`, `max_tokens` / `max_completion_tokens`, `stream_options.include_usage`).

### Exemplos `curl`

Chat com streaming SSE e contagem de tokens em cache:

```sh
curl -N http://127.0.0.1:8080/v1/chat/completions \
  -H 'Content-Type: application/json' \
  -d '{
    "model": "meu-modelo",
    "messages": [
      {"role": "system", "content": "Responda de forma objetiva."},
      {"role": "user", "content": "Explique o que é uma árvore B+."}
    ],
    "max_tokens": 128,
    "temperature": 0,
    "stream": true,
    "stream_options": {"include_usage": true}
  }'
```

Chamada de ferramenta (Tool Calling restrito por JSON Schema):

```sh
curl -s http://127.0.0.1:8080/v1/chat/completions \
  -H 'Content-Type: application/json' \
  -d '{
    "model": "meu-modelo",
    "messages": [{"role": "user", "content": "Qual o clima em Curitiba?"}],
    "tools": [{
      "type": "function",
      "function": {
        "name": "obter_clima",
        "description": "Consulta a previsão do tempo para uma cidade.",
        "parameters": {
          "type": "object",
          "properties": {"cidade": {"type": "string"}},
          "required": ["cidade"]
        }
      }
    }],
    "tool_choice": "auto",
    "temperature": 0
  }'
```

Saída JSON estruturada (`response_format`):

```sh
curl -s http://127.0.0.1:8080/v1/chat/completions \
  -H 'Content-Type: application/json' \
  -d '{
    "model": "meu-modelo",
    "messages": [{"role": "user", "content": "Extraia nome e idade: Maria tem 34 anos."}],
    "response_format": {
      "type": "json_schema",
      "json_schema": {
        "name": "pessoa",
        "schema": {
          "type": "object",
          "properties": {
            "nome": {"type": "string"},
            "idade": {"type": "integer"}
          },
          "required": ["nome", "idade"]
        }
      }
    },
    "temperature": 0
  }'
```

---

## 3. Variáveis de ambiente

| Variável | Valores | Efeito |
|---|---|---|
| `SCHIPIA_THREADS` | inteiro `>= 1` | Define o número de threads de execução |
| `SCHIPIA_PAGED_KV` | `0` ou `1` | Ativa o Paged KV Cache automaticamente ao abrir modelos |
| `SCHIPIA_KV_Q8` | `0` ou `1` | Armazena KV Cache em 8 bits (reduz RAM de contexto longo) |
| `SCHIPIA_KV_Q4` | `0` ou `1` | Armazena KV Cache em 4 bits (menor uso de RAM de contexto) |
| `SCHIPIA_MMAP_STREAM` | `0` ou `1` | Ativa dicas de streaming `mmap` para modelos maiores que a RAM |
| `SCHIPIA_GPU` | `0`, `1`, `cuda`, `vulkan` | Habilita aceleração em GPU quando disponível |
