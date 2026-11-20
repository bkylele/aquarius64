#!/usr/bin/env bash
# Preprocess the Aquarius 1.0 compiler and library sources into OUT_DIR,
# as include/Makefile.m4 does: traditional cpp (the ULTRIX /lib/cpp was a
# K&R preprocessor; GNU cpp -traditional-cpp reproduces it), then the
# `simplify' filter (drop empty lines and lines starting with a comment).
# Usage: preprocess.sh CONFIG OUT_DIR. CONFIG is mips (the shipped
# MIPS/ULTRIX settings) or llvm64 (the 64-bit configuration,
# docs/configuration.md: MIPS code-generation family, no OS symbol).
set -euo pipefail
config=$1; out=$2
src=aquarius-1.0/src
case $config in
  mips) defines=(-DVERSION_preliminary -DMIPS -DULTRIX); include=$src/include ;;
  llvm64) defines=(-DVERSION_preliminary -DMIPS); include=$src/include ;;
  *) echo "unknown configuration $config" >&2; exit 2 ;;
esac
mkdir -p "$out/compiler" "$out/library"
pp() {
  gcc -E -P -traditional-cpp -x c -undef -DLANGUAGE_PROLOG "${defines[@]}" \
    -I"$include" "$1" | { grep '.' || true; } | { grep -v '^[ 	]*%' || true; }
}
# compiler/sources/misc/Makefile.m4 COMPILER_SOURCES, in load order.
compiler=(compile utility con_check tables mutex conditions multiple analyze fail
  absdom_aquarius absdom_product aiutil preamble expression transform_cut factor
  standard flatten inline segment selection peephole synonym proc_code testset
  clause_code regalloc unify)
install -m 644 $src/compiler/sources/Prolog/copyright.pl $src/compiler/sources/Prolog/version.pl "$out/compiler/"
for f in "${compiler[@]}"; do pp $src/compiler/sources/Prolog/$f.cpp > "$out/compiler/$f.pl"; done
printf '%s\n' copyright version "${compiler[@]}" > "$out/compiler/ORDER"
# library/sources/misc/Makefile.m4 make_pl(library) and modal_entries.pl.
lib=$src/library/sources/Prolog
{
  echo ":- option(analyze)."; echo ":- option(float)."
  echo ":- notoption(comment)."; echo ":- notoption(protect_builtins)."
  for m in choice_points_modes comparison_modes control_modes copy_modes \
    databases_modes foreign_modes garbage_collect_mode input_output_modes \
    repeat_mode terms_modes; do cat $lib/$m.pl; done
  for p in comparison_macros control_macros databases_macros destructive_macros \
    operators_macros streams_macros terms_macros arithmetic comparison control \
    databases destructive errors for_compiler foreign foreigns garbage_collect \
    grammar init input_output is_built_in load operators sets state streams terms \
    unix; do pp $lib/$p.cpp; done
} > "$out/library/library.pl"
cat $lib/{comparison,databases,input_output,sets,terms}_modal_entry.pl > "$out/library/modal_entries.pl"
install -m 644 $src/apc/sources/misc/init_directives "$out/library/init_directives.cpp"
pp $src/apc/sources/misc/init_directives > "$out/library/init_directives"
# top_level/sources/misc/Makefile.m4: the top level.
mkdir -p "$out/top_level"
pp $src/top_level/sources/Prolog/top_level.cpp > "$out/top_level/top_level.pl"
# library/sources/misc/Makefile.m4 include_as(...): hand-written runtime files.
mkdir -p "$out/assembly"
for f in $src/library/sources/Assembly/*.cpp; do
  pp "$f" > "$out/assembly/$(basename "$f" .cpp).b"
done
