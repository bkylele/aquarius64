#!/usr/bin/env bash
set -euo pipefail
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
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
        for test in arena startup growth collect; do
        NIX_HARDENING_ENABLE="$hardening" clang -std=c11 -O"$opt" -g \
            -Wall -Wextra -Werror -Wshorten-64-to-32 \
            -Wint-to-pointer-cast -Wpointer-to-int-cast \
            "${flags[@]}" -Iruntime/include runtime/arena.c runtime/startup.c runtime/growth.c \
            runtime/collect.c runtime/gCHeap.c runtime/gCFirmHeap.c runtime/gCTrail.c runtime/overflows.c \
            "tests/llvm_suite/$test.c" -o "$work/arena"
        ASAN_OPTIONS=detect_leaks=1 "$work/arena"
        done
    done
done
