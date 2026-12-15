# Prefill em CPU com entradas de 4k, 8k e 16k

> **Série histórica.** Para os resultados atuais, consulte a [rodada de dezembro de 2026](2026-12/README.md).

O SchipIA teve a menor mediana de tempo e de energia até o primeiro trecho e o menor pico de RSS entre os três motores em todos os seis cenários. **As respostas não tiveram qualidade equivalente.** No Nemotron de 16k, o primeiro trecho do SchipIA foi “Contexto” em todas as rodadas. A medição indica quanto o motor levou para começar a gerar, sem garantir que a saída seja útil.

## Medições

[Dados das 54 execuções e dos seis controles](prefill-4k-16k.csv). Tempo e energia são medianas até o primeiro trecho de texto. A faixa mostra o menor e o maior tempo. A memória é o maior pico observado durante um pedido inteiro. A última coluna conta respostas com menos de 40 tokens.

| Modelo | Entrada | Motor | N | Tempo (s) | Faixa (s) | RSS (MiB) | CPU (J) | Curtas |
|---|---|---|---:|---:|---:|---:|---:|---:|
| Qwen | 4k | SchipIA | 3 | 24,84 | 24,4–26,3 | 1125,7 | 570,0 | 3 |
| Qwen | 4k | llama.cpp | 3 | 37,85 | 33,4–37,9 | 2152,6 | 796,1 | 0 |
| Qwen | 4k | Ollama | 3 | 77,83 | 76,6–81,8 | 1765,4 | 1757,0 | 0 |
| Qwen | 4k | SchipIA anterior | 1 | 89,14 | 89,1–89,1 | 1140,7 | 2252,6 | 1 |
| Qwen | 8k | SchipIA | 3 | 57,31 | 56,7–61,1 | 1182,6 | 1320,4 | 0 |
| Qwen | 8k | llama.cpp | 3 | 89,18 | 84,8–89,4 | 2271,2 | 1946,3 | 0 |
| Qwen | 8k | Ollama | 3 | 232,18 | 229,6–251,2 | 1769,9 | 5502,9 | 0 |
| Qwen | 8k | SchipIA anterior | 1 | 305,11 | 305,1–305,1 | 1205,0 | 7661,2 | 0 |
| Qwen | 16k | SchipIA | 3 | 145,42 | 144,1–156,5 | 1191,1 | 3354,2 | 2 |
| Qwen | 16k | llama.cpp | 3 | 235,98 | 235,7–241,1 | 2505,0 | 5283,8 | 0 |
| Qwen | 16k | Ollama | 3 | 784,27 | 780,0–878,4 | 1775,7 | 18461,2 | 0 |
| Qwen | 16k | SchipIA anterior | 1 | 1073,70 | 1073,7–1073,7 | 1233,6 | 25966,6 | 0 |
| Nemotron | 4k | SchipIA | 3 | 108,76 | 106,6–115,0 | 2161,2 | 2497,1 | 0 |
| Nemotron | 4k | llama.cpp | 3 | 120,78 | 118,9–131,8 | 4073,4 | 2639,3 | 0 |
| Nemotron | 4k | Ollama | 3 | 164,87 | 162,6–166,8 | 5485,3 | 3765,7 | 0 |
| Nemotron | 4k | SchipIA anterior | 1 | 142,01 | 142,0–142,0 | 2192,4 | 3108,8 | 0 |
| Nemotron | 8k | SchipIA | 3 | 221,71 | 218,7–233,3 | 2195,8 | 5060,0 | 0 |
| Nemotron | 8k | llama.cpp | 3 | 246,85 | 244,2–269,5 | 4382,6 | 5519,8 | 0 |
| Nemotron | 8k | Ollama | 3 | 391,74 | 382,8–399,1 | 5556,1 | 9214,2 | 0 |
| Nemotron | 8k | SchipIA anterior | 1 | 365,24 | 365,2–365,2 | 2257,4 | 8507,6 | 0 |
| Nemotron | 16k | SchipIA | 3 | 458,87 | 456,4–491,3 | 2260,6 | 10406,8 | 3 |
| Nemotron | 16k | llama.cpp | 3 | 522,95 | 521,3–566,5 | 4756,9 | 11881,6 | 0 |
| Nemotron | 16k | Ollama | 3 | 1070,24 | 1058,0–1078,1 | 5665,1 | 25332,6 | 0 |
| Nemotron | 16k | SchipIA anterior | 1 | 1173,41 | 1173,4–1173,4 | 2259,8 | 26863,7 | 1 |

