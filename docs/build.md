# Current build and checks

Use the pinned Nix environment on x86-64 Linux. LLVM/Clang is 23.1.3 from
`llvmPackages_23`; the default LLVM in this pin is older. No lock update was
needed. Original source membership and checksums are verified on every check.

```
nix develop
nix flake check
bash tests/llvm_suite/instructions.sh
```

The flake currently checks immutable sources, 14 tests of the runnable
Appendix C reference, and 12 native instruction cases at both `-O0` and `-O2`.
Expected native output is computed by the runnable reference and compared
byte for byte. Its explicit corrections are in `source-disagreements.md`.
The native tests use a small C test boundary, not the ported Aquarius manager.
There is not yet a Prolog-to-executable package.

The single representation header is `runtime/include/representation.h`.
The Prolog translator reads its literal parameters, and C includes it.
It defines pointer-sized words, tag widths and the original offboard slots.
Float rounding and the full compiler configuration remain to be implemented.
The required unoptimized test builds disable only Nix's fortify options,
because glibc explicitly rejects fortify with `-O0`; compiler diagnostics
including pointer truncation remain errors.
