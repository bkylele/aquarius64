# Shipped-library integration toward C

`translator/library.pl` reads the immutable shipped BAM and chain file.
Its chain reader is adapted from `back_end/sources/Prolog/top.cpp`
`input_chain/1,3`, preserving open bucket lists and arity trees. Tagged atoms
use the original ordinals and canonical representation parameters, following
`output.cpp` and `tags.h`; this replaces fixture-specific numbering for the
new tests. Unit tests check all ordinals 0 through 896 exactly once.

SWI's prefix operators otherwise misparse three original chain entries:
`+ -[...]`, `- -[...]`, and the backslash entry. A private reader module
disables those prefix operators, without changing the compiler's operators
or editing the chain file. This is a reader compatibility fix, not a change
to atom identity or ordering.

Dependency selection retains entire procedures, including error paths and
address-taken labels. It follows references transitively, handles recursion,
rejects duplicate labels and returns missing entries explicitly. It does
not prune unexecuted branches or manufacture successful/error stubs.

Native integration cases call the shipped `ground/1` and `is_list/1` with
their complete closures (`'$ ground'/2`, `'$ arg 1 2 *3'/3`, and
`'$ functor 1 *2 *3'/3` as needed). They exercise atomic and structured
terms, unbound variables, success/failure, proper/improper/open lists and
10,000-element live lists with GC/growth. Aquarius `is_list/1` accepts an
open list; tests deliberately preserve that behavior rather than adopting
SWI's stricter predicate. The new library cases have no external-entry
sentinels. The older checkpoint-B `call(true)` fixture remains separately
scoped and unchanged.

This is not full-library support. In the shipped BAM, each of `write/1`,
`is/2`, `setof/3`, `length/2`, and `sort/2` reaches a closure of 55,511
instructions through error handling. That closure also needs 34 assembly
entries outside `library.b.Z`: compiled meta-call, term comparison, database
access, copying, I/O, foreign conversions/marshalling, collection and abort.
Basic float operations/conversions have since been added (see
`numeric-lowering.md`); shifts now follow the approved 1.0 semantics.
Integer division/remainder are also implemented, including the approved
constant-numerator correction; checked arithmetic remains incomplete.
Production atom/system/firm images,
initializers, foreign-workspace roots and chain output remain required.

The new reader alone does not claim those dependencies are implemented.
Checkpoint C has not been marked complete on the strength of the smaller
closed-library cases. The stage-2 compiler has not been started.
