# BAM to LLVM progress

## Initialization (2026-11-19)

Read BAM_LLVM_PROMPT.md, tests/aquarius_suite/README.md and FURTHER_WORK.md.
There was no existing Git repository or progress report. Initialized Git.
The original sources are immutable; the checksum check compares file membership
as well as contents. Removed the thesis compiler package/check from the flake
and added the LLVM toolchain and Ghostscript to the development shell.

No checkpoints have been reached. Next: extract Appendix C using the word
position reconstruction in tools/extract.py, make it runnable under SWI,
and build instruction-level differential checks for checkpoint A. Stop at
checkpoints B and D as requested. No out-of-scope work is authorized.

Initial commit: `18efde9`. `nix flake check` passed the immutable-source
check. The pinned nixpkgs default LLVM is 21.1.8; explicitly selected
`llvmPackages_23` from the same pin (23.1.3), matching the requested version.

While reading Appendix C, found a behavioral conflict in negative integer
arithmetic: its arithmetic helper takes absolute values, unlike the 1.0
MIPS lowering. See `docs/source-disagreements.md` for the exact clauses,
minimal example and proposed resolution. Pausing for developer direction
under the prompt's explicit source-disagreement rule, before checkpoint A.
No translator or runtime has been implemented and no semantic fixes made.
Appendix C was extracted into `tests/llvm_suite/reference/appendix_c.pl`
(1,020 lines), with its reproduction command alongside it. It is not yet
runnable under SWI-Prolog. The extractor now accepts `semantics` as a mode.

## Signed arithmetic resolution and runnable reference (2026-11-19)

The developer directed that arithmetic preserve signs. Implemented this in
the separate `tests/llvm_suite/reference/semantics.pl` copy for arithmetic
and conditional comparisons, retaining tag/value decomposition unchanged.
The verbatim extraction is untouched. `load.pl` loads the original 1.0
Extended DCG expander, adds SWI compatibility for the local `ground/1`, and
exports state-step and program-run interfaces for differential testing.

All 11 reference tests pass: signed arithmetic/comparison, tag decomposition,
heap dereference, simple calls, environment-backed calls, and restoring
arguments on backtracking. Added these checks to the flake. No LLVM
translator or runtime has been implemented; checkpoint A remains incomplete.

A further behavioral disagreement was reproduced: Appendix C restores
trailed cells but fails to reset TR to the choicepoint's saved value.
`probe_trail.pl` reports TR=1 after failing back to a choicepoint with TR=0;
the MIPS runtime decrements TR back to its saved value. Evidence and proposed
repair are in `docs/source-disagreements.md`, item 2. Pausing under the
prompt's source-disagreement rule; no trail restoration repair applied yet.
Validation: `nix flake check` passes both the original-source checksum check
and the 11 reference tests. The unresolved trail probe is documented as a
diagnostic, not represented as a passing correctness test.

## Trail pointer restoration (2026-11-19)

Developer direction: restore the saved trail pointer; from now on prefer
the 1.0 solution when it is clearly a fix. This supersedes the requirement
to pause for those clear fixes; still document and test each correction.
The runnable Appendix C reference now restores TR after detrailing.
All 14 reference tests pass, including repeated failures, restored variable
cells and a nested choicepoint with a nonzero saved trail mark. The verbatim
extraction remains unchanged. Continue toward checkpoint A.

## Initial native instruction slice (2026-11-19)

Added a Prolog textual LLVM emitter and the canonical representation header.
It accepts a deliberately limited slice of the real 1.0 input dialect
(typed arithmetic and explicit tagged integer immediates). Appendix C test
fixtures are converted to that dialect in the test harness, not in the
translator. Twelve native cases match the reference at `-O0` and `-O2`:
signed integer arithmetic/bitwise operations, heap access, dereferencing
chains, pointer increments, padding and ignored pragmas. The slice has an
aligned tailcc entry and returns through an indirect musttail transfer via CP.
No LLVM value survives that transfer. Unsupported instructions are rejected.

The reference's program-run API now requires global success, so a failing
program cannot accidentally yield a passing register comparison.
The first Nix run exposed two integration issues, both fixed: traditional
SWI string parsing of representation parameters, and Nix fortify flags
conflicting with the required unoptimized builds. See docs/build.md and
docs/llvm-instructions.md for commands, source references and limitations.

Checkpoint A's basic native differential milestone is demonstrated for this
instruction slice. Coverage remains partial: no full translator, split-point
analysis, library or manager port yet. Checkpoint B has NOT been reached.
Next: control-flow partitioning and its assertion pass, extend differential
coverage, and port the original manager (do not replace it with the C test
harness). The B and D approval gates still apply.
Validation: `nix flake check` passes all three checks (original sources,
reference interpreter and native instruction comparisons); staged diff has
no whitespace errors.

