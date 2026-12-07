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
