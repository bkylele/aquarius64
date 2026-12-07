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

## Step 1: inline overflow check at entry (`bench/results/`)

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
