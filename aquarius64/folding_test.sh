#!/usr/bin/env bash
# Constant folding agrees with run-time arithmetic: compile
# aquarius64/folding_test.pl's program with the hosted 1.0 compiler (MIPS
# settings), link it natively with the shipped library, and require every
# folded result to be identical (==) to the run-time result.
set -euo pipefail
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
bash aquarius64/preprocess.sh mips "$work"
swipl --traditional -q -g "use_module('aquarius64/folding_test'), \
  write_folding_program('$work/fold.pl')" -t halt
# As apc compiled a program: modal entries, init directives, the program.
cat "$work/library/modal_entries.pl" "$work/library/init_directives" "$work/fold.pl" |
  swipl --traditional -q -g "use_module('aquarius64/compiler'), load_compiler('$work'), main" \
    -t halt > "$work/fold.b"
swipl --traditional -q -g "use_module('translator/link'), use_module('translator/library'), use_module('runtime/boundary'), \
  read_bam('$work/fold.b', Program), \
  library_module('$work/library.ll'), write_boundary('$work/boundary.ll'), \
  program_module(Program, '$work/program.ll', '$work/tables.ll', _)" -t halt
cases=$(swipl --traditional -q -g "use_module('aquarius64/folding_test'), \
  aggregate_all(count, folding_case(_), N), write(N)" -t halt)
seq 1 "$cases" | sed 's/$/ same/' > "$work/expected"
for opt in 0 2; do
  hardening=${NIX_HARDENING_ENABLE-}
  if [[ $opt == 0 ]]; then hardening=${hardening//fortify3/}; hardening=${hardening//fortify/}; fi
  NIX_HARDENING_ENABLE="$hardening" clang -O"$opt" -Wall -Wextra -Werror -Wno-override-module \
    -Wno-unused-command-line-argument -Iruntime/include runtime/*.c "$work/boundary.ll" \
    "$work/library.ll" "$work/program.ll" "$work/tables.ll" -o "$work/fold"
  (ulimit -s 256; timeout 30 "$work/fold" < /dev/null) > "$work/actual"
  diff -u "$work/expected" "$work/actual"
  echo "constant folding: $cases expressions agree with run-time arithmetic (O$opt)"
done
