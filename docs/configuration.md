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
| `MIPS` | defined | **defined** | In the Prolog sources it only selects two code-generation preferences shared by all real targets: `testset.cpp` `goodness_key(equal(atomic,...))` (`MIPS \| SPARC`) and `peephole.cpp` `merge_branch(jump(_),...)` (`MIPS \| SPARC \| MC68020 \| PARISC`). Neither involves word size or representation. The translator follows the MIPS back end, so its BAM conventions are the intended ones. The C and assembly users of `cpu.h` are replaced by the runtime and translator |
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

- **Compile-time arithmetic.** `expression.cpp` folds constant arithmetic
  with the host Prolog's `is/2` (`arith_one_tab/2`). Under Quintus this used
  Quintus arithmetic; under SWI-Prolog it uses unbounded integers and IEEE
  doubles. Constant expressions that overflow 60 bits, or whose float result
  depends on the reduced 49-bit mantissa, can fold differently from run-time
  evaluation. Check against the test suite and record any expected
  difference.
- **Float printing.** The library's float-to-text code (`terms.cpp`) decides
  how many digits to print. Its output with 64-bit immediate floats has to be
  checked against `test_lg_007` and the derived expected outputs for
  `test_lg_001`.
- **Host-Prolog artifacts** in the stage-2 build: label numbering (the order
  of unbound variables in `sort/2`) and `writeq` spacing. They do not change
  the meaning of the BAM (`docs/stage2-compiler.md`).
