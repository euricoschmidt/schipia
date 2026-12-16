# Desempenho do SchipIA

O [teste de lotes do Ultra 550B](benchmarks/ultra-lotes-2026-12/README.md) mediu **0,1353 token/s** no padrão novo e 0,1306 na versão anterior reavaliada. A leitura caiu para 18,08 GB/token e a energia do pacote da CPU para 149,3 J/token. A meta de 1 token/s continua aberta.

Na série anterior, o [Ultra 550B em três textos livres](benchmarks/ultra-texto-2026-12/README.md) registrou **0,149 token/s** com Nano e 150,5 J/token de CPU. As três saídas coincidiram com o SQT v2 sem Nano. A configuração final teve uma rodada por tarefa.

**Ultra 550B** · [Geração de 64 e 128 tokens com Nano adaptativo, memória, energia e conferência das respostas](benchmarks/ultra-2026-12/README.md).

Consulte a [comparação atual e a metodologia](benchmarks/2026-12/README.md) e o [índice de dados em CSV](benchmarks/README.md). A série inclui Qwen 1,5B e 7B, Nano 4B e Ultra 550B. As referências a seguir documentam a versão distribuída no kit.

## Histórico do kit 0.21.1

Medições de referência realizadas em **CPU x86_64 AVX2 (8 núcleos físicos, 4 threads)** com CPU ociosa, usando modelos quantizados nativos da SchipIA. Os valores variam conforme largura de banda de memória, geração de CPU e número de threads.

## 1. Throughput em CPU (4 threads, prompt de 512 tokens)

| Modelo | Formato | Prefill (tok/s) | Decode (tok/s) |
|---|---|---:|---:|
| Qwen2.5-Coder 1.5B | `Q4P` | 114,3 | 31–37 |
| Qwen2.5-Coder 1.5B | `BF16` | 114,1 | — |
| Qwen3 4B | `Q4P` | 43,3 | 12–14 |
| Qwen3 4B | `BF16` | 43,2 | — |
| Qwen2.5-Coder 7B | `Q4P` | 25,7 | 7,7 |
| **NVIDIA Nemotron-3-Nano 4B** *(híbrido Mamba-2 + $\text{ReLU}^2$ + GQA)* | `Q4P` | 22,7 *(4t)* / 24,7 *(6t)* | **17,9** *(4t)* / **19,4** *(6t)* (`2,04 GB` RSS) |

## 2. Servidor multi-slot, Paged KV e Persistência (`libschiptree`)

Medições no `schipia-qwen-server` com `Qwen2.5-Coder 1.5B (Q4P, 4 threads)`:

| Cenário | Sem cache / 1ª chamada | Com Paged KV (hit zero-copy) | Ganho no prefill |
|---|---:|---:|---:|
| 4 clientes concorrentes com mesmo prefixo (`--slots 4`) | `0,69 s` (`cached=0`) | `0,18 s` (`cached=32`) | **3,8× mais rápido** |
| Persistência em disco via `libschiptree` após **restart completo** (`--kv-cache-dir`) | `0,38 s` (`cached=0`) | `0,07 s` (`cached=32`) | **5,4× mais rápido** |

## 3. Speculative Decoding (verificação exata)

| Modo | Configuração | Resultado | Paridade vs baseline |
|---|---|---|---|
| Draft model (`--draft`) | `Coder-7B Q4P` + `Coder-1.5B Q4P` (`k=5`, 4 threads) | `8,04 tok/s` (`55,3%` aceitação) vs `7,74 tok/s` | **100% idêntico byte-a-byte** |
| Prompt-lookup (`--spec-ngram`) | `Coder-1.5B Q4P` (zero modelo extra) | `30–37 tok/s` conforme repetição de contexto | **100% idêntico byte-a-byte** |

## 4. Reproduzir benchmarks localmente

O script [benchmarks/run_suite.sh](benchmarks/run_suite.sh) permite medir prefill, decode, escalonamento de threads e uso de RAM no seu próprio hardware:

```sh
bash benchmarks/run_suite.sh --help
```
