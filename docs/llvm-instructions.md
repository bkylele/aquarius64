# Initial instruction lowering

This is the checkpoint A instruction slice, not a complete BAM compiler.
The input dialect is the 1.0 back end's input: arithmetic has a `ti` type
argument and tagged integer literals use `tint^N`. `grammar.BAM` is stale
on these points; `b_to_i1.cpp` dispatch and the shipped BAM are authoritative.
Tests explicitly adapt their Appendix C fixtures to this dialect.

| Instruction | Reference | Current lowering |
| --- | --- | --- |
| `procedure/1` | Appendix C p. 196; `procedural.cpp`, `procedure` | One aligned `tailcc` entry; currently only one procedure accepted |
| `return` | Appendix C p. 196; `procedural.cpp`, `return` | Load CP from offboard registers; indirect `musttail` call |
| `move/2` | Appendix C p. 194; `unification.cpp`, `move` | Tagged constants, register and indirect loads/stores |
| `push/3` | Appendix C p. 194; `unification.cpp`, `push` | Store then increment pointer by word-scaled count |
| `adda/3`, `pad/1` | Appendix C p. 194; `unification.cpp` | Word-scaled pointer increment |
| `deref/2` | Appendix C pp. 193, 200, `deref_rtn` | Recognizable internal `alwaysinline` helper; self-reference terminates loop |
| `add/4`, `sub/4`, `mul/4` (`ti`) | `arithmetic.cpp` MIPS `add`, `sub`, `mul`; corrected Appendix C `arith` | Signed payload arithmetic followed by re-tagging; unchecked arithmetic wraps |
| `and/4`, `or/4`, `xor/4`, `not/3` (`ti`) | `arithmetic.cpp`; Appendix C pp. 200-201 | Decode payload, bitwise operation, re-tag |
| `nop`, `pragma/1` | Appendix C pp. 196-197 | No operation; no pragma-based assumptions yet |

All BAM registers used by this slice are in the original offboard slots
(`include/memory.h`). SSA temporaries are confined to the sole function;
stores happen immediately. The return address is a function pointer.
The entry and exit glue in the tests is not a substitute for the manager port.
IR has no target triple, target data layout, inline assembly or target intrinsics.

Still unsupported (rejected, never silently omitted): multiple procedures,
labels, jumps, switches, hash tables and pairs, calls/simple calls and returns,
allocation/deallocation, choice/fail/cut, unification/equality tests,
trailing/BDA/SDA, indirect jumps, numeric conversions, division/remainder,
shifts, floating-point operations and user instructions. Addressing is also
partial (no permanents or atom/system-table references).

Next work includes split-point analysis, cross-function SSA assertions, full
instruction inventory with per-predicate references, reusable back-end table
construction, pragma facts, and verifying merged heap increments. No runtime
port, library linkage or full-suite claim is made by these tests.