## Control-flow implementation toward B (2026-11-19)

Added explicit split-point analysis, local-block sharing by duplication,
named functions, call/simple-call continuations and an independent emitted-IR
assertion rejecting references to SSA values from other functions. Added
integer conditional branches, equality, stored code addresses, jump_ind,
environments/permanents, choicepoints, cut, basic/BDA trailing and failure.
Layout/lowering follows the 1.0 MIPS sources; SDA/BDA are enabled in the
choicepoint/trail representation. No original sources were changed.

The harness demonstrates a million nested calls (with matching returns), a
million choicepoints, and a million indirect transfers at -O0 and -O2 with
a 256 KiB C stack. It is still a test boundary, not the original C manager.
The indirect stress test does not claim to be the library call/1 test.
20 native differential cases and 12 control-plan/assertion checks are wired
into the flake. Original reference tests remain in place.

The manager allocation audit found an additional porting decision:
SYSTEM_MALLOC does not replace its sbrk-based contiguous-growth contract.
Expansion routines discard returned addresses and shift regions assuming
contiguous growth. A direct malloc substitution is wrong. A concrete
malloc-backed resizable-arena adaptation is documented for review in
docs/runtime-allocation.md. It retains the GC but restructures allocation
coordination, so approval is requested under the prompt's no-restructuring
and design-change rules. No allocator implementation has been made.
Checkpoint B is not reached: the manager port and actual library meta-call
remain required, as do runtime/sanitizer integration and other BAM coverage.
Final validation: all four `nix flake check` checks pass, including the
12 control-plan/SSA tests, the 20 native differential cases, and the
million-transfer/BDA tests. `git diff --cached --check` is clean.

## Approved arena allocation layer (2026-11-19)

Developer approved the allocation-coordination exception. Added an explicit
exceptions section to BAM_LLVM_PROMPT.md covering this approval, signed
arithmetic, saved TR restoration, and the standing preference for clear 1.0
fixes. No expected-output or read-only-source exemptions were introduced.

Implemented runtime/arena.c with system malloc/free, checked sizes, replacement
allocation, bidirectional old/new mappings, descending tagged-root traversal,
explicit ownership for ambiguous one-past bounds, raw metadata preservation,
and commit-before-free. Added runtime-arena flake check: normal and ASan/UBSan
builds at O0/O2, forced moves in both directions, real allocations, repeated
growth, allocation failure and boundary/root checks.

This completes the standalone allocation layer, not the full approved manager
adaptation. Startup/overflow/GC integration and exhaustive root enumeration
remain; docs/runtime-allocation.md lists the required wiring. No original
collector has been replaced. B is NOT reached. Next: port original manager
descriptors/collectors, wire this layer at quiescent overflow boundaries, and
link the native BAM tests to that runtime. No new approval is needed for the
already authorized allocation adaptation; B and D gates remain in effect.
Validation: all five `nix flake check` checks pass, including the new allocator
normal/sanitizer matrix and all existing reference/control-flow tests.
`git diff --cached --check` is clean; the immutable source manifest still passes.

## Original manager startup integration (2026-11-19)

Ported section/auxiliary descriptor types and the original startup allocation,
fan-out, image relocation, sentinel choicepoint and offboard initialization
procedures into runtime/include/manager.h and runtime/startup.c. They use the
approved arena allocation exception; original files remain unchanged. Preserved
section order, both heap partitions (active B/mark A), tagged ref-ID zeros,
and the SDA sentinel's leading pad word. Initial table mapping avoids undefined
subtraction of unrelated pointers. Capacities/tables/entry addresses are explicit
inputs; argv/default sizing, C_STRINGS, signals, collectors, overflow handling
and real compiled entry/exit remain to port. Growth is not wired to this manager
yet. See docs/runtime-allocation.md for the precise interface limitations.

Added startup tests alongside allocator tests in the normal/ASan/UBSan O0/O2
matrix. Native differential and constant-stack tests now run both the old
harness and the manager-startup-backed boundary; they retain the test entry/exit
shim. Checkpoint B remains incomplete: next port collector/overflow root
synchronization and growth, then the real runtime entry/exit path. The original
GC is not replaced and no checkpoint approval gate is bypassed.
Validation: all five flake checks passed, including both native boundaries,
million-transfer tests under the unchanged 256 KiB stack limit, startup/arena
sanitizer tests, reference tests and immutable-source verification.

## Checkpoint B: native-runtime demonstration reached (2026-11-19)

Continued past the startup commit as directed, through collector/overflow
integration, actual runtime entry/exit and the required control-flow tests.

