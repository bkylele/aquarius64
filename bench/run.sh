#!/usr/bin/env bash
# Compare the Appendix F benchmarks (Benchmarks/) across Prolog systems and C
# compilers. Run inside `nix develop` after `nix build` (uses result/bin/aqpc).
#
# Every program runs unmodified. Each answer is checked before timing. Times
# are whole-process wall-clock times from hyperfine, so they include start-up;
# each system's start-up is measured separately on an empty program ("null").
# A second pass counts user-space instructions, cycles and branch misses with
# `perf stat` (counts.tsv). Instruction counts are nearly deterministic, so
# they show small code-generation changes that wall-clock noise hides.
#
# Usage: bench/run.sh [OUTDIR]   (default bench/results)
# Environment:
#   ROUNDS=N     timing rounds (default 3); 0 skips timing (runs.tsv and
#                results.tsv are then left alone)
#   COUNTS=0     skip the perf count pass
#   SYSTEMS="aquarius64 gcc ..."   only these system ids (default: all).
#                With a subset, use a separate OUTDIR or ROUNDS=0, because
#                report.py expects every system in results.tsv.
#   AQPC=path    aqpc to use (default result/bin/aqpc)
set -euo pipefail
root=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
out=${1:-$root/bench/results}
aqpc=${AQPC:-$root/result/bin/aqpc}
[[ -x $aqpc ]] || { echo "run 'nix build' first (needs result/bin/aqpc)" >&2; exit 1; }
mkdir -p "$out"; out=$(cd "$out" && pwd)
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
benchmarks=(tak fib hanoi quicksort)

# GNU Prolog's default stacks overflow on tak and fib: the X =< Y / X > Y
# clauses leave a choicepoint per call (it indexes only on the first
# argument's type), so environments accumulate. These are the smallest sizes
# (KB) that run all four benchmarks in both of its modes; larger ones fail to
# allocate.
export LOCALSZ=524288 TRAILSZ=65536 GLOBALSZ=262144

expect() {
  case $1 in
    tak) echo 9 ;;
    fib) echo 1346269 ;;
    hanoi|null) printf '' ;;
    quicksort) echo '[0,2,4,6,7,8,10,11,11,17,18,18,21,27,27,28,28,28,29,31,32,33,37,39,40,46,47,51,53,53,55,59,61,63,65,66,74,74,75,81,82,83,85,85,90,92,94,95,99,99]' ;;
  esac
}
# Lines some systems print on stdout besides the answer: GNU Prolog's consult
# messages, Scryer's singleton warnings.
clean() { grep -v -e '^compiling ' -e 'compiled, .* lines read' -e 'warning: singleton' -e '^% Warning: singleton' || true; }

selected=" ${SYSTEMS:-gcc clang aquarius64a aquarius64 gplc swipl gprolog trealla scryer} "
want() { [[ $selected == *" $1 "* ]]; }

# Build the native programs and the null programs.
printf 'main.\n' > "$work/null.pl"
printf 'int main(void) { return 0; }\n' > "$work/null.c"
for b in "${benchmarks[@]}" null; do
  src=$root/Benchmarks/$b.pl; [[ $b == null ]] && src=$work/null.pl
  csrc=$root/Benchmarks/$b.c; [[ $b == null ]] && csrc=$work/null.c
  [[ $b == null ]] || cp "$src" "$work/$b.pl"
  ! want aquarius64 || "$aqpc" -O2 -o "$work/$b.aquarius64" "$src"
  # The same program with the compiler's global dataflow analysis turned on
  # (a compiler directive, as the 1.0 library is compiled; aqpc's default is off).
  { echo ':- option(analyze).'; cat "$src"; } > "$work/${b}_analyze.pl"
  ! want aquarius64a || "$aqpc" -O2 -o "$work/$b.aquarius64a" "$work/${b}_analyze.pl"
  { cat "$src"; echo ':- initialization(main).'; } > "$work/${b}_gplc.pl"
  ! want gplc || (cd "$work" && gplc --no-top-level -o "$b.gplc" "${b}_gplc.pl" >/dev/null 2>&1)
  ! want gcc || gcc -std=c17 -O2 -Wall -Wextra -Werror -o "$work/$b.gcc" "$csrc"
  ! want clang || clang -std=c17 -O2 -Wall -Wextra -Werror -o "$work/$b.clang" "$csrc"
done

# system id | label | command template (%B = benchmark name, %D = work dir)
systems=(
  "gcc|C, GCC $(gcc -dumpversion) -O2|%D/%B.gcc"
  "clang|C, Clang $(clang -dumpversion) -O2|%D/%B.clang"
  "aquarius64a|Aquarius 1.0 → LLVM -O2, analyze|%D/%B.aquarius64a"
  "aquarius64|Aquarius 1.0 → LLVM -O2|%D/%B.aquarius64"
  "gplc|GNU Prolog 1.5.0 (gplc, native)|%D/%B.gplc"
  "swipl|SWI-Prolog 10.0.2 (-O)|swipl -O -q -g main -t halt %D/%B.pl"
  "gprolog|GNU Prolog 1.5.0 (byte code)|gprolog --init-goal (consult(%B),main,halt)"
  "trealla|Trealla 3.13.13|tpl -q -g main,halt %D/%B.pl"
  "scryer|Scryer 0.10.0|scryer-prolog -g main -g halt %D/%B.pl"
)

