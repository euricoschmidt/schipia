# Ferramentas de utilização

Os exemplos usam `MODEL` e `STATE` de [Instalação](INSTALACAO.md). A ferramenta
principal de geração e memória está descrita em [Uso](USO.md).

## `schipia-qwen` — importar, quantizar e executar Qwen2 / Qwen3 / MoE

```sh
# Importar GGUF v2/v3 (denso ou MoE) direto para Q4P alinhado por página
schipia-qwen import-gguf modelo.gguf modelo-q4p.qw q4p

# Importar HuggingFace .safetensors (qwen2, qwen3, qwen2_moe, qwen3_moe)
schipia-qwen import ./dir-hf modelo.qw 8

# Converter modelo .qw existente para Q4P ou Q4P-HQ (lm_head/embed/router em Q8)
schipia-qwen quantize-q4p modelo.qw modelo-q4p.qwt
schipia-qwen quantize-q4p-hq modelo.qw modelo-q4p-hq.qwt

# Medir perplexidade real (mean_nll e perplexity) em um arquivo de texto/código
schipia-qwen ppl modelo-q4p.qw vocab.qw texto.txt 256

# Empacotar em diretório SQT e verificar integridade
schipia-qwen pack-tree modelo.qw modelo.sqt
schipia-qwen verify-tree modelo.sqt

# Gerar texto (CPU dinâmica, CUDA ou Vulkan) ou JSON estritamente válido (RFC 8259)
schipia-qwen generate modelo-q4p.qw vocab.qw 'Explique o que é RAID 10.' 64
schipia-qwen generate-json modelo-q4p.qw vocab.qw 'Retorne JSON com campos status e resumo.' 128
SCHIPIA_GPU=1 schipia-qwen generate modelo-q4p.qw vocab.qw 'Explique o que é RAID 10.' 64
```

## Tokenizar texto com o modelo instalado

```sh
schipia-tokenize "$MODEL/vocab.sct_tokens" 'Olá, São Paulo!'
schipia-tokenize "$MODEL/vocab.sct_tokens" --file entrada.txt
```

A saída é uma linha de IDs. O vocabulário do Tucano instalado usa as regras
correspondentes ao modelo; não remova os arquivos que acompanham esse vocabulário.

## Converter um vocabulário independente

```sh
convert_vocab json tokenizer.json meu-vocab.sct_tokens
convert_vocab sentencepiece modelo.vocab meu-sentencepiece.sct_tokens
convert_vocab lines vocab.txt minhas-linhas.sct_tokens
```

Cada destino é um diretório novo. `json` aceita vocabulários em mapas token→ID e
estruturas de vocabulário compatíveis de Hugging Face. `sentencepiece` recebe um
arquivo textual com token e score separados por tabulação. `lines` recebe um
token por linha, sem linhas vazias. IDs são preservados quando explícitos ou
atribuídos pela ordem das entradas, conforme o formato.

Essa conversão genérica importa somente o vocabulário. Não reproduz todo o
tokenizador original, normalizações, BPE, WordPiece ou regras Unigram. Ela não
substitui o importador específico de um modelo treinado. Um arquivo SentencePiece
binário `.model`, um GGUF ou um `merges.txt` isolado não são entradas suportadas.
Marcadores como `▁`, `Ġ` e `##` permanecem literais nessa conversão genérica.

Tokens têm de 1 a 256 bytes; conflitos de IDs ou tokens são rejeitados. A opção
avançada `--embedding-stride BYTES` associa um passo por ID, sem criar embeddings;
normalmente não é necessária para testar um vocabulário independente.

## Avaliar previsão de texto

```sh
OMP_NUM_THREADS=4 schipia-eval "$MODEL/model.sct_model" "$MODEL/vocab.sct_tokens" \
  /usr/share/schipia/fixtures/historias-pt.txt 8 128
```

Argumentos finais: número de histórias e máximo de tokens por história.
Padrões: 8 e 128. Arquivos próprios devem usar UTF-8 e separar histórias com a
linha `<|endoftext|>`. O vocabulário precisa corresponder ao modelo.

| Campo da saída | Como interpretar |
|---|---|
| `scored_tokens` | Quantidade de previsões efetivamente avaliadas. |
| `mean_nll`, `perplexity` | Erro de previsão; menor costuma ser melhor no mesmo corpus. |
| `top1` | Fração de próximos tokens acertados pela escolha mais provável. |
| `forward_tokens_s` | Taxa de processamento das previsões medidas. |
| `median_us`, `p95_us` | Latência mediana e percentil 95, em microssegundos. |
| `peak_rss_kib` | Pico de memória residente, em KiB. |
| `perf_available` | Se os contadores de hardware estavam disponíveis. |

