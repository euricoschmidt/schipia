# Notas da Versão — SchipIA 0.20.0

## 0.20.0 (2026-12-02)

### Inferência e Arquitetura
- **Motor C11 completo** para modelos densos e MoE (Qwen2 / Qwen2.5 / Qwen3, até 160 camadas, contexto até 128K tokens) com importação de **Safetensors** e **GGUF v3**.
- **Formatos de quantização**: `BF16`, `Q8`, `Q4`, `Q4P`, `Q4P-HQ` e **`MXFP4`** (OCP Microscaling E2M1 + E8M0, `4,25` bits/peso com quantização seletiva para MoE).
- **Atenção Híbrida SWA + NoPE** (`qw_set_swa`, `--swa WINDOW[:PATTERN]`): suporte a Sliding Window Attention e camadas globais NoPE em `qw_forward`, `qw_prefill` e `qw_batch_forward`.
- **Primitivas MoE modernas**: roteador Softmax ou **Sigmoid + bias**, ativação SwiGLU ou **$\text{ReLU}^2$ não-gated**, normalização opcional por expert (`expert_norm`), `shared_expert` e camadas iniciais densas (`first_k_dense`).
- **Multi-LoRA em tempo de execução** e **Gramática JSON nativa (RFC 8259)**.

### Escala, Cache e Aceleração
- **Paged KV Cache com Prefix Sharing físico, CoW, Pinning e persistência via `libschiptree`**: páginas FP16 de 16 tokens alocadas sob demanda, compartilhamento zero-copy entre slots, proteção anti-LRU (`qw_paged_kv_pin_prefix`) e persistência incremental em árvore `Tschiptree` com demand-load $O(\log N)$ pós-restart (`--kv-cache-dir DIR`).
- **Speculative Decoding exato**: suporte a modelo draft (`qw_spec_create`, `--draft MODEL`) e **prompt-lookup / n-gram** sem modelo extra (`qw_spec_create_ngram`, `schipia-qwen spec-ngram`, `--spec-ngram K`), com saída idêntica byte-a-byte em greedy e rejeição exata em amostragem.

### Servidor OpenAI e Ferramentas
- **Servidor HTTP/SSE multi-slot (`schipia-qwen-server --slots N`)**: Continuous Batching com até 32 slots simultâneos, streaming SSE, Tool Calling restrito por JSON Schema, `response_format` estruturado e **Reasoning Parser** (`--reasoning-parser auto|qwen3|ergo|none`) expondo `reasoning_content` separado de `content`.
- **Central de ajuda integrada (`schipia-helpdesk`)** com memória persistente e recuperação semântica local.
