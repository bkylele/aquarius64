# Building and using the native Aquarius pipeline

Prolog source is compiled by the Aquarius 1.0 compiler (running under
SWI-Prolog), the resulting BAM is translated to LLVM IR, and clang links it
with the ported 64-bit runtime and the 64-bit library. All compiled code goes
through LLVM; the runtime is C compiled by clang.

## With Nix

```sh
nix build                       # result/bin/aqpc, result/bin/aquarius
result/bin/aqpc -o hello hello.pl
./hello
result/bin/aquarius             # interactive top level
nix run . -- -o hello hello.pl  # aqpc without installing
nix flake check                 # all checks, including the regression suite
```

## From a checkout

```sh
nix develop
bash aquarius64/build_library.sh build/aquarius64   # once, ~5 min
aquarius64/aqpc [-O0|-O2] [-sanitize] [-keep DIR] [-o OUT] prog.pl
aquarius64/aqpc -o aquarius build/aquarius64/lib/top_level.b   # the top level
```

`build_library.sh` preprocesses the 1.0 sources with the 64-bit
configuration (`docs/configuration.md`), compiles the library with the
hosted compiler, builds the chain file (`library.x`) in library mode,
translates the library and the top level, and prebuilds runtime and library
objects for `-O0`/`-O2`, with and without ASan/UBSan.

## Programs

As with 1.0's `apc`:

- Execution starts at the program's **first** predicate (conventionally
  `main/0`). Returning from it is success (exit status 0); failure is exit
  status 1, as are aborts without a top level. A runtime error such as
  exhausted memory exits with status 2.
- Compiler options are directives in the source: `:- option(analyze).`,
  `:- notoption(arithmetic_error_check).`, and so on. Operators declared with
  `op/3` apply both to reading the rest of the file and at run time.
- `aqpc` accepts `.pl` (compiled with the library's modal entries and
  `apc`'s init directives prepended) or `.b` (BAM, linked directly).
- Program arguments after the executable name are visible to the program
  (the `-aP...` memory options of 1.0 are not parsed).

## Steps

| Step | Code |
|---|---|
| Prolog → BAM | `aquarius64/compiler.pl` (1.0 compiler from `compiler/sources/Prolog/*.cpp`), `compat.pl`, `folding.pl` |
| BAM → LLVM IR, system tables | `translator/llvm.pl`, `control.pl`, `chain.pl`, `tables.pl`, `link.pl` |
| Runtime | `runtime/*.c`, `runtime/bam/*.b`, `runtime/boundary.pl` |
| Driver | `aquarius64/aqpc` |

## Tests

| Command | What |
|---|---|
| `tests/llvm_suite/run.sh [-O0\|-O2] [-sanitize] [-sets "a0_f0 ..."] [TEST ...]` | 1.0 regression suite, `check_engine.cpp` protocol, four option sets |
| `tests/llvm_suite/benchmarks.sh` | Appendix F benchmarks, answers and timings |
| `bash aquarius64/stage2.sh` | stage 2: the hosted compiler reproduces the shipped MIPS library |
| `bash aquarius64/folding_test.sh` | constant folding agrees with run-time arithmetic |
| `bash tests/llvm_suite/link.sh`, `runtime.sh`, ... | earlier checkpoints (`docs/build.md`) |

Expected differences from the 1.0 outputs are listed in
`tests/llvm_suite/expected_differences.md`.
