# Histórico de versões — SchipIA

Todas as mudanças relevantes publicadas no repositório APT (`https://deb.schip.com.br`) e no kit público.

## 0.20.0 (2026-12-02)
- **Paged KV Cache persistente via `libschiptree` com demand-load O(log N) e Pinning (`qw_paged_kv_pin_prefix`, `qw_paged_kv_save`, `qw_paged_kv_load`, `--kv-cache-dir DIR`)**: páginas físicas seladas de 16 tokens são indexadas diretamente em árvore `Tschiptree` (`paged_kv.sct` + `paged_kv.bin` alinhado a 4 KB) com carregamento sob demanda em `O(log N)` na primeira requisição pós-restart (`prefill` **5,4× mais rápido**, `0,38s → 0,07s` em `Coder-1.5B`), persistência incremental (grava apenas páginas novas) e pinning anti-LRU para prefixos de sistema e ferramentas.
- **Prompt-Lookup / N-gram Speculative Decoding (`qw_spec_create_ngram`, `schipia-qwen spec-ngram`, `--spec-ngram K`)**: aceleração especulativa com zero modelo extra usando histórico de n-gramas do prompt e saída, com verificação exata greedy e por amostragem (`100%` byte-a-byte idêntico ao decode normal).
- **Reasoning Parser OpenAI (`--reasoning-parser auto|qwen3|ergo|none`)**: separa automaticamente blocos `<think>...</think>` em `reasoning_content` vs `content` tanto em respostas JSON quanto em streaming SSE (`delta.reasoning_content`), mantendo compatibilidade direta com agentes de código.
- **Atenção Híbrida SWA + NoPE (`qw_set_swa`, `--swa WINDOW[:PATTERN]`)**: suporte a Sliding Window Attention com camadas globais NoPE (padrão híbrido `3:1` estilo Ergo/Gemma 3) em `qw_forward`, `qw_prefill` e `qw_batch_forward` (`diff = 0,00e+00`).
- **MXFP4 (OCP Microscaling E2M1 + E8M0) e Primitivas MoE de nova geração (`qw_quantize_tree_mxfp4`, `schipia-qwen quantize-mxfp4`, `qw_moe_select_topk_ex`)**: formato nativo `type=6` (17 bytes/32 pesos = `4,25` bits/peso) com quantização seletiva em MoE (routed experts em MXFP4; atenção, `shared_expert` e `lm_head` em Q8), além de roteador Sigmoid + bias, ativação $\text{ReLU}^2$ não-gated, `expert_norm` opcional e `first_k_dense`.

## 0.19.0 (2026-12-01)
- **Paged KV Cache com compartilhamento físico de prefixos e Copy-on-Write (`src/qwen_paged_kv.c`, `qw_enable_paged_kv`, `SCHIPIA_PAGED_KV=1`)**: páginas físicas de 16 tokens em `FP16` alocadas 100% sob demanda (zero reserva prévia de RAM), tabela hash de prefixos encadeados (estilo RadixAttention / vLLM Automatic Prefix Caching) com `refcount` e CoW automático entre slots concorrentes (`max_diff = 0.000e+00`, eviction LRU).
- **Speculative Decoding com verificação exata (`src/qwen_speculative.c`, `qw_spec_*`, CLI `schipia-qwen spec` e `--draft MODEL` no servidor)**: gera `K` tokens no modelo draft e valida `[pending_tok, d_0..d_{k-1}]` em um único `qw_prefill_logits` no target (sem `qw_forward` extra), suportando vocabulários com padding diferente na mesma família (ex.: `Coder-1.5B` `151.936` → `Coder-7B` `152.064`) com saída 100% byte-a-byte idêntica em greedy e rejeição exata em amostragem.
- **Servidor OpenAI multi-slot concorrente (`schipia-qwen-server --slots N`)**: pool de até 32 slots (`--slots 4` por padrão) com Paged KV ativado automaticamente, threads de I/O HTTP/SSE desacopladas e loop dedicado de Continuous Batching (`qw_batch_forward`) atendendo múltiplos clientes simultâneos com streaming SSE, tool calling restrito por JSON Schema e compartilhamento físico de prefixo (`prefill` 3,8× mais rápido nos clientes concorrentes).

