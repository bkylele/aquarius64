# Initial instruction lowering

This is the instruction/control-flow implementation toward checkpoint C,
not a complete BAM compiler.
The input dialect is the 1.0 back end's input: arithmetic has a `ti` type
argument and tagged integer literals use `tint^N`. `grammar.BAM` is stale
on these points; `b_to_i1.cpp` dispatch and the shipped BAM are authoritative.
Tests explicitly adapt their Appendix C fixtures to this dialect.

| Instruction | Reference | Current lowering |
| --- | --- | --- |
| `procedure/1`, `simple_procedure/1` | Appendix C p. 196; `procedural.cpp` | Aligned named `tailcc` entries |
| `label/1` | Appendix C p. 196 | A basic block; a separate `tailcc` function only when it is a split point (retry label, call target, stored address or cross-function reference) |
| `return` | Appendix C p. 196; `procedural.cpp`, `return` | Load CP from offboard registers; indirect `musttail` call |
| `move/2` | Appendix C p. 194; `unification.cpp`, `move` | Tagged constants, register and indirect loads/stores |
| `push/3` | Appendix C p. 194; `unification.cpp`, `push` | Store then increment pointer by word-scaled count |
| `adda/3`, `pad/1` | Appendix C p. 194; `unification.cpp` | Word-scaled pointer increment |
| `deref/2` | Appendix C pp. 193, 200, `deref_rtn` | Recognizable internal `alwaysinline` helper; self-reference terminates loop |
| `add/4`, `sub/4`, `mul/4` (`ti`) | `arithmetic.cpp` MIPS `add`, `sub`, `mul`; corrected Appendix C `arith` | Signed payload arithmetic followed by re-tagging; unchecked arithmetic wraps |
| `and/4`, `or/4`, `xor/4`, `not/3` (`ti`) | `arithmetic.cpp`; Appendix C pp. 200-201 | Decode payload, bitwise operation, re-tag |
| `sll/4`, `sra/4` (`ti`, `nt`) | `arithmetic.cpp` MIPS `sll/sra`; approved disagreement 4 | Reverse direction for negative counts; `sll` reverses logically, `sra` normally sign-extends; word-width count masking, optional retagging |
| `div/4`, `mod/4` (`ti`, `nt`) | `arithmetic.cpp` MIPS `div/rem`; approved constant-numerator correction | Truncating quotient and dividend-signed remainder; guards before LLVM division, optional retagging; invalid raw operations currently return embedding error 2 |
| `add/4`, `sub/4` (`nt`) | `arithmetic.cpp` MIPS `add(nt,...)`, `sub(nt,...)` (`addu`/`subu`) | Wrapping raw-word arithmetic without tag conversion |
| `nop`, `pragma/1` | Appendix C pp. 196-197 | No operation; no pragma-based assumptions yet |
| `call/1`, `simple_call/1`, `simple_return` | `procedural.cpp` MIPS clauses | Save continuation in CP/TCP; guaranteed tail transfers |
| `jump/1`, `jump/5`, `equal/3` | `procedural.cpp`, `conditional.cpp`, `unification.cpp` | Local branches or tail-transfer blocks; signed/unsigned integer comparisons |
| `jump_ind/1` | `procedural.cpp` MIPS clause; library `control.cpp` | Indirect musttail transfer |
| `allocate/1`, `deallocate/1`, `p(I)` | `procedural.cpp` MIPS; `i3_to_i4.cpp` `offboard_register_address` | BAM-stack frame above max(E,B); saved E/CP and negative permanent offsets |
| `choice/3`, `cut/1` | `conditional.cpp` MIPS; `memory.h` | Original SDA-enabled choicepoint layout; saved argument restoration |
| `fail` | Manager `support.cpp` MIPS `procedure(fail)` | Restore saved state, untrail BDA entries, restore TR, tail-transfer to retry |
| `trail/1`, `trail_bda/1` | `unification.cpp` MIPS `trail_register`, `trail_bda` | Compare with HB; save address/old-value pair |
| `entry/2` | `procedural.cpp` MIPS `entry`; manager `overflows.c` | Inline compare of every dynamic section end with its published soft limit (`AQ_LIMIT_*`) and of the overflow flag; only then call the runtime gateway with the active register count, at the original safe point |
| `test/4`, `switch/5` | `conditional.cpp` MIPS clauses | Width-correct tag masking and conditional branches |
| `hash/3` (structure, denumerable) | `conditional.cpp` MIPS `hash` | Exact key comparisons, local branches, fallthrough on miss; linear lowering for now |
| `unify/5` (`any`, `var`, `nonvar`) | `unification.cpp` MIPS clauses; manager `support.cpp` general/argument unification | Modes dispatched as in the 1.0 back end. Inline: variable/variable binds the higher address to the lower and trails it; variable/nonvariable stores, trails against HB and updates the explicit variable operand register; `any` operands are tag-tested into those cases. Nonvariable/nonvariable: equal words succeed, unequal words fail unless both are compound, otherwise the runtime gateway (explicit pair work vector, dereference, younger-variable binding, BDA-layout trailing). Failure goes to the supplied label |
| `unify_atomic/3` | `unification.cpp` MIPS `unify_atomic` | Untrailed store through a variable operand, otherwise atomic comparison; does not read an uninitialized cell |
| `ord/3`, `val/3`, `val/4` | `arithmetic.cpp` MIPS `ord_register`, `val` | Signed integer payload, unsigned atom ordinal and arity extraction; integer/atom construction from raw ordinals |
| `queue_sda/2`, `step` | `unification.cpp` MIPS clauses | Queue untagged target/value pairs; apply in order with conditional old-value trailing, then reset queue |
| `call_c/1` (runtime BAM only) | back end `macros.cpp` `call_c`; MIPS `call_c` uses in library `Assembly/*.cpp` | Not compiler output: used only by `runtime/bam/support.b`. Calls the single gateway `aq_runtime_service` with a `natives.h` routine id; continue, fail through `aq_fail`, or return after the routine recorded an exit status |
| `add/sub/mul/div` (`tf`), float `jump/5`, `i2f/2`, `f2i/2` | `arithmetic.cpp`, `conditional.cpp` MIPS; manager `support.cpp` `single_to_29` | IEEE double arithmetic, immediate ties-to-even boxing, signed/truncating conversions; invalid conversion exits with embedding error status pending fatal-signal port |

