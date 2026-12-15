# Benchmarks de inferência em CPU

**O Nemotron 3 Ultra 550B gerou 0,106 token/s com o SQT v2** em um Ryzen 5 4600H com 30 GiB de RAM e SSD NVMe. No mesmo teste, o SchipIA com GGUF gerou 0,090 token/s. O SQT v2 reduziu o tempo por token em 14,9% e a energia do pacote da CPU por pedido em 11,7%. O primeiro token demorou 0,70 s a mais e a mediana dos picos de memória do processo subiu 4,7 MiB.

São ensaios de desenvolvimento do SchipIA. A disponibilidade dos recursos depende da versão instalada. As tabelas descrevem este equipamento e estas cargas de trabalho. Cada relatório inclui os dados individuais em CSV.

| Pergunta | Relatório | Dados |
|---|---|---|
| Quanto muda ao converter o Ultra para SQT v2? | [Tamanho, velocidade, energia e qualidade](sqt-v2.md) | [6 execuções finais](sqt-v2.csv) e [6 piloto](sqt-v2-piloto.csv) |
| Como os três motores executaram o mesmo Ultra IQ3_M? | [SchipIA, llama.cpp e Ollama em GGUF](ultra-io.md) | [12 execuções contínuas e 6 com controle térmico](ultra-io.csv) |
| Quanto tempo leva para começar a resposta com 4k, 8k e 16k tokens? | [Qwen2.5 Coder 1.5B e Nemotron 3 Nano 4B](prefill-4k-16k.md) | [60 execuções](prefill-4k-16k.csv) e [2 testes adicionais](prefill-16k-registros.csv) |

## Como conferir os resultados

- **Ultra.** Agrupe por motor ou formato e, quando houver, por fase. Para cada resposta de sete tokens, divida a diferença entre `last_s` e `first_s` por seis. A taxa em tokens/s é o inverso da mediana desses tempos. A abertura entra no primeiro token. A coluna `total_s` inclui o encerramento. Mantenha o piloto e a série final separados.
- **Contexto longo.** Agrupe por modelo, motor e tamanho aproximado de entrada. Use a mediana de `first_s` e `first_j` e o máximo de `rss_peak_mib`. Confira também `text` e `output_tokens`. Houve respostas incompletas e erros de contagem. Os testes de 16k usam modelos menores que o Ultra.
- **Memória e energia.** RSS mede páginas residentes dos processos observados. Os pesos continuam no SSD e o cache do sistema pode consumir memória adicional. Os joules medidos via RAPL cobrem o pacote da CPU e incluem outras cargas. O consumo do SSD fica fora dessa medição.
- **Limite da comparação.** O ensaio SQT v2 começou com o SSD a até 60 °C e alterou a quantização. A comparação dos três motores usou GGUF em sequência contínua. Para comparar motores, use apenas as linhas da mesma fase desse segundo ensaio.
