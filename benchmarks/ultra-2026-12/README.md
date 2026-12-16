# Nemotron 3 Ultra 550B • geração em CPU com 64 e 128 tokens

**0,144 token/s em texto livre e 0,511 token/s em contagem.** A meta de 1 token/s permanece aberta. O ganho de velocidade do Nano adaptativo frente ao Nano anterior foi de cerca de 2% no texto, dentro da variação observada, e de 2,33 vezes na contagem. As duas tarefas têm comprimentos e conteúdos diferentes. Não é possível atribuir a diferença de velocidade só ao comprimento.

[30 medições individuais](runs.csv) · [Trechos gerados e hashes SHA-256](answers.csv) · [Ensaio anterior de sete tokens](../2026-12/README.md)

## Explicação em português • 64 tokens

“Explique em português como funciona a fotossíntese. Escreva três parágrafos sobre a luz, a água e o carbono.”

| Perfil | 1º token (s) | Geração (tok/s) | Faixa (tok/s) | Total (s) | RSS (MiB) | CPU (J/token) | GB/token¹ |
|---|---:|---:|---:|---:|---:|---:|---:|
| SQT v2 | 52,25 | 0,099 | 0,097–0,100 | 688,54 | 552,8 | 194,6 | 28,89 |
| SQT v2 + Nano anterior | 56,08 | 0,141 | 0,140–0,145 | 502,58 | 2700,4 | 173,4 | 20,26 |
| SQT v2 + Nano adaptativo | 56,36 | 0,144 | 0,135–0,147 | 494,38 | 2598,5 | 170,1 | 19,86 |
| SchipIA GGUF | 54,24 | 0,066 | 0,063–0,073 | 1029,01 | 527,4 | 253,0 | 39,09 |
| llama.cpp GGUF | 381,61 | 0,036 | 0,035–0,037 | 2139,89 | 24115,6 | 650,2 | — |

O Nano adaptativo acertou 34 de 92 propostas por rodada. Diante de rejeições, o motor retomou o estado do Nano 18 vezes por pedido. A mediana de energia por token caiu cerca de 2% e o pico mediano de RSS diminuiu 102 MiB em relação ao perfil anterior. O primeiro token levou 0,28 s a mais.

## Contagem • 128 tokens

“Conte de 1 a 100, em algarismos separados por vírgulas, sem explicações. Comece com 1.”

| Perfil | 1º token (s) | Geração (tok/s) | Faixa (tok/s) | Total (s) | RSS (MiB) | CPU (J/token) | GB/token¹ |
|---|---:|---:|---:|---:|---:|---:|---:|
| SQT v2 | 54,80 | 0,093 | 0,082–0,094 | 1414,88 | 551,1 | 194,5 | 28,89 |
| SQT v2 + Nano anterior | 55,67 | 0,219 | 0,219–0,238 | 635,02 | 2684,1 | 105,0 | 12,65 |
| SQT v2 + Nano adaptativo | 52,80 | 0,511 | 0,455–0,512 | 301,74 | 2609,3 | 55,9 | 5,12 |
| SchipIA GGUF | 55,13 | 0,063 | 0,063–0,064 | 2066,86 | 523,5 | 256,8 | 39,09 |
| llama.cpp GGUF | 382,89 | 0,035 | 0,034–0,036 | 3971,27 | 24117,9 | 596,2 | — |

O Nano acertou 118 de 120 propostas por rodada. A leitura direta caiu 60% e a energia por token caiu 47% frente ao Nano anterior. Mesmo aqui, os produtos matriciais medidos após o primeiro token ocuparam aproximadamente 144 s na rodada mediana para 127 intervalos. A computação por si só ainda ultrapassa o orçamento de um segundo por token.

## Qualidade e funcionamento

Em todas as repetições, o SQT v2 sozinho e as duas variantes com Nano produziram os mesmos bytes. O SchipIA GGUF e o llama.cpp também coincidiram entre si, excluindo duas quebras de linha finais da CLI do llama.cpp. A resposta de fotossíntese difere entre GGUF e SQT v2. A conversão SQT v2 altera a precisão de projeções do Mamba. A igualdade entre perfis SQT nestas duas tarefas não garante qualidade equivalente em outros textos. O limite de geração cortou ambas as respostas antes da conclusão.

O Nano 4B propõe tokens. O Ultra verifica cada lote e aceita apenas o prefixo que coincide com suas escolhas determinísticas. O perfil anterior propunha até três tokens. O novo começa com três e pode chegar a 23 após acertos consecutivos. A confiança do Nano limita o lote. O motor pode recuperar o estado recorrente do auxiliar após rejeições, processa sua saída em blocos e agrupa leituras assíncronas. A medição combina essas mudanças. O perfil sem Nano continua disponível para menor RSS.

## Método

- Ryzen 5 4600H, 30 GiB de RAM, SSD NVMe, seis núcleos físicos, sem GPU. Cada pedido abre um novo processo. Três execuções por perfil e tarefa com 42 tokens ChatML de entrada, janela de 4.096 posições e geração greedy. Cada rodada começou com o sensor do NVMe em até 60 °C. O resfriamento fica fora dos tempos. O cache do sistema não foi limpo.
- A linha anterior usa o executável preservado antes das mudanças. Os demais perfis SchipIA usam o novo motor. SQT v2 ocupa 255,61 GB e requer o vocabulário. Com o auxiliar, os pesos do Nano ocupam mais 2,45 GB aproximadamente. Os dois motores GGUF usam o mesmo IQ3_M de 265,74 GB. llama.cpp b13171 em mmap, sem aquecimento, sem reempacotamento e sem BOS adicional. O Ollama está fora desta série porque a cópia unificada do Ultra excederia o espaço livre.
- Medianas de cada métrica e intervalo mínimo–máximo da taxa de geração. A taxa divide os 63 ou 127 intervalos pelo tempo entre primeira e última saída. Tokens verificados juntos podem chegar em rajadas. O tempo total inclui abertura e encerramento. RSS é o pico por processo via wait4 e exclui parte do cache de arquivos do Linux. A energia por token divide os joules do pacote da CPU via RAPL durante o pedido completo pelo número de tokens gerados. Inclui outras cargas do pacote e exclui o SSD.
- ¹ Leituras diretas de matrizes do Ultra por intervalo após a primeira saída. A coluna `disk_gb` usa a contabilidade do sistema no pedido completo. Traços indicam dados ausentes. `sha256` cobre stdout bruto e `content_sha256` o conteúdo sem o delimitador da CLI.
- Ensaio da versão em desenvolvimento. Os binários do kit 0.21.1 permanecem inalterados.