Ported original gCHeap/gCFirmHeap/gCTrail algorithms with modern C prototypes,
pointer-sized counts, safe empty/reverse loops and the approved arena allocation
hooks. Added offboard synchronization, explicit saved-bound ownership, both
active-partition mappings, raw workspace preservation, and atomic replacement
growth. Overflow handling retains the original collect-then-reclaimed-word
threshold decision, with explicit scaled settings for small embedding arenas.
Native entry/exit and the single compiled-to-C gateway replace the test shim in
the runtime suite. The MIPS general-unification support is rewritten in C with
an explicit work vector rather than recursive C calls.

Translator additions: entry safe points, tag tests, `switch/5`,
structure/denumerable hash dispatch, any/any unification, displaced operands,
U0..U3 and explicit external entries. The shipped BAM exposed local-label calls
that were missing split points; fixed and regression-tested. Unknown external
labels still fail unless explicitly declared. Production atom/system-table and
chain-file construction are not implemented by this link interface.

Checkpoint evidence (normal and ASan/UBSan, O0 and O2):

- Hand-written BAM runs through the real manager startup/entry/exit, including
  global success, global failure, and explicit runtime service failure.
- Original heap/firm/trail collection reclaims garbage, preserves live terms,
  switches partitions and continues correctly through subsequent relocation.
- Native environment-root collection and BDA failure after GC preserve values
  and restore the saved TR. A live 10,000-element list drives automatic growth and
  is traversed afterwards; garbage-only allocation drives repeated collection.
- A million nested calls and returns, a million backtracked choicepoints, a
  million indirect transfers and a million shipped `call(true)` invocations
  run under the unchanged 256 KiB C-stack limit and 30-second per-run timeout.
- The meta-call fixture reads the complete shipped `call/1` and `'$ call'/2`
  procedures without pruning branches. Unrelated library entries are explicit
  error sentinels, and numeric atom encoding is confined to the test fixture.
  This proves that call/1 path, not the complete library or checkpoint C.
- Allocator tests force both relocation directions and allocation failure;
  manager tests cover both active partitions, saved endpoints, foreign-root
  registration, invalid chains and failed-growth rollback.

Known remaining work/scope: library and foreign-workspace roots must be audited
when linked; arbitrary '@ call_c'/4 marshalling, the interactive signal/abort
and top-level paths, command-line sizing, timer scheduling and tracing UI are
not provided by this embedding runtime. Safe-point overflow checks currently
run synchronously. Full BAM coverage, production tables/chain files, checked
arithmetic/floats, stage-2 compiler and the 196-test pipeline remain unfinished.
No full-library or final-runtime claim is made. See docs/runtime-boundary.md
and docs/runtime-allocation.md for exact source mappings and limitations.

Final verification: all six `nix flake check` checks passed after aligning
overflow expansion with the original reclaimed-word threshold, adding an SDA
root regression, and routing exits through the same C gateway as every other
compiled-to-C call. Normal and ASan/UBSan tests pass at O0/O2; original source
checksums and whitespace checks pass. No timeout, stack limit, output comparison
or original test was weakened.

Checkpoint B's native embedding demonstration is reached, with the explicit
scope/remaining work above. Stopping at the required B approval gate. Do not
start checkpoint C or the compiler stage without the developer's go-ahead.

## Shipped-library integration toward C (2026-11-19)

Developer authorized continuing to the next checkpoint. Added an adapted
original chain reader, exact original atom encoding, and whole-procedure
dependency closure in `translator/library.pl`. Selection retains error paths
and address-taken dependencies and reports unresolved entries rather than
substituting stubs. Fixed SWI prefix-operator parsing of three chain entries;
the reader tests now verify every original ordinal 0..896.

Added native calls to shipped `ground/1` and `is_list/1`, with complete
transitive procedure closures and no link sentinels. Tests include nonground
structures, open/improper lists, failure and 10,000-element live lists with
collection/growth. Their requirements exposed missing ord/val lowering;
implemented it from MIPS arithmetic.cpp, retaining integer signs. Added
specialized unification modes, original operand-register updates,
untrailed `unify_atomic`, and SDA queue/step lowering with GC and backtracking
regressions. Source differences are documented. The original Appendix C
model and all immutable sources remain unchanged.

Removed quadratic unused transfer-block emission: each function emits only
its actual outgoing CFG edges, checked by control-plan assertions/tests.
The runtime matrix now reuses C objects within each O0/O2 normal/sanitizer
configuration; no case, timeout, stack bound, comparison or C diagnostic was
weakened. Nix-injected C include flags are ignored only as unused command-line
arguments for LLVM-only compilation/linking.

Checkpoint C is **not yet marked complete**. The listed example predicates
write/1, is/2 and setof/3 each pull in 55,511 shipped instructions plus 34
assembly dependencies through error handling. Full table construction,
initialization, foreign/I/O/copying/database primitives and remaining numeric
instructions are still required for those examples. Asked the developer
whether C requires those examples or accepts the smaller fully linked
library milestone; absent clarification, do not claim the larger milestone
or proceed to stage 2. Details are in docs/library-linking.md.

