# Benchmarks do SchipIA

**[Resultados atuais • dezembro de 2026](2026-12/README.md)**

O [teste de lotes do Ultra 550B](ultra-lotes-2026-12/README.md) mediu **0,1353 token/s** no padrão novo e 0,1306 na versão anterior reavaliada. A leitura caiu para 18,08 GB/token e a energia do pacote da CPU para 149,3 J/token. A meta de 1 token/s continua aberta.

Na série anterior, o [Ultra 550B em três textos livres](ultra-texto-2026-12/README.md) registrou **0,149 token/s** com Nano e 150,5 J/token de CPU. As três saídas coincidiram com o SQT v2 sem Nano. A configuração final teve uma rodada por tarefa.

O [ensaio anterior do Ultra com 64 e 128 tokens](ultra-2026-12/README.md) chegou a 0,144 token/s no texto livre e 0,511 na contagem. [30 medições](ultra-2026-12/runs.csv) e [saídas com hashes](ultra-2026-12/answers.csv). A tabela abaixo preserva a série anterior de sete tokens e os ensaios dos modelos menores.

| Ensaio | CSV |
|---|---|
| Qwen 1,5B e 7B e Nano 4B • SchipIA, llama.cpp e Ollama | [30 pedidos curtos](2026-12/cpu.csv) |
| Contexto longo e acerto das respostas | [81 pedidos](2026-12/long.csv) |
| KV FP16, Q8 e Q4 | [9 pedidos](2026-12/kv.csv) |
| Ultra GGUF, SQT v2, SQT v2 + Nano e cache de especialistas | [12 pedidos SchipIA](2026-12/ultra.csv), [3 llama.cpp](2026-12/ultra-llama.csv) e [pergunta aberta](2026-12/open.csv) |
| Q8, Q4P, Q4P-HQ, calibrado e MXFP4 | [15 avaliações de perplexidade e concordância](2026-12/quality.csv) |

A [série anterior](https://github.com/euricoschmidt/schipia/tree/b79a5046d11528aaab4d8849ac52fb3798a430dc/benchmarks) permanece no histórico para consulta. As comparações atuais usam apenas medições desta rodada.
