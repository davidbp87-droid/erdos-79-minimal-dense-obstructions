#!/bin/sh
set -e
cd "$(dirname "$0")"
gcc -O3 -o enum79 enum79.c
gcc -O3 -o enum79b enum79b.c
for v in 4 5 6 7 8; do nice -n 10 ./enum79 $v; nice -n 10 ./enum79b $v; done
nice -n 10 python3 verify_independent.py
sha256sum -c SHA256SUMS
echo "RUN PASS"
