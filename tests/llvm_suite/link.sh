#!/usr/bin/env bash
# Checkpoint C: link programs with the complete shipped library and run them
# at -O0/-O2, normally and with ASan/UBSan, under a 256 KiB C stack.
set -euo pipefail
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
mkdir "$work/run-out"
swipl --traditional -q -s tests/llvm_suite/link.pl -g "link_generate('$work')" -t halt
runtime=(runtime/arena.c runtime/startup.c runtime/growth.c runtime/collect.c
  runtime/gCHeap.c runtime/gCFirmHeap.c runtime/gCTrail.c runtime/execution.c
  runtime/overflows.c runtime/unify.c runtime/natives.c runtime/foreigns.c
  runtime/main.c "$work/boundary.ll" "$work/library.ll")
for opt in 0 2; do
  for sanitize in no yes; do
    flags=(-O"$opt" -g -Wall -Wextra -Werror -Wno-override-module -Wshorten-64-to-32
      -Wint-to-pointer-cast -Wpointer-to-int-cast -Wno-unused-command-line-argument
      -Iruntime/include)
    if [[ $sanitize == yes ]]; then
      flags+=(-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
    fi
    hardening=${NIX_HARDENING_ENABLE-}
    if [[ $opt == 0 ]]; then
      hardening=${hardening//fortify3/}
      hardening=${hardening//fortify/}
    fi
    objects="$work/objects-$opt-$sanitize"
    mkdir "$objects"
    for source in "${runtime[@]}"; do
      NIX_HARDENING_ENABLE="$hardening" clang "${flags[@]}" -c "$source" \
        -o "$objects/$(basename "$source").o"
    done
    for status in "$work"/*.status; do
      base=${status%.status}
      NIX_HARDENING_ENABLE="$hardening" clang "${flags[@]}" -c "$base.ll" -o "$base.o"
      NIX_HARDENING_ENABLE="$hardening" clang "${flags[@]}" -c "$base.tables.ll" -o "$base.tables.o"
      NIX_HARDENING_ENABLE="$hardening" clang "${flags[@]}" "$objects"/*.o "$base.o" \
        "$base.tables.o" -o "$work/run"
      set +e
      (ulimit -s 256; ASAN_OPTIONS=detect_leaks=1 timeout 30 "$work/run" \
        > "$work/run-out/actual.stdout" 2> "$work/run-out/actual.stderr" < /dev/null)
      echo $? > "$work/run-out/actual.status"
      set -e
      diff -u "$base.stdout" "$work/run-out/actual.stdout"
      diff -u "$base.stderr" "$work/run-out/actual.stderr"
      diff -u "$status" "$work/run-out/actual.status"
      echo "link: $(basename "$base") passed (O$opt, sanitizers $sanitize)"
    done
  done
done
echo 'Shipped-library programs passed (O0/O2, normal/ASan/UBSan)'