Validation: all six `nix flake check -L` checks passed. The expanded runtime
matrix has 40 cases, each at O0/O2 normally and with ASan/UBSan; the seven
chain/link unit tests and 18 control-plan tests pass. All existing instruction,
allocator/collector, reference and million-transfer tests remain passing.
The immutable-source check verified all 1,027 original files. Whitespace
checks passed. This is a validated implementation increment, not a claim
that write/1, is/2 or setof/3 work or that checkpoint C is complete.

## Numeric slice and pending shift semantics (2026-11-19)

Committed the closed-library increment as `c2514c0`, then continued as
requested rather than stopping at that commit. Added basic immediate-double
arithmetic, float comparisons, signed integer-to-float and truncating
float-to-integer conversion. A single transparent LLVM boxing helper follows
the original `single_to_29` ties-to-even rule, widened to the configured
double format. Invalid float-to-integer conversion is guarded before LLVM
fptosi and currently returns embedding error 2; the original fatal SIGFPE
diagnostics/checked language errors remain unported. Native tests cover
negative values, halfway rounding, arithmetic and NaN/infinity/out-of-range
conversion guards. See docs/numeric-lowering.md.

While auditing the remaining shifts, found an unresolved behavioral conflict:
the sign-corrected Appendix C gives sll(-1,-5)=-1, while the 1.0 MIPS/SPARC
lowering uses logical right shift for negative left-shift counts. Widened
to the selected native word, that yields 2^59-1. Reproduced the signed
reference result and recorded the exact original lowering in
docs/source-disagreements.md item 4. This is not clearly a bug fix.
Under the prompt's semantic-disagreement rule, pause for the developer's
decision; shift lowering remains unimplemented. C is not complete and
stage 2 has not started. The earlier optional C-scope question does not
override this concrete semantic gate or authorize narrowing the milestone.

Numeric increment validation: all six flake checks passed. The native matrix
now has 52 cases at O0/O2, normally and with ASan/UBSan (208 native runs),
including explicit NaN/infinity conversion guards. Original sources, all
existing differential/control/allocator tests and the million-operation
constant-stack cases remain passing. Whitespace checks pass. Pausing at the
required semantic-decision gate, not because a commit was made or a smaller
checkpoint was substituted.

## Approved 1.0 shifts and continued arithmetic audit (2026-11-19)

Developer explicitly chose 1.0's negative-count shift implementation. Added
`sll/sra` for tagged integers and untagged native words: negative `sll` uses
logical right shift, ordinary `sra` uses arithmetic right shift, and negative
`sra` uses left shift. All operations use configured word widths and mask
count magnitudes before LLVM shifts, following the original variable-count
machine operation widened to native words. Literal counts use that same rule;
historical assembler handling of oversized immediates is not claimed.
The most-negative raw count cannot introduce LLVM poison. Updated the prompt's
approved exceptions and numeric/instruction/source-disagreement documentation.

Added 39 native shift cases, covering three literal/register/destination-alias
forms, sign/direction combinations, zero, wrapping, width boundaries, raw
words and minimum counts. The thesis shift reference and original sources
remain unchanged. All six `nix flake check -L` checks passed, including 91
native cases at O0/O2 normally and with ASan/UBSan (364 runs), the existing
reference/control/link/allocator checks, and all 1,027 immutable source files.
`git diff --check` is clean. No timeouts, comparisons or stack limits changed.

Continued toward C and found an apparent original MIPS division bug:
the constant-numerator specialization reverses the numerator and divisor,
unlike its general register path and Appendix C. Confirmed the two-operand
meaning from `i2_to_i3.cpp`'s `div(X,X,Y) -> div(X,Y)` rewrite. Asked whether
to correct that inconsistency rather than preserve it. This is a separate
semantic gate, recorded in `docs/source-disagreements.md` item 5; no integer
division behavior has been selected or implemented. C remains incomplete;
stage 2 has not started and no checkpoint scope has been reduced.

## Corrected integer division and library-link preparation (2026-11-19)

Developer approved correcting 1.0's constant-numerator division reversal
rather than preserving it; recorded under approved exceptions in
BAM_LLVM_PROMPT.md and resolved as `docs/source-disagreements.md` item 5.
Added `div/mod` for tagged and native integers: truncating quotient and
dividend-signed remainder, following MIPS `arithmetic.cpp` `div/rem`, with
literal and register operands in the same order. Zero divisors and native
minimum / -1 are checked before LLVM `sdiv/srem` and currently exit through
the sole C gateway with embedding status 2; tagged minimum / -1 wraps on
retagging. Original signal handling and checked language errors are not
ported. The shipped `$ quo`/`$ rem` route zero divisors to `$ handle_error`
code 105, whose closure is still needed for C. Also added raw-word
`sub(nt,...)` from the same MIPS source. See docs/numeric-lowering.md.

