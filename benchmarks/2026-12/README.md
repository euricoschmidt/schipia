# Inferência em CPU • dezembro de 2026

O SchipIA acertou a sequência pedida em **18 de 18 testes de contexto longo** nos perfis automáticos do Qwen2.5 Coder 1,5B e do Nemotron 3 Nano 4B. No Ultra 550B, o Nano como modelo auxiliar reduziu a mediana de geração de **10,77 para 4,25 s/token** no pedido aritmético. O pico típico de memória do processo subiu de 517 para 2.649 MiB. A meta de 1 token/s continua aberta.

Esta série substitui as tabelas experimentais anteriores. São resultados da versão em desenvolvimento, posteriores ao kit 0.21.1. **135 execuções de desempenho com três repetições por cenário**, mais um par exploratório e 15 avaliações de perplexidade. Cada tabela usa medianas, inclusive dos picos de RSS, exceto a faixa de tempo e a contagem de acertos. A qualidade de uma tarefa de contagem não representa a qualidade geral em diálogo.

## Pedidos curtos

[30 execuções](cpu.csv) com janela de 4.096 posições e limite de 40 tokens. O tempo até o primeiro trecho e o tempo total incluem a comunicação HTTP. A geração mede os intervalos entre o primeiro e o último trecho. Algumas respostas usam espaços depois da vírgula e outras não. Isso muda quantos números cabem em 40 tokens.

| Modelo / motor | Pesos¹ (GB) | Início (s) | Geração (tok/s) | Total (s) | RSS (MiB) | CPU (J) | Sequência |
|---|---:|---:|---:|---:|---:|---:|---:|
| Qwen 1.5B / SchipIA | 0,99 | 0,81 | 29,42 | 2,15 | 1065,0 | 49,5 | 3/3 |
| Nano 4B / SchipIA | 2,45 | 2,04 | 12,59 | 5,13 | 2117,8 | 114,2 | 3/3 |
| Qwen 1.5B / llama.cpp | 0,99 | 0,46 | 30,49 | 1,74 | 1742,6 | 50,5 | 3/3 |
| Nano 4B / llama.cpp | 2,84 | 2,07 | 11,29 | 5,52 | 3843,2 | 141,1 | 3/3 |
| Qwen 1.5B / Ollama | 0,99 | 0,97 | 17,19 | 3,24 | 1250,2 | 74,9 | 3/3 |
| Nano 4B / Ollama | 2,84 | 2,50 | 10,09 | 6,40 | 5095,9 | 154,1 | 3/3 |
| Qwen 1.5B / HQ | 1,07 | 0,71 | 30,84 | 1,97 | 1136,0 | 49,5 | 3/3 |
| Qwen 7B / SchipIA | 4,56 | 3,72 | 7,64 | 8,83 | 3911,7 | 194,6 | 3/3 |
| Qwen 7B / llama.cpp | 4,68 | 2,40 | 7,74 | 7,42 | 7777,1 | 187,3 | 3/3 |
| Qwen 7B / Ollama | 4,68 | 3,37 | 6,83 | 9,02 | 4915,8 | 227,7 | 3/3 |

¹ Pesos e vocabulário nativo do SchipIA ou arquivo GGUF dos outros motores, em GB decimais. HQ identifica o SchipIA Q4P-HQ. Os arquivos Q4P vieram dos GGUF usados pelos outros motores, com requantização. A comparação combina diferenças de motor e de formato.

O Nano teve a menor mediana de tempo total e de energia no SchipIA. O llama.cpp iniciou e terminou primeiro nos dois Qwen. A vantagem de memória do SchipIA foi mais pronunciada no 7B frente ao llama.cpp, com redução de cerca de 50% no RSS.

## Contextos de 4K, 8K e 16K

[81 execuções](long.csv). A coluna **Sequência** conta respostas cujo texto, após remover espaços, começa com a contagem correta até pelo menos 11 e é prefixo da contagem até 100. O limite de 40 tokens impede terminar a tarefa inteira. Os perfis automáticos do SchipIA também alcançaram 40 tokens em todas as rodadas. O CSV preserva cada texto e seu comprimento.

