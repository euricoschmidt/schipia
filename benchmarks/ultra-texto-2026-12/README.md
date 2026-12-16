# Nemotron 3 Ultra 550B em texto livre · 16 de dezembro de 2026

**0,149 token/s com SQT v2 + Nano em três respostas em português.** A meta de 1 token/s continua aberta. A diferença de 3,2% frente aos 0,144 anteriores está dentro da variação observada. A versão final teve uma execução por tarefa e foi ajustada durante o ensaio. Estes resultados são exploratórios.

[29 execuções em CSV](runs.csv) · [Saídas integrais com SHA-256](answers.csv) · [Série histórica com contagem](../ultra-2026-12/README.md)

## Comparação no mesmo equipamento

| Perfil | Rodadas por texto | Decode (token/s) | Pico RSS típico (MiB) | CPU (J/token) | Leitura direta no decode (GB/token) | Aceitos/propostos | Passagens do Ultra |
|---|---:|---:|---:|---:|---:|---:|---:|
| SQT v2 sem Nano | 1 | 0,076 | 553 | 247,8 | 28,89 | — | 285 |
| Nano anterior | 3 | 0,144 | 2.507 | 157,3 | 18,96 | 163/389 | 122 |
| Duas opções seletivas | 3 | 0,147 | 2.499 | 154,2 | 18,69 | 159/346 | 126 |
| Nano final, janela curta após rejeição | 1 | 0,149 | 2.488 | 150,5 | 18,70 | 157/330 | 128 |

O Nano final propôs 59 tokens a menos. A fração aceita subiu de 41,9% para 47,6%, mas o número absoluto caiu em seis. O Ultra escolheu a segunda opção em 5 das 13 bifurcações. O rendimento caiu de 2,34 para 2,23 tokens por passagem. Houve redução de 4,3% em J/token e de 0,7% no pico típico de RSS frente ao Nano anterior. Usar o Nano demanda cerca de 1,9 GiB adicionais frente ao Ultra sozinho.

| Tarefa | Entrada / saída | Anterior (token/s) | Final (token/s) | Primeiro token final (s) | Tempo total final (s) | RSS final (MiB) | J/token anterior → final |
|---|---:|---:|---:|---:|---:|---:|---:|
| Fotossíntese | 42 / 64 | 0,142 | 0,148 | 54,3 | 480 | 2.433 | 168,1 → 157,9 |
| Conto | 49 / 96 | 0,134 | 0,148 | 53,4 | 696 | 2.488 | 169,9 → 159,3 |
| Cidade | 46 / 128 | 0,154 | 0,150 | 66,3 | 916 | 2.506 | 142,4 → 140,1 |

A resposta de 128 tokens ficou 2,6% mais lenta. No conto o RSS aumentou 9 MiB. O pacote da CPU gastou menos energia por token nas três amostras finais.

## Fidelidade e gargalos

Todas as saídas com Nano coincidiram byte a byte com as respectivas referências SQT v2 sem Nano. O Ultra seleciona cada token por argmax. A verificação isola os estados de atenção e recorrência das alternativas. Os resultados cobrem somente os trechos medidos, com corte pelo limite de tokens. Não avaliam qualidade geral, perplexidade ou contexto longo.

Nos 285 tokens após o primeiro de cada resposta, a espera pelas leituras somou 848 s e os produtos matriciais, 954 s. Mesmo eliminando apenas a espera, o cálculo medido ainda supera o orçamento de 285 s. Mantido o volume atual, 1 token/s exigiria aproximadamente 18,7 GB/s de leitura direta sustentada. O ganho necessário é de 6,7 vezes.

## Controle GGUF de 64 tokens

| Motor | Decode (token/s) | Pico RSS (MiB) | CPU (J/token) |
|---|---:|---:|---:|
| SchipIA GGUF | 0,0617 | 524 | 292,0 |
| llama.cpp b13171 GGUF | 0,0343 | 17.786 | 639,8 |

Uma execução por motor com os mesmos dois arquivos IQ3_M. As saídas GGUF coincidiram ao remover os dois saltos de linha finais da CLI do llama.cpp. O SQT v2 gerou texto diferente do GGUF. A comparação de fidelidade do Nano usa exclusivamente o SQT v2 como referência. Não houve novas medições GGUF para conto e cidade nem execução do Ollama nesta série.

## Método

Ryzen 5 4600H, seis núcleos físicos, seis threads, 30 GiB de RAM utilizável, Linux, NVMe, CPU sem GPU. Pesos IQ3_M em GGUF de 265,74 GB ou SQT v2 de 255,61 GB. Processo novo por amostra, início com sensor do NVMe até 60 °C, cache explícito de especialistas desligado. O RSS do processo exclui o cache de arquivos do sistema fora do processo. Energia RAPL do pacote da CPU desde a inicialização até a saída, incluindo prefill. O valor exclui o consumo do SSD e não representa a tomada.

Decode usa os intervalos entre o primeiro e o último fragmento emitido. Para cada tarefa, calculamos a mediana de cada métrica entre repetições. No agregado, dividimos 285 tokens pela soma dos tempos de decode e a energia total por 288 tokens. O pico típico é a mediana dos três picos por tarefa. GB usa unidades decimais. Campos vazios indicam métricas inaplicáveis ou indisponíveis.

No CSV, `anterior` usa a política linear adaptativa. `pilot` registra o primeiro ensaio com duas opções frequentes, descartado por regressões. `selective` exige diferença de logits até 1 e massa conjunta de pelo menos 75% nas duas primeiras posições da proposta. `auto` também reduz a janela de três para duas propostas após rejeição total e recupera três após acerto. O limite é 23. `sqt` é a referência sem Nano. `schipia` e `llama.cpp` usam GGUF. O teste de fotossíntese orientou o diagnóstico inicial. Os três textos participaram do ajuste.

### Pedidos usados

- **texto** — Explique em português como funciona a fotossíntese. Escreva três parágrafos sobre a luz, a água e o carbono.
- **conto** — Escreva um conto em português sobre uma relojoeira que descobre uma carta no mecanismo de um relógio. Desenvolva a história em quatro parágrafos.
- **cidade** — Em português, explique por que algumas cidades ficam mais quentes que a zona rural. Dê exemplos práticos e discuta os limites de duas soluções.

O formato de conversa inclui apenas o turno do usuário e a abertura da resposta com o bloco de raciocínio vazio. A publicação contém documentação e dados da versão em teste. O kit público permanece inalterado.
