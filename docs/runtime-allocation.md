# Approved allocation adaptation toward checkpoint B

The original manager assumes contiguous allocation even with SYSTEM_MALLOC.
This is separate from the bundled `malloc.c`, which will be excluded.

Evidence in the unchanged 1.0 sources:

- `manager/sources/C/allocate.c`, `allocate`, calls `sbrk(sizeInBytes)`.
  There is no SYSTEM_MALLOC alternative in this function.
- `gCHeap.c`, `allocateHeap`, allocates two adjacent partitions.
  `expandHeap` calls `allocate(expansion)` twice, checks only for NULL,
  and changes partition/mark-table addresses arithmetically.
- `gCFirmHeap.c`, `expandFirmHeap`, does the same.
- `gCTrail.c`, `expandTrail`, and `overflows.c`, `expandDynamicSection`,
  discard successful allocation addresses and increase section sizes.
- `overflows.c`, `correctOverflows1`, computes shifts for later sections,
  updates references, then moves the sections inside the existing arena.
- `startUp.c`, `setStandardStreamBuffering` and `allocateSections`, contains
  SYSTEM_MALLOC branches to prevent libc stream allocations from disturbing
  that layout. They do not make manager allocations independent.

Replacing sbrk with independent malloc calls would break this contract.
Keeping sbrk and relying on libc never disturbing the program break would
not satisfy the requested robust system-allocator port either.

Approved adaptation: a single resizable malloc-backed arena. Keep the 1.0
GC algorithms, region ordering, representation and reference traversals.

1. Size the initial arena from the existing descriptors, including both
   heap/firm-heap partitions and the reference-ID table.
2. On expansion, compute the new layout, allocate a replacement arena, and
   retain the old arena while rewriting references and copying. Do not use
   realloc to invalidate addresses the old collectors may still inspect.
3. Extend the existing reference updates to include the arena-base change
   and each region's expansion. Audit descriptors, collector partition and
   mark-table pointers, stack/trail references, offboard roots and pointers
   held by the library. Handle lower as well as higher new addresses; the
   old nonnegative shifts need signed displacements or explicit mappings.
4. Commit the descriptors and free the old arena. Allocation failure must
   leave the old storage and descriptors usable.
5. Test forced relocation in both directions, live roots, repeated growth
   and allocation failure with ASan/UBSan before linking the full library.

This adds no platform-specific code and does not replace the GC. It does
restructure allocation/expansion coordination. The prompt says "Convert
K&R function definitions to prototyped C only as far as needed to compile.
Do not restructure" and requires stopping before changing a decision.
The developer approved this specific adaptation ("Okay. Do it, and add a
section to the markdown explaining exceptions."). The governing exceptions
are now recorded in `BAM_LLVM_PROMPT.md`. Original sources remain unchanged.

## Implemented allocation layer

`runtime/arena.c` and `runtime/include/arena.h` provide initial allocation,
checked layout/growth, reference relocation, and destruction. System malloc
and free are the production defaults. Injectable allocation is only a testing
facility; no fixed-capacity reservation is used in the default implementation.
Old storage survives until copying, reference rewriting and descriptor commit
finish. Allocation or validation failure leaves old storage, descriptors and
roots unchanged. Size arithmetic is checked before allocating.

The original descending live-cell/static-root traversal is adapted to explicit
old/new mappings. All declared scanned regions and roots are visited because
even the first section can move. Atomic tags and external addresses are left
alone; pointer tags survive relocation. Integer address intervals avoid C
pointer subtraction/comparison across allocations. Raw metadata is copied but
not interpreted as tagged terms.

Generic references use half-open capacity intervals. Explicitly owned roots
handle one-past pointers, including bounds stored in environments/choicepoints
and offboard registers: at an adjacent-region boundary the same old address
can mean either the previous region's end or the next region's start. Ownership
preserves this distinction across growth. Explicit slots can be in live arena
storage or external roots and take precedence over generic scanning. External
root spans must be disjoint; explicit slots must be unique. The caller supplies
valid live extents, complete roots, and word-valued pointer slots (not casts
from `location *` that violate C aliasing). Growth occurs at a quiescent manager
boundary, not concurrently with compiled execution or a collector.

## Validation and remaining integration

`bash tests/llvm_suite/arena.sh` (inside `nix develop`) tests `-O0` and `-O2`,
each normally and with AddressSanitizer/UndefinedBehaviorSanitizer. The flake
includes the same check. Tests cover repeated growth, forced moves upward and
downward, real malloc/free lifetimes, self/list/structure references, trail
address/value pairs, stack links, internal/external saved bounds, untouched
atomic and raw metadata, zeroed expansion, initial and growth allocation
failure, overflow, shrinking rejection and invalid explicit ownership.

The allocation layer now has a partial original-manager startup integration,
but **not yet a complete ported manager**.
The following integration work remains before checkpoint B:

- Wire overflow/collector descriptors to the startup regions described below.
  Retain the original partition-switching GC algorithms.
- Port original overflow/GC code, replacing discarded allocation results and
  positive shifts with one growth transaction. Set live extents/scan flags;
  register current and saved bounds plus partition/mark-table/scratch pointers.
- Audit static roots, auxiliary descriptors and library-held pointers. Stage
  C pointer fields as word values and write them back after successful growth.
  Keep collector scratch bitmaps unscanned, with their actual used sizes.
- Link the original manager to native BAM and run real overflow, collection,
  backtracking and runtime-boundary tests under sanitizers. Synthetic allocation
  tests do not demonstrate collector correctness or complete root enumeration.

## Original startup integration

`runtime/startup.c` ports the allocation and initialization procedures from
`manager/sources/C/startUp.c`; its header records the original procedure names.
`runtime/include/manager.h` ports the section and auxiliary descriptors from
`include/types.h`, with word counts and statistics widened to `size_t`.
The allocation-specific context holds those descriptors and arena mappings;
pointer members into the context are rebound after allocation succeeds.

Physical order is reference-ID hash storage, firm A/B, system heap, atom table,
heap A/B, trail, stack, SDA queue. Both copying heaps start in B with their
mark-table pointers in A, exactly as `allocateHeap`/`allocateFirmHeap` specify.
Inactive partitions start with zero live extent and are not scanned as terms.
Original fan-out sets, heap HB and stack E0/E/B0/B are initialized.

Word-form initial firm/system/atom tables are copied and relocated using
explicit integer-address mappings; input images remain unchanged. The name
hash table is updated in place as in the original. Ref-ID buckets receive
tagged zero. The initial SDA choicepoint has the original leading pad word,
seven saved fields and supplied success/failure entry addresses. Offboard
register initialization follows `startUp1`, preserving other supplied slots.

This interface takes explicit capacities and already-produced word tables.
It does not yet implement command-line size adjustment, C_STRINGS conversion,
signal installation, overflow scheduling, collection, or compiled entry/exit.
Margin/expansion settings are not configured yet. Callers must provide a
zero-initialized manager and keep external register/hash storage alive. Do not
copy a live manager: internal descriptor pointers refer back into it.

Startup layout, initial-table relocation, signed atomic values, read-only
images, failure atomicity, auxiliary pointers, sentinel fields and teardown
are checked in the same O0/O2 normal/ASan/UBSan matrix as the allocator.
The 20 native instruction cases also run through this startup instead of
only the old allocation harness. The constant-stack stress suite runs both
boundaries, still with the same timeout and 256 KiB stack. Both paths retain
the test entry/exit shim; these are not claims of a finished checkpoint B or
the actual library `call/1` test.
