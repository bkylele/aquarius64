# Further work: BAM → LLVM

Work deliberately left out of the first task (`BAM_LLVM_PROMPT.md`) to keep
the proof of concept simple. Each item records why it was deferred and what
must be true before starting it. None of these should be started until the
proof of concept passes the test suite.

## Performance

### Pass the most-used BAM registers as function arguments

Decision 5 keeps every BAM register in the "offboard registers" memory area
and passes only a pointer to it. Every transfer between functions stores the
changed registers and the next function loads them again.

The improvement: pass the most-used registers (H, E, B, TR, CP, HB and the
first few argument registers) as arguments of every function, using LLVM's
GHC calling convention or `tailcc`. Then they stay in machine registers
across transfers, as in the native back ends (`include/registers.h`).

Why deferred: every call into C, every garbage-collection point and every
entry from the runtime would need an exact spill to memory and reload. A
missed spill gives a stale register or a missed garbage-collection root,
which is hard to find. On x86-64 only a few registers fit as arguments
anyway.

Before starting: the full suite passes under decision 5. Every call into C
already goes through one mechanism, so the spill and reload can be added in
one place. Measure the gain on the Appendix F benchmarks and the large tests.

### Use more of the compiler's information

The first task requires using `pragma/1` information (Table 3.9 of the
thesis) and the mode arguments of instructions such as `unify/5` "where it
helps". Further gains:

- Tag pragmas as `llvm.assume` or range metadata, so tag tests and masking
  disappear.
- `align` pragmas as alignment on loads and stores.
- `push(structure(N))` and similar pragmas to allocate a whole term with a
  single heap-limit check.
- `hash_length` to choose how `hash` tables are laid out.

Measure each one; drop any that do not pay off.

### Heap allocation and dereferencing

- The native back ends merge heap-pointer increments across consecutive
  `push` instructions (pass 1, `b_to_i1.cpp`). The first task only requires
  checking that the generated code gets the same effect. If LLVM does not,
  do it in the translator.
- `deref` is kept recognisable so redundant dereferences can be removed
  (thesis, section 3). A dedicated LLVM pass, or translator-level removal
  using what the compiler's analysis proved, could go further.

### Machine-level optimisations

The native back ends had a SPARC peephole optimiser and instruction scheduler
(`back_end/sources/Prolog/peephole.cpp`), delay-slot filling and per-target
register mapping. These were left to LLVM. Compare generated code on the
benchmarks with the original back end's output and look for patterns LLVM
misses.

## Runtime

- **Replace the garbage collector.** Decision 3 ports the 1992 collector
  (`manager/sources/C/garbageCollect.c`, `gCHeap.c`, `gCTrail.c`, …) to
  64-bit words. A modern replacement is allowed only after the test suite
  passes, and must keep the same root-finding contract (registers in the
  offboard area, environments, choicepoints, trail).
- **Modernise the C** beyond what compiling needed: prototypes everywhere,
  `const`, removal of dead platform code.

## Numbers

- **Floats on the heap.** Decision 1 keeps floats immediate, with the 3-bit
  tag taking the low mantissa bits (49 bits instead of IEEE double's 52).
  Full-precision doubles would need floats allocated on the heap, which
  changes the back end, the library and the garbage collector.
- **Bignums.** Integers are 60-bit and wrap or raise an error on overflow.
  Unbounded integers would be a much larger change.
- **Exact 32-bit configuration.** 28-bit integers and 20-bit floats,
  reproducing Aquarius 1.0 bit for bit, built as a 32-bit process. It would
  make every original expected output valid again, including `test_lg_001`.
  Word size is kept as a single parameter so this stays possible.

## Platforms

- **AArch64 Linux**, the intended second target. The translator should need
  no changes; only the named target-specific parts of the C runtime should.
  This also checks the rule that generated IR is target-independent.
- **macOS**: different signal handling, linker and symbol naming.

## Testing

- **A general Aquarius arithmetic model for SWI-Prolog.** The SWI-based
  reference (`tests/aquarius_suite/`) agrees with Aquarius only while numbers
  stay in range. A `goal_expansion` that sends every `is/2` and arithmetic
  comparison through the Aquarius integer and float model would remove that
  limit. `aquarius_arith.pl` is the 32-bit version of that model.
- **Output normalisation** for the SWI-based reference: float digits and
  operator spacing in `write`/`writeq` (`md_016`, `lg_007`, one line of
  `lg_002`).
- **Generated test programs**, checked against SWI-Prolog with the shims, to
  cover more than the 196 fixed tests.
- **Self-hosting.** Compile the 1.0 compiler and back end themselves with the
  new pipeline, instead of running them under SWI-Prolog, and check that the
  native compiler produces the same BAM as the SWI-hosted one on the library
  and the test suite. The shipped `compiler….b.Z` and `back_end….b.Z` are the
  32-bit references.
- **The interpreter path.** `check_engine.cpp` also runs every test through
  the Aquarius interpreter (the top level). Building the top level with the
  new pipeline and running the suite through it would test the interpreter
  too.
