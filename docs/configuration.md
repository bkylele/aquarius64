# Configuration switches: shipped MIPS settings and the 64-bit plan

This is the single place for configuration decisions. The compiler and
library sources are configured by the C preprocessor
(`aquarius64/preprocess.sh`): `include/config.h` and
`compiler/sources/Prolog/compile_options.h` derive every switch from the
symbols passed with `-D`. The original sources are not edited, so a
configuration is a choice of symbols.

## Symbols

| Symbol | Shipped (verified) | 64-bit plan | Reason |
|---|---|---|---|
| `LANGUAGE_PROLOG` | defined | defined | Prolog dialect of the shared headers (`include/Makefile.m4` CPP) |
| `VERSION_preliminary` | defined | defined | Selects none of the experimental variants in `config.h` (`VERSION_timing`, `_newbam`, `_bud`, `_fail`, `_flatten`) |
| `MIPS` | defined | **defined** (developer decision, 2026-11-20) | In the Prolog sources it only selects two code-generation preferences shared by all real targets: `testset.cpp` `goodness_key(equal(atomic,...))` (`MIPS \| SPARC`) and `peephole.cpp` `merge_branch(jump(_),...)` (`MIPS \| SPARC \| MC68020 \| PARISC`). Neither involves word size or representation. The translator follows the MIPS back end, so its BAM conventions are the intended ones. The C and assembly users of `cpu.h` are replaced by the runtime and translator |
| `ULTRIX` | defined | not defined | No compiler or library Prolog source tests an OS symbol: preprocessing with and without it gives identical files (checked) |

Checked: preprocessing with `-DVERSION_preliminary -DMIPS` gives files
identical to the shipped MIPS/ULTRIX ones. With no CPU symbol at all, only
`peephole.pl` and `testset.pl` change; `library.pl` stays identical. **So the
64-bit plan gives the same preprocessed compiler and library as the verified
MIPS build.** Word size is not visible to the compiler or library Prolog;
it lives in `runtime/include/representation.h`, used by the translator and
runtime.

## include/config.h switches

| Switch | Shipped MIPS | 64-bit | Reason |
|---|---|---|---|
| `FLOAT` | on | on | Decision 1 keeps immediate floats; the library and tests use them |
| `GC` | on | on | The original collectors are ported (checkpoint B); `garbage_collect/0` |
| `HEAP_ALIGN_2` | off | off | Double-word term alignment for SPARC/VLSI-BAM double loads. 64-bit words already satisfy the 2-bit pointer tags; no double-word access is generated. Alignment checked against decision 1 |
| `FIRM_HEAP_ALIGN_2` | off | off | Same, for the firm heap (VLSI-BAM only) |
| `SDA` | on | on | Stepped destructive assignment (`steparg`, SDA queue); the runtime's choicepoint layout includes the SDA slot |
| `BDA` | on | on | Backtrackable destructive assignment (`setarg`); required when SDA is on; BDA trail entries are two words |
| `NOFOREIGN` | off | off | Streams and file I/O go through the foreign interface |
| `C_STRINGS` | on | not used | Affects only back-end table output (`output.cpp`) and `startUp.c`, not compiler or library BAM. The translator emits the `!C_STRINGS` word form (`docs/library-linking.md`): same names in memory, without porting `strings.c` |
| `BAM_MODS` | off | off | The "new BAM" dialect changes instruction forms (e.g. `switch/3`). The shipped library and translator use the 1.0 dialect |
| `CONST_TERMS`, `DEREF_WITH_MODE`, `YOU_WANT_A_PREDICATE_ENTRY_TRACE` | off | off | `VERSION_bud` experiments |

## compile_options.h switches

| Switch | Shipped MIPS | 64-bit | Reason |
|---|---|---|---|
| `FLOAT_OPTION` | on | on | Follows `FLOAT`; the library is compiled with `:- option(float)` |
| `DEBUG_COMPILER`, `FAIL`, `FAIL_PRODUCT`, `FAIL_MODE`, `FAIL_ALIASING`, `FAIL_RENAME` | off | off | `VERSION_fail` analyzer experiments |
| `SPLIT_INTEGER` | off | off | VLSI-BAM split integer tags; decision 1 keeps the single `tint` tag |
| `BELLS_AND_WHISTLES` | off | off | Never defined |
| `WRITE_ONCE` | on | on | Unconditional; register allocation only |
| `COMPLEXITY` 0, `DEPTH_LIMIT` 2, `FIRSTARG` 0, `FLAT` 1, `FUNCTOR_LIMIT` 5, `HASH_SIZE` 5, `INLINE` 0, `LOW_PERM` 0, `LOW_REG` 0, `SAME_NUMBER_SOLUTIONS` 1, `SAME_ORDER_SOLUTIONS` 1, `SHORT_BLOCK` 6 | as listed | unchanged | Unconditional analysis/optimization limits, unrelated to word size |
| `HIGH_REG` 300 | 300 | unchanged | Highest temporary register. The offboard area (`memory.h`, 320 words from `R0_OFFSET` 64) holds r(0)..r(255); the translator rejects a higher register rather than overflow the area. The compiled library uses at most r(17) |

