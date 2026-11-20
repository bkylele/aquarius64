#!/usr/bin/env bash
# Regenerate the library for the 64-bit configuration (stage 3):
# preprocess with llvm64, compile library.pl with the hosted 1.0 compiler
# (as apc -tb), build the chain file in library mode, and translate the
# library to LLVM. Usage: build_library.sh OUT_DIR
# OUT_DIR/lib holds library.b, library.x, library.labels, the hand-written
# runtime .b files and library.ll.
set -euo pipefail
out=$1
mkdir -p "$out"
bash aquarius64/preprocess.sh llvm64 "$out/build"
lib="$out/lib"
mkdir -p "$lib"
cat "$out/build/library/modal_entries.pl" "$out/build/library/init_directives" \
    "$out/build/library/library.pl" |
  swipl --traditional -q -g "use_module('aquarius64/compiler'), load_compiler('$out/build'), main" \
    -t halt > "$lib/library.b"
cp "$out"/build/assembly/*.b "$lib/"
cp "$out/build/library/modal_entries.pl" "$out/build/library/init_directives" "$lib/"
swipl --traditional -q -g "use_module('translator/link'), build_library('$lib'), \
  library_module('$lib', '$lib/library.ll')" -t halt
# The top level (top_level/sources/misc/Makefile.m4), with the 64-bit banner
# (aquarius64/top_level.pl).
cat "$lib/modal_entries.pl" "$lib/init_directives" aquarius64/top_level.pl |
  swipl --traditional -q -g "use_module('aquarius64/compiler'), load_compiler('$out/build'), main" \
    -t halt > "$lib/top_level.b"
echo "64-bit library: $lib"
# Prebuilt objects for the driver: runtime C, entry/exit glue and the
# library, per optimization level, normally and with ASan/UBSan.
swipl --traditional -q -g "use_module('runtime/boundary'), write_boundary('$lib/boundary.ll')" -t halt
for opt in ${AQ64_OPT_LEVELS:-0 2}; do
  for sanitize in ${AQ64_SANITIZE:-no yes}; do
    objects="$out/objects-O$opt-$sanitize"
    mkdir -p "$objects"
    flags=(-O"$opt" -g -Wall -Wextra -Werror -Wno-override-module -Wshorten-64-to-32
      -Wint-to-pointer-cast -Wpointer-to-int-cast -Wno-unused-command-line-argument
      -Iruntime/include)
    if [[ $sanitize == yes ]]; then
      flags+=(-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
    fi
    hardening=${NIX_HARDENING_ENABLE-}
    if [[ $opt == 0 ]]; then hardening=${hardening//fortify3/}; hardening=${hardening//fortify/}; fi
    for source in runtime/*.c "$lib/boundary.ll" "$lib/library.ll"; do
      NIX_HARDENING_ENABLE="$hardening" clang "${flags[@]}" -c "$source" \
        -o "$objects/$(basename "$source").o"
    done
    echo "objects: $objects"
  done
done
