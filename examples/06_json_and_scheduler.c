/*
 * Exemplo 06 — Gramática JSON (RFC 8259) + Scheduler Continuous Batching concorrente.
 * Valida o autômato JSON de saída estruturada e executa 2 threads concorrentes
 * compartilhando o mesmo modelo via qw_scheduler (Continuous Batching).
 */
#define _POSIX_C_SOURCE 200809L
#include <qwen.h>
#include <math.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void w_str(FILE *f, const char *s) {
  uint64_t n = strlen(s); fwrite(&n, 8, 1, f); fwrite(s, 1, n, f);
}
static void w_kv_str(FILE *f, const char *k, const char *v) {
  uint32_t t = 8; w_str(f, k); fwrite(&t, 4, 1, f); w_str(f, v);
}
static void w_kv_u32(FILE *f, const char *k, uint32_t v) {
  uint32_t t = 4; w_str(f, k); fwrite(&t, 4, 1, f); fwrite(&v, 4, 1, f);
}
static void w_kv_f32(FILE *f, const char *k, float v) {
  uint32_t t = 6; w_str(f, k); fwrite(&t, 4, 1, f); fwrite(&v, 4, 1, f);
}

struct client_job {
  qw_scheduler *sched;
  uint32_t prompt[3];
  uint32_t out[8];
  size_t out_len;
  int rc;
};

static void *run_client(void *arg) {
  struct client_job *j = arg;
  j->rc = qw_scheduler_generate(j->sched, j->prompt, 3, 4, 999999u,
                                j->out, &j->out_len);
  return NULL;
}

