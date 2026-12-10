# Notas da Versão — SchipIA 0.21.1

## 0.21.1 (2026-12-09)
- **Validação em checkpoint real `NVIDIA-Nemotron-3-Nano-4B` (GGUF v3 → `Q4P`)**:
  - Importador GGUF estendido para `Q4_1` e `Q5_K`, metadados em array por camada (`feed_forward_length`, `head_count_kv`), achatamento 2D de `ssm_a`/`ssm_d`/`ssm_norm.weight` e flag `a_is_direct` para `ssm_a` negativo direto.
  - Motor atualizado com **Partial RoPE** (`rope_dim < head_dim`) e camadas MLP densas **$\text{ReLU}^2$ não-gated** (sem `gate_proj`).
  - Importador de vocabulário (`schipia-qwen vocab`) compatível com `tokenizer.json` com `normalizer: null` e qualquer pattern BPE moderno (Nemotron-3, Llama-3, Qwen).

## 0.21.0 (2026-12-09)

### Arquiteturas Híbridas e Inferência
- **Arquitetura Híbrida Mamba-2 (SSM) + LatentMoE + Atenção (família NVIDIA Nemotron-3 / Nemotron-H)**:
  - Kernel nativo **Mamba-2** em C11 (convolução causal 1D depthwise + SiLU, recorrência diagonal SSM paralelizada por head, gate SiLU + RMSNorm por grupo) com estado recorrente de tamanho constante por slot (`qw_fork_slot`, `qw_reset`) e suporte a todos os formatos quantizados (`Q4P`, `Q4`, `MXFP4`, `Q8`, `BF16`).
  - **Camadas heterogêneas** autodetectadas por camada (`Transformer`, `Mamba-2`, `Atenção pura`, `MoE/MLP puro`) em `qw_forward`, `qw_prefill` e `qw_batch_forward`, mantendo 100% de retrocompatibilidade binária.
  - **LatentMoE**: suporte às projeções latentes (`fc1_latent_proj` / `fc2_latent_proj`) com roteador Sigmoid + bias, ativação $\text{ReLU}^2$ não-gated, `expert_norm` opcional e `shared_expert`.
  - Importação **GGUF v3** nativa para `nemotron_h`, `nemotron_h_moe` e `nemotron3`, além de `qwen2`, `qwen3`, `qwen2moe` e `qwen3moe` (até 160 camadas, contexto até 128K tokens).
- **Formatos de quantização**: `BF16`, `Q8`, `Q4`, `Q4P`, `Q4P-HQ` e **`MXFP4`** (OCP Microscaling E2M1 + E8M0, `4,25` bits/peso com quantização seletiva para MoE).
- **Atenção Híbrida SWA + NoPE** (`qw_set_swa`, `--swa WINDOW[:PATTERN]`), **Multi-LoRA em tempo de execução** e **Gramática JSON nativa (RFC 8259)**.

### Escala, Cache e Aceleração
- **Paged KV Cache com Prefix Sharing físico, CoW, Pinning e persistência via `libschiptree`**: páginas FP16 de 16 tokens alocadas sob demanda, compartilhamento zero-copy entre slots, proteção anti-LRU (`qw_paged_kv_pin_prefix`) e persistência incremental em árvore `Tschiptree` com demand-load $O(\log N)$ pós-restart (`--kv-cache-dir DIR`).
- **Speculative Decoding exato**: modelo draft (`qw_spec_create`, `--draft MODEL`) e **prompt-lookup / n-gram** sem modelo extra (`qw_spec_create_ngram`, `schipia-qwen spec-ngram`, `--spec-ngram K`), com saída idêntica byte-a-byte em greedy e rejeição exata em amostragem.

### Servidor OpenAI e Ferramentas
- **Servidor HTTP/SSE multi-slot (`schipia-qwen-server --slots N`)**: Continuous Batching com até 32 slots simultâneos, streaming SSE, Tool Calling restrito por JSON Schema, `response_format` estruturado e **Reasoning Parser** (`--reasoning-parser auto|qwen3|ergo|none`) expondo `reasoning_content` separado de `content`.
- **Central de ajuda integrada (`schipia-helpdesk`)** com memória persistente e recuperação semântica local.
