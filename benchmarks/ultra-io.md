# Ultra 550B IQ3_M após a otimização do prefill

> **Série histórica.** Para os resultados atuais, consulte a [rodada de dezembro de 2026](2026-12/README.md).

**A meta de 1 token/s não foi alcançada.** O ganho mais consistente aconteceu antes da primeira resposta. A geração continuou limitada pelo volume de pesos necessário a cada novo token. [CSV das 18 execuções finais](ultra-io.csv).

## Comparação dos motores

Medianas de três execuções por motor, sem pausa térmica imposta. O tempo até o primeiro token inclui abrir o modelo. A geração considera somente os seis intervalos entre os sete tokens. Os valores de RSS e energia são, respectivamente, a mediana dos picos e a mediana da energia total do pacote da CPU.

| Motor | Primeiro token (s) | Geração (s/token) | Tokens/s | Total (s) | RSS (MiB) | CPU (kJ) |
|---|---:|---:|---:|---:|---:|---:|
| SchipIA anterior | 37,18 | 11,15 | 0,090 | 105,15 | 534,2 | 2,08 |
| SchipIA atualizado | 31,98 | 11,94 | 0,084 | 104,92 | 532,5 | 2,03 |
| llama.cpp b13171 | 329,96 | 25,45 | 0,039 | 483,97 | 22.911,4 | 8,66 |
| Ollama 0.40.22 | 447,57 | 29,69 | 0,034 | 624,54 | 22.840,6 | 11,73 |

Na sequência contínua, o tempo mediano por token do SchipIA **subiu 7,1%** em relação ao binário anterior. A energia do pedido caiu 2,4%, mas a energia após o primeiro token passou de 210,3 para 217,8 J/token. Um dos intervalos de geração atingiu 21,87 s, dos quais 16,55 s foram medidos na fila de leitura. Três repetições não permitem separar todos os efeitos da carga do sistema e da temperatura.

## Controle com resfriamento do SSD

Repetimos três pares dos dois binários do SchipIA, alternando a ordem e aguardando o sensor do NVMe de modelos ficar abaixo de 60 °C antes de cada início. As seis leituras iniciais foram de 59,85 °C. Os resultados são separados da comparação com os outros motores.

| Mediana | Anterior | Atual |
|---|---:|---:|
| Primeiro token | 35,99 s | 30,01 s |
| Geração | 11,251 s/token | 11,245 s/token |
| Tempo total | 103,63 s | 97,63 s |
| Pico de RSS | 511,1 MiB | 511,1 MiB |
| Energia do pedido | 2.290 J | 2.144 J |
| Energia após o primeiro token | 220,2 J/token | 219,8 J/token |
| Leitura contabilizada pelo sistema | 328,44 GB | 326,92 GB |

Neste controle, o primeiro token chegou 16,6% antes e a energia total caiu 6,4%. Não há evidência de ganho relevante na velocidade dos tokens seguintes. O tempo de resfriamento não faz parte das medições.

## Mudanças e limites

- Os kernels AVX2 para Q8_0 e IQ3_S compartilham pesos entre quatro entradas. O teste numérico compara os produtos com o GGML em 2.048 valores de saída. A fila AIO antecipa as projeções conhecidas entre camadas durante o prefill. A geração de um token usa planejamento por camada.
- A última camada MoE não guarda estado. Só calculamos a posição necessária para os logits nessa camada, preservando as atualizações recorrentes e de atenção das anteriores. Em um controle separado com 69 tokens (64 + 5), o tempo interno até o primeiro token passou de 101,59 para 67,31 s. O ID coincidiu (35168). Uma execução por versão com texto sintético repetitivo.
- O orçamento opcional `SCHIPIA_ULTRA_CACHE_MIB` é zero por padrão. O piloto de 8.192 MiB durante o desenvolvimento aproveitou páginas recuperáveis do Linux para matrizes Q8_0. As leituras por token após o prefill caíram de 39,09 para 30,57 GB, à custa de até 8.115 MiB adicionais em páginas de arquivo, além do RSS do processo. Por isso esse modo ficou fora da configuração e das medições finais.
- No modo padrão cada novo token ainda requer cerca de 39,09 GB de leituras diretas, incluindo alinhamento. A 1 token/s seriam necessários cerca de 39 GB/s mantendo esse padrão. Mesmo descontando a espera explícita pela fila, só os produtos escalares ocuparam cerca de 4 s por token. A meta exigiria reduzir tanto a movimentação de pesos quanto o trabalho por token.

## Procedimento

Ryzen 5 4600H, 30 GiB de RAM, seis núcleos físicos, CPU, mesmo GGUF em duas partes ou unificado sem requantização, contexto 4.096, temperatura zero, 15 tokens ChatML de entrada e sete de saída. Nas 18 execuções a pergunta `3+4=?` resultou em `3 + 4 = 7`. Isso testa desempenho em um exemplo curto, sem estabelecer equivalência de qualidade em outras tarefas.

A entrada ChatML foi `<|im_start|>user\n3+4=?<|im_end|>\n<|im_start|>assistant\n<think></think>`, com `\n` representando uma quebra de linha. O SHA-256 do GGUF unificado foi `8c852b59c75c16f160bdba2624fbf7ba5972c421e2dcccf0fad8a9199e546502`. O serviço 0.40.22 isolado e temporário usou `LLAMA_ARG_REPACK=0` e aquecimento padrão. O llama.cpp usou `--no-repack --no-warmup`. Cada medição começou sem o modelo carregado no motor. O Ollama já tinha o daemon em execução. O cache do Linux não foi limpo. O RSS dos executáveis veio de wait4 e o do Ollama da soma amostrada do serviço e filhos a cada 100 ms. Não equivale à memória total da máquina. A energia RAPL do pacote da CPU inclui outras cargas e exclui a energia do SSD. A fase contínua usou rodadas separadas por motor e ordem alternada entre as duas versões finais do SchipIA. O campo `decode_j_per_token` divide a diferença de energia entre a primeira saída e o fim do pedido por seis. Campos vazios identificam métricas não coletadas.
