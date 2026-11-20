#!/usr/bin/env bash
# Checkpoint D: build the Aquarius 1.0 compiler under SWI-Prolog with the
# shipped MIPS/ULTRIX settings and recompile the library, comparing every
# stage with the shipped artifacts in aquarius-1.0/src/*/preliminary/.
set -euo pipefail
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
src=aquarius-1.0/src
bash aquarius64/preprocess.sh mips "$work"

# 1. C preprocessing reproduces the shipped intermediates byte for byte.
count=0
while read -r f; do
  shipped=$src/compiler/preliminary/MIPS,ULTRIX/$f.pl
  [[ -f $shipped ]] || continue
  cmp "$work/compiler/$f.pl" "$shipped"; count=$((count+1))
done < "$work/compiler/ORDER"
cmp "$work/library/library.pl" $src/library/preliminary/MIPS,ULTRIX/library.pl
cmp "$work/library/modal_entries.pl" $src/library/preliminary/MIPS,ULTRIX/modal_entries.pl
for b in "$work"/assembly/*.b; do
  cmp "$b" "$src/library/preliminary/MIPS,ULTRIX/$(basename "$b")"; count=$((count+1))
done
cmp "$work/top_level/top_level.pl" "$src/top_level/preliminary/top_level.MIPS,ULTRIX,AQUARIUS.pl"
echo "preprocessing: $count compiler and hand-written files, library.pl, modal_entries.pl and top_level.pl identical"

# 2. Grammar and EDCG expansion equals the shipped compiler.pl.
swipl --traditional -q -g "use_module('aquarius64/verify'), \
  verify_expansion('$work','$src/compiler/preliminary/MIPS,ULTRIX/compiler.pl')" -t halt

# Grammar rules read by the hosted compiler use the grammar.cpp translation.
swipl --traditional -q -g "use_module('aquarius64/compat'), \
  expand_term((a --> [x], b, {c}), E), \
  E =@= (a(S0,S) :- 'C'(S0,x,S1), b(S1,S), c), \
  writeln('grammar rules: Quintus/Aquarius translation')" -t halt

# 3. Compile the library as apc -tb did: modal entries, init directives,
#    library.pl through the compiler's pipe (QUINTUS3_comp_head.pl main/0).
cat "$work/library/modal_entries.pl" "$work/library/init_directives" \
    "$work/library/library.pl" > "$work/library/input.pl"
swipl --traditional -q -g "use_module('aquarius64/compiler'), load_compiler('$work'), main" \
  -t halt < "$work/library/input.pl" > "$work/library/library.b"

# 4. Compare with the shipped library BAM; every difference must be listed.
gzip -dc $src/library/preliminary/MIPS,ULTRIX/library.b.Z > "$work/library/shipped.b"
swipl --traditional -q -g "use_module('aquarius64/verify'), \
  verify_library('$work/library/shipped.b','$work/library/library.b', \
                 'aquarius64/library_differences.pl')" -t halt
# 5. The top level, compiled as apc -tb did, equals the shipped BAM.
cat "$work/library/modal_entries.pl" "$work/library/init_directives" \
    "$work/top_level/top_level.pl" |
  swipl --traditional -q -g "use_module('aquarius64/compiler'), load_compiler('$work'), main" \
    -t halt > "$work/top_level/top_level.b"
swipl --traditional -q -g "use_module('aquarius64/verify'), \
  verify_identical('$src/top_level/preliminary/top_level.MIPS,ULTRIX,AQUARIUS.b', \
                   '$work/top_level/top_level.b')" -t halt
echo 'Stage 2: 1.0 compiler under SWI-Prolog reproduces the shipped MIPS library and top level'