## 0.18.3 (2026-12-01)
- **Prefill `BF16` ~10× mais rápido (`6×16` BLIS em L1)**: novo `sct_matvec_rows_bf16_batch` / `sct_bf16_batch_avx2_raw` com painel transposto de 16 KiB em L1 e 12 acumuladores YMM (zero spill), levando o prefill de 512 tokens em 4 threads (`i7-9700`) de `11,7` para `114,1 tok/s` no `Coder 1.5B` e de `4,2` para `43,2 tok/s` no `Qwen3-4B`.
- **Prefill `Q4P` +16% a +18% mais rápido (`prefill_panel_q4p_f32`)**: micro-kernel `6×16` AVX2 FMA em L1 sobre painel `Q4P` descompactado uma única vez por lote com ativações em FP32 (`Coder 1.5B`: `96,7 → 114,3 tok/s`; `Qwen3-4B`: `37,0 → 43,3 tok/s`; `Coder 7B`: `22,2 → 25,7 tok/s`), além de `q4p_quantize_x_i8` vetorizada em AVX2.
- **Qualidade 4 bits aprimorada (`Q4P` e `Q4P-HQ`)**: `sct_q4_quantize_row_mse` com assimetria `max_pos/7` vs `max_neg/8` + refinamento analítico de mínimos quadrados; `Q4P-HQ` agora protege também `v_proj` (todas as camadas) e `down_proj` nas camadas críticas (`Qwen3-4B` PT-BR PPL `9,477 → 9,196`).
- **Robustez do `schipia-qwen-server`**: fechamento de `qw_constraint *call` em caminhos de erro, cancelamento imediato da geração quando o cliente SSE desconecta (`!st->failed`) e `prompt_tokens_details.cached_tokens` no chunk SSE com `include_usage`.

