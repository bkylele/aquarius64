# Task: an LLVM back end for Aquarius Prolog's BAM

## Goal

Build a compiler that takes Berkeley Abstract Machine (BAM) code produced by
the Aquarius Prolog compiler and emits LLVM IR. Together with the ported
Aquarius runtime, it should produce native 64-bit executables that pass the
Aquarius 1.0 regression suite. This is a proof of concept that must build and
run on the developer's machine.

Read this whole document before starting. Then read
`tests/aquarius_suite/README.md`, then `PROGRESS.md` if it exists (it does
when resuming). `FURTHER_WORK.md` lists work that is deliberately out of
scope.

## What exists in this repository

- `aquarius-1.0/src/`: the full Aquarius Prolog 1.0 distribution (1992).
  - `compiler/`: Prolog → BAM.
  - `back_end/`: BAM → native assembly (SPARC, MIPS, MC68020), written in
    Prolog. It lowers in five passes (`b_to_i1` … `i4_to_i5`) plus a peephole
    pass. The BAM grammar it accepts is in `back_end/notes/grammar.BAM`, and
    its intermediate format is in `back_end/notes/Intermediate_Format`.
  - `manager/`: runtime written in C with some per-CPU assembly. It handles
    start-up, memory areas, garbage collection, overflow checks and signals.
  - `library/`: built-in predicates, mostly Prolog compiled through the same
    pipeline, with per-CPU hand-written assembly in `library/sources/Assembly/`
    and C in `library/sources/C/`.
  - `include/`: shared definitions, including tag layout (`tags.h`) and
    register assignments (`registers.h`).
  - `apc/sources/misc/apc.cpp`: the driver script (compile, back end,
    assemble, link with manager and library objects).
  - `tests/`: the regression suite (see below).
- `Compiler/`: the 1990 thesis version of the compiler (Appendix G), which
  the current `flake.nix` runs under SWI-Prolog through `swi/`. It is a
  reference only (see "How to work"). Its BAM is an older dialect:
  the 1.0 back end adds instructions the thesis compiler never emits
  (`jump_reg`, `simple_call`/`simple_return`, `trail_bda`, `queue_sda`, `step`,
  float arithmetic). `grammar.BAM` is incomplete: the back end also handles
  `pad/1`, which it does not list.
- `Benchmarks/`: the Appendix F benchmarks (tak, fib, hanoi, quicksort), each
  in C and Prolog.
- `tools/extract.py`: rebuilds `Compiler/` and `Benchmarks/` from the PDF
  using word positions. Reuse its approach to extract Appendix C.
- `tests/aquarius_suite/`: a harness that runs the 1.0 regression suite under
  SWI-Prolog, with shims that make SWI behave like Aquarius. Read its
  `README.md` before anything else: it documents every known semantic
  difference between Aquarius and SWI-Prolog.

## The test suite

### What it is

- 196 test programs in `aquarius-1.0/src/tests/sources/Prolog/`, each defining
  `main/0`, with expected output in `Output/` and stdin in `Input/`. Some tests
  write files besides stdout (`test_lg_001`: `.output.9100`..`.9109`;
  `test_lg_005`: `.output.1`, `.output.2`).
- Expected outputs were produced by the Aquarius 1.0 **interpreter**
  (`misc/make_expected_output.cpp` runs the top level, `$API`). They record
  Aquarius semantics, including its 32-bit machine arithmetic.
- The original driver is `tests/sources/misc/check_engine.cpp`. For each test it
  prepends compiler directives, compiles with `apc`, runs the binary with stdin
  from each `Input/<test>*.input` (or `/dev/null`), and diffs every
  `Output/<name>.output*` file. Four option sets are defined (`analyze` on or
  off × `factor` on or off, with `arithmetic_error_check` off), though only
  `a1_f1` is enabled in the script.

### The oracle is `Output/`, not SWI-Prolog

The new system runs Aquarius's own library and runtime, so it is measured
against `Output/`. The SWI-Prolog harness in `tests/aquarius_suite/` is a
secondary reference (see below), and the README's list of SWI failures does
not carry over. In particular, these tests fail under SWI only because SWI is
not Aquarius, and **must pass** with the new system:

- `sm_030`, `sm_039`, `sm_040`: nonstandard Aquarius arithmetic and functor
  behaviour, implemented by Aquarius's library.
- `sm_152`, `md_016`: `/` returning a float, and Aquarius's `writeq` style.
- `lg_000`, `lg_002`: Aquarius's `setof`/`bagof` rules and DCG translation.
- `lg_003`: too slow under SWI, should be fast natively.

### What changes for the tests

**Never edit anything under `aquarius-1.0/src/tests/`.** Test programs,
inputs and expected outputs stay exactly as they are. All changes are
additions elsewhere:

1. **A new harness** (for example `tests/llvm_suite/run.sh`) that follows
   `check_engine.cpp`: prepend the option directives, compile each test with
   the new pipeline, run it with each input, and compare every expected output
   file byte for byte. Run all four option sets, not just `a1_f1`. They produce
   different BAM, and all four must pass.