| Perfil | Entrada | Início (s) | Mín–máx (s) | RSS (MiB) | CPU até início (J) | Sequência |
|---|---:|---:|---:|---:|---:|---:|
| Qwen 1.5B / SchipIA | 4K | 28,34 | 28,3–28,7 | 1411,6 | 604,6 | 3/3 |
| Qwen 1.5B / SchipIA | 8K | 64,64 | 64,3–64,9 | 1411,6 | 1370,3 | 3/3 |
| Qwen 1.5B / SchipIA | 16K | 162,12 | 161,4–162,5 | 1411,6 | 3445,6 | 3/3 |
| Qwen 1.5B / Q4P KV Q8 | 4K | 24,78 | 24,7–24,8 | 1190,9 | 542,2 | 0/3 |
| Qwen 1.5B / Q4P KV Q8 | 8K | 57,79 | 57,3–57,9 | 1190,9 | 1265,8 | 3/3 |
| Qwen 1.5B / Q4P KV Q8 | 16K | 146,92 | 146,8–147,1 | 1190,9 | 3246,6 | 1/3 |
| Qwen 1.5B / HQ | 4K | 28,14 | 26,9–28,5 | 1262,0 | 581,5 | 0/3 |
| Qwen 1.5B / HQ | 8K | 64,66 | 61,5–67,1 | 1262,0 | 1345,2 | 3/3 |
| Qwen 1.5B / HQ | 16K | 161,11 | 155,0–163,6 | 1262,0 | 3375,7 | 3/3 |
| Qwen 1.5B / Calibrado | 4K | 26,61 | 26,5–26,6 | 1261,9 | 582,8 | 2/3 |
| Qwen 1.5B / Calibrado | 8K | 60,78 | 60,7–61,3 | 1261,9 | 1348,3 | 3/3 |
| Qwen 1.5B / Calibrado | 16K | 154,11 | 154,1–154,4 | 1261,9 | 3406,2 | 3/3 |
| Nano 4B / SchipIA | 4K | 108,77 | 107,7–109,1 | 2260,1 | 2400,4 | 3/3 |
| Nano 4B / SchipIA | 8K | 221,82 | 221,7–221,9 | 2260,1 | 4885,5 | 3/3 |
| Nano 4B / SchipIA | 16K | 460,08 | 458,5–460,3 | 2260,1 | 10088,5 | 3/3 |
| Qwen 1.5B / llama.cpp | 4K | 40,32 | 38,7–41,0 | 2955,4 | 853,0 | 3/3 |
| Qwen 1.5B / llama.cpp | 8K | 96,97 | 96,7–120,2 | 3069,9 | 2103,7 | 3/3 |
| Qwen 1.5B / llama.cpp | 16K | 267,35 | 260,0–279,9 | 3297,5 | 5831,8 | 3/3 |
| Nano 4B / llama.cpp | 4K | 131,54 | 126,9–141,1 | 5256,4 | 2830,2 | 3/3 |
| Nano 4B / llama.cpp | 8K | 282,39 | 272,3–285,1 | 5565,6 | 6040,8 | 3/3 |
| Nano 4B / llama.cpp | 16K | 581,65 | 568,8–595,0 | 5939,9 | 12522,8 | 3/3 |
| Qwen 1.5B / Ollama | 4K | 93,36 | 84,1–99,2 | 1695,4 | 1847,2 | 3/3 |
| Qwen 1.5B / Ollama | 8K | 268,48 | 257,8–282,1 | 1697,1 | 5820,1 | 3/3 |
| Qwen 1.5B / Ollama | 16K | 956,63 | 903,4–993,0 | 1698,7 | 20400,8 | 3/3 |
| Nano 4B / Ollama | 4K | 187,95 | 185,9–202,5 | 5508,0 | 3880,4 | 3/3 |
| Nano 4B / Ollama | 8K | 451,29 | 451,1–497,0 | 5556,7 | 9672,9 | 3/3 |
| Nano 4B / Ollama | 16K | 1233,31 | 1222,6–1279,7 | 5738,9 | 26852,9 | 3/3 |