## 0.18.2 (2026-11-30)
- **Chamada de ferramentas (tool calling) compatível com a API da OpenAI**: novo `schipia-qwen-server` com `POST /v1/chat/completions` aceitando `tools`, `tool_choice` (`auto`, `none`, `required` ou função nomeada) e `parallel_tool_calls`, devolvendo `tool_calls` e `finish_reason: "tool_calls"`, com e sem streaming SSE; também `response_format` `json_object`/`json_schema`.
- **Gramática restrita por esquema** (`qw_constraint_*`, `include/qwen_tools.h`): dentro de `<tool_call>` o modelo só consegue emitir `{"name": <ferramenta declarada>, "arguments": <objeto válido para o JSON Schema dela>}`; tipos, `required`, `enum`, chaves desconhecidas e repetidas são barrados token a token. A amostragem escolhe só entre candidatos validados (correto também com temperatura).
- **Template de chat Qwen3 e Qwen2.5 em C** (`qw_chat_render`), byte a byte igual ao `apply_chat_template` do Transformers em 11 gabaritos (`tests/fixtures/chat`).
- **Chamadas escritas como texto** (comuns no Qwen2.5-Coder, sem `<tool_call>`) são reconhecidas quando a resposta inteira é uma chamada válida para o esquema.
- **Laço de agente barato**: cada requisição reaproveita o prefixo em comum com a anterior (`qw_prefill_cached`); o uso informa `prompt_tokens_details.cached_tokens`.
- **Serviço e publicação**: `schipia-qwen.service` (desabilitado por padrão, núcleos 0–3, `Nice=10`) e `deploy-qwen.sh DOMINIO` (HTTPS com Let's Encrypt, chave de API no Nginx, limites por IP, streaming sem buffer).
- Testes: `test_qwen_tools` (no `run_checks.sh`) e `test_qwen_server.sh MODELO VOCAB [qwen3|qwen2.5]` de ponta a ponta.
- **Correção no helpdesk (rejeição de contribuição)**: respostas dadas a partir de uma contribuição aprovada ficavam gravadas como diálogos (`source: learned:N`) e continuavam sendo reaproveitadas pela memória depois que o curador rejeitava a contribuição. Agora o diálogo herda a proveniência (seguindo também `learned:dialogue:N`) e some junto com a fonte rejeitada. Defeito anterior à 0.18.2; `test_helpdesk_http` linha 86 voltou a passar com o modelo.

## 0.18.1 (2026-11-29)
- **Correção de `quantize-q4`, `quantize-q4p` e `quantize-q4p-hq` com origem BF16/FP32**: `pack_tree_internal` agora expande tensores `BF16` (`type=16`) e `FP32` (`type=32`) antes de quantizar (em vez de copiá-los sem conversão); tensores `embed`, `lm_head` e `router` em `BF16`/`FP32` são convertidos para `Q8` para manter máxima precisão e ativar os caminhos rápidos `q4p_fast` e `qw_batch_forward`.
- **Paridade bit-a-bit entre `qw_batch_forward` e `qw_forward` em Q4P (`max_diff = 0.000e+00`, `8/8` idêntico no `qw_scheduler`)**: a atenção em `qw_batch_forward` passou a usar exatamente o mesmo `sct_softmax` de 2 passes do `qw_forward`, eliminando a diferença de `~5e-8` que podia cruzar fronteiras de arredondamento `int8` no `Q4P` em sequências longas.
- **Kernels AVX-512 VNNI tornados *opt-in* (`SCHIPIA_AVX512_VNNI=1`)**: em CPUs Xeon com AVX-512, o padrão passa a usar o caminho AVX2 `int8×int8` já validado em produção (evitando o gargalo de 16 reduções horizontais por bloco no kernel VNNI atual até a reescrita com acumulação vetorial e validação em hardware AVX-512).
- **CLI, benchmark e documentação**: `schipia-qwen` agora lista todos os subcomandos no `usage:`; `benchmarks/run_suite.sh` funciona mesmo sem `/usr/bin/time` instalado (fallback automático via `date +%s%N`); corrigido o limite de camadas em `MODELOS.md` (160 camadas) e adicionadas notas explícitas de metodologia em `DESEMPENHO.md`.

## 0.18.0 (2026-11-29)
- **Saída estruturada garantida (Gramática JSON RFC 8259)**: autômato determinístico e mascaramento rápido de logits (`qw_json_grammar_*`, CLI `schipia-qwen generate-json`) garantindo 100% de JSON válido para automações, ERPs e tool calling.
- **Scheduler Continuous Batching concorrente (`qw_scheduler`)**: thread dedicada de agendamento que recebe requisições de múltiplas threads simultâneas (`qw_scheduler_generate`), compartilha o `mmap` de pesos entre slots e avança todos os clientes ativos em um único `qw_batch_forward`.
- **Suíte reproduzível de benchmarks (`benchmarks/run_suite.sh`)**: script pronto para auditar prefill, decode, pico de RAM (`KV F16` vs `Q8` vs `Q4`) e perplexidade (`schipia-qwen ppl`) em modelos 4B, 7B, 30B-MoE e 70B+.
- **Novo exemplo em C (`examples/06_json_and_scheduler.c`)**: valida gramática JSON RFC 8259 e atendimento concorrente multi-thread via `qw_scheduler`.

## 0.17.0 (2026-11-28)
- **Continuous Batching / Multi-Slot (`qw_fork_slot` + `qw_batch_forward`)**: permite abrir múltiplos slots de sessão compartilhando o mesmo `mmap` somente-leitura dos pesos (zero duplicação de RAM de pesos) e executar `N` requisições concorrentes em um único forward em lote.
- **Radix Prefix Cache persistente em blocos de 64 tokens (`libschiptree`)**: reutilização automática de qualquer prefixo comum (prompt de sistema, manuais, telas, histórico) entre usuários e sessões diferentes.
- **Multi-LoRA em runtime (`qw_lora_create`, `qw_lora_set_layer`, `qw_set_lora`)**: troca de adaptadores por cliente/aplicativo em `O(1)` sem recarregar o modelo base.
- **KV Cache quantizado em `Q4` (`SCHIPIA_KV_Q4=1`)**: quantização assimétrica 4-bit por cabeça (-72% RAM vs FP16), voltada a contextos de 64K–128K em modelos 70B+.
- **GGUF zero-fricção direto no `qw_open`**: abrir qualquer `.gguf` diretamente cria e reutiliza automaticamente o cache local `<arquivo>.q4p.qw` alinhado por página.
- **Kit público (`kit.py`)**: `make` e `make check` agora compilam e validam os exemplos em C diretamente do ZIP/Git sem exigir o download prévio do `.deb` grande (467 MB).

## 0.16.0 (2026-11-28)
- **Modelos ultra-grandes e contexto até 128K (`131.072`)**: cabeçalho v3 retrocompatível para até **160 camadas**, **4.096 tensores**, `dim <= 16.384`, `hidden <= 65.536`, `heads <= 256`, `vocab <= 300.000` e `rope_scaling` (YaRN/Linear).
- **FlashAttention / Online Softmax em blocos de 64** no prefill: passagem única sobre tiles quentes em L1 sem alocar `scores[heads × context]`.
- **KV Cache quantizado em `Q8` (`SCHIPIA_KV_Q8=1`)**: -48% de RAM no KV cache (ativado automaticamente para `context > 8192` ou `layers > 48`).
- **Quantização mista `Q4P-HQ` + avaliador de perplexidade (`schipia-qwen ppl`)**: `quantize-q4p-hq` e `import-gguf ... q4p-hq` mantêm `embed`, `lm_head` e `router` em `Q8` e o restante em `Q4P`; perplexidade auditada em PT-BR (`Qwen3-4B`: `6,94` Q8 vs `7,46` Q4P com +65% velocidade e -47% RAM).
- **Fusão de kernels em GPU CUDA**: `sct_cuda_matvec_qkv_q4p` e `sct_cuda_ffn_gate_up_swiglu_q4p` (PTX `swiglu_f32` na GPU), reduzindo em até 66% as transferências CPU↔GPU.
- **Micro-tiling `4×1` + prefetch no `FP32` AVX2** (`sct_rows_avx2_raw`).

## 0.15.1 (2026-11-27)
- **Kernels nativos AVX-512 VNNI (`vpdpbusd`)**: micro-kernel `4×4` em 32 registradores sem *spilling*, com dispatch automático em runtime (`sct_has_avx512_vnni()`).
- **Tensor Cores em PTX puro (`sm_75+`)**: kernel `q4p_tc_m16n8k8` (`mma.sync.aligned.m16n8k8.row.col.f32.f16.f16.f32`) para lotes (`m >= 8`), alcançando `0,944 ms` para `m=32` (`0,0295 ms/tok`, 18,5× mais throughput/token vs FP32 na GTX 1650).
- **Atenção causal em prefill com K/V contíguo pré-descompactado**: reduziu o prefill de 1.990 tokens no `subspace` de `55,37 s` para `50,49 s` (`58,30 s` total, 1,25× mais rápido que `llama.cpp` com metade da RAM).

## 0.15.0 (2026-11-26)
- **Formato `Q4P` (`type=5`)**: blocos 4×4 intercalados + MSE + AVX2 `int8×int8` (`maddubs`) + fusão QKV/SwiGLU + região OpenMP única no decode.
- **Runtime MoE (`qwen3_moe`, `qwen2_moe` e *shared experts*)**: experts alinhados a `4096 B`, streaming `mmap` sob demanda, mapa de calor LFRU persistente, prefetch assíncrono em thread dedicada (`MADV_WILLNEED`), eviction (`MADV_COLD`) e prefill agrupado por expert (`qw_moe_mlp_batch`).
- **Importador GGUF v2/v3 → `Q4P`** (`schipia-qwen import-gguf`, suportando `F32/F16/BF16/Q4_0/Q8_0/Q4_K/Q6_K`).
- **Backends GPU zero-dependência (`dlopen`)**: CUDA (`libcuda.so.1`) e Vulkan 1.0 (`libvulkan.so.1` com SPIR-V 1.0 embutido) com cache LRU automático de VRAM.
- **Threads dinâmicas (`sct_auto_threads`)**: respeita `OMP_NUM_THREADS`, cota `cgroup v2` e reserva 2 núcleos em servidores com ≥6 cores.
- **Exemplos em C no kit público** (`examples/01..05`).
