/* Exemplo 07: Arquitetura hibrida Mamba-2 + LatentMoE + GQA (Nemotron-3),
 * Paged KV persistente via libschiptree e Speculative Decoding N-gram. */
#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "qwen.h"

#define G_STR(f, s) do { uint64_t _l = strlen(s); fwrite(&_l, 8, 1, f); fwrite((s), 1, _l, f); } while (0)
#define G_KV_STR(f, k, v) do { G_STR(f, k); uint32_t _t = 8; fwrite(&_t, 4, 1, f); G_STR(f, v); } while (0)
#define G_KV_U32(f, k, v) do { G_STR(f, k); uint32_t _t = 4, _v = (v); fwrite(&_t, 4, 1, f); fwrite(&_v, 4, 1, f); } while (0)
#define G_KV_F32(f, k, v) do { G_STR(f, k); uint32_t _t = 6; float _v = (v); fwrite(&_t, 4, 1, f); fwrite(&_v, 4, 1, f); } while (0)

int main(void) {
  const unsigned dim = 64, lat = 32, hid = 64, heads = 4, kvh = 2, hd = 16;
  const unsigned nexp = 4, topk = 2, voc = 64;
  const unsigned m_din = 64, m_nh = 4, m_ng = 2, m_ds = 16, m_dc = 4;
  const unsigned m_cdim = m_din + 2 * m_ng * m_ds;
  const unsigned m_in_rows = m_din + m_cdim + m_nh;

  struct { const char *name; uint32_t nd; uint64_t dims[3]; } ts[] = {
      {"token_embd.weight", 2, {dim, voc, 1}},
      {"output_norm.weight", 1, {dim, 1, 1}},
      {"output.weight", 2, {dim, voc, 1}},
      {"blk.0.attn_norm.weight", 1, {dim, 1, 1}},
      {"blk.0.ssm_in.weight", 2, {dim, m_in_rows, 1}},
      {"blk.0.ssm_conv1d.weight", 2, {m_dc, m_cdim, 1}},
      {"blk.0.ssm_conv1d.bias", 1, {m_cdim, 1, 1}},
      {"blk.0.ssm_a", 1, {m_nh, 1, 1}},
      {"blk.0.ssm_dt.bias", 1, {m_nh, 1, 1}},
      {"blk.0.ssm_d", 1, {m_nh, 1, 1}},
      {"blk.0.ssm_norm.weight", 1, {m_din, 1, 1}},
      {"blk.0.ssm_out.weight", 2, {m_din, dim, 1}},
      {"blk.1.attn_norm.weight", 1, {dim, 1, 1}},
      {"blk.1.ffn_gate_inp.weight", 2, {dim, nexp, 1}},
      {"blk.1.ffn_gate_inp.bias", 1, {nexp, 1, 1}},
      {"blk.1.ffn_latent_down.weight", 2, {dim, lat, 1}},
      {"blk.1.ffn_latent_up.weight", 2, {lat, dim, 1}},
      {"blk.1.ffn_up_exps.weight", 3, {lat, hid, nexp}},
      {"blk.1.ffn_down_exps.weight", 3, {hid, lat, nexp}},
      {"blk.2.attn_norm.weight", 1, {dim, 1, 1}},
      {"blk.2.attn_q.weight", 2, {dim, heads * hd, 1}},
      {"blk.2.attn_k.weight", 2, {dim, kvh * hd, 1}},
      {"blk.2.attn_v.weight", 2, {dim, kvh * hd, 1}},
      {"blk.2.attn_output.weight", 2, {heads * hd, dim, 1}},
  };
  const size_t nts = sizeof(ts) / sizeof(ts[0]);

  char gpath[128], qpath[128], kvdir[] = "/tmp/schipia_ex07_kv_XXXXXX";
  snprintf(gpath, sizeof(gpath), "/tmp/schipia_ex07_%d.gguf", (int)getpid());
  snprintf(qpath, sizeof(qpath), "/tmp/schipia_ex07_%d.qw", (int)getpid());
  unlink(gpath); unlink(qpath);

  FILE *gf = fopen(gpath, "wb");
  assert(gf != NULL);
  uint32_t magic = 0x46554747u, ver = 3;
  uint64_t nt = nts, nkv = 14;
  fwrite(&magic, 4, 1, gf); fwrite(&ver, 4, 1, gf);
  fwrite(&nt, 8, 1, gf); fwrite(&nkv, 8, 1, gf);
  G_KV_STR(gf, "general.architecture", "nemotron_h_moe");
  G_KV_U32(gf, "nemotron_h_moe.embedding_length", dim);
  G_KV_U32(gf, "nemotron_h_moe.feed_forward_length", hid);
  G_KV_U32(gf, "nemotron_h_moe.expert_feed_forward_length", hid);
  G_KV_U32(gf, "nemotron_h_moe.block_count", 3);
  G_KV_U32(gf, "nemotron_h_moe.attention.head_count", heads);
  G_KV_U32(gf, "nemotron_h_moe.attention.head_count_kv", kvh);
  G_KV_U32(gf, "nemotron_h_moe.attention.key_length", hd);
  G_KV_F32(gf, "nemotron_h_moe.attention.layer_norm_rms_epsilon", 1e-6f);
  G_KV_F32(gf, "nemotron_h_moe.rope.freq_base", 1000000.0f);
  G_KV_U32(gf, "nemotron_h_moe.vocab_size", voc);
  G_KV_U32(gf, "nemotron_h_moe.expert_count", nexp);
  G_KV_U32(gf, "nemotron_h_moe.expert_used_count", topk);
  G_KV_U32(gf, "nemotron_h_moe.ssm.group_count", m_ng);

  uint64_t off = 0;
  for (size_t i = 0; i < nts; i++) {
    G_STR(gf, ts[i].name);
    fwrite(&ts[i].nd, 4, 1, gf);
    for (uint32_t d = 0; d < ts[i].nd; d++) fwrite(&ts[i].dims[d], 8, 1, gf);
    uint32_t f32t = 0;
    fwrite(&f32t, 4, 1, gf); fwrite(&off, 8, 1, gf);
    size_t elems = (size_t)ts[i].dims[0] * (size_t)ts[i].dims[1] * (size_t)ts[i].dims[2];
    off = (off + elems * 4 + 31) & ~UINT64_C(31);
  }
  long cur = ftell(gf);
  for (long p = cur; p < ((cur + 31) & ~31L); p++) fputc(0, gf);
  uint64_t seed = 0x55AA123456789ABCULL;
  for (size_t i = 0; i < nts; i++) {
    size_t elems = (size_t)ts[i].dims[0] * (size_t)ts[i].dims[1] * (size_t)ts[i].dims[2];
    float *buf = malloc(elems * sizeof(float));
    assert(buf != NULL);
    int is_norm = strstr(ts[i].name, "norm") != NULL;
    int is_a = strcmp(ts[i].name, "blk.0.ssm_a") == 0;
    for (size_t e = 0; e < elems; e++) {
      seed = seed * 6364136223846793005ULL + 1442695040888963407ULL;
      float u = (float)((int32_t)(seed >> 33) % 1000) / 5000.0f;
      buf[e] = is_norm ? 1.0f : (is_a ? -0.5f + u : u);
    }
    fwrite(buf, sizeof(float), elems, gf);
    free(buf);
    size_t bytes = elems * 4;
    for (size_t p = bytes; p < ((bytes + 31) & ~((size_t)31)); p++) fputc(0, gf);
  }
  fclose(gf);

  /* 1. Importar GGUF v3 hibrido Nemotron-3 -> Q4P e validar prefill vs forward vs batch */
  assert(qw_import_gguf(gpath, qpath, 5) == 0);
  qw_model *m1 = qw_open(qpath, 64);
  qw_model *m2 = qw_open(qpath, 64);
  assert(m1 && m2);
  uint32_t seq[6] = {2, 5, 9, 13, 17, 21};
  assert(qw_prefill(m1, seq, 6, 1) == 0);
  for (int i = 0; i < 6; i++) assert(qw_forward(m2, seq[i], i == 5) == 0);
  double diff = 0.0;
  for (unsigned v = 0; v < voc; v++) {
    double d = fabs((double)qw_logits(m1)[v] - (double)qw_logits(m2)[v]);
    if (d > diff) diff = d;
  }
  assert(diff < 1e-4);

  /* 2. Paged KV persistente via libschiptree (save + load sob demanda em nova instancia) */
  assert(mkdtemp(kvdir) != NULL);
  uint32_t pfx[20];
  for (unsigned i = 0; i < 20; i++) pfx[i] = (i * 3 + 1) % voc;
  qw_model *pk1 = qw_open(qpath, 64);
  assert(pk1 && qw_enable_paged_kv(pk1, 64) == 0);
  assert(qw_prefill_cached(pk1, pfx, 20, 1) == 0);
  assert(qw_paged_kv_pin_prefix(pk1, 16) == 1);
  assert(qw_paged_kv_save(pk1, kvdir) >= 1);
  qw_close(pk1);
  qw_model *pk2 = qw_open(qpath, 64);
  assert(pk2 && qw_enable_paged_kv(pk2, 64) == 0);
  assert(qw_paged_kv_load(pk2, kvdir) == 0);
  assert(qw_prefill_cached(pk2, pfx, 20, 1) == 0);
  assert(qw_cached_tokens(pk2) == 16);
  qw_close(pk2);

  /* 3. Speculative Decoding N-gram exato (zero modelo extra) */
  qw_reset(m2);
  assert(qw_prefill(m2, seq, 4, 1) == 0);
  uint32_t ref[12], ng_out[16];
  for (int i = 0; i < 12; i++) {
    const float *lg = qw_logits(m2);
    uint32_t best = 0;
    for (unsigned v = 1; v < voc; v++) if (lg[v] > lg[best]) best = v;
    ref[i] = best;
    if (i + 1 < 12) assert(qw_forward(m2, best, 1) == 0);
  }
  qw_reset(m1);
  qw_spec *sp = qw_spec_create_ngram(m1, 4, 4);
  assert(sp && qw_spec_prefill(sp, seq, 4) == 0);
  size_t got_tot = 0;
  while (got_tot < 12) {
    uint32_t chunk[16]; size_t got = 0;
    assert(qw_spec_step(sp, 0.0f, NULL, chunk, &got) == 0);
    for (size_t i = 0; i < got && got_tot < 12; i++) ng_out[got_tot++] = chunk[i];
  }
  assert(memcmp(ref, ng_out, 12 * sizeof(uint32_t)) == 0);
  qw_spec_close(sp);
  qw_close(m1); qw_close(m2);

  char f1[256], f2[256];
  snprintf(f1, sizeof(f1), "%s/paged_kv.sct", kvdir); unlink(f1);
  snprintf(f2, sizeof(f2), "%s/paged_kv.bin", kvdir); unlink(f2);
  rmdir(kvdir); unlink(gpath); unlink(qpath);

  printf("OK: Nemotron-3 hibrido (Mamba-2 + LatentMoE + GQA, diff=%.3e) + PagedKV libschiptree (cached=16) + Speculative N-gram (12/12 exact)\n",
         diff);
  return 0;
}
