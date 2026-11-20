#!/usr/bin/env bash
# Tests for the Aquarius compiler running under SWI-Prolog, and for the
# Appendix F benchmarks.
# Usage: tests/run.sh path/to/aquarius
# Needs swipl and cc on PATH for the benchmark runs.
set -euo pipefail
AQ=${1:-aquarius}
DIR=$(cd "$(dirname "$0")" && pwd)
BENCH=$DIR/../Benchmarks
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT
fail=0

check() {   # check NAME FILE  -- output must hold no Prolog or compiler error
  if grep -qE '^ERROR|Sorry old chap|\*\*\* Error' "$2"; then
    echo "FAIL $1"; sed -n '1,20p' "$2"; fail=1
  else
    echo "ok   $1"
  fi
}

expect() {  # expect NAME FILE LINE  -- output must hold LINE exactly
  if grep -qxF -- "$3" "$2"; then echo "ok   $1: $3"
  else echo "FAIL $1: missing line: $3"; fail=1; fi
}

# Appendix A, section 7: the example as given, with default options.
"$AQ" < "$DIR/appendix_a_example.pl" > "$TMP/a.out" 2>&1
check appendix_a "$TMP/a.out"
expect appendix_a "$TMP/a.out" 'procedure(a/1).'
expect appendix_a "$TMP/a.out" $'\tderef(r(0),r(0)).'

# The thesis output uses a hash table for the two clauses.  The 1990
# compiler only hashes from hash_size(5) clauses on, so lower it to 2.
{ echo ':- o(hash_size(2)).'; cat "$DIR/appendix_a_example.pl"; } \
  | "$AQ" > "$TMP/a2.out" 2>&1
check appendix_a_hash "$TMP/a2.out"
expect appendix_a_hash "$TMP/a2.out" $'\thash(atomic,r(0),2,l(a/1,2)).'
expect appendix_a_hash "$TMP/a2.out" $'\tpragma(hash_length(2)).'

# Appendix F benchmarks: the Aquarius compiler must compile each Prolog
# version, with and without dataflow analysis.
for b in tak fib hanoi quicksort; do
  "$AQ" < "$BENCH/$b.pl" > "$TMP/$b.out" 2>&1
  check "$b" "$TMP/$b.out"
  expect "$b" "$TMP/$b.out" 'procedure(main/0).'
  { echo ':- o(analyze).'; cat "$BENCH/$b.pl"; } | "$AQ" > "$TMP/$b.an.out" 2>&1
  check "$b+analyze" "$TMP/$b.an.out"
  expect "$b+analyze" "$TMP/$b.an.out" 'procedure(main/0).'
done

# Appendix F benchmarks: run the C version (cc) and the Prolog version
# (SWI-Prolog) and compare their results.  The C sources are K&R C, so
# compile them as gnu89.  The thesis does not print the results; the
# expected values are the mathematical answers.
nums() { tr -c '0-9\n' ' ' | tr -s ' ' | sed 's/^ //; s/ $//'; }
declare -A want=(
  [tak]='9'
  [fib]='1346269'
  [hanoi]=''
  [quicksort]='0 2 4 6 7 8 10 11 11 17 18 18 21 27 27 28 28 28 29 31 32 33 37 39 40 46 47 51 53 53 55 59 61 63 65 66 74 74 75 81 82 83 85 85 90 92 94 95 99 99'
)
for b in tak fib hanoi quicksort; do
  cc -std=gnu89 -O2 -w -o "$TMP/$b" "$BENCH/$b.c"
  # The K&R main() functions fall off the end without a return, so under
  # C89 their exit status is undefined: ignore it.
  c=$( { "$TMP/$b" || true; } | nums)
  p=$(swipl -q -g main -t halt "$BENCH/$b.pl" 2>/dev/null | nums)
  if [ "$c" = "${want[$b]}" ] && [ "$p" = "${want[$b]}" ]; then
    echo "ok   $b: C and Prolog both give '${want[$b]}'"
  else
    echo "FAIL $b: C gives '$c', Prolog gives '$p', want '${want[$b]}'"; fail=1
  fi
done

exit $fail
