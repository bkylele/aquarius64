# Native runtime boundary and collector port

`runtime/startup.c`, `growth.c`, `collect.c`, and `overflows.c` adapt the
original manager allocation, synchronization, collection dispatch and overflow
coordination. `gCHeap.c`, `gCFirmHeap.c`, and `gCTrail.c` retain the original
mark/compact/update and choicepoint-reversal/segment-compaction algorithms.
The files identify their original sources. No original files were edited.

## C representation and allocation

Words and tags come from `representation.h`. Section word counts, statistics
and active-register counts use `size_t`; pointer fields remain `word *`.
Collector bodies have prototyped declarations. Reverse scans were expressed
without constructing pointers before arrays, including empty trails/heaps.
Mark-table initialization uses exclusive ends rather than base-minus-one.
Tracing/alignment-2 branches are excluded in this stage-1 profile; GC, SDA
and BDA are enabled. Word-form initial tables are used (`C_STRINGS` off).
The original collector workspace/partition fields reside in the manager;
transient collector locals are reloaded on every invocation.

Growth synchronizes from offboard state and builds a replacement layout before
committing. It supports either active heap partition. Explicit roots identify
current and saved H/TR/E/B/SDA bounds, descriptor/auxiliary fields, partition
and mark-table pointers, and reference-ID storage. Choicepoint and environment
links are walked and checked for descending order. Inactive partition contents
are preserved as raw workspace, not scanned as tagged terms. Additional foreign
roots can be supplied explicitly; complete library-held-root enumeration is
still required when the library/foreign interface is linked.

Collection requires the original spare forwarding cell at the heap's next
pointer. Hard-full regions are rejected. At `entry/2` safe points compiled
code compares each dynamic section's end (H, TR, E and B, the firm and system
heap pointers, the atom count, the SDA queue pointer) with its soft limit in
offboard slots `AQ_LIMIT_*` (48..54, in 1.0's free expansion space), and
tests the overflow flag. Only when one is reached does it call the runtime
(action 3). The runtime rewrites the limits (`aq_manager_publish_limits`)
before entering compiled code and on every return from `aq_runtime_service`,
so collection, growth and natives keep them current. The runtime then
checks synchronously, collects overflowing specialized
sections first, then grows remaining overflowing sections in one transaction.
The supplied capacities use half-capacity initial margins, quarter-capacity
reclamation thresholds, and the original quarter-size expansion factor.
The original reclaimed-word test decides whether collection avoids growth.
These are explicit embedding/test settings,
not a claimed port of the original command-line size defaults. Other expansion
factors are rejected. Failed allocation preserves the pre-growth state; a
collection already completed before growth is not rolled back.

## Entry, exit, and C calls

`execution.c` and LLVM emitted by `boundary.pl` replace the per-CPU startup
entry and native success/failure pieces. `aq_runtime_start` installs real
success/failure addresses in CP and the sentinel; `aq_execute` enters one
tailcc function through `aq_enter`. Success, failure and service errors report
status through `aq_runtime_exit` and return to the embedding caller. No BAM
call/return uses the C stack. The runtime is single-threaded and non-reentrant.

All calls from compiled BAM into C, including exits, go through
`aq_runtime_service`. Generated code stores every modified BAM register in
the offboard area before calling; no live BAM root is hidden in a C register.
The helper clears `PROLOG_CONTEXT` during service work and restores it before
resuming compiled code. Collectors receive the actual active argument count.
U0 is a temporary service operand, saved/restored by inline unification.
Unification cannot trigger GC while its pair vector contains pointers.

References for the original saving rules:

- `back_end/sources/Prolog/macros.cpp`, MIPS `call_c/[2,3]`: save/restore
  BAM registers around a C call; t(0)..t(2) are scratch, restore Prolog context
  and the overflow flag, and move the C return value into the requested register.
- `library/sources/Assembly/foreign.cpp`, MIPS `'@ call_c'/4`: clear context,
  unpack arguments into native argument registers/stack, save CP/frame size,
  call the supplied code, restore CP/tags/frame, place the result in r(3), reset
  foreign workspace, restore context/overflow, and jump to CP.

The new manager gateway implements the equivalent memory-state contract for
its services. Gateway actions: 0-2 collect the heap, firm heap or trail;
3 is the `entry/2` overflow check; 4 general unification; 5 runtime exit;
6 a native runtime routine (`natives.h`, reached by `call_c/1` from
`runtime/bam/support.b`). `'@ call_c'/4` marshals up to five word arguments
into the 21 registered `foreigns.c` routines with their exact function types,
uses and resets the bounded foreign work space, and returns the result word
in r(3), as the MIPS `foreign.cpp` does. Arbitrary user foreign routines are
not registered yet. See `library-linking.md`.

## Platform-specific surface and scope

Generated IR contains no target triple, data layout, inline assembly or target
intrinsics. The native boundary is explicit LLVM C/tailcc glue; function
addresses are pointer-sized words. Validation is on x86-64 Linux only.

Legacy signal-context rewriting and the interactive interrupt/abort path are
not installed by this embedding boundary. Those belong in a named runtime
signal module when the library's abort/top-level path is linked. There is no
claim here of the original interactive shell, argv parser, timer scheduling,
tracing UI, complete foreign interface or full regression-suite runtime.
`entry/2` checks overflow inline against published limits instead of relying
on a virtual timer to set the overflow flag.
`runtime/main.c` is the program entry for linked programs (from `startUp.c`):
original MIPS/ULTRIX default section sizes enlarged for the initial images,
no `-aP...` option parsing, exit status 0/1 for global success/failure and 2
for a runtime error. Target-specific places remain the explicit LLVM
entry/exit glue (`boundary.pl`) and, for C addresses stored in Prolog terms,
the alignment check in `natives.c` (16-byte FILE objects on x86-64 glibc).

## Verification

`tests/llvm_suite/arena.sh` checks allocation, startup, growth and original
collectors at O0/O2, normally and with ASan/UBSan. Tests include rollback,
both move directions, both active partitions, list reachability, dead-cell
reclamation, firm-heap roots through atom blocks, BDA trail compaction and
collection followed by relocation.

`runtime.sh` links generated BAM with this runtime, including collection across
environments and BDA backtracking, success/failure/error exits, unification,
and overflow-driven collection/growth. A million nested calls, a million
choicepoints, a million indirect transfers and a million shipped `call(true)`
iterations are checked with a 256 KiB C stack at both optimization levels,
normally and with sanitizers. The meta-call fixture reads the complete shipped
`call/1` and `'$ call'/2` procedures; unrelated library entries are fail-closed
link sentinels. It verifies that path, not general library availability.
