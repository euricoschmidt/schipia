# Ultra 550B em texto livre · verificação em lotes · 16/12/2026

**O SchipIA atingiu 0,1353 token/s no conjunto de três textos.** A meta de 1 token/s exigiria mais 7,4 vezes a velocidade medida. Os dois ajustes diminuíram as leituras por token e aumentaram o número de tokens gerados por passagem do Ultra.

[9 medições do SchipIA](runs.csv) · [Textos e hashes de referência](../ultra-texto-2026-12/answers.csv) · [Método, equipamento e pedidos originais](../ultra-texto-2026-12/README.md)

## Resultados agregados

| SQT v2 + Nano | Anterior | Padrão novo | Lote amplo |
|---|---:|---:|---:|
| Decode (token/s) | 0,1306 | **0,1353** | 0,1345 |
| Tempo total das três execuções (s) | 2.398 | 2.323 | 2.347 |
| Leitura direta no decode (GB/token) | 18,70 | 18,08 | **17,86** |
| Passagens de decode | 128 | 122 | **119** |
| Tokens por passagem | 2,23 | 2,34 | **2,39** |
| Aceitos / propostos | 157 / 330 | 163 / 341 | 166 / 350 |
| Alternativas aproveitadas / verificadas | 5 / 13 | 8 / 22 | 10 / 31 |
| CPU (J/token) | 157,2 | 149,3 | **148,1** |
| Mediana dos picos RSS (MiB) | 2.503,4 | 2.507,4 | **2.483,1** |
| Maior pico RSS (MiB) | 2.509,6 | 2.507,9 | **2.507,2** |

Na comparação desta rodada, o padrão foi 3,6% mais rápido, leu 3,3% menos dados por token e gastou 5,0% menos energia por token. A mediana de RSS subiu 4 MiB e o máximo caiu 1,7 MiB. A aceitação passou de 47,6% para 47,8%. Os 176 GB de leitura evitada no conjunto representam tráfego de dados. Os pesos SQT v2 continuam ocupando 255,61 GB.

O Nano estima a probabilidade acumulada de cada continuação. A política corta caudas pouco prováveis e permite verificar uma alternativa sem interromper o caminho principal. O padrão limita os lotes ramificados a quatro linhas, incluindo a raiz. O lote amplo admite cinco. Os lotes lineares podem crescer até 23 propostas. A decisão final continua sendo do Ultra.

## Variação entre tarefas

| Texto | Saída | Anterior (token/s) | Padrão (token/s) | Amplo (token/s) | J/token anterior → padrão |
|---|---:|---:|---:|---:|---:|
| Fotossíntese | 64 | 0,1235 | 0,1198 | 0,1543 | 161,8 → 166,0 |
| Conto | 96 | 0,1242 | 0,1265 | 0,1255 | 166,6 → 155,2 |
| Cidade | 128 | 0,1399 | 0,1531 | 0,1332 | 147,8 → 136,5 |

O padrão piorou em velocidade e energia na fotossíntese. O lote amplo perdeu velocidade em cidade. Os nove textos corresponderam byte a byte às respectivas referências anteriores do SQT v2 sem Nano, verificadas por SHA-256. Essa verificação cobre os trechos avaliados. Não mede qualidade geral ou contexto longo.

### Limites da medição

Uma execução de cada configuração por texto, sem outros motores. O lote amplo (`pilot`) foi medido primeiro. A versão anterior (`anterior`) e o padrão novo (`auto`) foram medidos em pares, invertendo a ordem no conto. As opções foram reunidas no mesmo executável após as medições. Os mesmos textos orientaram os ajustes. A variação entre rodadas impede atribuir com confiança diferenças pequenas ao motor. A versão anterior havia registrado 0,1487 token/s na série passada, acima dos três resultados desta rodada.

Ryzen 5 4600H, seis threads em núcleos físicos, CPU, NVMe, SQT v2 e Nano. Sensor do SSD entre 57,85 e 59,85 °C no início e 77,85 a 79,85 °C ao final. A temperatura pode afetar a comparação. Energia RAPL do pacote de CPU durante toda a execução, dividida pelos 288 tokens de saída. Exclui SSD e consumo total da máquina. RSS mede o processo. Decode usa 285 intervalos após o primeiro token por resposta, divididos pela soma dos tempos entre o primeiro e o último fragmento. A leitura direta usa o mesmo conjunto de intervalos.

No padrão novo, as esperas por leitura somaram 985 s e os produtos matriciais 1.002 s. O orçamento para a meta seria 285 s no total. Mesmo que toda a espera fosse eliminada, os produtos matriciais sozinhos ainda excederiam esse orçamento em 3,5 vezes.

A publicação inclui apenas resultados e documentação. O kit público continua na versão anterior.