Preparing for whole-library linking: mapped system registers 6..19 from
original `include/memory.h` offsets and `i3_to_i4.cpp` names, with a layout
test. The control plan now records lexical procedure ownership once instead
of scanning every node for each edge; ownership tests cover simple
procedures and independent plans. No original source or oracle was edited.

Added 44 native cases: every sign combination for div/mod in literal,
value-alias and count-alias forms, constant-numerator vs constant-denominator
(`12 // 3` = 4 in both), tagged wrap and remainder boundaries, raw tagged
operands, zero divisors and native overflow, and raw subtraction including
wrapping. Three control-plan tests were added (21 in total).

Validation: all six `nix flake check -L` checks passed. The native matrix
now has 135 cases at O0/O2, normally and with ASan/UBSan (540 native runs),
together with the existing reference, control, link, allocator/collector and
million-operation constant-stack tests and all 1,027 immutable source files.
No timeout, stack limit or comparison was changed.

Checkpoint C remains incomplete and stage 2 has not started. Still required
for write/1, is/2 and setof/3: production atom/system/firm tables and
initialization, checked arithmetic and the error-handler closure, and the
foreign/I/O/copying/database primitives. The earlier question of whether C
requires those examples or accepts the smaller fully linked library milestone
is still unanswered; do not claim the larger milestone until it is decided.

## Checkpoint C scope decision (2026-11-19)

The developer answered the open scope question: C requires `write/1`,
`is/2` and `setof/3` to run natively against the shipped library BAM, with
their complete 55,511-instruction closure (556 procedures) and the 34
hand-written entries it reaches. No error-path stubs. Recorded under the
prompt's approved exceptions and clarifications. Analysis: every public
predicate reaches `'$ handle_error'/3`, which calls `call/1`; `'$ call'/2`
jumps directly to 159 built-ins, so the closure is ~89% of the library.

## Checkpoint C: shipped-library programs run natively (2026-11-20)

Programs calling `write/1`, `is/2`, `setof/3`, `findall/3` and other library
predicates now run natively, linked with the complete shipped library BAM.
Nothing is pruned or stubbed: every one of the 701 procedures `library.x`
names is defined (680 BAM procedures, 21 foreign routines). Details and
source mappings: `docs/library-linking.md`.

What was built:

- `translator/chain.pl` ports the program-mode symbol table code of
  `i3_to_i4.cpp`. New program atoms get the original bucket positions and
  ordinals, using the same hash as the runtime `'# hash_name'/4`.
- `translator/tables.pl` ports `output.cpp` `encode_chain/2`: name hash
  table, atom table, system heap (atom, functor and databases blocks),
  firm-heap names and offboard registers, emitted as LLVM globals. It also
  builds the MIPS `initialize` routine as translated BAM. Names use the
  original `!C_STRINGS` word form, not the shipped `C_STRINGS` setting; this
  configuration choice is documented and is to be revisited in stage 2.
- `translator/link.pl` builds a library module (`library.b`, the pure-BAM
  hand-written `.b` files and the runtime BAM). It checks that every chain
  entry is defined, then maps programs against `library.x`.
- `runtime/bam/copy.b` adapts the portable-BAM copy routines.
  `runtime/bam/support.b` rewrites the remaining MIPS-only routines in BAM,
  plus the translator-only `call_c/1`, which reaches `runtime/natives.c`
  through the single service gateway. `runtime/foreigns.c` ports
  `foreigns.c` with exact-arity word signatures. `runtime/main.c` adapts
  `startUp.c`.
- Translator: `add(nt,...)` and `call_c/1`. System registers 6..19.

Evidence, from `tests/llvm_suite/link.sh` (flake check `library-link`):
13 programs, each at `-O0`/`-O2` with and without ASan/UBSan, under a
256 KiB C stack. Standard output, standard error and exit status are
compared exactly.

- `write/1` of atoms and structures; `X is 3+4*5` gives 23 and
  `X is 10/2` gives `5.0`.
- `X is foo+1` prints the `errors.cpp` message 155 on standard error and
  fails.
- `setof/3` over program clauses reached through `call/1` gives `[a,b,c]`;
  `setof/3` over 3,000 solutions also works.
- `findall/3` of structures with fresh variables (firm-heap copy in, heap
  copy out).
- 6,000 new atoms: instrumentation showed 4 atom-table growths, 2
  system-heap growths, firm-heap collection and growth, and 3 heap
  collections. A final lookup goes through the relocated name hash table.
- `garbage_collect/0`, `halt/0`, global failure, and start-up alone.

There are also 8 new unit tests (`test_link.pl`) for the chain, the
sections reader, the table layout and the native-routine check. The previous
`runtime.sh` matrix, reference, control, allocator and immutable-source
checks all still pass.