selected_systems=()
for entry in "${systems[@]}"; do want "${entry%%|*}" && selected_systems+=("$entry"); done
systems=("${selected_systems[@]}")

cd "$work"  # gprolog consults %B.pl from here (no quotes for hyperfine to split)

# Check every answer before timing anything.
for entry in "${systems[@]}"; do
  IFS='|' read -r id label tmpl <<< "$entry"
  for b in "${benchmarks[@]}" null; do
    cmd=${tmpl//%B/$b}; cmd=${cmd//%D/$work}
    expect "$b" > "$work/want"
    read -r -a argv <<< "$cmd"
    "${argv[@]}" < /dev/null 2>/dev/null | clean > "$work/got" || true
    if ! cmp -s "$work/want" "$work/got"; then
      echo "$id $b: wrong answer:" >&2; head -c 300 "$work/got" >&2; exit 1
    fi
  done
done

# The CPU frequency governor (powersave on the reference machine) makes the
# first measurements after idle slow, which biased whichever system ran first.
# So: several rounds, each in a freshly shuffled order, and a short busy loop
# before every measurement to bring the core up to speed.
rounds=${ROUNDS:-3}
if (( rounds > 0 )); then
printf 'round\tsystem\tlabel\tbenchmark\tmean_s\tstddev_s\tmedian_s\tmin_s\tmax_s\truns\n' > "$out/runs.tsv"
jobs=()
for entry in "${systems[@]}"; do for b in "${benchmarks[@]}" null; do jobs+=("$b|$entry"); done; done
for round in $(seq 1 "$rounds"); do
  mapfile -t order < <(printf '%s\n' "${jobs[@]}" | shuf)
  for job in "${order[@]}"; do
    IFS='|' read -r b id label tmpl <<< "$job"
    cmd=${tmpl//%B/$b}; cmd=${cmd//%D/$work}
    timeout 0.5 sh -c 'while :; do :; done' || true
    hyperfine -N --style none --warmup 3 --min-runs 10 --max-runs 30 \
      --export-json "$work/h.json" -- "$cmd" > /dev/null 2>&1
    python3 - "$work/h.json" "$round" "$id" "$label" "$b" >> "$out/runs.tsv" <<'PY'
import json, statistics, sys
# hyperfine 2.0 schema: one wall-clock value per run.
r = json.load(open(sys.argv[1]))["results"][0]
t = [m["time_wall_clock"]["value"] for m in r["measurements"]]
stats = [statistics.mean(t), statistics.stdev(t), statistics.median(t), min(t), max(t)]
print("\t".join(sys.argv[2:6] + [f"{v:.6f}" for v in stats] + [str(len(t))]))
PY
    printf 'round %s  %-12s %-10s %9.4f s\n' "$round" "$id" "$b" "$(tail -1 "$out/runs.tsv" | cut -f7)"
  done
done

# Summary: per system and benchmark, the median over rounds of each round's
# median, and the spread between rounds.
python3 - "$out/runs.tsv" > "$out/results.tsv" <<'PY'
import csv, statistics, sys
rows = list(csv.DictReader(open(sys.argv[1]), delimiter="\t"))
keys = sorted({(r["system"], r["label"], r["benchmark"]) for r in rows})
print("system\tlabel\tbenchmark\tmedian_s\tround_min_s\tround_max_s\trounds")
for s, l, b in keys:
    m = [float(r["median_s"]) for r in rows if (r["system"], r["benchmark"]) == (s, b)]
    print(f"{s}\t{l}\t{b}\t{statistics.median(m):.6f}\t{min(m):.6f}\t{max(m):.6f}\t{len(m)}")
PY
echo "results: $out/results.tsv"
fi

# Count pass: user-space events only (works with perf_event_paranoid <= 2),
# summed over the process and its children, mean of 5 runs.
if [[ ${COUNTS:-1} != 0 ]]; then
  events=instructions:u,cycles:u,branch-misses:u
  printf 'system\tlabel\tbenchmark\tinstructions\tcycles\tbranch_misses\n' > "$out/counts.tsv"
  for entry in "${systems[@]}"; do
    IFS='|' read -r id label tmpl <<< "$entry"
    for b in "${benchmarks[@]}" null; do
      cmd=${tmpl//%B/$b}; cmd=${cmd//%D/$work}
      read -r -a argv <<< "$cmd"
      perf stat -x $'\t' -r 5 -e "$events" -o "$work/perf.txt" -- "${argv[@]}" < /dev/null > /dev/null 2>&1
      # perf -x: value, unit, event, ...; keep the value of each event in order.
      vals=$(awk -F'\t' '/^[0-9]/ { printf "\t%s", $1 }' "$work/perf.txt")
      [[ $(wc -w <<< "$vals") == 3 ]] || { echo "$id $b: perf stat failed:" >&2; cat "$work/perf.txt" >&2; exit 1; }
      printf '%s\t%s\t%s%s\n' "$id" "$label" "$b" "$vals" >> "$out/counts.tsv"
      printf 'count  %-12s %-10s %15s instructions\n' "$id" "$b" "$(cut -f2 <<< "$vals")"
    done
  done
  echo "counts: $out/counts.tsv"
fi
{ uname -srm; grep -m1 'model name' /proc/cpuinfo | sed 's/.*: //'; date -Iseconds; } > "$out/machine.txt"
