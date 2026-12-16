# Benchmarks do SchipIA

**[Resultados atuais • dezembro de 2026](2026-12/README.md)**

O [Ultra com 64 e 128 tokens](ultra-2026-12/README.md) chegou a 0,144 token/s no texto livre e 0,511 na contagem. [30 medições](ultra-2026-12/runs.csv) e [saídas com hashes](ultra-2026-12/answers.csv). A tabela abaixo preserva a série anterior de sete tokens e os ensaios dos modelos menores.

| Ensaio | CSV |
|---|---|
| Qwen 1,5B e 7B e Nano 4B • SchipIA, llama.cpp e Ollama | [30 pedidos curtos](2026-12/cpu.csv) |
| Contexto longo e acerto das respostas | [81 pedidos](2026-12/long.csv) |
| KV FP16, Q8 e Q4 | [9 pedidos](2026-12/kv.csv) |
| Ultra GGUF, SQT v2, SQT v2 + Nano e cache de especialistas | [12 pedidos SchipIA](2026-12/ultra.csv), [3 llama.cpp](2026-12/ultra-llama.csv) e [pergunta aberta](2026-12/open.csv) |
| Q8, Q4P, Q4P-HQ, calibrado e MXFP4 | [15 avaliações de perplexidade e concordância](2026-12/quality.csv) |

A [série anterior](https://github.com/euricoschmidt/schipia/tree/b79a5046d11528aaab4d8849ac52fb3798a430dc/benchmarks) permanece no histórico para consulta. As comparações atuais usam apenas medições desta rodada.
