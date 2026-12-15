# SQT v2 para o Nemotron 3 Ultra 550B

> **Série histórica.** Para os resultados atuais, consulte a [rodada de dezembro de 2026](2026-12/README.md).

O perfil Ultra usa dois arquivos em `models/ultra/sqt-v2/`. O arquivo `weights.sqt` contém o cabeçalho, os descritores e todos os pesos. O índice `tensors.sct` da libschiptree associa os nomes aos descritores na abertura. Depois disso, a inferência calcula os deslocamentos diretamente. O vocabulário continua em `models/nemotron/vocab.qw`. O leitor não precisa dos GGUF para executar o pacote.

A opção `--pack` converte as 96 projeções Q8_0 do Mamba-2 em Q4P. Isso introduz perda de precisão. Os demais tipos, incluindo IQ3_S dos especialistas, são preservados. A alternativa `--pack-lossless` mantém também as projeções originais e requer mais espaço. Essa opção não foi aferida com o Ultra completo. O perfil é específico para a topologia de 927 tensores do Ultra e usa a ABI little-endian de 64 bits do projeto. A leitura dos outros formatos nativos segue disponível.

Os dados são alinhados a 4 KiB. Cada par de matrizes de entrada e saída de um mesmo especialista fica junto no arquivo. O roteador escolhe 22 de 512 por camada MoE. O leitor usa a fila AIO ou o mapeamento do arquivo. No backend AVX2, as ativações Q4P são preparadas uma vez por projeção e os pesos de quatro linhas são usados para dois tokens de cada vez. O ganho observado inclui a nova quantização, a disposição física e os kernels. Este teste não isola um ganho atribuível à libschiptree.

## Resultados

Medianas de três execuções por formato, alternando a ordem em cada par. CPU Ryzen 5 4600H, seis núcleos físicos, janela de 4.096 posições e sem GPU. Antes de cada rodada, o sensor do SSD estava em até 60 °C. Mesmo prompt ChatML `3+4=?` com 15 tokens, geração determinística e limite de sete tokens. Nas seis execuções, a saída foi `3 + 4 = 7`.

| Medida | GGUF IQ3_M | SQT v2 |
|---|---:|---:|
| Pesos e índice (GB decimais) | 265,74 | 255,61 |
| Primeiro token (s) | 28,02 | 28,72 |
| Geração após o primeiro (s/token) | 11,08 | 9,43 |
| Geração (tokens/s) | 0,090 | 0,106 |
| Pedido completo (s) | 94,61 | 85,40 |
| Leitura direta por token seguinte (GB) | 39,09 | 28,89 |
| Pico de RSS do processo (MiB) | 512,0 | 516,7 |
| Energia da CPU por pedido (J) | 2.046,9 | 1.807,0 |
| Energia após o primeiro token (J/token) | 204,4 | 171,9 |

[Seis medições finais](sqt-v2.csv) e [seis medições piloto](sqt-v2-piloto.csv). O piloto, anterior à reutilização por pares de tokens, obteve 8,24 s/token no SQT v2. Não há evidência de que o último ajuste por si só tenha acelerado o pedido. O valor final variou de 8,18 a 9,47 s/token. A medição considera os seis intervalos entre tokens. O RSS não cobre todo o cache do Linux. A energia do pacote da CPU via RAPL inclui outras cargas e não mede o SSD.

A entrada ChatML foi `<|im_start|>user\n3+4=?<|im_end|>\n<|im_start|>assistant\n<think></think>`, com `\n` representando uma quebra de linha.

## Qualidade e limites

Em uma amostra curta de português e código, os dois formatos escolheram o mesmo token mais provável em 64 de 66 posições, recebendo o prefixo de referência a cada passo. A perplexidade foi 6,106 em GGUF e 6,072 em SQT v2. Essa amostra é insuficiente para estabelecer equivalência de qualidade. No Desktop experimental, o modelo em SQT v2 respondeu “Brasília” à pergunta sobre a capital do Brasil.

A meta de 1 token/s continua em aberto. A mediana de 9,43 s/token corresponde a 0,106 token/s. Mesmo com a redução de 26,1% nas leituras por token, a geração ainda movimenta 28,89 GB por passo. A [comparação entre motores](ultra-io.md) usa o GGUF original e condições térmicas diferentes.
