#!/usr/bin/env bash
set -euo pipefail
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
swipl --traditional -q -s tests/llvm_suite/instructions.pl \
  -g "generate('$work')" -t halt
for ir in "$work"/*.ll; do
  for boundary in harness manager; do
  extra=()
  if [[ $boundary == manager ]]; then
    extra=(-DAQ_TEST_MANAGER runtime/arena.c runtime/startup.c)
  fi
  for opt in 0 2; do
    # Nix enables fortify by default; glibc rejects it at the required -O0.
    hardening=${NIX_HARDENING_ENABLE-}
    if [ "$opt" = 0 ]; then
      hardening=${hardening//fortify3/}
      hardening=${hardening//fortify/}
    fi
    NIX_HARDENING_ENABLE="$hardening" clang -Wno-override-module -O"$opt" -Wall -Wextra -Werror \
      -Wshorten-64-to-32 -Wint-to-pointer-cast -Wpointer-to-int-cast \
      -Iruntime/include "${extra[@]}" tests/llvm_suite/instructions.c "$ir" -o "$work/run"
    "$work/run" > "$work/actual"
    diff -u "${ir%.ll}.expected" "$work/actual"
  done
  done
done
echo 'Native instruction tests match Appendix C at -O0 and -O2 with harness and manager startup'