2. **An expected-differences list** (for example
   `tests/llvm_suite/expected_differences.md`). Each entry names the test, the
   output files, the cause and the evidence. A test may be listed only when the
   difference is shown to come from decision 1 (64-bit words), not from a bug.
   It starts with one entry:
   - `test_lg_001`, files `.output.9100`..`.9109`. Its pseudo-random number
     generator depends on 28-bit integer overflow and 20-bit floats (see
     `tests/aquarius_suite/README.md`). `test_lg_001.output` (stdout) must still
     match.
3. **Replacement expected outputs for 64-bit**, kept in a separate directory
   (for example `tests/llvm_suite/expected64/`) and used by the harness in
   place of the original file when present. For `test_lg_001`, produce them
   with a 64-bit variant of `tests/aquarius_suite/repro_lg_001.sh`: wrap to
   60 bits instead of 28, and round floats to 49 mantissa bits instead of 20,
   using the rounding defined in decision 1. Mark each such file as derived,
   with the command that produced it, and get it reviewed. The originals stay
   the reference for the 32-bit configuration.
4. **Any other test that differs** is a bug until proven otherwise.
   Candidates: `test_lg_007`, which prints floats (Aquarius prints about 6
   significant digits, which may hide the wider mantissa), and anything doing
   large integer or float arithmetic. To add a test to the list, show
   that its expected output follows from 32-bit arithmetic and that the new
   output follows from 64-bit arithmetic. For example, run it under SWI with
   the 32-bit and the 64-bit arithmetic models.

### SWI-Prolog as a differential reference

`tests/aquarius_suite/` runs the suite under SWI-Prolog with shims
(`prelude.pl`, `dec10_setof.pl`, `aquarius_dcg.pl`) that make SWI behave like
Aquarius. With 64-bit words, Aquarius integers (60 bits) and SWI integers
agree for any program that stays within ±2⁵⁹, so the same shims can be used
to check new test programs written for this project, beyond the fixed suite.
Read its `README.md` for the remaining known differences.

## Design decisions

### 1. Word size and numeric semantics

**Decision: native 64-bit words. Word size and tag widths stay a single
parameter.**

Why 64-bit and not exact 32-bit behaviour: the C runtime stores host
addresses directly in tagged words (`include/types.h`: `typedef unsigned word;
typedef word *location;`), and the manager alone has about 216 casts between
`word`, `location` and `int`. If words were 32 bits on a 64-bit host, every one
of those would need a hand-written translation between memory-area offset and
address. A missed one compiles cleanly and fails silently, typically in the
garbage collector. With pointer-sized words those casts stay correct, and the
remaining mistakes (truncation through 32-bit `int`) are ones the compiler and
sanitizers report. The compiler and library Prolog contain no word-width
constants; width is known only by the back end, `include/tags.h` and the
hand-written runtime code, all of which are being rewritten or reconfigured.

Representation (64-bit configuration):

- A word is a 64-bit unsigned integer that can hold a host pointer. Define it
  in exactly one header. Use `uintptr_t` or `uint64_t`, never `unsigned`,
  `int` or `long`.
- Keep Aquarius's tag scheme, with tags in the low bits (`include/tags.h`):
  2-bit pointer tags, 3-bit float tag, 4-bit tags for other atomic values.
  Heap, stack and trail cells must be aligned so that pointer tags fit.
- Integers are 60-bit signed values (64 minus the 4-bit tag).
- Floats are IEEE doubles with the low 3 mantissa bits taken by the float tag
  (49 explicit mantissa bits). They stay immediate values, as in Aquarius, so
  the compiler and library need no change and no heap-allocated floats are
  introduced. Define the rounding into this format once, and document it
  (Aquarius 1.0 rounded to the reduced width; see
  `tests/aquarius_suite/aquarius_arith.pl` for the 32-bit model inferred from
  `test_lg_001`).
- Float-to-integer conversion (`integer/1`) truncates toward zero, as in
  Aquarius.
- `/` always returns a float, as in Aquarius (`X is 10/2` gives `5.0`).

Overflow, both modes required:

- `arithmetic_error_check` is a compiler option that changes the BAM produced.
  Support BAM compiled both with it and without it.
- Without it, integer arithmetic wraps silently to 60 bits. The test suite
  runs in this mode (`check_engine.cpp` uses
  `notoption(arithmetic_error_check)`).
- With it, overflow raises the error Aquarius raises. Find out what that is
  from the 1.0 back end and library, and test it with your own programs.

Parameterisation:

- Word size, tag widths and number formats live in one place, in the spirit
  of `include/tags.h`, and are used by both the translator and the C runtime.
  No other code may hard-code 64, 60, 32, 28, 8 or 4 as a word, tag or
  byte-per-word width.