O Nano passou a usar atenção sem rotação posicional no caminho Nemotron-H importado, como na [referência b13171](https://raw.githubusercontent.com/ggml-org/llama.cpp/b13171/src/models/nemotron-h.cpp). No Qwen 1,5B, o perfil automático escolheu KV FP16. Em 16K, custou 15,20 s e 220,7 MiB adicionais frente ao KV Q8, com três acertos contra um. Os perfis HQ e Calibrado desta tabela usaram KV Q8 forçado. O Calibrado vem de uma fonte Q8 distinta, por isso a tabela de perplexidade abaixo é mais adequada para comparar as quantizações.

## Memória do cache KV

[9 execuções](kv.csv) com os mesmos pesos Q4P do Qwen 1,5B, janela de 16.640 posições e entrada de 4K. Aqui o servidor só recebe entradas de 4K. Na série longa o processo também atende 8K e 16K e pode manter páginas residentes entre pedidos.

| Perfil | Entrada | Início (s) | Mín–máx (s) | RSS (MiB) | CPU até início (J) | Sequência |
|---|---:|---:|---:|---:|---:|---:|
| Qwen 1.5B / FP16 | 4K | 25,71 | 25,6–25,8 | 1178,3 | 561,2 | 3/3 |
| Qwen 1.5B / Q8 | 4K | 24,81 | 24,7–24,9 | 1121,4 | 546,1 | 0/3 |
| Qwen 1.5B / Q4 | 4K | 83,17 | 77,4–89,6 | 1097,1 | 1929,6 | 0/3 |

O KV Q4 teve o menor RSS e o maior custo de processamento. Com o KV Q8 a sequência terminou em 10 em todas as tentativas de 4K. O FP16 foi o único perfil que passou nas três.

## Nemotron 3 Ultra 550B

> Este teste de sete tokens foi sucedido pela [comparação de 64 e 128 tokens](../ultra-2026-12/README.md).

[12 execuções do SchipIA](ultra.csv) e [3 do llama.cpp](ultra-llama.csv) em CPU. Pergunta `3+4=?`, 15 tokens de entrada, 7 de saída, 6 intervalos. Todas produziram `3 + 4 = 7`. A geração em lote pode entregar vários tokens juntos. A taxa efetiva é o inverso da mediana do tempo por token. Cada pedido abriu o modelo. A janela de 4.096 posições é a capacidade configurada.

| Perfil | Início (s) | s/token | tok/s | Total (s) | RSS (MiB) | CPU (J) | GB diretos/token |
|---|---:|---:|---:|---:|---:|---:|---:|
| sqt | 30,62 | 10,77 | 0,093 | 95,36 | 516,8 | 1762,3 | 28,89 |
| draft | 28,62 | 4,25 | 0,235 | 54,34 | 2649,0 | 1322,0 | 13,25 |
| experts | 31,08 | 9,49 | 0,105 | 88,82 | 1329,6 | 1826,0 | 28,44 |
| schipia | 32,84 | 11,99 | 0,083 | 106,28 | 511,4 | 2062,7 | 39,09 |
| llama.cpp | 335,21 | 25,92 | 0,039 | 492,62 | 18326,8 | 8908,4 | — |

- **schipia e llama.cpp** usam o mesmo GGUF IQ3_M em duas partes, 265,74 GB. O llama.cpp usou mmap, sem aquecimento e sem reempacotar os pesos. O Ollama ficou fora desta série do Ultra porque a união dos arquivos exigiria mais espaço livre. [Comparação histórica com Ollama](https://github.com/euricoschmidt/schipia/blob/b79a5046d11528aaab4d8849ac52fb3798a430dc/benchmarks/ultra-io.md).
- **sqt** usa SQT v2 com 255,61 GB. O pacote reúne os pares de matrizes dos especialistas e converte 96 projeções Q8 do Mamba em Q4P. Essa conversão tem perda de precisão. O índice libschiptree é usado na abertura. As medições não isolam seu efeito.
- **draft** acrescenta o Nano 4B local, com até três propostas por lote. O Ultra verifica as propostas e só incorpora o prefixo aceito ao estado recorrente. Os 12 candidatos foram aceitos nas três execuções somadas. O tempo total mediano caiu 43% frente ao SQT v2 sozinho e a energia da CPU caiu 25%. A memória da tabela inclui o Nano. Para usar esse perfil é preciso ter também os pesos do Nano.
- **experts** acrescenta ao SQT v2 até 1.024 MiB para matrizes de especialistas recorrentes. Houve 289 acertos em 12.902 consultas por execução. Após acrescentar uma verificação de memória disponível, repetimos este perfil em bloco separado. A geração variou de 8,41 a 10,73 s/token e a energia mediana superou a do SQT v2 sozinho. A economia de leitura foi pequena e esse cache permanece opcional.
- **GB diretos/token** conta apenas leituras diretas de matrizes do Ultra após o primeiro token. A coluna `disk_gb` usa a contabilidade do sistema para o pedido completo. Não se deve atribuir zero a valores ausentes.

**Pergunta aberta.** Em [um par adicional](open.csv), perguntamos “Explique como funciona a fotossíntese em linguagem simples.” O Nano teve 3 de 6 propostas aceitas. Os dois perfis produziram o mesmo início de resposta em sete tokens. O tempo total foi de 120,70 s no SQT v2 e 79,35 s com Nano. Um trecho curto não mede a qualidade de uma explicação completa nem garante igualdade em outros pedidos.

## Qualidade por quantização

[15 avaliações](quality.csv) no Qwen2.5 Coder 1,5B. O Q8 nativo é a fonte dos quatro perfis. Os textos de teste são distintos da calibração. As colunas mostram perplexidade em 76, 69 e 62 posições, respectivamente. Cada previsão recebe o prefixo correto. Menor perplexidade indica maior probabilidade atribuída ao texto de referência. A última coluna conta quantas vezes o token mais provável coincidiu com o do Q8.

| Perfil | MB | Português | Código | JSON | Top 1 igual ao Q8 |
|---|---:|---:|---:|---:|---:|
| q8 | 1640,8 | 10,610 | 2,097 | 8,509 | 207/207 |
| q4p | 986,2 | 11,782 | 2,278 | 9,109 | 175/207 |
| q4p-hq | 1060,5 | 12,190 | 2,252 | 10,328 | 185/207 |
| calibrated | 1060,5 | 11,133 | 2,233 | 9,490 | 186/207 |
| mxfp4 | 1024,2 | 12,949 | 2,437 | 10,568 | 186/207 |

O perfil calibrado reduziu a perplexidade nos três textos em relação ao HQ convencional, com o mesmo tamanho. Em JSON, o Q4P simples foi melhor que os dois. A amostra é pequena. O teste de JSON mede probabilidade textual. Em teste funcional separado, Q4P, HQ e calibrado completaram a suíte do servidor Qwen2.5 com seleção de ferramenta, resposta após o retorno, streaming, restrições de esquema e tratamento de erros.

## Método e limites

- Ryzen 5 4600H, 30 GiB de RAM, NVMe, seis núcleos físicos, inferência sem GPU. llama.cpp b13171 e Ollama 0.21.1. Um pedido por vez. Seleção determinística. Ordem por blocos de motores e perfis, sem limpar cache do Linux nem impor temperatura inicial ao SSD. As diferenças pequenas podem refletir temperatura e carga.
- Para modelos menores, servidores aquecidos com um pedido curto, três rodadas, comprimentos crescentes por rodada. Texto “Contexto. ” repetido 1.344, 2.709 ou 5.440 vezes antes da instrução “Conte de 1 a 100, em algarismos, separados por vírgulas. Comece em 1 e não acrescente explicações.” O sistema inclui a identificação da rodada e do tamanho. A janela longa tem 16.640 posições. O SchipIA usa mensagens de chat e os outros recebem ChatML. O número de tokens processados varia com o template e o reaproveitamento de prefixos.
- RSS soma processos e filhos em amostras de 50 ms para servidores. Para o Ultra, usa o pico do processo informado por wait4. RSS não representa toda a memória do sistema nem o cache do SSD. A energia RAPL inclui outras cargas no pacote da CPU e exclui o SSD. A coluna `first_j` termina no primeiro trecho e `total_j` no fim do pedido.
- Os CSV permitem recalcular as tabelas. Esta publicação contém documentação e resultados. A reprodução da inferência depende da versão experimental e dos respectivos pesos.