Em 16k, o Qwen passou de 1.073,70 s para 145,42 s e o Nemotron de 1.173,41 s para 458,87 s. O pico de memória do Nemotron ficou 0,8 MiB acima do controle em 16k (0,04%). Nos outros cinco casos o pico caiu. Há só uma execução de controle por tamanho, portanto as diferenças contra a versão anterior são indicativas.

## Conteúdo das respostas

O pedido foi contar de 1 a 100, com limite de 40 tokens. Avaliamos o começo da sequência, pois o limite impede completar a tarefa. O CSV conserva os primeiros 40 caracteres. Os dois motores de referência atingiram o limite em todas as rodadas e mantiveram a ordem no trecho registrado.

- O Qwen do SchipIA parou no 10 nas três rodadas de 4k e em duas de 16k. O controle parou no 10 em 4k e chegou a 40 tokens em 16k. A mudança em 16k merece investigação.
- O Nemotron do SchipIA pulou o 16 em duas rodadas de 4k e omitiu 5 e 6 nas três de 8k. Em 16k, repetiu a palavra do preenchimento. O controle já apresentava os problemas de 8k e 16k.
- No [teste adicional com 1.031 registros variados](prefill-16k-registros.csv), cada modelo recebeu 16.383 tokens no SchipIA. O Qwen chegou a 40 tokens em sequência e o Nemotron contou até 10 e parou. Um teste por modelo não permite isolar a causa nem concluir que o problema está resolvido.

## Ambiente e procedimento

- Ryzen 5 4600H, CPU, seis threads, afinidade 0,2,4,6,8,10 para o cliente e os servidores iniciados por ele. Ollama 0.21.1 em serviço separado com seis threads solicitadas, llama.cpp b13171 e SchipIA local. Uma solicitação por vez, janela de 16.640 tokens, temperatura zero.
- Qwen2.5 Coder 1.5B e Nemotron 3 Nano 4B. Os dois motores de referência usam GGUF. O SchipIA usa pesos convertidos e vocabulário próprio, com cache KV Q8 automático nesta janela. Os arquivos somam 992,4 contra 986,0 MB no Qwen e 2.453,9 contra 2.837,1 MB no Nemotron (SchipIA contra GGUF, MB decimais). O formato dos pesos, o cache e a construção do prompt podem afetar a saída.
- Servidor ou modelo recarregado por rodada, aquecimento curto e três comprimentos crescentes. A ordem dos motores variou entre rodadas. O prefixo de sistema muda com a rodada e o comprimento para evitar reutilização longa. O preenchimento repete “Contexto. ”. As contagens efetivamente processadas variam alguns tokens com o motor. O SchipIA recebe mensagens de chat e os demais recebem o texto formatado em ChatML.
- O cliente mede o tempo até o primeiro trecho não vazio do stream, incluindo HTTP e tokenização. O contador de energia do pacote da CPU via RAPL inclui outras cargas da máquina. A coluna `first_j` termina no primeiro trecho e `package_j` inclui toda a resposta. RSS soma processos e filhos a cada 50 ms e pode contar páginas compartilhadas mais de uma vez. As diferenças de comprimento da saída impedem comparar o tempo total como trabalho equivalente.
- Na primeira rodada do Nemotron no Ollama, corrigimos a coluna de identificação do preenchimento pela ordem dos três tamanhos, confirmada pelas contagens de entrada. Os valores medidos foram preservados.

## Implementação

A atenção global em AVX2 calcula o softmax por blocos e reutiliza chaves e valores entre cabeças agrupadas. A conversão de Q8 ou FP16 ocorre por bloco, evitando expandir o cache completo. O caminho otimizado do Q4P também aceita KV Q8. Na geração, o cálculo dos produtos com as chaves e a soma ponderada dos valores distribuem trabalho entre threads. Os testes cobrem máscaras causais, blocos parciais, cache paginado e comparação com a referência numérica em mais de 16 mil posições.
