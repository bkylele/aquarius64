# Benchmark history

What changed in the generated code, and what the Appendix F benchmarks did
before and after. Each entry has its own results directory (`bench/run.sh`
output plus `report.html`). The current results are in `bench/results/` and
`bench/report.html`.

Times are whole-process wall-clock medians in ms (start-up included).
Instructions are user-space counts from the `perf stat` pass of `bench/run.sh`.
Machine: 11th Gen Intel Core i7-1185G7, Linux 6.19.8, `powersave` governor.

## Baseline: proof of concept (`bench/results-baseline/`)

Code at `7fa9c3f` (checkpoint F). Timing run 2026-12-06 05:06.
The instruction counts were taken later the same day with the same build,
for a subset of the systems (`counts.tsv`: GCC, both Aquarius builds,
SWI-Prolog, GNU Prolog byte code).

| | tak | fib | hanoi | quicksort |
|---|---|---|---|---|
| Aquarius, time | 70.9 | 72.2 | 41.1 | 84.8 |
| Aquarius analyze, time | 48.9 | 50.6 | 40.7 | 71.7 |
| GCC -O2, time | 3.5 | 1.9 | 4.0 | 2.7 |
| Aquarius, instructions | 1,560 M | 1,559 M | 888 M | 1,817 M |
| Aquarius analyze, instructions | 1,057 M | 1,134 M | 878 M | 1,584 M |
| GCC -O2, instructions | 41.8 M | 18.8 M | 6.2 M | 32.1 M |

Where the time went: every procedure entry (`entry/2`) made an out-of-line
call to `aq_runtime_service`, which synchronised all section descriptors and
ran the overflow check over every dynamic section, whether or not any was
near full.

## Step 1: inline overflow check at entry (`bench/results-step1/`)

Code at `3a7e756`. Run 2026-12-06 17:47, all systems, 3 rounds, counts for
every system.

Change: `entry/2` now compares each dynamic section's end with a soft limit
published by the runtime (offboard slots 48..54) and calls the runtime only
when a limit is reached or the overflow flag is set.

| | tak | fib | hanoi | quicksort |
|---|---|---|---|---|
| Aquarius, time | 40.5 (0.57×) | 36.9 (0.51×) | 10.8 (0.26×) | 25.7 (0.30×) |
| Aquarius analyze, time | 11.7 (0.24×) | 12.6 (0.25×) | 10.6 (0.26×) | 14.8 (0.21×) |
| Aquarius, instructions | 793 M (0.51×) | 690 M (0.44×) | 147 M (0.17×) | 513 M (0.28×) |
| Aquarius analyze, instructions | 176 M (0.17×) | 183 M (0.16×) | 136 M (0.16×) | 243 M (0.15×) |

Ratios are to the baseline. GCC is unchanged (tak 3.5 ms, 41.8 M
instructions).

Headline (geometric mean over the four benchmarks, Aquarius with analyze):

| | baseline | step 1 |
|---|---|---|
| × GCC's run time | 17.8 | 3.8 |
| faster than GNU Prolog native | 1.8× | 7.5× |
| faster than SWI-Prolog | 12× | 52× |
| time saved by analyze | 20% | 51% |

Remaining cost, from `perf record`: with analyze, about 95% of the time is
in compiled code; the hot loads are BAM registers in the offboard area and
the entry check's limits. Without analyze, about half the time is one call:
`unify/5` goes to the C general unifier (`aq_unify_terms`, which mallocs a
work vector per call) for every mode, where the 1.0 back end handles the
modes with a variable inline. Next: inline `unify/5`.

## Step 2: inline `unify/5` (`bench/results/`)

Code at `21ace0a`. Run 2026-12-06, all systems, 3
rounds, counts for every system.

Change: `unify/5` follows the MIPS cases of `unification.cpp`. Every mode
involving a variable is inline (bind, trail against HB, update the variable
operand's register); nonvar/nonvar succeeds on equal words, fails unless
both words are compound, and only then calls the C unifier. The C unifier
uses an on-stack work vector (malloc only when it outgrows it), and the
runtime no longer republishes the overflow limits after a unification.

| | tak | fib | hanoi | quicksort |
|---|---|---|---|---|
| Aquarius, time | 17.3 (0.43×) | 18.9 (0.51×) | 10.8 (1.00×) | 19.3 (0.75×) |
| Aquarius analyze, time | 11.8 (1.00×) | 12.3 (0.98×) | 10.7 (1.01×) | 15.0 (1.01×) |
| Aquarius, instructions | 290 M (0.37×) | 319 M (0.46×) | 147 M (1.00×) | 369 M (0.72×) |
| Aquarius analyze, instructions | 176 M (1.00×) | 183 M (1.00×) | 136 M (1.00×) | 243 M (1.00×) |

Ratios are to step 1. The analyze builds were already free of general
unification calls in these benchmarks, so they are unchanged. GCC's
instruction counts are unchanged; its times moved by up to 1.8× between the
two runs (quicksort 2.6 → 4.6 ms), which shows how noisy millisecond wall
times are here and why the counts are kept.

Headline (geometric mean, Aquarius with analyze): 3.8× GCC's run time,
7.7× faster than GNU Prolog native, 53× faster than SWI-Prolog. The gap
between the two Aquarius builds narrows: analyze now saves 24% of the time
(51% at step 1), because the build without it lost most of its overhead.

Regression suite (`tests/llvm_suite/run.sh -counts`, all 784 runs of the
196 tests × 4 option sets; files in `bench/suite-counts/`, compared with
`tests/llvm_suite/compare_counts.py`):

- total instructions over the 788 counted runs: 208.6 G → 167.2 G (0.80×);
- runs of at least 5 M instructions (121): geometric mean 0.76×, median
  0.80×, best 0.39× (`test_sm_139`), worst 1.01× (`test_sm_145`).

Suite: 784 of 784 at O2 and 784 of 784 with ASan/UBSan.