Decisions and findings:

- Source disagreement 6: the portable copy branch's `sub(ti,...)` structure
  result was corrected to the MIPS result.
- Hand-written BAM must respect the library's entry modes; for example,
  `write/1` requires a dereferenced argument. The compiler guarantees this,
  so a test that passes a bound variable reference is wrong, not the runtime.
- Prolog addresses of C objects need clear atomic tag bits. FILE objects on
  x86-64 glibc are 16-byte aligned, and this is checked at the boundary.

Known remaining work:

- Checked arithmetic (not present in the shipped library BAM).
- The floating-point exception paths.
- The interactive top level, signals, abort with a top-level choicepoint,
  `-aP` options, and arbitrary user foreign routines.
- Library-mode chain output.
- The stage-2 compiler (checkpoint D), the 64-bit library regeneration and
  the test suite.

Checkpoint C is complete as scoped by the developer. The developer asked
to stop at the next checkpoint, so work stops here. Next is checkpoint D:
run the 1.0 compiler under SWI-Prolog and reproduce the shipped `library.b`
with the MIPS settings (stage 2). D ends at a stop gate.

## Checkpoint D: 1.0 compiler under SWI-Prolog reproduces the MIPS library (2026-11-20)

The developer asked to continue to checkpoint D. D is a stop gate: stopping
here for the developer's go-ahead before stage 3.

The 1.0 compiler is built from `compiler/sources/Prolog/*.cpp` and runs
under SWI-Prolog. With the shipped MIPS settings it compiles the library to
BAM that equals the shipped `library.b.Z` except for listed, explained
differences. Details: `docs/stage2-compiler.md`. Run with
`bash aquarius64/stage2.sh` (flake check `stage2-mips`, about 2.5 minutes).

Each stage is checked against the shipped intermediates:

- GNU `cpp -traditional-cpp` plus the Makefile's `simplify` filter
  reproduces byte for byte the 28 compiler `.pl` files, `library.pl`,
  `modal_entries.pl` and the 11 hand-written `.b` files.
- `aquarius64/preprocessor.pl` (driver port, unchanged `accumulator.pl`) and
  `aquarius64/dcg.pl` (grammar rules, adapted from the library's
  `grammar.cpp`) give the 3,917 clauses of the shipped `compiler.pl` as
  variants.
- The compiled library: same 633 procedures in the same order and the same
  62,177 instruction terms. 595 procedures are identical. 37 differ only by a
  one-to-one renaming of their own labels: label variables are numbered in
  `sort/2` order of unbound variables, which differs between Quintus and SWI.
  One, `'$ statistics_memory'/3`, comes from RCS revision 1.2 of
  `garbage_collect.cpp`; the distribution has the 1.3 fix. Comments are
  equal as terms, except one shipped line that Quintus `writeq` printed
  unreadably. All listed in `aquarius64/library_differences.pl`; the check
  fails on anything else.

SWI-Prolog compatibility (`aquarius64/compat.pl`): Quintus read flags, the
`mode`/`public`/`spy`/`nospy` operators, failing `arg/3`, a no-op
`op(1000,xfy,',')`, and `prolog_flag/3` for character escapes. No original
source is changed.

Planned 64-bit configuration (`docs/configuration.md`): every `config.h` and
`compile_options.h` switch, with reasons. The plan keeps `MIPS` (in the Prolog
sources it only selects two code-generation preferences) and drops `ULTRIX`
(unused). This preprocesses to the same compiler and library sources as the
verified MIPS build. Word size is not visible to the compiler or library
Prolog: the only fixed widths are arity 255 (8 arity bits, kept) and the
1024-entry name hash. Hazards recorded for stage 3:

- the compiler folds constant arithmetic with the host Prolog;
- the library's float printing has to be checked with 64-bit floats;
- `HIGH_REG` 300 exceeds the 256 offboard argument registers, but the
  compiled library uses at most r(17).

Follow-ups found while closing D:

- **Correction to checkpoint C.** The C notes said checked arithmetic was
  "not in the shipped library BAM". In fact `arithmetic_error_check` is a
  compiler default, so the shipped library was compiled with it. It only adds
  operand type tests that jump to error routines (`'$ fadd_error'/2`), and
  these are ordinary BAM, already translated and tested. No 1.0 component
  detects integer overflow, in either mode. Docs corrected.
- The hosted compiler calls `expand_term/2` on every clause it reads, so it
  would have used SWI's grammar-rule translation for user programs.
  `compat.pl` now routes it to the `grammar.cpp` translation; `stage2.sh`
  checks this. The library has no grammar rules, so the D result is unchanged.
- Integer literals wider than 60 bits are masked silently by the translator.
  Recorded as a stage-3 hazard.

For the developer's decision at this gate:

