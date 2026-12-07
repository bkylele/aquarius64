#!/usr/bin/env bash
# Aquarius 1.0 regression suite with the native pipeline, following
# aquarius-1.0/src/tests/sources/misc/check_engine.cpp: prepend the option
# set's directives, compile with aqpc, run with stdin from each
# Input/<test>*.input (or /dev/null), and compare every Output/<name>.output*
# file byte for byte. tests/llvm_suite/expected64/<file> replaces an
# original expected file when present (derived 64-bit outputs, see
# tests/llvm_suite/expected_differences.md). Nothing under
# aquarius-1.0/src/tests is modified.
# Usage: run.sh [-sanitize] [-O0|-O2] [-sets "a0_f0 ..."] [-j N] [-run-j N] [-keep DIR]
#               [-counts FILE] [TEST ...]
# -counts FILE: run each program under `perf stat` and write the user-space
# instruction count of every passing run to FILE (test, set, input,
# instructions). Compare two such files with compare_counts.py. Needs perf
# and perf_event_paranoid <= 2, so it is for local use, not the flake checks.
set -euo pipefail
root=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)
suite=$root/aquarius-1.0/src/tests/sources
expected64=$root/tests/llvm_suite/expected64
sets="a0_f0 a0_f1 a1_f0 a1_f1" opt=2 sanitize= jobs=$(nproc) run_jobs=2 keep= counts= timeout=${AQ_TEST_TIMEOUT:-60}
tests=()
while (( $# )); do
  case $1 in
    -sanitize) sanitize=-sanitize ;;
    -O0|-O2) opt=${1#-O} ;;
    -sets) shift; sets=$1 ;;
    -j) shift; jobs=$1 ;;
    -run-j) shift; run_jobs=$1 ;;
    -keep) shift; keep=$1 ;;
    -counts) shift; counts=$(realpath -m "$1") ;;
    *) tests+=("$1") ;;
  esac
  shift
done
if (( ${#tests[@]} == 0 )); then
  for f in "$suite"/Prolog/test_*.pl; do tests+=("$(basename "$f" .pl)"); done
fi
work=${keep:-$(mktemp -d)}
mkdir -p "$work"
[[ -n $keep ]] || trap 'rm -rf "$work"' EXIT

# check_engine.cpp option sets.
header() {
  case $1 in
    a0_f0) printf ':- notoption(analyze).\n:- notoption(factor).\n' ;;
    a0_f1) printf ':- notoption(analyze).\n:- option(factor).\n' ;;
    a1_f0) printf ':- option(analyze).\n:- option(analyze_uninit_reg).\n:- notoption(factor).\n' ;;
    a1_f1) printf ':- option(analyze).\n:- option(analyze_uninit_reg).\n:- option(factor).\n' ;;
  esac
  printf ':- notoption(arithmetic_error_check).\n'
}

# Phase 1 (parallel): compile. Phase 2: run and compare, with fewer
# concurrent programs (-run-j, default 2), so that the per-run timeout
# measures the program rather than the load of concurrent compilations.
compile_one() {
  local t=$1 set=$2 dir=$work/$1.$2
  rm -rf "$dir"; mkdir -p "$dir"
  { header "$set"; cat "$suite/Prolog/$t.pl"; } > "$dir/$t.pl"
  if ! bash "$root/aquarius64/aqpc" -O"$opt" $sanitize -o "$dir/$t" "$dir/$t.pl" > "$dir/compile.log" 2>&1; then
    { echo "FAIL $t $set (compile)"; tail -n 3 "$dir/compile.log" | sed 's/^/    /'; } > "$dir/result"
  fi
  return 0
}
run_one() {
  local t=$1 set=$2 dir=$work/$1.$2 status=pass limit=$timeout
  # Developer-approved exception (BAM_LLVM_PROMPT.md): test_lg_003, a BAM
  # simulator, takes ~24 s normally but ~118 s with ASan/UBSan; under the
  # sanitizers only, its limit is 300 s. Every other limit is unchanged.
  [[ -n $sanitize && $t == test_lg_003 ]] && limit=300
  [[ -e $dir/result ]] && { cat "$dir/result"; return 0; }
  local inputs=()
  for i in "$suite"/Input/"$t"*.input; do [[ -e $i ]] && inputs+=("$i"); done
  (( ${#inputs[@]} )) || inputs=(/dev/null)
  for i in "${inputs[@]}"; do
    local base=$t
    [[ $i == /dev/null ]] || base=$(basename "$i" .input)
    rm -f "$dir/$base".output* "$dir/$base.perf"
    local wrap=()
    [[ -z $counts ]] || wrap=(perf stat -x $'\t' -e instructions:u -o "$base.perf" --)
    # check_engine.cpp compares output files only. Exit status 1 is Aquarius
    # global failure (also the result of abort without a top level), so it
    # is accepted; a timeout, signal or runtime error (status 2) is not.
    local rc=0
    ( cd "$dir"; ulimit -s 8192
      timeout "$limit" "${wrap[@]}" "./$t" > "$base.output" 2> "$base.stderr" < "$i" ) || rc=$?
    if (( rc > 1 )); then
      echo "FAIL $t $set (exit $rc input $(basename "$i"))"; status=fail; continue
    fi
    for e in "$suite"/Output/"$base".output*; do
      local name=$(basename "$e") want=$e
      [[ -e $expected64/$name ]] && want=$expected64/$name
      if ! cmp -s "$want" "$dir/$name"; then
        echo "FAIL $t $set (differs: $name)"; status=fail
      fi
    done
  done
  [[ $status == pass ]] && echo "PASS $t $set"
  return 0
}
export -f compile_one run_one header
export root suite expected64 work opt sanitize timeout counts
jobs_list() { for t in "${tests[@]}"; do for s in $sets; do echo "$t $s"; done; done; }
jobs_list | xargs -P "$jobs" -n 2 bash -c 'compile_one "$0" "$1"'
jobs_list | xargs -P "$run_jobs" -n 2 bash -c 'run_one "$0" "$1"' | sort | tee "$work/results"
pass=$(grep -c '^PASS' "$work/results" || true)
total=$(( ${#tests[@]} * $(wc -w <<< "$sets") ))
echo "suite: $pass of $total passed (O$opt${sanitize:+, sanitizers})"
if [[ -n $counts ]]; then
  printf 'test\tset\tinput\tinstructions\n' > "$counts"
  grep '^PASS' "$work/results" | while read -r _ t set; do
    for f in "$work/$t.$set"/*.perf; do
      [[ -e $f ]] || continue
      n=$(awk -F'\t' '/^[0-9]/ { print $1; exit }' "$f")
      printf '%s\t%s\t%s\t%s\n' "$t" "$set" "$(basename "$f" .perf)" "$n"
    done
  done >> "$counts"
  echo "counts: $counts"
fi
(( pass == total ))
