#!/usr/bin/env bash
# Run the Aquarius 1.0 regression suite (aquarius-1.0/src/tests/sources) under
# SWI-Prolog, following the protocol of tests/sources/misc/check_engine.cpp:
# load test_*.pl, run main/0 with stdin from each Input/<test>*.input (or
# /dev/null), and compare stdout and any files the test writes against Output/.
# Usage: run.sh OUTDIR [swipl flags...]
#   PRELUDE="file.pl ..."  files prepended to each test (default: none)
#   TIMEOUT=seconds        per run (default 60)
#   SWIPL=path             (default: swipl on PATH)
SWIPL=${SWIPL:-swipl}
TIMEOUT=${TIMEOUT:-60}
SRC=$(cd "$(dirname "$0")/../../aquarius-1.0/src/tests/sources" && pwd)
OUT=$1; shift
FLAGS=("$@")
rm -rf "$OUT"; mkdir -p "$OUT"; OUT=$(cd "$OUT" && pwd)
for f in "$SRC"/Prolog/test_*.pl; do
  t=$(basename "$f" .pl)
  w="$OUT/$t"; mkdir -p "$w"
  src="$f"; if [ -n "$PRELUDE" ]; then src="$w/$t.pl"; cat $PRELUDE "$f" > "$src"; fi
  inputs=( $(cd "$SRC/Input" && ls $t.input $t.*.input 2>/dev/null) )
  [ ${#inputs[@]} -eq 0 ] && inputs=(NONE)
  status=pass; notes=""
  for i in "${inputs[@]}"; do
    if [ "$i" = NONE ]; then root=$t; in=/dev/null; else root=${i%.input}; in="$SRC/Input/$i"; fi
    ( cd "$w" && timeout "$TIMEOUT" "$SWIPL" "${FLAGS[@]}" -q -g main -t halt "$src" < "$in" > "$root.output" 2> "$root.stderr" )
    [ $? -eq 124 ] && notes="$notes timeout:$root"
    for e in $(cd "$SRC/Output" && ls $root.output $root.output.* 2>/dev/null); do
      if [ ! -e "$w/$e" ]; then status=fail; notes="$notes missing:$e"
      elif ! diff -q "$SRC/Output/$e" "$w/$e" >/dev/null; then status=fail; notes="$notes diff:$e"; fi
    done
  done
  echo "$status $t$notes"
done > "$OUT/summary.txt"
echo "pass $(grep -c '^pass' "$OUT/summary.txt")  fail $(grep -c '^fail' "$OUT/summary.txt")"