1. Keeping the `MIPS` symbol for the 64-bit configuration: **decided**, keep
   it (no extra work; the 64-bit library stays comparable with the verified
   MIPS build). Without it, 50 library procedures would compile differently
   (31 more BAM instructions), with no change in behaviour.
2. Integer overflow with `arithmetic_error_check`: **decided** by the
   developer, match 1.0 and wrap in both modes (recorded in the prompt's
   approved exceptions).
3. Back-end reuse: **decided**. The developer wants every part of the end
   result to be LLVM, so the back end's table construction stays adapted
   (`translator/chain.pl`, `translator/tables.pl`, emitting LLVM globals)
   instead of running the MIPS back end. No cross-check against the MIPS back
   end's assembly output is planned.

Not done: rebuilding the compiler's own BAM, back end, top level and
preprocessor from source (not needed for D), and the whole of stage 3.

Constant folding under SWI-Prolog (found after D): the hosted compiler folds
`X is 10/2` to `5`, `-7 mod 2` to `1` and `integer(2.5)` to `3`. At run time
Aquarius gives `5.0`, `-1` and `2`. The cause is `expression.cpp`
`arith_one_tab/2` using the host `is/2`. Details and the proposed
compatibility-layer fix are in `docs/configuration.md`; this awaits the
developer.

