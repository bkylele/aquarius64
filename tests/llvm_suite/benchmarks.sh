#!/usr/bin/env bash
# Appendix F benchmarks (tak, fib, hanoi, quicksort): compile each Prolog
# version with aqpc, check its answer, and report run times next to
# SWI-Prolog's and the C version's (for information only).
# The C sources are K&R C (Appendix F): gnu89, with -Wno-return-mismatch as
# current compilers reject their bare return in non-void functions.
# Usage: benchmarks.sh [-O0|-O2]
set -euo pipefail
root=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)
opt=${1:--O2}
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
expect() {
  case $1 in
    tak) echo 9 ;;
    fib) echo 1346269 ;;
    hanoi) printf '' ;;
    quicksort) echo '[0,2,4,6,7,8,10,11,11,17,18,18,21,27,27,28,28,28,29,31,32,33,37,39,40,46,47,51,53,53,55,59,61,63,65,66,74,74,75,81,82,83,85,85,90,92,94,95,99,99]' ;;
  esac
}
seconds() { local s e; s=$(date +%s.%N); "$@" > /dev/null; e=$(date +%s.%N); echo "$e - $s" | bc; }
printf '%-10s %10s %10s %10s\n' benchmark aquarius64 swipl C
for b in tak fib hanoi quicksort; do
  bash "$root/aquarius64/aqpc" "$opt" -o "$work/$b" "$root/Benchmarks/$b.pl"
  "$work/$b" > "$work/$b.out" < /dev/null
  expect "$b" > "$work/$b.want"
  cmp -s "$work/$b.want" "$work/$b.out" || { echo "$b: wrong answer"; cat "$work/$b.out"; exit 1; }
  cc -std=gnu89 -Wno-return-mismatch -O2 -w -o "$work/$b.c.bin" "$root/Benchmarks/$b.c"
  printf '%-10s %10s %10s %10s\n' "$b" "$(seconds "$work/$b")" \
    "$(seconds swipl --traditional -q -g main -t halt "$root/Benchmarks/$b.pl")" \
    "$(seconds "$work/$b.c.bin")"
done
echo "benchmarks: all four answers correct ($opt)"
