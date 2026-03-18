#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TMP_DIR="$ROOT_DIR/tests/.tmp"

cleanup() {
  rm -rf "$TMP_DIR"
}
trap cleanup EXIT

mkdir -p "$TMP_DIR"

cd "$ROOT_DIR"

echo "[1/5] Building binaries"
gcc -O2 -Wall -Wextra -std=c11 rle_v1.c -o "$TMP_DIR/rle_v1"
gcc -O2 -Wall -Wextra -std=c11 rle_v2.c -o "$TMP_DIR/rle"

assert_same() {
  local expected="$1"
  local actual="$2"
  local label="$3"

  if cmp -s "$expected" "$actual"; then
    echo "  PASS: $label"
  else
    echo "  FAIL: $label"
    echo "  expected: $expected"
    echo "  actual  : $actual"
    exit 1
  fi
}

roundtrip() {
  local bin="$1"
  local input="$2"
  local prefix="$3"

  local compressed="$TMP_DIR/${prefix}.rle"
  local restored="$TMP_DIR/${prefix}.out"

  "$bin" compress "$input" "$compressed"
  "$bin" decompress "$compressed" "$restored"
  assert_same "$input" "$restored" "$prefix"
}

echo "[2/5] Preparing fixtures"

# Text fixture with mixed short and long repeats.
cat > "$TMP_DIR/text.txt" <<'EOF'
AAAAABBBCCDDEEEEEEEEEEEEEEEE
The quick brown fox jumps over the lazy dog.
11112222333344445555
EOF

# Empty fixture.
: > "$TMP_DIR/empty.bin"

# Binary-like fixture (contains null and high bytes).
printf '\x00\x00\x00\x01\x02\xff\xff\x10\x10\x10\x10\x7f\x80\x81' > "$TMP_DIR/binary.bin"

# Long run fixture (> 128 chars) to stress run chunking logic.
printf 'Z%.0s' {1..400} > "$TMP_DIR/long_run.txt"

echo "[3/5] Round-trip tests for rle_v1"
roundtrip "$TMP_DIR/rle_v1" "$TMP_DIR/text.txt" "v1_text"
roundtrip "$TMP_DIR/rle_v1" "$TMP_DIR/binary.bin" "v1_binary"
roundtrip "$TMP_DIR/rle_v1" "$TMP_DIR/long_run.txt" "v1_long_run"

echo "[4/5] Round-trip tests for rle_v2"
roundtrip "$TMP_DIR/rle" "$TMP_DIR/text.txt" "v2_text"
roundtrip "$TMP_DIR/rle" "$TMP_DIR/binary.bin" "v2_binary"
roundtrip "$TMP_DIR/rle" "$TMP_DIR/empty.bin" "v2_empty"
roundtrip "$TMP_DIR/rle" "$TMP_DIR/long_run.txt" "v2_long_run"

echo "[5/5] All tests passed."