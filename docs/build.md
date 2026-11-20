# Current build and checks

Use the pinned Nix environment on x86-64 Linux. LLVM/Clang is 23.1.3 from
`llvmPackages_23`; the default LLVM in this pin is older. No lock update was
needed. Original source membership and checksums are verified on every check.

```
nix develop
nix flake check
bash tests/llvm_suite/instructions.sh
bash tests/llvm_suite/arena.sh
bash tests/llvm_suite/runtime.sh
bash tests/llvm_suite/link.sh
```

`link.sh` (flake check `library-link`) is checkpoint C: hand-written BAM
programs calling `write/1`, `is/2`, `setof/3`, `findall/3` and others are
linked with the complete shipped library and run. To link a program by hand:

```
swipl --traditional -q -g "use_module('translator/link'), \
  library_module('library.ll'), \
  program_module([procedure(main/0), ...], 'program.ll', 'tables.ll', _)" -t halt
swipl --traditional -q -g "use_module('runtime/boundary'), write_boundary('boundary.ll')" -t halt
clang -O2 -Wno-override-module -Iruntime/include runtime/*.c boundary.ll \
  library.ll program.ll tables.ll -o program
```

There is not yet a Prolog-to-executable driver: the 1.0 compiler runs at
stage 2. See `library-linking.md`.

The flake checks immutable sources, 14 tests of the runnable Appendix C
reference, 20 native differential cases at both `-O0` and `-O2`, and 12
original control-flow/SSA assertion tests, plus explicit external-link and
same-procedure-call regressions. Native stress checks run a million nested
calls, a million choicepoints, and a million indirect transfers with a
256 KiB C-stack limit at both optimization levels. A BDA test checks restored
values and TR. The separate runtime check also runs a million `call(true)`
iterations through the complete shipped `call/1` and `'$ call'/2` procedures.
Other library predicates are fail-closed link sentinels in that scoped test;
the complete library is linked by `link.sh`.
Expected native output is computed by the runnable reference and compared
byte for byte. Its explicit corrections are in `source-disagreements.md`.
The instruction/control suites retain their isolated test boundaries. The new
runtime suite uses `runtime/execution.c` and generated `runtime/boundary.pl`
entry/exit code with the ported manager, not that shim. It covers native GC,
BDA failure after collection, automatic overflow collection/growth, unification,
global failure and service errors. Runtime and generated code are checked at
O0/O2 both normally and with ASan/UBSan, including the constant-stack tests.

The single representation header is `runtime/include/representation.h`.
The Prolog translator reads its literal parameters, and C includes it.
It defines pointer-sized words, tag widths and the original offboard slots.
Float rounding follows the original ties-to-even routine; see
`numeric-lowering.md`. Full numeric/exception support and the compiler
configuration remain unfinished.
The required unoptimized test builds disable only Nix's fortify options,
because glibc explicitly rejects fortify with `-O0`; compiler diagnostics
including pointer truncation remain errors.

The runtime matrix also includes fully resolved shipped `ground/1` and
`is_list/1` cases using original chain-file ordinals, plus `ord`/`val`,
unification-register, untrailed atomic assignment, and queued destructive
assignment regressions. See `library-linking.md` for scope and remaining
checkpoint-C dependencies. Run the reader/linker unit tests with:

```
swipl --traditional -q -s tests/llvm_suite/test_library.pl -g run_tests -t halt
```

The native matrix compiles runtime objects once per optimization/sanitizer
configuration and reuses them across cases; generated BAM remains compiled
in each configuration. LLVM-only compilation/linking suppresses only unused
command-line-option warnings caused by Nix injecting C header search paths.
All C warnings, sanitizer settings, stack limits, timeouts and exact output
comparisons are unchanged.
