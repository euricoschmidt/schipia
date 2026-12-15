# Benchmarks do SchipIA

**[Resultados atuais • dezembro de 2026](2026-12/README.md)**

No Ryzen 5 4600H, os perfis automáticos do Qwen 1,5B e do Nano 4B completaram as 18 verificações de contagem em 4K, 8K e 16K. No Ultra 550B, o Nano como auxiliar reduziu a geração de 10,77 para 4,25 s/token em aritmética curta, com aumento do RSS de 517 para 2.649 MiB. O resultado varia com a aceitação das propostas.

| Ensaio | CSV |
|---|---|
| Qwen 1,5B e 7B e Nano 4B • SchipIA, llama.cpp e Ollama | [30 pedidos curtos](2026-12/cpu.csv) |
| Contexto longo e acerto das respostas | [81 pedidos](2026-12/long.csv) |
| KV FP16, Q8 e Q4 | [9 pedidos](2026-12/kv.csv) |
| Ultra GGUF, SQT v2, SQT v2 + Nano e cache de especialistas | [12 pedidos SchipIA](2026-12/ultra.csv), [3 llama.cpp](2026-12/ultra-llama.csv) e [pergunta aberta](2026-12/open.csv) |
| Q8, Q4P, Q4P-HQ, calibrado e MXFP4 | [15 avaliações de perplexidade e concordância](2026-12/quality.csv) |

A [série anterior](https://github.com/euricoschmidt/schipia/tree/b79a5046d11528aaab4d8849ac52fb3798a430dc/benchmarks) permanece no histórico para consulta. As comparações atuais usam apenas medições desta rodada.