Compare sempre o mesmo texto, modelo, limite e número de threads. Perplexidade
não mede criatividade, segurança infantil nem a qualidade de uma história inteira.
Contadores de ciclos do avaliador cobrem a thread principal; não representam a
soma do trabalho de todas as threads numa execução paralela.

Para comparar sem a aceleração de consultas, acrescente `--no-hot-cache` depois
dos dois argumentos numéricos. Builds com esparsidade também aceitam
`SCT_SPARSITY=0.3` no ambiente; compare com 0 e confira a qualidade, além da taxa.

## Administrar contexto diretamente por IDs

Para quem já tem IDs válidos do tokenizador:

```sh
schipia-context new "$MODEL/model.sct_model" "$STATE/contexto-ids" 7
schipia-context state "$MODEL/model.sct_model" "$STATE/contexto-ids" 7
schipia-context sequence "$MODEL/model.sct_model" "$STATE/contexto-ids" 8
schipia-context add "$MODEL/model.sct_model" "$STATE/contexto-ids" 7 675
```

`new` cria o diretório e a primeira sequência; `sequence` cria outro ID dentro
dele; `state` consulta; `add` acrescenta um ou mais IDs. No último exemplo, 675 é
um ID do vocabulário Tucano; para seu texto, obtenha os IDs com `schipia-tokenize`.
Para histórias, prefira `engine_run`, que já faz a conversão do texto.
Não misture contextos administrados diretamente por IDs com sessões textuais já
existentes: crie diretórios independentes para esses usos.

## Demonstrações sintéticas

`engine_run demo DIRETORIO [SEED]` e `schipia-context model ARQUIVO [SEED]`
criam modelos de demonstração sem treinamento. Servem para verificar comandos,
não para produzir histórias legíveis. Não os confunda com o Tucano fornecido.


## Catálogo completo em `bin/`, `lib/` e `include/`

Com `export LD_LIBRARY_PATH="$PWD/lib:${LD_LIBRARY_PATH:-}"`:

### CLIs de produção e conversão
- `bin/engine_run`: geração, modo interativo, inspeção, chat (`--chat`), `--out-of-core`, `--sparse` e memória associativa (`memory-put` / `memory-get`).
- `bin/schipia-server`: servidor HTTP persistente (`GET /health`, `POST /v1/completions`, `POST /v1/chat/completions`).
- `bin/schipia-import-gguf`: importador direto GGUF v2/v3 -> Q4 + BPE (`F32`/`F16`/`BF16`/`Q8_0`/`Q4_0`/`Q4_K`).
- `bin/schipia-import-tucano` e `bin/schipia-import-llama`: importadores para pesos Tucano/HuggingFace e `llama2.c`.
- `bin/schipia-pack`: empacotador (`--q4`, `--q8`, `--tree`, `--page-align`).
- `bin/schipia-tokenize` e `bin/convert_vocab`: tokenização e conversão de vocabulários.
- `bin/schipia-context`: manipulação direta de sequências e checkpoints KV por IDs.
- `bin/schipia-eval`: medição de perplexidade e throughput em corpus de texto.

### Benchmarks e autoverificação
- `bin/bench_kernels`: benchmark de `gemm`, `softmax`, `rmsnorm` e `swiglu` (AVX2/FMA vs escalar/auto-vec).
- `bin/bench_transformer`: benchmark de `sct_forward`, checkpoint/reabertura e leitura KV.
- `bin/bench_engine`: benchmark fim-a-fim da engine (`bench_engine MODEL VOCAB ...`).
- `bin/bench_store` e `bin/bench_tokenizer`: benchmarks da camada de persistência e tokenizador `libschiptree`.
- `bin/test_store`, `bin/test_tokenizer`, `bin/test_kernels`, `bin/test_transformer`, `bin/test_engine`: suíte de testes unitários e validação bit-exact.

### SDK C (`lib/libschipia.so` e `include/`)
- Headers públicos em `include/`: `schipia.h` (guarda-chuva), `engine.h`, `transformer.h`, `tokenizer.h`, `kernels.h`, `memory_store.h`, `vocab_import.h`.
- Biblioteca compartilhada: `lib/libschipia.so` (acompanhada de `libschiptree.so.1.0` e `libschipbase.so` / `libschipjson.so`).