int main(void) {
  /* 1. Teste do autômato JSON (RFC 8259) */
  qw_json_grammar *g = qw_json_grammar_create(NULL);
  if (!g) return 1;
  const char *good = "{\"acao\":\"emitir_nfe\",\"itens\":[1,2.5,-3e2,true,false,null],\"ok\":\"sim\\n\"}";
  if (qw_json_grammar_advance(g, good, strlen(good)) != 0 || !qw_json_grammar_done(g)) {
    fprintf(stderr, "Falha ao validar JSON valido\n");
    return 2;
  }
  /* Rejeita lixo após fechamento do objeto */
  if (qw_json_grammar_advance(g, "extra", 5) == 0) {
    fprintf(stderr, "Falha: aceitou lixo apos JSON\n");
    return 3;
  }
  qw_json_grammar_reset(g);
  if (qw_json_grammar_advance(g, "{chave_sem_aspas:1}", 19) == 0) {
    fprintf(stderr, "Falha: aceitou chave sem aspas\n");
    return 4;
  }
  qw_json_grammar_close(g);
  puts("OK: gramatica JSON (RFC 8259) validou objeto complexo e rejeitou entradas invalidas.");

  /* 2. Teste do Scheduler Continuous Batching com 2 clientes concorrentes */
  const unsigned dim = 64, hidden = 64, heads = 4, kv_heads = 2, hd = 16, vocab = 32;
  char gguf[128], cache[160];
  snprintf(gguf, sizeof(gguf), "/tmp/schipia_ex_sched_%ld.gguf", (long)getpid());
  snprintf(cache, sizeof(cache), "%s.q4p.qw", gguf);
  FILE *gf = fopen(gguf, "wb");
  if (!gf) return 5;
  uint32_t magic = 0x46554747u, ver = 3;
  uint64_t nt = 13, nkv = 11;
  fwrite(&magic, 4, 1, gf); fwrite(&ver, 4, 1, gf);
  fwrite(&nt, 8, 1, gf); fwrite(&nkv, 8, 1, gf);
  w_kv_str(gf, "general.architecture", "qwen3");
  w_kv_u32(gf, "qwen3.embedding_length", dim);
  w_kv_u32(gf, "qwen3.feed_forward_length", hidden);
  w_kv_u32(gf, "qwen3.block_count", 1);
  w_kv_u32(gf, "qwen3.attention.head_count", heads);
  w_kv_u32(gf, "qwen3.attention.head_count_kv", kv_heads);
  w_kv_u32(gf, "qwen3.attention.key_length", hd);
  w_kv_f32(gf, "qwen3.attention.layer_norm_rms_epsilon", 1e-6f);
  w_kv_f32(gf, "qwen3.rope.freq_base", 1000000.0f);
  w_kv_u32(gf, "qwen3.vocab_size", vocab);
  w_kv_u32(gf, "general.alignment", 32);

  struct { const char *name; uint32_t nd; uint64_t d0, d1; size_t nb; } ts[13] = {
    {"token_embd.weight", 2, dim, vocab, (size_t)vocab * dim * 4},
    {"output_norm.weight", 1, dim, 1, (size_t)dim * 4},
    {"blk.0.attn_norm.weight", 1, dim, 1, (size_t)dim * 4},
    {"blk.0.ffn_norm.weight", 1, dim, 1, (size_t)dim * 4},
    {"blk.0.attn_q.weight", 2, dim, heads * hd, (size_t)heads * hd * dim * 4},
    {"blk.0.attn_k.weight", 2, dim, kv_heads * hd, (size_t)kv_heads * hd * dim * 4},
    {"blk.0.attn_v.weight", 2, dim, kv_heads * hd, (size_t)kv_heads * hd * dim * 4},
    {"blk.0.attn_q_norm.weight", 1, hd, 1, (size_t)hd * 4},
    {"blk.0.attn_k_norm.weight", 1, hd, 1, (size_t)hd * 4},
    {"blk.0.attn_output.weight", 2, heads * hd, dim, (size_t)dim * heads * hd * 4},
    {"blk.0.ffn_gate.weight", 2, dim, hidden, (size_t)hidden * dim * 4},
    {"blk.0.ffn_up.weight", 2, dim, hidden, (size_t)hidden * dim * 4},
    {"blk.0.ffn_down.weight", 2, hidden, dim, (size_t)dim * hidden * 4},
  };
  uint64_t off = 0;
  for (int i = 0; i < 13; i++) {
    w_str(gf, ts[i].name);
    fwrite(&ts[i].nd, 4, 1, gf);
    fwrite(&ts[i].d0, 8, 1, gf);
    if (ts[i].nd >= 2) fwrite(&ts[i].d1, 8, 1, gf);
    uint32_t tt = 0;
    fwrite(&tt, 4, 1, gf);
    fwrite(&off, 8, 1, gf);
    off += ts[i].nb;
  }
  long pos = ftell(gf), pad = ((pos + 31) & ~31L) - pos;
  for (long p = 0; p < pad; p++) fputc(0, gf);
  float *buf = malloc(off);
  if (!buf) { fclose(gf); return 6; }
  for (size_t i = 0; i < off / 4; i++) buf[i] = 0.04f * sinf((float)(i + 1) * 0.11f);
  fwrite(buf, 1, off, gf);
  free(buf);
  fclose(gf);

  /* Abre GGUF diretamente (auto-cache Q4P) e cria scheduler de 2 slots */
  qw_model *base = qw_open(gguf, 64);
  if (!base) return 7;
  qw_scheduler *sched = qw_scheduler_create(base, 2, 64);
  if (!sched) { qw_close(base); return 8; }

  struct client_job j0 = {.sched = sched, .prompt = {1, 2, 3}};
  struct client_job j1 = {.sched = sched, .prompt = {4, 5, 6}};
  pthread_t t0, t1;
  pthread_create(&t0, NULL, run_client, &j0);
  pthread_create(&t1, NULL, run_client, &j1);
  pthread_join(t0, NULL);
  pthread_join(t1, NULL);

  qw_scheduler_close(sched);
  qw_close(base);
  unlink(gguf);
  unlink(cache);

  if (j0.rc != 0 || j1.rc != 0 || j0.out_len != 4 || j1.out_len != 4) return 9;
  printf("OK: Continuous Batching scheduler executou 2 clientes concorrentes (out0=%zu out1=%zu tokens)\n",
         j0.out_len, j1.out_len);
  return 0;
}