All BAM registers used by this slice are in the original offboard slots
(`include/memory.h`). SSA temporaries are confined to each function;
stores happen immediately. The return address is a function pointer.
The isolated test glue remains; runtime tests separately link the manager's
real entry/exit and C-service gateway.
IR has no target triple, target data layout, inline assembly or target intrinsics.

Still unsupported (rejected, never silently omitted): other switch/hash forms
and user instructions. There is no separate checked-arithmetic instruction:
`arithmetic_error_check` code is ordinary tests and jumps. Every instruction form in the shipped
library BAM and the pure-BAM hand-written runtime files is supported; the
complete library translates (`library-linking.md`). Floating exception handling
remains partial; see `numeric-lowering.md`. System registers 0-19 are the
original `memory.h` offsets.

`control.pl` computes split points from procedures, continuations, retry labels,
cross-procedure references, local call targets and stored code addresses. Shared local blocks
are emitted in each function that reaches them. `assertions.pl` rejects SSA
references from outside each function; LLVM also verifies dominance and
musttail legality. Undefined/duplicate labels are errors. `translate/3` accepts
an explicit list of separately defined predicate entries and emits tailcc
declarations for them. Transfer blocks are generated only for outgoing CFG
edges, not for every entry in every function. `library.pl` reads original
chain-file atom ordinals and computes whole-procedure dependency closures.
`chain.pl`, `tables.pl` and `link.pl` map programs against the chain and emit
the production system tables (see `library-linking.md`); chain-file output for
library mode is not needed until stage 2.

Next work includes pragma facts and verifying merged heap increments. The
scoped checkpoint-B meta-call fixture still encodes symbolic atom constants
numerically; the linked-library tests use the production tables.