- A 32-bit configuration (28-bit integers, 20-bit floats, reproducing
  Aquarius 1.0 bit for bit) is not part of this task. It must remain possible
  by changing that one place and building as a 32-bit process. Do not build
  it, and do not attempt 32-bit words inside a 64-bit process.

### 2. Translator architecture

**Decision: a new BAM → LLVM translator, written in Prolog, that emits
textual LLVM IR and reuses the target-independent parts of the 1.0 back end.**

Background, from the implementation notes and the back-end sources:

- The back end's intermediate levels are not target-neutral. Pass 1
  (`b_to_i1.cpp` with `procedural.cpp`, `conditional.cpp`, `unification.cpp`
  and `arithmetic.cpp`) is an "intelligent macro expansion" of BAM directly
  into SPARC, MIPS or MC68020 instructions. Do not add LLVM as a fifth target
  inside these passes, and do not take any intermediate level as input.
- The logic-level optimisations (global dataflow analysis, determinism
  extraction, clause selection, factoring, mode- and type-specialised
  unification) happen in the **compiler**, before the back end. They are
  already present in the BAM the translator reads. The back end's own
  optimisations (delay-slot filling, SPARC peephole and scheduling, register
  mapping) are left to LLVM.

What to build:

- **Input:** the BAM produced by the 1.0 compiler
  (`aquarius-1.0/src/compiler`), which is read as Prolog terms. The syntax
  reference is `back_end/notes/grammar.BAM`. It is incomplete: `pad/1` is
  handled by the back end but not listed.
- **Implementation:** Prolog, running under SWI-Prolog next to the 1.0
  compiler, writing textual `.ll` files that `clang` or `llc` compiles.
