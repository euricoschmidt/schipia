# Modelos e Formatos — SchipIA 0.21.1

## Arquiteturas suportadas

- **Família Qwen2 / Qwen2.5 / Qwen3** (modelos densos e **Mixture-of-Experts**).
- **Família NVIDIA Nemotron-3 / Nemotron-H** (arquitetura híbrida de camadas heterogêneas: **Mamba-2 SSM** com estado recorrente constante + **LatentMoE** + **Atenção GQA**).
- Até **160 camadas** e contexto de até **128K tokens** (`131.072`).
- Suporte a **GQA** (Grouped-Query Attention), **QK-Norm**, **RoPE**, **atenção híbrida SWA + NoPE** (Sliding Window Attention + camadas globais sem RoPE) e **Mamba-2 (SSM + conv1d causal)**.
- **MoE e LatentMoE**: roteamento **Softmax** ou **Sigmoid + bias**, projeções latentes (`fc1_latent_proj` / `fc2_latent_proj`), ativação **SwiGLU** ou **$\text{ReLU}^2$ não-gated**, normalização opcional por expert (`expert_norm`), `shared_expert` e camadas iniciais densas (`first_k_dense`).
- **Importação direta**: diretórios **Safetensors** (Hugging Face) e arquivos **GGUF v3**.

---

## Formatos de quantização

| Formato | Bits/peso (aprox.) | Comando | Quando usar |
|---|---|---|---|
| `BF16` | ~16,0 | `import ... 16` | Referência sem perda de quantização |
| `Q8` | ~8,5 | `import ... 8` | Alta fidelidade com metade da RAM do BF16 |
| `Q4P-HQ` | ~5,0 | `quantize-q4p-hq` | Melhor equilíbrio qualidade/velocidade em CPU (protege projeções sensíveis em Q8) |
| `Q4P` | ~4,8 | `quantize-q4p` | Padrão recomendado para velocidade em CPU |
| `Q4` | ~4,6 | `quantize-q4` | Formato compacto de 4 bits |
| `MXFP4` | ~4,25 | `quantize-mxfp4` | OCP Microscaling FP4 (E2M1 + expoente compartilhado E8M0); em MoE quantiza os routed experts em MXFP4 e mantém atenção, `shared_expert` e `lm_head` em Q8 |

---

## Memória estimada (pesos em RAM)

Os pesos são mapeados via `mmap` e compartilhados entre todos os slots (`--slots N`) sem duplicação de RAM.

| Porte do modelo | `Q4P` / `MXFP4` | `Q8` | `BF16` |
|---|---|---|---|
| 1,5B | ~1,0 GB | ~1,7 GB | ~3,1 GB |
| 4B | ~2,6 GB | ~4,4 GB | ~8,0 GB |
| 7B | ~4,6 GB | ~8,0 GB | ~15,2 GB |
| 14B | ~8,8 GB | ~15,5 GB | ~29,5 GB |
| 32B | ~19,5 GB | ~34,5 GB | ~65,0 GB |

### Memória do KV Cache

- **Paged KV Cache (padrão em `--slots > 1` e `--kv-cache-dir`)**: aloca páginas FP16 de 16 tokens apenas para os tokens efetivamente presentes no contexto ativo e compartilha prefixos idênticos entre clientes sem cópia (zero-copy).
- **Compactação opcional**: `SCHIPIA_KV_Q8=1` reduz o KV Cache em ~50% e `SCHIPIA_KV_Q4=1` em ~75% em relação a FP16.
- **SWA + NoPE (`--swa 512:4`)**: reduz o custo de atenção nas camadas de janela deslizante para $O(W)$.
- **Streaming `mmap` (`SCHIPIA_MMAP_STREAM=1`)**: permite executar modelos maiores que a RAM disponível com gerenciamento de páginas pelo kernel e aquecimento LFRU de experts em MoE.
