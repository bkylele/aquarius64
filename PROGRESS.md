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