- **Reuse these target-independent parts of the 1.0 back end,** adapting
  rather than rewriting where possible:
  - `top.cpp`: the overall flow (the implementation notes say it "contains no
    target-specific processing").
  - Atom numbering and table construction for `hash` instructions (pass 4).
  - Writing the system tables: initial system heap, firm heap, atom table and
    its hash table, and the program initialisation routine.
  - Chain files (`.x`, `encode_chain/2`, `output_chain`) for separate
    compilation and linking against the built-in predicates, as described in
    the user manual.
- **Pragmas:** turn `pragma/1` information (Table 3.9 of the thesis: `tag`,
  `align`, `push(...)`, `hash_length`) and the extra mode arguments of
  instructions such as `unify/5` into LLVM facts where it helps: assumptions,
  alignment, skipping tag masking. Ignoring a pragma must never change
  behaviour.
- **Keep `deref` recognisable:** the BAM keeps dereferencing as a single
  instruction so later passes can remove redundant dereferences (thesis,
  section 3). Lower it so this stays possible, for example as a helper the
  optimiser understands, not as an early opaque loop.
- **Heap allocation:** pass 1 merges heap-pointer increments across
  consecutive `push` instructions. Check that the generated code gets the same
  effect, from LLVM or by doing it in the translator.

Semantics of each BAM instruction:

- **Appendix C of the thesis is the primary definition.** It is an executable
  Prolog specification of BAM semantics ("Formal specification of the Berkeley
  Abstract Machine semantics", `ThesisAppendix.pdf`). Implement each
  instruction to match it. Appendix B is the matching syntax specification,
  and Appendix D is an English description.
- Appendix C covers the 1990 dialect only, and leaves out the target-specific
  "user instructions". For instructions it does not cover (`jump_ind`,
  `simple_call`/`simple_return` if they differ, `trail_bda`, `queue_sda`,
  `step`, float operations, user instructions), use the 1.0 back end's pass 1
  as the reference. Prefer the MIPS branch, the simplest RISC lowering.
- Where Appendix C and the 1.0 back end disagree, record the difference and
  follow the 1.0 back end: the 1.0 runtime, library and test suite were built
  against it.
- Keep a table in the repository listing, for every BAM instruction, the
  reference it was implemented from (an Appendix C clause or a back-end file
  and predicate) and how it is lowered.

Instruction-level testing:

- Extract the Appendix C interpreter from the PDF into runnable Prolog, the
  way `tools/extract.py` extracted Appendix G, and run it under SWI-Prolog.
  Use it as a reference: run the same BAM through it and through the LLVM
  build, and compare results. This finds translator bugs long before the full
  runtime and library work.

### 3. Runtime strategy

**Decision: port the existing 1.0 runtime (manager and library) to 64-bit
words. Do not rewrite it from scratch.**

The runtime, by part:

| Part | Size | Language | What to do |
|---|---|---|---|
| `manager/sources/C/` | ~4.5k lines | K&R C | Port (see below) |
| `manager/sources/Assembly/` (`start_up`, `globals`, `support`, `abort`, `check_for_overflows`) | ~2.3k lines | Per-CPU intermediate code, some BAM | Rewrite the intermediate-code parts in C or hand-written LLVM IR. Translate the BAM parts with the new translator. |
| `library/sources/Assembly/` | ~8k lines with `foreigns.c` | `comparison`, `databases`, `repeat`, `terms` are pure BAM. `choice_points`, `control`, `copy`, `foreign`, `garbage_collect`, `input_output` mix BAM and per-CPU intermediate code. | Translate the BAM with the new translator. Rewrite the intermediate-code parts in C or LLVM IR, using the MIPS branch as the reference. |
| `library/sources/C/foreigns.c` | | C | Port |
| `library/sources/Prolog/` | ~14.5k lines | Prolog | Compile through the normal pipeline unchanged |

Porting the C:

- Change the `word` typedef to the 64-bit type from decision 1. Keep
  `location` as `word *`.
- Convert K&R function definitions to prototyped C only as far as needed to
  compile. Do not restructure.
- Build with warnings for pointer/integer truncation and implicit conversion
  as errors (with clang: `-Wall -Wextra -Wshorten-64-to-32
  -Wint-to-pointer-cast -Wpointer-to-int-cast -Werror`, plus anything else
  that catches 64-bit truncation). Fix each warning by finding where the value
  comes from, not by adding a cast.
- Audit every `int`, `unsigned`, `long` and `nonnegative` (which is `int`)
  that can hold a word, pointer, offset or size. Known cases: `signal.c` (the
  `(int) abort` stores, which are machine-specific signal-context code and need
  rewriting for the host), and `malloc.c`.
- Use the system allocator. The source has a `SYSTEM_MALLOC` switch; drop
  Aquarius's own `malloc.c`.
- Run the test suite with AddressSanitizer and UndefinedBehaviorSanitizer
  builds as well as the normal build.

BAM registers and calls into C:

- The C runtime and the overflow handler read H, TR, E, B, CP, HB and the
  argument registers from the "offboard registers" memory area
  (`include/memory.h`). Under decision 5, all BAM registers live in that area,
  and every changed register is stored back before any call into C (built-ins,
  the overflow handler, the garbage collector). Every call into C must go
  through one helper that guarantees this. It is what makes garbage collection
  precise: the collector must be able to find every live tagged value.
- Document the register-saving rules of the foreign interface (`call_c` in
  `back_end/sources/Prolog/macros.cpp`, `'@ call_c'/4` in
  `library/sources/<CPU>/foreign.cpp`) and implement the equivalent.

Later replacement of individual runtime parts (the garbage collector first)
is allowed only after the test-suite milestone is reached.

### 4. Target platforms

**Decision: x86-64 Linux only. The goal is a working proof of concept on the
developer's machine, which is x86-64 NixOS (unstable) with Nix 2.34.** It
must build and run there.

Toolchain:

- Everything comes from Nix. Extend the repository's `flake.nix` dev shell
  (`nix develop`) with the LLVM/clang toolchain and anything else needed.
  Pin it through the flake's existing `nixpkgs` input. Do not rely on tools
  installed outside Nix.
- The current flake package builds the thesis compiler from `Compiler/`,
  which will no longer be tracked by git (see "How to work"), so it stops
  building once the repository is initialised. Remove that package (and its
  `tests/run.sh` check) when initialising git, and keep the dev shell. From
  then on `nix flake check` must always pass: at first it runs only the
  checksum check, then the new checks as they appear. Add the new pipeline
  and the test harness as flake outputs (a package and a check) once they
  run.
- Use the LLVM version from that `nixpkgs` (currently 23.x). Write textual IR
  that this version accepts, and record the version in the documentation.

Keep the translator target-independent, so a second target needs no
translator changes:

- No inline assembly, no target-specific intrinsics, and no hard-coded data
  layout in the generated IR. The target triple is chosen only at the final
  compile step.
- Guaranteed tail calls (`musttail` with the `tailcc` calling convention)
  are required by the control-flow design (decision 5) and exist on x86-64
  and AArch64. Do not use LLVM's GHC calling convention; passing BAM
  registers in machine registers is listed in `FURTHER_WORK.md`.
- Target-specific code may appear only in a small, named part of the C runtime:
  signal-context handling (`manager/sources/C/signal.c` rewrites the saved
  program counter) and entry into compiled code. List these places in the
  documentation.
- AArch64 Linux is the intended second target, after this task. It is not
  required now, but nothing should rule it out.

### 5. Control flow

**Decision: continuation-passing style with one LLVM function per entry
point, connected by guaranteed tail calls. All BAM registers live in memory.**

What the BAM requires (Appendix C, and the 1.0 library):

- `call N/A` stores the address of the next instruction in CP, and `return`
  jumps to CP. Every point just after a call is entered from outside.
- `choice` stores a retry label in the choicepoint, and `fail` jumps to it,
  possibly long after the procedure that created it has returned.
- `simple_call`/`simple_return` use a separate one-level return register
  (`tmp_cp` in Appendix C).
- Code addresses appear in data. Meta-call (`'# call_compiled'/2` in
  `library/sources/Assembly/control.cpp`) loads arguments and jumps through a
  register with `jump_ind`.
- The runtime jumps into compiled code as well. For example, `'@ abort'` reads
  choicepoint fields and jumps to global failure.
- `jump_reg` is listed in `grammar.BAM` but never emitted by the compiler or
  library.

Ruled out:

- Using the C stack (LLVM `call`/`ret` for BAM `call`/`return`).
  Backtracking resumes retry labels after the frames that created them have
  returned, and environments live on the BAM stack.
- One function for the whole program with `indirectbr`. It prevents separate
  compilation and makes LLVM compile times explode.
- A trampoline (each piece returns the next address to a driver loop). It
  is a debugging aid at most; it must not be the design.

The design:

- **Split points.** Each of these starts its own LLVM function:
  - every `procedure` entry;
  - the instruction after every `call` and `simple_call` (return points);
  - every label named in a `choice` instruction (retry points);
  - every target of `jump_ind`, and any label referenced from another
    procedure or stored as data.
  
  The translator computes split points from the instructions. It must not
  guess them, and it must stop with an error on any label it cannot
  classify. Labels used only by jumps within a procedure (`switch`, `test`,
  `hash`, `jump`) stay basic blocks inside a function.
- **No LLVM values live across a split point.** By BAM convention, temporary
  registers are dead after a `call`, and `fail` restores state from the
  choicepoint, so only BAM registers and memory carry state across a split.
  The translator must enforce this by construction. Add an assertion pass that
  rejects any IR value crossing a split point.
- **Transfers.** Every jump to another function is a `musttail` call with the
  `tailcc` calling convention. This includes `call`, `return`, `execute`-style
  jumps to another procedure, `fail`, and `jump_ind`. Nothing may grow the C
  stack.
- **Registers in memory.** All BAM registers (H, TR, E, B, CP, HB, `tmp_cp`,
  the argument and temporary registers) live in the "offboard registers"
  memory area (`include/memory.h`). Every function receives a pointer to it as
  its only state argument. Within a function, LLVM may keep values in machine
  registers. Before any transfer or call into C, every BAM register that was
  changed is stored back. With this design:
  - the save and restore around calls into C required by decision 3 is
    automatic;
  - garbage-collection roots are always in memory;
  - the C runtime finds the registers where it already looks.
- **Code addresses.** A code address is the pointer to the function for that
  entry point. Align these functions so the low tag bits are free (at least
  16 bytes). Store code addresses in words the same way Aquarius stored them;
  find out from the 1.0 back end and library how `'# call_compiled'` gets its
  code argument and how environments and choicepoints hold CP and retry
  addresses.
- **Runtime boundary.** The C runtime enters compiled code through a single
  entry function and regains control through a single exit path. Together
  these replace `start_up`, global success, global failure and `'@ abort'`.

Required tests for this design, built at `-O0` and with optimisation:

- A deterministic recursion a million calls deep.
- Backtracking through a million choicepoints.
- A meta-call (`call/1`) in a loop a million times.

Each must run in constant C-stack space. Check this, for example by running
under a small `ulimit -s`.

Further optimisations, including passing the most-used registers as function
arguments, are listed in `FURTHER_WORK.md`. They are out of scope for this
task. Do not start them.

### 6. Build order and the 1.0 tool chain

**Decision: build in three stages, each one checked on its own before the
next depends on it. Everything in the final system is ported to 64-bit
words; nothing 32-bit is left in it.**

To run one test, all of these must work: the 1.0 compiler (Prolog → BAM),
the library compiled to BAM, the translator (BAM → LLVM IR), the runtime C,
and the link step. Built strictly in that order, nothing can be tested until
the compiler runs under SWI-Prolog, and a failure could come from any piece.
The 1.0 distribution ships output of the real 1.0 compiler, built for 32-bit
MIPS, under `*/preliminary/MIPS,ULTRIX/`. It lets the pieces be checked
separately:

| Artifact | Contents |
|---|---|
| `library/preliminary/MIPS,ULTRIX/library.b.Z` | The whole library in BAM: 65k lines, 633 procedures |
| `library/preliminary/MIPS,ULTRIX/library.x` | The library's chain file (symbol tables for linking) |
| `library/…/*.b`, `manager/…/*.b` | The BAM parts of the hand-written runtime files |
| `top_level/preliminary/top_level.MIPS,ULTRIX,AQUARIUS.b` | The interpreter (top level) in BAM |
| `compiler/…/compiler.MIPS,ULTRIX,AQUARIUS.b.Z`, `back_end/…/back_end.MIPS,ULTRIX.b.Z` | The compiler and back end themselves in BAM |
| `compiler/…/*.pl`, `back_end/…/*.pl` | Their Prolog sources after the preprocessor, with the MIPS settings |

The library BAM uses 36 instruction kinds (counted with
`gzip -dc library.b.Z | grep -o '^\s*[a-z_]*('`). That list is the minimum
instruction set the translator must handle. It includes `trail_bda`,
`queue_sda`, `jump_ind`, `hash`, `switch` and the arithmetic instructions.

These files are read-only ground truth, like the test suite. Never edit
them. `.Z` files are compressed; read them with `gzip -dc`.

**Stage 1: translator and runtime, using the shipped BAM.**

- Build the translator and port the runtime C (decision 3) against the
  shipped library and runtime BAM and the shipped chain file. No compiler is
  involved, so every failure is in the translator or the runtime.
- Start with the Appendix C instruction-level checks (decision 2), then small
  hand-written BAM programs, then programs that call library predicates.
- The shipped BAM was produced for 32-bit words. It serves only to get
  stage 1 running. Wherever it contains a 32-bit assumption (an integer
  constant at the 28-bit limit, a two-word alignment, a word offset that
  depends on word size), document it and do not patch the shipped file. It is
  replaced in stage 2.

**Stage 2: run the 1.0 compiler under SWI-Prolog, configured for 64-bit.**

- The compiler was bootstrapped on Quintus Prolog
  (`compiler/sources/Prolog/QUINTUS3_comp_head.pl`). Run it under SWI-Prolog
  with a compatibility layer, as `swi/` does for the thesis compiler and
  `tests/aquarius_suite/` does for the test programs. Build it from
  `compiler/sources/Prolog/*.cpp` through the C preprocessor, not from the
  MIPS-preprocessed files.
- The compiler and library sources contain configuration switches, not CPU
  switches: `BAM_MODS`, `FLOAT`, `FLOAT_OPTION`, `HEAP_ALIGN_2`,
  `FIRM_HEAP_ALIGN_2`, `FAIL_MODE`, `FAIL_ALIASING`, `SDA`, `BDA`, `GC`,
  `NOFOREIGN`, `DEBUG_COMPILER` and others, set in `include/config.h`. Decide
  each one for the 64-bit configuration and write the reason next to it in one
  place. Check every switch that concerns alignment, word size or number
  representation against decision 1.
- **Check:** first build the compiler with the MIPS settings and recompile the
  library. The result must reproduce the shipped `library.b` exactly, apart
  from differences explained in writing (for example, a difference that comes
  from SWI-Prolog). Only then switch to the 64-bit settings, and explain every
  resulting difference in the library BAM by a switch change.
- Regenerate everything the final system uses with the 64-bit compiler: the
  library BAM, the BAM parts of the runtime files, the top level and the chain
  file. The shipped 32-bit files are then used only as references.
- Run the back end's target-independent parts reused by the translator
  (decision 2) under the same compatibility layer.

**Stage 3: the test suite.**

- Compile the tests with the stage 2 compiler under all four option sets,
  link with the 64-bit library and runtime, and run the harness described
  under "What changes for the tests".

The final system must contain no 32-bit artifacts: no shipped `.b` or `.x`
files, no MIPS-preprocessed sources, and no 32-bit word assumptions in the
translator, runtime or compiler configuration.

### 7. Checkpoints and definition of done

Work through these checkpoints in order. At each one, write a short report
(what works, how it was checked, what is known to be wrong) in the progress
notes. At **B** and **D**, stop and wait for the developer's go-ahead before
continuing. At the others, report and continue.

- **A.** The Appendix C interpreter is extracted and runs under SWI-Prolog.
  Single BAM instructions translate to LLVM IR and behave as Appendix C says
  they should.
- **B. (stop)** A hand-written BAM program runs natively, linked with the
  ported 64-bit runtime, without the library (stage 1). The control-flow
  design (decision 5) and the runtime port (decision 3) are shown to work,
  including the constant-stack tests.
- **C.** A program that calls library predicates (`write/1`, `is/2`,
  `setof/3`, …) runs, using the shipped library BAM.
- **D. (stop)** The 1.0 compiler runs under SWI-Prolog and, with the MIPS
  settings, reproduces the shipped `library.b` exactly or with every
  difference explained (stage 2). The planned 64-bit configuration switch
  values are written down with reasons.
- **E.** The library, runtime BAM, top level and chain file are regenerated
  with the 64-bit configuration, and the first tests from the suite pass
  (stage 3).
- **F.** Done, as defined below.

The proof of concept is **done** when all of these hold:

1. **Test suite.** All 196 tests pass under all four option sets, run by
   `nix flake check`. The only exceptions are entries in the
   expected-differences list, each with its evidence. For `test_lg_001`, the
   derived 64-bit expected outputs exist and are marked for review.
2. **Benchmarks.** The four Appendix F benchmarks (`Benchmarks/tak.pl`,
   `fib.pl`, `hanoi.pl`, `quicksort.pl`) compile and give the correct
   answers: tak(24,16,8) = 9, fib(30) = 1346269, hanoi prints nothing, and
   quicksort prints its 50 numbers in sorted order. Report their run times
   next to SWI-Prolog's and the C versions', for information only.
3. **Constant stack.** The tests from decision 5 pass at `-O0` and with
   optimisation.
4. **Sanitizers.** The suite passes with AddressSanitizer and
   UndefinedBehaviorSanitizer builds of the runtime and generated code.
5. **Documentation**, in the repository:
   - how to build and use the pipeline;
   - the instruction table (each BAM instruction, its reference and its
     lowering);
   - the configuration switch decisions with reasons;
   - every disagreement found between ground-truth sources;
   - the target-specific places in the runtime;
   - the expected-differences list.

### 8. How to work

**Repository and version control.**

- Initialise a git repository at the start, and commit at least at every
  checkpoint and whenever a coherent piece works.
- Do not track the PDFs (`ThesisMain.pdf`, `ThesisAppendix.pdf`,
  `user_manual.pdf`), the original archives in `aquarius-1.0/dist/`, or
  `Compiler/`. Add them to `.gitignore`.
- Track `aquarius-1.0/src/` in full (about 21 MB, including the `RCS/`
  revision-history directories). The new build needs it: the 1.0 compiler,
  runtime, library, shipped BAM and test suite all live there.
- Enforce that it stays read-only with a checksum manifest: before the first
  commit, write a SHA-256 manifest of every file under `aquarius-1.0/src/`
  (for example `checksums/aquarius-1.0-src.sha256`, outside `aquarius-1.0/`). Add a flake check that fails if
  any file is changed, added or removed. Never update the manifest to make
  the check pass.
- Nix flakes only see files git tracks. Run `git add` on new files before
  `nix build` or `nix flake check`.

**Read-only sources.** Never edit `aquarius-1.0/` or `Compiler/`. They are
reference material. When code must be adapted (the runtime port, the compiler
build, reused back-end parts), copy it into the new layout and record at the
top of each file which original it came from.

- `aquarius-1.0/src/` is the primary reference: the 1.0 compiler, back end,
  runtime, library, test suite and shipped BAM.
- `Compiler/` is the 1990 thesis compiler, extracted from Appendix G. It is a
  weaker reference than the 1.0 compiler, useful for understanding a design
  but not for 1.0 behaviour. The new pipeline does not use it.

**Layout of new work.**

| Directory | Contents |
|---|---|
| `translator/` | The BAM → LLVM IR translator (Prolog) |
| `runtime/` | The ported runtime: manager and library C, the replacements for per-CPU code |
| `aquarius64/` | The 1.0 compiler build under SWI-Prolog: compatibility layer, 64-bit configuration, regenerated library BAM and chain file |
| `tests/llvm_suite/` | The new test harness, expected differences, derived 64-bit expected outputs |
| `docs/` | The documentation required under "done" |

**The flake.** Once the pipeline works, change `flake.nix` so that it builds
and runs the new pipeline: a package providing a driver that takes a Prolog
program to a native executable (the role `apc` played), and a check that runs
the test suite. The current flake package (the thesis compiler under
SWI-Prolog, with `swi/` and `tests/run.sh`) is replaced, not kept.

**Progress notes.** Keep `PROGRESS.md` up to date: checkpoint reports, open
problems, decisions taken within the rules of this prompt, and anything the
next session needs to continue without re-deriving it. Read it first when
resuming.

**Stop and ask the developer, instead of deciding, when:**

- two ground-truth sources disagree in a way that changes behaviour;
- you want to add a test to the expected-differences list;
- you want to change or work around one of the decisions in this prompt;
- you would need to edit anything read-only (`aquarius-1.0/`, `Compiler/`,
  the test suite, shipped artifacts);
- you are tempted to start anything in `FURTHER_WORK.md`;
- you have been stuck on one failure for a long time without progress. Report
  what you tried instead of continuing to guess.

**Never weaken the tests.** Do not normalise output, skip output files,
loosen comparisons or raise timeouts to make tests pass. The only exception
is the timeout for `test_lg_003`, if the native build still turns out to be
slow, and only after asking.

## Approved exceptions and clarifications

These developer-approved changes supersede only the requirements named here.
All other decisions, read-only protections and checkpoint gates still apply.

- **Signed arithmetic:** preserve operand signs in arithmetic and comparisons.
  Correct the runnable Appendix C adaptation to match 1.0; keep the verbatim
  extraction unchanged. Evidence and regression tests are recorded in
  `docs/source-disagreements.md`.
- **Negative-count shifts:** the developer explicitly chose Aquarius 1.0's
  implementation. A negative `sll` count reverses to a logical, zero-filling
  right shift, not a sign-preserving right shift. Ordinary `sra` remains
  arithmetic/sign-preserving. This is a specific clarification of the signed
  arithmetic direction above; document and test the 1.0 behavior separately
  from the thesis reference.
- **Constant-numerator division:** correct the 1.0 MIPS specialization that
  reverses numerator and divisor when the numerator is a literal. Literal and
  register operands must agree; `12 // 3` is 4 in both forms. The developer
  approved this correction separately from retaining the shift semantics.
- **Saved trail pointer:** restore TR to the choicepoint's saved value after
  untrailing. The developer also authorized preferring the 1.0 solution when
  it is clearly a fix, without stopping for approval each time. Continue to
  document and test each disagreement; ambiguous semantic changes still need
  approval.
- **Allocation/expansion coordination:** the developer approved the
  malloc-backed resizable arena proposed in `docs/runtime-allocation.md`.
  This is a narrow exception to decision 3's "Do not restructure": replace
  the manager's sbrk/contiguous-growth assumptions with replacement allocation,
  explicit relocation mappings, and commit followed by release of old storage.
  Preserve the original GC algorithms, section ordering and representation;
  audit all roots and collector metadata during integration. Handle moves in
  either direction and allocation failure, and test with ASan/UBSan. This
  does not authorize a replacement collector, a fixed-capacity reserve, edits
  to original sources, or skipping runtime integration at checkpoint B.

- **Integer overflow:** the developer chose 1.0 behaviour: integer
  arithmetic wraps silently in both `arithmetic_error_check` modes. 1.0 has no
  overflow error; the option only adds operand type checks and their error
  routines (`docs/configuration.md`). This replaces decision 1's requirement
  that overflow raise an error when the option is on.
- **test_lg_003 timeout under sanitizers:** the developer approved raising
  the per-run limit for `test_lg_003` to 300 s in ASan/UBSan runs only. It
  takes ~24 s normally and ~118 s sanitized, with identical output. All other
  tests and all normal builds keep the 60 s limit.
- **Checkpoint C scope:** the developer chose the full reading of C.
  `write/1`, `is/2` and `setof/3` must run natively using the shipped
  library BAM, with their complete dependency closure (about 55,500
  instructions plus the hand-written runtime routines it reaches). Error
  paths are not replaced by stubs or sentinels. The smaller closed-library
  milestone (`ground/1`, `is_list/1`) does not complete C.

These are implementation exceptions, not expected-output exceptions. The
196-test oracle and rules for adding 64-bit expected differences are unchanged.

## Ground truth

When a question about Aquarius behaviour comes up, do not guess or rely on
general knowledge of Prolog or the WAM. Look it up in one of these, and cite
the document and section, or the file and predicate, in code comments and
notes:

- `ThesisMain.pdf`: Van Roy's 1990 thesis, volume 1. Covers the BAM design
  (section 3), instruction set tables, pragmas (Table 3.9), the compiler's
  optimisations and the rationale behind them.
- `ThesisAppendix.pdf`: volume 2. Appendix A is the user manual of the thesis
  compiler, B is BAM syntax, **C is the formal BAM semantics**, D is an
  English BAM description, F has the benchmarks and G the compiler source.
- `user_manual.pdf`: the Aquarius Prolog 1.0 user manual (`apc`, file types,
  chain files, built-in predicates, the foreign interface, memory
  management).
- Thesis source: `Compiler/` (extracted from Appendix G).
- Aquarius 1.0 source: `aquarius-1.0/src/`, including
  `Documentation/imp_notes/imp_notes.ps` (implementation notes and porting
  guidelines: register conventions, back-end passes, memory layout, overflow
  handling) and the `notes/` directory of each component.

When the sources disagree, the 1.0 source is authoritative for 1.0 behaviour
(the runtime, library and expected test outputs), and the thesis is
authoritative for the meaning of the original BAM. Record every disagreement
you find.

To read the PDFs as text, use `pdftotext -layout` (poppler, already in the
`nix develop` shell). For the PostScript implementation notes, add Ghostscript
to the dev shell and use:
`gs -q -dNOPAUSE -dBATCH -sDEVICE=txtwrite -sOutputFile=imp_notes.txt imp_notes.ps`.

## Known hazards

Each of these is addressed by a decision above; they are listed together
because they are where subtle bugs are most likely.

- Which BAM: the input is the 1.0 compiler's BAM (`grammar.BAM`, plus
  `pad/1`), not the thesis compiler's (decisions 2 and 6).
- Control flow: code addresses are first-class (`call` saves the return
  address in CP, choicepoints store retry addresses, `jump_ind` jumps through
  a register), so control enters procedures in the middle (decision 5).
- Registers: the native back ends pin BAM registers to machine registers;
  here they live in memory (decision 5). Every call into C must go through the
  one helper that stores them (decision 3).
- Garbage collection must find every live tagged value (decisions 3 and 5).
- 64-bit truncation through `int` in the 1992 C (decision 3).
- Program-wide state: atom tables, label numbering and chain files carried
  across separately compiled units (decision 2).
- Smaller semantics: deep cut, conditional trailing against HB, destructive
  assignment (SDA, `trail_bda`, `queue_sda`), overflow handling in both
  `arithmetic_error_check` modes, floating-point exceptions, and pragmas that
  must never change behaviour.
