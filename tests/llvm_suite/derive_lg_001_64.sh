#!/usr/bin/env bash
# Derive 64-bit expected outputs for test_lg_001 (prompt, "What changes for
# the tests", item 3): tests/aquarius_suite/repro_lg_001.sh with the 64-bit
# arithmetic of decision 1 instead of the 32-bit model. Integers wrap at the
# 60-bit payload instead of 28 bits; every float result is rounded to the
# immediate double format (49 explicit mantissa bits, ties to even) by
# aq_box/2, the single rounding definition shared with the translator's
# constant folding (aquarius64/folding.pl, checked against the runtime's C
# rounding). Usage: derive_lg_001_64.sh OUT_DIR   (SWIPL=path optional)
set -euo pipefail
SWIPL=${SWIPL:-swipl}
root=$(cd "$(dirname "$0")/../.." && pwd)
SRC=$root/aquarius-1.0/src/tests/sources
out=$(realpath -m "$1"); mkdir -p "$out"
W=$(mktemp -d); trap 'rm -rf "$W"' EXIT; cd "$W"
# Original:  NewSeed is (Seed*601+66390) mod 314159,
#            I is Low+integer((High-Low)/314159.0*NewSeed+0.5), !.
sed -e 's/^\tNewSeed is (Seed\*601+66390) mod 314159,$/\tP0 is Seed*601+66390, wrap60(P0, P1), NewSeed is P1 rem 314159,/' \
    -e 's/^\tI is Low+integer((High-Low)\/314159.0\*NewSeed+0.5), !.$/\tD0 is High-Low, wrap60(D0, Dw), A0 is Dw\/314159.0, f49(A0,A), B0 is A*NewSeed, f49(B0,B), C0 is B+0.5, f49(C0,C), I is Low+truncate(C), !./' \
    "$SRC/Prolog/test_lg_001.pl" > patched.pl
[ "$(grep -c 'wrap60(' patched.pl)" = 2 ] || { echo "patch did not apply"; exit 1; }
cat > arith64.pl <<PL
:- use_module('$root/aquarius64/folding').
wrap60(X, Y) :- aq_wrap(X, Y).
f49(X, Y) :- F is float(X), aq_box(F, Y).
PL
cat "$root/tests/aquarius_suite/prelude.pl" arith64.pl patched.pl > t.pl
"$SWIPL" --traditional -q -g main -t halt t.pl > test_lg_001.output 2>/dev/null
cmp -s test_lg_001.output "$SRC/Output/test_lg_001.output" ||
  { echo "derived stdout differs from the original test_lg_001.output"; exit 1; }
for f in test_lg_001.output.*; do
  { printf '%s\n' "$f"; } > /dev/null
  cp "$f" "$out/$f"
done
echo "derived $(ls "$out" | wc -l) files into $out"
