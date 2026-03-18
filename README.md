# RLE Compressor Project

This repository contains two C implementations of Run-Length Encoding (RLE):

- `rle_v1.c`: basic `[count][value]` byte-pair encoding.
- `rle_v2.c`: hybrid packbits-style encoding with literal and repeated runs.

## Build

Compile both versions with `gcc`:

```bash
gcc -O2 -Wall -Wextra -std=c11 rle_v1.c -o rle_v1
gcc -O2 -Wall -Wextra -std=c11 rle_v2.c -o rle
```

Notes:

- `rle` binary name matches the current workflow shown in terminal history.
- You can rename outputs as you like.

## Usage

Both binaries use the same CLI:

```bash
./<binary> [compress|decompress] <input_file> <output_file>
```

Examples:

```bash
./rle compress Black_colour.PPM Black_colour.PPM.rle
./rle decompress Black_colour.PPM.rle Black_colour_restored.PPM

./rle_v1 compress sample.txt sample.rle
./rle_v1 decompress sample.rle sample_restored.txt
```

## Format Summary

### Version 1 (`rle_v1.c`)

- Encodes as repeated pairs of 2 bytes:
  - `count` (1 byte)
  - `value` (1 byte)
- Decompressor reads pairs and writes `value` exactly `count` times.

### Version 2 (`rle_v2.c`)

Uses a signed 1-byte header followed by data:

- If header is non-negative (`0..127`):
  - it represents a literal block of `header + 1` bytes that follow.
- If header is negative (`-127..-1`):
  - next single byte is repeated `1 - header` times.

`THRESHOLD` controls when a repeated sequence is emitted as a run token.

## Tests

Automated tests are provided in `tests/run_tests.sh`.

The script:

- builds both binaries,
- checks round-trip correctness (`compress -> decompress`) for both versions,
- covers text, binary-like bytes, empty file, and long-run cases.

Run all tests:

```bash
bash tests/run_tests.sh
```

If everything passes, script exits with code `0` and prints `All tests passed.`