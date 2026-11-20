#!/usr/bin/env bash
# Reproduce test_lg_001's expected output (all 11 files) under SWI-Prolog by
# rewriting its random number generator to use Aquarius arithmetic
# (aquarius_arith.pl). Usage: repro_lg_001.sh   (SWIPL=path optional)
SWIPL=${SWIPL:-swipl}
D=$(cd "$(dirname "$0")" && pwd)
SRC=$(cd "$D/../../aquarius-1.0/src/tests/sources" && pwd)
W=$(mktemp -d); trap 'rm -rf "$W"' EXIT; cd "$W"
# Original:  NewSeed is (Seed*601+66390) mod 314159,
#            I is Low+integer((High-Low)/314159.0*NewSeed+0.5), !.
sed -e 's/^\tNewSeed is (Seed\*601+66390) mod 314159,$/\tP0 is Seed*601+66390, wrap28(P0, P1), NewSeed is P1 rem 314159,/' \
    -e 's/^\tI is Low+integer((High-Low)\/314159.0\*NewSeed+0.5), !.$/\tD0 is High-Low, wrap28(D0, Dw), A0 is Dw\/314159.0, f20(A0,A), B0 is A*NewSeed, f20(B0,B), C0 is B+0.5, f20(C0,C), I is Low+truncate(C), !./' \
    "$SRC/Prolog/test_lg_001.pl" > patched.pl
[ "$(grep -c 'wrap28(' patched.pl)" = 2 ] || { echo "patch did not apply"; exit 1; }
cat "$D/prelude.pl" "$D/aquarius_arith.pl" patched.pl > t.pl
"$SWIPL" --traditional -q -g main -t halt t.pl > test_lg_001.output 2>/dev/null
fail=0
for f in "$SRC"/Output/test_lg_001.output*; do
  if cmp -s "$f" "$(basename "$f")"; then echo "ok   $(basename "$f")"; else echo "FAIL $(basename "$f")"; fail=1; fi
done
exit $fail