Constant folding fixed (developer: "constant folding should not break any
tests"). When the compiler is loaded, `aquarius64/folding.pl` replaces
`expression.cpp` `arith_one_tab/2`. It folds with Aquarius run-time
semantics (60-bit wrap, float `/`, `rem`, truncation, boxed float rounding
after each operation) or declines, leaving the expression for run time.

`aquarius64/folding_test.sh` (flake check `constant-folding`) compiles 30
expressions with the hosted compiler, once folded and once with run-time
operands, links natively with the shipped library at O0/O2, and checks
that all results are identical. Without the fix, 5 differ and 2 stop the
compiler. The stage-2 library result is unchanged. This test also exercises
the hosted-compiler → translator → native path that stage 3 builds on.

Found while doing this:
- A program's entry is its first procedure, as in 1.0.
- The compiler can emit calls to `'$ xor_error'/2`, which no 1.0 library
  defines (source disagreement 7). The test suite's options avoid it.

## Stage 3 started: 64-bit library, driver, suite harness (2026-11-20)

The developer gave the go-ahead after D.

New pieces:
- `aquarius64/build_library.sh` regenerates the library with the `llvm64`
  configuration. It compiles the library with the hosted compiler, builds
  `library.x` in library mode (`translator/chain.pl` `library_chain/2`,
  `write_chain/2`), translates the library, and prebuilds the runtime and
  library objects. Applied to the shipped MIPS BAM, the library-mode chain
  port reproduces the shipped `library.x` exactly: same ordinals, symbol
  table and initializer list.
- `aquarius64/aqpc` is the Prolog-to-native driver (the role of 1.0's `apc`).
- `tests/llvm_suite/run.sh` is the suite harness, following
  `check_engine.cpp`: four option sets, inputs, and every output file.

First full run (O0, option set a1_f1): 188 of 196 tests pass byte for byte.
Not passing:
- `lg_001`: the random-number files differ, an expected 64-bit difference;
  stdout matches.
- `lg_003`: hit the 60 s timeout at O0.
- `sm_038`: fails at run time.
- `lg_000`, `lg_006`, `lg_007`, `md_025`, `sm_010`: compile or link failure.

`lg_006` exposed quadratic list scans in the translator (`control.pl`
`walk/5` and `function_exits/3`, the SSA assertion pass) and plan copying in
`llvm.pl`. They are now assoc- and global-based. `lg_006` translates in 45 s
instead of more than 30 minutes and now passes. Its 1.0 compile under SWI
still takes about 7 minutes (`analyze` on a 512-clause fact table).

## Checkpoint E reached; toward F (2026-11-20)

The library, runtime BAM, top level and chain file are regenerated with the
64-bit configuration, and the regression suite runs through the new
pipeline. Details: `docs/pipeline.md`.

- Library: `build_library.sh`. The library-mode chain reproduces the
  shipped `library.x` exactly from the shipped BAM.
- Runtime BAM: the hand-written runtime `.b` files come from cpp with the
  64-bit configuration (byte-identical to the shipped ones).
- Top level: the original top level, compiled under the MIPS settings,
  equals the shipped BAM (`stage2.sh`). The 64-bit build uses
  `aquarius64/top_level.pl`, the same code with a 64-bit banner, because the
  original's banner `#if` has no branch for this configuration. The
  interactive top level `aquarius` runs.
- Driver and package: `aqpc` and `aquarius` in the flake package; `nix build`
  works from a clean environment.

Reading programs like the 1.0 compiler (`aquarius64/compat.pl`):
- the backquote is a symbol character (`sm_010`, `md_025`, `lg_000`);
- the operator table is exactly Aquarius's standard table plus the
  compiler's own operators;
- `op/3` on `|` below priority 1001 is skipped by the hosted compiler but
  still executed at run time (`lg_007`).

Harness: `tests/llvm_suite/run.sh`, following the `check_engine.cpp`
protocol. Exit status 1 (global failure, or abort without a top level) is
accepted, because `check_engine` compares only output files (`sm_038`).

Results, all four option sets:
- **O2: 781 of 784.** The only failures are `lg_006` in three option sets
  (below). Two earlier failures came from editing `aqpc` during a run and
  passed on rerun.
- **ASan/UBSan: 776 of 780** (`lg_006` excluded). No sanitizer reports.
  `lg_003` passes with identical output but needs 118 s under the
  sanitizers, against the 60 s limit (24 s without them). The timeout was
  not changed; the prompt reserves that change for the developer.

Expected differences (`tests/llvm_suite/expected_differences.md`):
- `lg_001`: the random-number files. Derived 64-bit files are produced by
  `derive_lg_001_64.sh`, and the native build matches them.
- `lg_007`: two float lines, pending developer approval. Evidence shows that
  1.0 printed `1.75506` only because MIPS `single_to_29` rounds an exact tie
  to even. The existing `aquarius_arith.pl` model rounds halves up and misses
  this case.

`lg_006` (a microcode simulator with a 512-clause fact table):
- Translation was made linear: assoc-based walks, IR streamed to the file
  and checked line by line, `--stack_limit=8g`.
- Without `analyze`, the compiler emits one 106,184-instruction function
  (76 MB of IR). clang compiles it in 104 s at O2.
- The 1.0 compiler itself is slow on this program: with `notoption(analyze)`
  plus `option(factor)`, compile time is quadratic in the size of the fact
  table (128 clauses: 9 min, 256: 38 min; about 2.5 h expected for 512). A
  profile is being taken to see whether this is inherent to `factor.cpp` or
  SWI-specific.

## Checkpoint F status: one developer decision left (2026-11-20)

`nix flake check` at `7591597`: every check passes except
`suite-sanitizers`.

- **Suite, O2, all four option sets: 784 of 784** in the Nix sandbox, with
  `test_lg_001` and `test_lg_007` compared against `expected64/`.
- **Suite, ASan/UBSan: 780 of 784.** No sanitizer reports. The four failures
  are `test_lg_003`: identical output, but 118 s against the 60 s timeout
  (24 s without sanitizers). The prompt allows raising this timeout for
  `lg_003` only after asking: **decision needed**.
- **Benchmarks:** all four answers correct. Times in s, aquarius64 / SWI / C:
  tak 0.22 / 3.04 / 0.016; fib 0.22 / 3.84 / 0.011; hanoi 0.12 / 1.88 /
  0.010; quicksort 0.26 / 0.72 / 0.008.
- Constant-stack tests, earlier checkpoints, stage 2 and constant folding all
  pass.

Done since E:
- `test_lg_006` passes in all sets. The hosted compiler's dead-code peephole
  pass (`peephole.cpp`, quadratic `member/2` on label lists) is replaced at
  load time by an equivalent set-based version
  (`aquarius64/peephole_sets.pl`). It gives identical BAM (checked, and stage
  2 still reproduces the library) and makes the `a0_f1` compile 18 min
  instead of more than 2.5 h.
- The suite harness compiles in parallel and then runs at most two programs
  at a time, so the timeout measures the program, not machine load. The
  sanitizer suite runs after the normal suite.
- Driver scripts are invoked through bash (the Nix sandbox has no
  `/usr/bin/env`).

Open for the developer:
1. `test_lg_003` timeout under sanitizers: **approved** (2026-11-20),
   300 s for that test in sanitized runs only.
2. `test_lg_007` in `tests/llvm_suite/expected_differences.md`:
   **approved** (2026-11-20), with the rounding strategies documented.
3. Review the derived `expected64/test_lg_001.output.91xx` files.

## Checkpoint F: done (2026-11-20)

`nix flake check` passes completely at `30ba8ce` (all checks, about 1.5 h):
- the regression suite passes **784 of 784** (196 tests × 4 option sets) at
  O2, and **784 of 784** with ASan/UBSan (`test_lg_003` with the approved
  300 s sanitizer limit);
- the four Appendix F benchmarks give correct answers; times are recorded in
  the suite check log;
- constant-stack tests, earlier checkpoints, stage 2 and constant folding
  all pass.

Expected differences: `test_lg_001` (derived 64-bit files) and `test_lg_007`
(approved). Remaining review item: the derived `test_lg_001` files. Further
work, including items found during this task, is in `FURTHER_WORK.md`.
