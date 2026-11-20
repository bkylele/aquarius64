#!/usr/bin/env bash
set -euo pipefail
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
swipl --traditional -q -s tests/llvm_suite/control_stress.pl -g "stress_generate('$work')" -t halt
for ir in "$work"/*.ll; do
  for boundary in harness manager; do
  extra=()
  if [[ $boundary == manager ]]; then
    extra=(-DAQ_TEST_MANAGER runtime/arena.c runtime/startup.c)
  fi
  for opt in 0 2; do
    hardening=${NIX_HARDENING_ENABLE-}
    if [ "$opt" = 0 ]; then
      hardening=${hardening//fortify3/}
      hardening=${hardening//fortify/}
    fi
    NIX_HARDENING_ENABLE="$hardening" clang -O"$opt" -Wno-override-module \
      -Wall -Wextra -Werror -Wshorten-64-to-32 \
      -Wint-to-pointer-cast -Wpointer-to-int-cast -DAQ_TEST_STACK_WORDS=9000016 \
      -Iruntime/include "${extra[@]}" tests/llvm_suite/instructions.c "$ir" -o "$work/run"
    (ulimit -s 256; timeout 30 "$work/run") > "$work/actual"
    diff -u "${ir%.ll}.expected" "$work/actual"
  done
  done
done
echo 'Million-call recursion, choicepoints, and indirect transfers pass with a 256 KiB C stack (harness and manager startup)'
