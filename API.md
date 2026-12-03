# Referência da API C — SchipIA 0.20.0

Os cabeçalhos públicos ficam em `include/` neste kit (ou em `/usr/include/schip` quando instalado via `schipia-dev`).

## Compilação de aplicações em C

Usando o kit local:

```sh
cc -O2 meu_app.c -Iinclude -Llib -Wl,-rpath,'$ORIGIN/lib' \
   -lschipia -lschiptree -lschipbase -lm -lpthread -o meu_app
```

Com `schipia-dev` instalado via APT:

```sh
cc -O2 meu_app.c $(pkg-config --cflags --libs schipia) -o meu_app
```

---

## 1. Modelo, Importação e Quantização (`qwen.h`)

```c
#include <qwen.h>

/* Importação de formatos externos */
int qw_import(const char *source_dir, const char *destination, int bits);
int qw_import_gguf(const char *gguf_path, const char *destination, int bits);
int qw_tokenizer_import(const char *tokenizer_json, const char *output);

/* Empacotamento em árvore indexada e quantização */
int qw_pack_tree(const char *source, const char *destination);
int qw_quantize_tree_q4(const char *source, const char *destination);
int qw_quantize_tree_q4p(const char *source, const char *destination);
int qw_quantize_tree_q4p_hq(const char *source, const char *destination);
int qw_quantize_tree_mxfp4(const char *source, const char *destination);
int qw_verify_tree(const char *path);
uint64_t qw_signature(const char *path);
```

### Ciclo de vida e inferência

```c
qw_model *qw_open(const char *path, unsigned context);
qw_model *qw_fork_slot(const qw_model *base, unsigned context);
void      qw_close(qw_model *model);
void      qw_reset(qw_model *model);
void      qw_truncate(qw_model *model, unsigned position);

unsigned qw_dimension(const qw_model *model);
unsigned qw_vocabulary(const qw_model *model);
unsigned qw_position(const qw_model *model);
unsigned qw_cached_tokens(const qw_model *model);

int qw_forward(qw_model *model, uint32_t token, int compute_logits);
int qw_prefill(qw_model *model, const uint32_t *tokens, size_t count, int compute_logits);
int qw_prefill_cached(qw_model *model, const uint32_t *tokens, size_t count, int compute_logits);
int qw_prefill_logits(qw_model *model, const uint32_t *tokens, size_t count, float *out_logits);
int qw_batch_forward(qw_model **slots, const uint32_t *tokens, size_t n_slots, int compute_logits);

const float *qw_logits(const qw_model *model);
const float *qw_embedding(const qw_model *model);
```

### Paged KV Cache, Pinning, Persistência e SWA + NoPE

```c
int  qw_enable_paged_kv(qw_model *model, size_t max_pages);
int  qw_paged_kv_pin_prefix(qw_model *model, unsigned tokens);
int  qw_paged_kv_save(const qw_model *model, const char *dir);
int  qw_paged_kv_load(qw_model *model, const char *dir);
void qw_paged_kv_stats(const qw_model *model, size_t *active_pages,
                       size_t *shared_pages, size_t *prefix_hits,
                       size_t *cow_splits);

/* Atenção híbrida Sliding Window + NoPE (ex.: window=512, pattern=4 => 3 SWA + 1 global NoPE) */
void qw_set_swa(qw_model *model, unsigned window, unsigned pattern);
```

### Speculative Decoding (Draft Model e N-gram)

```c
qw_spec *qw_spec_create(qw_model *target, qw_model *draft, unsigned k_draft);
qw_spec *qw_spec_create_ngram(qw_model *target, unsigned k_draft, unsigned ngram_max);
int      qw_spec_prefill(qw_spec *sp, const uint32_t *tokens, size_t count);
int      qw_spec_step(qw_spec *sp, float temperature, uint64_t *rng,
                      uint32_t *out_tokens, size_t *out_count);
void     qw_spec_stats(const qw_spec *sp, size_t *drafted, size_t *accepted);
void     qw_spec_close(qw_spec *sp);
```

### Multi-LoRA, Scheduler e Gramática JSON

```c
/* Multi-LoRA (target: 0=q, 1=k, 2=v, 3=o, 4=gate, 5=up, 6=down) */
qw_lora *qw_lora_create(unsigned layers, unsigned rank, float alpha);
int      qw_lora_set_layer(qw_lora *lora, unsigned layer, int target,
                           const float *a, const float *b,
                           unsigned in_dim, unsigned out_dim);
void     qw_set_lora(qw_model *model, const qw_lora *lora);
void     qw_lora_close(qw_lora *lora);

/* Scheduler multi-slot com Continuous Batching */
qw_scheduler *qw_scheduler_create(const qw_model *base, unsigned max_slots, unsigned context);
int           qw_scheduler_generate(qw_scheduler *sched, const uint32_t *prompt,
                                    size_t prompt_len, unsigned max_tokens,
                                    uint32_t eos_token, uint32_t *out_tokens,
                                    size_t *out_len);
void          qw_scheduler_close(qw_scheduler *sched);

/* Gramática JSON estrita (RFC 8259) */
qw_json_grammar *qw_json_grammar_create(const qw_tokenizer *tok);
void             qw_json_grammar_reset(qw_json_grammar *g);
int              qw_json_grammar_advance(qw_json_grammar *g, const char *piece, size_t len);
void             qw_json_grammar_mask_logits(const qw_json_grammar *g,
                                             const qw_tokenizer *tok,
                                             float *logits, unsigned vocab);
int              qw_json_grammar_done(const qw_json_grammar *g);
void             qw_json_grammar_close(qw_json_grammar *g);
```

### Tokenizador

```c
qw_tokenizer *qw_tokenizer_open(const char *path);
void          qw_tokenizer_close(qw_tokenizer *tokenizer);
int           qw_encode(qw_tokenizer *tokenizer, const char *text, size_t length,
                        uint32_t *tokens, size_t capacity, int special);
const char   *qw_piece(qw_tokenizer *tokenizer, uint32_t token, size_t *length);
```

---

## 2. Chat Templates e Tool Calling (`qwen_tools.h`)

O cabeçalho `include/qwen_tools.h` fornece formatação de chat compatível com Qwen2.5/Qwen3, parsing de definições OpenAI `tools`, restrições por JSON Schema (`qw_constraint_tool_call`, `qw_constraint_response_format`) e seleção de tokens válidos (`qw_constraint_select`).

## 3. Exemplos prontos

A pasta `examples/` deste kit contém programas completos prontos para compilar e executar com `make check`.
