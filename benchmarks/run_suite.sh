#!/usr/bin/env bash
# Suite reproduzivel de benchmarks da SchipIA (7B / 30B-MoE / 70B / densos).
# Uso:
#   ./benchmarks/run_suite.sh <modelo.qw|modelo.gguf> <vocab.qw> [threads] [arquivo_ppl.txt]
set -euo pipefail

if [ $# -lt 2 ]; then
  echo "Uso: $0 <modelo.qw|modelo.gguf> <vocab.qw> [threads|auto] [arquivo_ppl.txt]" >&2
  exit 2
fi

MODEL="$1"
VOCAB="$2"
THREADS="${3:-auto}"
PPL_FILE="${4:-}"
BIN="${SCHIPIA_QWEN:-schipia-qwen}"

if [ "$THREADS" != "auto" ]; then
  export OMP_NUM_THREADS="$THREADS"
fi

echo "=== SchipIA Benchmark Suite ==="
echo "Host: $(hostname) | CPU: $(grep -m1 'model name' /proc/cpuinfo | cut -d: -f2 | xargs) | nproc=$(nproc)"
echo "Model: $MODEL ($(du -sh "$MODEL" | awk '{print $1}')) | Threads: $THREADS | GPU: ${SCHIPIA_GPU:-0}"
echo ""

P512=$(python3 -c 'print("Explique em detalhes tecnicos como funciona o faturamento eletronico NF-e, validacao de XML, assinatura digital, calculo de ICMS, PIS, COFINS, CFOP e contingencia SEFAZ. " * 10)')
P2000=$(python3 -c 'print("Explique em detalhes tecnicos como funciona o faturamento eletronico NF-e, validacao de XML, assinatura digital, calculo de ICMS, PIS, COFINS, CFOP e contingencia SEFAZ. " * 39)')

run_case() {
  local label="$1" prompt="$2" extra_env="${3:-}"
  echo "--- $label ---"
  if [ -x /usr/bin/time ]; then
    env $extra_env /usr/bin/time -f "wall=%es peak_rss_kib=%M" \
      "$BIN" generate "$MODEL" "$VOCAB" "$prompt" 64 2>&1 >/dev/null | grep -E "prompt=|wall="
  else
    local t0 t1 wall
    t0=$(date +%s%N)
    env $extra_env "$BIN" generate "$MODEL" "$VOCAB" "$prompt" 64 2>&1 >/dev/null | grep -E "prompt=" || true
    t1=$(date +%s%N)
    wall=$(awk -v a="$t0" -v b="$t1" 'BEGIN{printf "%.2f", (b-a)/1e9}')
    echo "wall=${wall}s peak_rss_kib=N/A (instale o pacote 'time' para medir RSS)"
  fi
}

run_case "Prefill ~512t + Decode 64t (KV F16)" "$P512" "SCHIPIA_KV_Q8=0 SCHIPIA_KV_Q4=0"
run_case "Prefill ~512t + Decode 64t (KV Q8)"  "$P512" "SCHIPIA_KV_Q8=1"
run_case "Prefill ~512t + Decode 64t (KV Q4)"  "$P512" "SCHIPIA_KV_Q4=1"
run_case "Prefill ~2000t + Decode 64t (KV F16)" "$P2000" "SCHIPIA_KV_Q8=0 SCHIPIA_KV_Q4=0"

if [ -n "$PPL_FILE" ] && [ -f "$PPL_FILE" ]; then
  echo "--- Perplexity ($PPL_FILE, 256t) ---"
  "$BIN" ppl "$MODEL" "$VOCAB" "$PPL_FILE" 256
fi
