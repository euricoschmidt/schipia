# SchipIA 0.21.1

Distribuição binária da **SchipIA 0.21.1** — motor de inferência nativo em C11 para modelos de linguagem (CPU e GPU opcional), servidor HTTP compatível com a API OpenAI, ferramentas de linha de comando, cabeçalhos C e exemplos compiláveis.

## Benchmarks experimentais em CPU

O [relatório de dezembro de 2026](benchmarks/2026-12/README.md) compara **SchipIA, llama.cpp e Ollama** em CPU, com os CSV de cada execução. Os perfis automáticos do Qwen 1,5B e do Nano 4B acertaram a sequência nas 18 rodadas de contexto longo, de 4K a 16K.

O [teste de lotes do Ultra 550B](benchmarks/ultra-lotes-2026-12/README.md) mediu **0,1353 token/s** no padrão novo e 0,1306 na versão anterior reavaliada. A leitura caiu para 18,08 GB/token e a energia do pacote da CPU para 149,3 J/token. A meta de 1 token/s continua aberta.

Na série anterior, o [Ultra 550B em três textos livres](benchmarks/ultra-texto-2026-12/README.md) registrou **0,149 token/s** com Nano e 150,5 J/token de CPU. As três saídas coincidiram com o SQT v2 sem Nano. A configuração final teve uma rodada por tarefa.

O [teste anterior do Ultra com 64 e 128 tokens](benchmarks/ultra-2026-12/README.md) mediu **0,144 token/s em texto livre e 0,511 na contagem** com SQT v2 + Nano adaptativo. O consumo mediano do pacote da CPU foi de 170,1 e 55,9 J/token, respectivamente. A geração variou com a aceitação das propostas. A versão pública do kit 0.21.1 segue inalterada.

## O que a SchipIA 0.21.1 oferece

- **Inferência local em CPU e GPU opcional**: execução nativa em x86_64 (AVX2 / AVX-512) e ARM64 (NEON), com suporte opcional a CUDA e Vulkan.
- **Modelos suportados**: famílias **Qwen2 / Qwen2.5 / Qwen3** (densos e MoE) e **NVIDIA Nemotron-3 / Nemotron-H** (híbridos **Mamba-2 SSM + LatentMoE + Atenção**), até 160 camadas e contexto de até 128K tokens, com importação direta de **Safetensors** e **GGUF v3**.
- **Formatos de quantização**: `BF16`, `Q8`, `Q4`, `Q4P`, `Q4P-HQ` e **`MXFP4`** (OCP Microscaling, `4,25` bits/peso).
- **Servidor OpenAI multi-slot (`schipia-qwen-server`)**:
  - Continuous Batching com até 32 slots concorrentes (`--slots N`).
  - **Paged KV Cache** sob demanda com compartilhamento zero-copy de prefixos, Copy-on-Write, pinning anti-LRU e **persistência em disco via `libschiptree`** (`--kv-cache-dir DIR`).
  - Streaming **SSE**, **Tool Calling** restrito por JSON Schema, `response_format` JSON estruturado e **Reasoning Parser** (`reasoning_content` separado de `content`).
- **Speculative Decoding exato**: aceleração sem perda de qualidade com modelo draft (`--draft MODEL`) ou **prompt-lookup / n-gram** sem modelo extra (`--spec-ngram K`).
- **Atenção Híbrida SWA + NoPE**, **Multi-LoRA** em tempo de execução e **Gramática JSON nativa** (RFC 8259).

## Instalação via APT (Debian 13 / amd64)

Configure o repositório uma vez (como root, omita `sudo`):

```sh
sudo apt update
sudo apt install ca-certificates curl
curl -fsSLo /tmp/schip-apt-setup.sh https://deb.schip.com.br/setup.sh
sudo sh /tmp/schip-apt-setup.sh
```

Instale ou atualize a SchipIA:

```sh
sudo apt update
sudo apt install schipia
```

Para compilar aplicações em C/C++ contra a biblioteca `libschipia`, instale também `schipia-dev`.

## Instalação e testes com este kit

```sh
sha256sum -c SHA256SUMS
make             # compila os exemplos com include/ e lib/ deste kit
make check       # executa as verificações locais
make clean       # limpa os artefatos temporários de build
```

Detalhes adicionais sobre instalação e configuração do APT estão em [INSTALL.md](INSTALL.md) e [APT.md](APT.md).

## Documentação

| Guia | Conteúdo |
|---|---|
| [USO.md](USO.md) | Comandos CLI (`schipia-qwen`), servidor OpenAI (`schipia-qwen-server`), variáveis de ambiente e exemplos `curl` |
| [MODELOS.md](MODELOS.md) | Arquiteturas suportadas, importação GGUF/Safetensors, formatos de quantização e uso de memória |
| [API.md](API.md) | Referência da API C pública (`qwen.h`, `qwen_tools.h`, `schipia.h`) e compilação de clientes |
| [DESEMPENHO.md](DESEMPENHO.md) | Métricas de referência da versão `0.21.1` e como reproduzir benchmarks localmente |
| [CHANGELOG.md](CHANGELOG.md) | Resumo dos recursos da versão `0.21.1` |
| [LICENCIAMENTO.md](LICENCIAMENTO.md) | Termos de uso e licença ([LICENSE](LICENSE)) |
