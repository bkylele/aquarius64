#!/usr/bin/env python3
"""Compare two instruction-count files from tests/llvm_suite/run.sh -counts.

Usage: compare_counts.py OLD NEW [--min M] [--top K]

Runs are matched on (test, set, input). Most tests run for little more than
start-up, so the summary uses only runs with at least M million instructions
(default 5) in the old file; the totals cover every matched run.
"""
import argparse
import csv
import math
import statistics


def load(path):
    with open(path) as f:
        return {(r["test"], r["set"], r["input"]): int(r["instructions"])
                for r in csv.DictReader(f, delimiter="\t")}


p = argparse.ArgumentParser()
p.add_argument("old")
p.add_argument("new")
p.add_argument("--min", type=float, default=5, help="million instructions (default 5)")
p.add_argument("--top", type=int, default=15)
a = p.parse_args()
old, new = load(a.old), load(a.new)
common = sorted(old.keys() & new.keys())
only_old, only_new = len(old.keys() - new.keys()), len(new.keys() - old.keys())

big = [k for k in common if old[k] >= a.min * 1e6]
ratios = {k: new[k] / old[k] for k in big}
total_old, total_new = sum(old[k] for k in common), sum(new[k] for k in common)
print(f"matched runs: {len(common)} (only in old: {only_old}, only in new: {only_new})")
print(f"total instructions: {total_old / 1e9:.3f} G -> {total_new / 1e9:.3f} G "
      f"({total_new / total_old:.3f}x)")
if ratios:
    r = list(ratios.values())
    print(f"runs with >= {a.min:g} M instructions: {len(r)}; ratio new/old: "
          f"geometric mean {math.exp(statistics.mean(map(math.log, r))):.3f}, "
          f"median {statistics.median(r):.3f}, min {min(r):.3f}, max {max(r):.3f}")


def show(title, keys):
    print(f"\n{title}")
    print(f"  {'test':<14} {'set':<6} {'input':<18} {'old':>10} {'new':>10} {'ratio':>7}")
    for k in keys:
        print(f"  {k[0]:<14} {k[1]:<6} {k[2]:<18} {old[k] / 1e6:9.1f}M {new[k] / 1e6:9.1f}M "
              f"{ratios[k]:7.3f}")


by_ratio = sorted(ratios, key=ratios.get)
show(f"largest decreases (runs >= {a.min:g} M)", by_ratio[:a.top])
worse = [k for k in reversed(by_ratio) if ratios[k] > 1][:a.top]
show(f"increases (runs >= {a.min:g} M)", worse) if worse else print("\nno increases")
