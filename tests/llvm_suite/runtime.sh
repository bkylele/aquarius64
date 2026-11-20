#!/usr/bin/env bash
set -euo pipefail
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
swipl --traditional -q -s tests/llvm_suite/runtime.pl -g "runtime_generate('$work')" -t halt
for expected in "$work"/*.expected; do
  ir=${expected%.expected}.ll
  extra_ir=()
  if [[ -f ${expected%.expected}.stubs.ll ]]; then
    extra_ir=("${expected%.expected}.stubs.ll")
  fi
  for opt in 0 2; do
    for sanitize in no yes; do
      flags=()
      if [[ $sanitize == yes ]]; then
        flags=(-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
      fi
      hardening=${NIX_HARDENING_ENABLE-}
      if [[ $opt == 0 ]]; then
        hardening=${hardening//fortify3/}
        hardening=${hardening//fortify/}
      fi
      objects="$work/objects-$opt-$sanitize"
      if [[ ! -d $objects ]]; then
        mkdir "$objects"
        for source in tests/llvm_suite/runtime.c runtime/arena.c runtime/startup.c \
          runtime/growth.c runtime/collect.c runtime/gCHeap.c runtime/gCFirmHeap.c \
          runtime/gCTrail.c runtime/execution.c runtime/overflows.c runtime/unify.c \
          runtime/natives.c runtime/foreigns.c \
          "$work/boundary.ll"; do
          ir_flags=()
          if [[ $source == *.ll ]]; then
            # Nix injects C include options even for LLVM-only compilation.
            ir_flags=(-Wno-unused-command-line-argument)
          fi
          NIX_HARDENING_ENABLE="$hardening" clang -O"$opt" -g -Wall -Wextra -Werror \
            -Wno-override-module -Wshorten-64-to-32 -Wint-to-pointer-cast -Wpointer-to-int-cast \
            "${flags[@]}" "${ir_flags[@]}" -Iruntime/include -c "$source" \
            -o "$objects/$(basename "$source").o"
        done
      fi
      NIX_HARDENING_ENABLE="$hardening" clang -O"$opt" -g -Wall -Wextra -Werror \
        -Wno-override-module -Wshorten-64-to-32 -Wint-to-pointer-cast -Wpointer-to-int-cast \
        -Wno-unused-command-line-argument \
        "${flags[@]}" "$objects"/*.o "${extra_ir[@]}" "$ir" -o "$work/run"
      (ulimit -s 256; ASAN_OPTIONS=detect_leaks=1 timeout 30 "$work/run") > "$work/actual"
      diff -u "$expected" "$work/actual"
    done
  done
  echo "runtime: $(basename "${expected%.expected}") passed"
done
echo 'Runtime entry/exit, GC/backtracking and million-transfer tests passed (O0/O2, normal/ASan/UBSan)'
