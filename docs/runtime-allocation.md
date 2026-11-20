# Allocation port decision needed before checkpoint B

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

Proposed adaptation: a single resizable malloc-backed arena. Keep the 1.0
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
Approval is requested for this specific adaptation. No arena implementation
or original-source edits have been made; no fixed-capacity reserve is being
substituted silently.