## Compiler options

Compiler options also determine the BAM. `compile.cpp` `default_option/1`
turns on: `write`, `peep`, `compile`, `factor`, `select_limit(1)`,
`include_limit(8)`, `analyze_uninit_reg`, `protect_builtins`,
`arithmetic_error_check` and `float`. The library is compiled with the
`library.pl` header `option(analyze)`, `option(float)`, `notoption(comment)`,
`notoption(protect_builtins)`; everything else is a default, including
`arithmetic_error_check`. Stage 3 keeps these for the 64-bit library. The test
suite (`tests/sources/misc/check_engine.cpp`) compiles each program four
times, with `analyze` (plus `analyze_uninit_reg`) on or off and `factor` on or
off, always with `notoption(arithmetic_error_check)`.

**What `arithmetic_error_check` does in 1.0.** Compiling
`p(X,Y,Z) :- Z is X+Y.` both ways with the stage-2 compiler shows that the
option adds operand type tests and a jump to an error routine
(`'$ fadd_error'/2`) when an operand is not a number (`conditions.cpp`
`arith_error/3`). Integer `add(ti,...)` is the same unchecked instruction in
both modes. The 1.0 back end (`arithmetic.cpp`) has no overflow-checking
lowering, and the library has no overflow error message. So in Aquarius 1.0
integer overflow wraps in both modes; the option controls type errors only.
Decision 1 assumed the option makes overflow raise an Aquarius error. The
developer decided (2026-11-20) to match 1.0: integers wrap in both modes,
and `arithmetic_error_check` affects type errors only.

## Representation-related constants in the Prolog sources

- Arity limit 255 (`terms.cpp`, `grammar.cpp`, `load.cpp`, `sets.cpp`,
  error 510): `AQ_SYMBOL_ARITY_BITS` stays 8 in the 64-bit representation,
  so this limit stays correct.
- Name hash table of 1024 buckets (`input_output.cpp`, `state.cpp`,
  `terms.b`): kept (`AQ_NAME_HASH_TABLE_SIZE`).
- Block layouts in `memory.h` (atom, functor, databases, clause, record,
  stream blocks) are in words, not bytes; they hold for any word size.
- No 28-bit integer bounds or 32-bit masks occur in the compiler or library
  Prolog (searched for 2^27, 2^28, 2^31 forms).

## Hazards for stage 3

- **Compile-time arithmetic (fixed).** `expression.cpp` `arith_one_tab/2`
  folds constant subexpressions with the host Prolog's `is/2`. Under SWI it
  folded `10/2` to `5`, `-7 mod 2` to `1` and `integer(2.5)` to `3`, where
  Aquarius computes `5.0`, `-1` and `2`, and it stopped the compiler on
  `1/0` and float overflow. Per the developer's direction ("constant folding
  should not break any tests"), `aquarius64/folding.pl` replaces those 20
  clauses when the compiler is loaded. It folds with Aquarius run-time
  semantics: 60-bit wrapping integers, `/` always a float, `rem` for `mod`,
  truncating `integer/1`, and floats rounded to the immediate format after
  every operation. Otherwise it declines, and the expression is evaluated
  at run time. `aquarius64/folding_test.sh` compiles 30 expressions both as
  constants and with run-time operands, links them natively and requires
  identical results. With SWI's folding, 5 of them differ and 2 stop the
  compiler. The float rounding agrees with the runtime's bit-level rounding
  on 19,989 random doubles, including ties and subnormals.
- **Float printing.** The library's float-to-text code (`terms.cpp`) decides
  how many digits to print. Its output with 64-bit immediate floats has to be
  checked against `test_lg_007` and the derived expected outputs for
  `test_lg_001`.
- **Integer literals.** Under SWI-Prolog, integer constants wider than the
  60-bit payload can reach the translator (Quintus integers were 32-bit).
  `translator/llvm.pl` `tagged_constant/2` masks them to the word width
  silently; they should be rejected or given the run-time wrapping semantics
  explicitly.
- **Grammar rules in compiled programs.** The compiler calls `expand_term/2`
  on every clause it reads; `aquarius64/compat.pl` makes it use the
  `grammar.cpp` translation (as Quintus and Aquarius did), not SWI-Prolog's.
  `test_lg_002` depends on this.
- **Host-Prolog artifacts** in the stage-2 build: label numbering (the order
  of unbound variables in `sort/2`) and `writeq` spacing. They do not change
  the meaning of the BAM (`docs/stage2-compiler.md`).
