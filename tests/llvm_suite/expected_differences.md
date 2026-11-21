# Expected differences (64-bit configuration)

A test is listed only when its difference from `Output/` is shown to come
from decision 1 (64-bit words), not from a bug. Derived expected files are in
`expected64/` (see its README).

## test_lg_001: `.output.9100` .. `.output.9109`

- **Cause:** the program's pseudo-random number generator
  (`NewSeed is (Seed*601+66390) mod 314159` and
  `integer((High-Low)/314159.0*NewSeed+0.5)`) depends on 28-bit integer
  overflow and 20-bit float mantissas (`tests/aquarius_suite/README.md`,
  `library/notes/integer_overflow`). With 60-bit integers the seed never
  wraps, so the generated diagnostics differ.
- **Evidence:** `tests/aquarius_suite/repro_lg_001.sh` reproduces all 11
  original files with the 32-bit arithmetic model.
  `tests/llvm_suite/derive_lg_001_64.sh` applies the 64-bit model (60-bit
  wrap, `aq_box/2` float rounding) to the same program under SWI-Prolog and
  produces `expected64/`. Its standard output equals the original, and the
  native build's 10 files equal the derived ones.
- **Still compared against the original:** `test_lg_001.output` (stdout).
- **Status:** listed by the prompt; the derived files need review.

## test_lg_007: `test_lg_007.output` (two lines) — approved

- **Difference:** `Raw speed-up is: 1.75506` and
  `Average parallelism for this run: 1.75506` print as `1.75507`. The rest of
  the file is identical.
- **Cause:** the value is 953/543 ≈ 1.7550644567. Library `terms.cpp`
  `'$ fraction_to_chars'/5` and `'$ rounding_direction'/3` print 6
  significant digits. A following digit 4 is resolved by scanning up to 4
  more digits, each obtained by one more float multiplication by 10.0.
  - On 32-bit Aquarius, the single-precision quotient's fraction ends in
    binary `100` beyond the 20 kept bits, an exact tie. MIPS `single_to_29`
    (manager `Assembly/support.cpp`) rounds ties to even, here downwards, to
    ≈1.75506401: printed `1.75506`.
  - With 64-bit floats the value keeps 49 bits (≈1.7550644567). The scan
    sees 4, 4, 5 and rounds up: `1.75507`.
- **Evidence:** `tests/llvm_suite/evidence/lg_007_float_print.pl` replays
  those library predicates under SWI-Prolog with each arithmetic model and
  prints `m32: 1.75506`, `m64: 1.75507`.
  (`tests/aquarius_suite/aquarius_arith.pl` `f20/2` rounds halves up and so
  does not model this tie; it was inferred from `test_lg_001`, which has
  none.)
- **Rounding strategies:** both configurations round to nearest, ties to
  even, but at different points. 1.0 on 32-bit machines rounds twice: the
  FPU result to IEEE single (24 bits), then `single_to_29` to the 20-bit
  immediate format, so a value can land exactly on a 20-bit tie and be
  rounded down. The 64-bit configuration rounds the IEEE double result once
  to 49 fraction bits (`aq_box`), which keeps this quotient above the
  printing routine's halfway digit. The library's `'$ rounding_direction'/3`
  then decides the printed digit from those differently rounded values.
- **Status:** approved by the developer (2026-11-20).
  `expected64/test_lg_007.output` is derived.

## Timeout exception: test_lg_003 under ASan/UBSan (approved)

Not an output difference. `test_lg_003` (a BAM simulator) runs in ~24 s at
O2 and ~118 s with ASan/UBSan, with identical output and no sanitizer
reports. With the developer's approval (2026-11-20), `run.sh -sanitize`
gives it a 300 s limit; every other test, and every normal build, keeps 60 s.
