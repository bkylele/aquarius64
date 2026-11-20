# Linking programs with the shipped library (checkpoint C)

Stage 1 links programs against the shipped MIPS library BAM
(`aquarius-1.0/src/library/preliminary/MIPS,ULTRIX/`), without the compiler.
`translator/link.pl` plays the role of `apc`'s back-end and link steps:

1. **Library module** (`library_module/1`), built once: `library.b.Z`, the
   pure-BAM hand-written runtime files and the runtime's own BAM
   replacements, translated to one LLVM module. Atoms are encoded with the
   ordinals of `library.x`; encoding the library must not add atoms. Every
   `compiled` entry of the chain (701 procedures, 21 of them foreign) must be
   defined; nothing is pruned or stubbed. The module is about 20 MB of IR
   (3,338 functions); translation takes about 26 s and `clang -O2` about 12 s.
2. **Program module** (`program_module/4`): the program's BAM is mapped in
   program mode against `library.x` and becomes two modules, the code
   (including the generated `initialize` procedure) and the system tables.
   References to library procedures must be defined by the library module.

`tests/llvm_suite/link.pl` and `link.sh` show the whole pipeline, compiling
library, runtime and program once per `-O0`/`-O2` × normal/ASan/UBSan.

## Chain and atom ordinals

`translator/chain.pl` ports the program-mode symbol table code of
`back_end/sources/Prolog/i3_to_i4.cpp` (`symbol_table/4`, `hash_name/4`,
`symbol_to_ordinals`, `declare_compiled`, `declare_foreign`,
`is_initializer`, and the `procedure/1` clauses that record the first
procedure and the initializer list). The chain read from `library.x` keeps
its open bucket lists and arity trees, so a program's new atoms are appended
exactly where the original back end would put them, with ordinals from 897.
The bucket hash `(9h + c) mod 1024` is the one the library uses at run time
(`terms.b`, `'# hash_name'/4`), so `'# get_atom'/5` finds program atoms.

`translator/library.pl` keeps the chain reader. SWI's prefix operators would
misparse three chain entries (`+ -[...]`, `- -[...]` and the backslash entry);
a private reader module disables those prefix operators. Reader tests check
every ordinal 0..896.

## System tables and initializer

`translator/tables.pl` ports `output.cpp` `encode_chain/2`. The original
printed assembler as a side effect of building its Names list; the port runs
the same traversal (`encode_bucket/3,4`, `encode_functors/4`,
`encode_atom/5`, `encode_functor/5`) and records each word in order, so the
images have the original layout and order:

| Table | Contents |
|---|---|
| `aq_name_hash_table` | 1024 words: first atom block of each bucket, or integer 0. Mutable; the manager relocates it in place |
| `aq_initial_atom_table` | atom block address for each ordinal |
| `aq_initial_system_heap` | atom blocks (6 words), functor blocks (3), databases blocks (3): code status `COMPILED`/`FOREIGN`, then a procedure entry address or foreign routine address |
| `aq_initial_firm_heap` | atom names as lists of character codes (the `!C_STRINGS` word form) |
| `aq_offboard_registers` | 20 system registers holding integer 0, then 300 zero words |

Words use `representation.h`: integers and atoms are tagged immediates,
block references are untagged addresses inside the images, name references
carry the list tag, procedure words are entry-function addresses. The
images are LLVM constants built from `getelementptr`/`ptrtoint` constant
expressions; `aq_manager_start` copies and relocates them (`startUp.c`
`initializeFirmHeap`, `initializeSystemHeap`, `initializeAtomTable`,
`updateNameHashTable`). The shipped MIPS configuration defines `C_STRINGS`
(names as C strings, converted at start-up by `startUp.c`); the word form is
the original `!C_STRINGS` path and gives the same names in memory without
porting `strings.c`. This is a configuration choice to revisit in stage 2.

The initializer is the MIPS `output_initialize/2` routine expressed as BAM:
`allocate(0)`, a `call` for each initializer in the chain's list (the library
contributes `'$ init_$ expand_arithmetic/2'/0`, which opens the standard
streams and declares the standard operators), `deallocate(0)` and a jump to
the program's first procedure. `runtime/main.c` (from `startUp.c`) sizes the
sections from the original MIPS/ULTRIX defaults plus the image sizes, starts
the manager and enters `initialize`. Returning to the initial CP is global
success (exit 0); failing into the initial choicepoint is global failure
(exit 1), as `globalSuccess()`/`globalFailure()`.

## Hand-written runtime code

Decision 3's split of `library/sources/Assembly/` and `manager/sources/Assembly/`:

| Source | Treatment |
|---|---|
| `comparison.b`, `databases.b`, `terms.b`, `repeat.b`, `control.b` (`'# call_compiled'/2`) | Shipped pure BAM, translated unchanged (`:- bam_input.` sections only) |
| `copy.cpp` `'@ make_copy'/2`, `'@ continue_copy'/2`, `'@ make_firm_copy'/2`, `'@ continue_firm_copy'/2` | `runtime/bam/copy.b`: the portable BAM branch (`PARISC \|\| VLSI_BAM`), same allocation and argument order and BAM-stack recursion as MIPS; one correction, source disagreement 6 |
| `copy.cpp` MIPS `'@ make_name_firm_copy'/2`, `choice_points.cpp`, `control.cpp` `'@ abort'/0`, `'@ halt'/0` | `runtime/bam/support.b`, BAM written from the MIPS code |
| `foreign.cpp`, `input_output.cpp`, `garbage_collect.cpp` | `support.b` entries calling `runtime/natives.c` through `call_c/1` |
| `library/sources/C/foreigns.c` | `runtime/foreigns.c` |
| manager `support.cpp` | general unification, `fail` and float boxing were ported at checkpoint B; `probe_hash_table` and `trace_procedure` are unused (no large-hash or trace lowering) |

`call_c/1` is accepted only from these runtime files. Like the MIPS
`call_c` macro (`back_end` `macros.cpp`), it reaches C with every BAM register
in the offboard area, through the single `aq_runtime_service` gateway
(action 6, `runtime/include/natives.h`). The routine continues, fails through
the current choicepoint, or records an exit status.

Native routines follow the MIPS code with `representation.h` widths:

- Prolog addresses are C addresses plus the integer tag. A C address whose
  atomic tag bits are not clear is a runtime error rather than a corrupted
  term; on x86-64 glibc, `stdin`, `stdout`, `stderr` and `fopen` results are
  16-byte aligned.
- `'@ prolog_integer_to_c_integer'/2` is MIPS `srl`, a logical shift.
- The 1024-byte foreign work space and the 256-entry pushback buffer keep
  their sizes but are bounds-checked (error exit instead of corruption).
- `'@ call_c'/4` calls only the 21 registered `foreigns.c` routines, each
  with its declared arity (`library/sources/Prolog/foreigns.cpp`) and exact
  function type, so `-fsanitize=function` checks every call. Arbitrary user
  foreign code is not supported yet.
- `statistics(total_memory)` reported `sbrk(0)`; with the approved arena it
  reports the bytes of all dynamic sections.
- `'@ abort'/0` with no top-level choicepoint is global failure.

`copy.cpp` forbids collection between `'@ make_copy'/2` (or the firm variant)
and the matching `'@ continue_copy'/2`: the variable-pair map above
`system_heap_next` is invisible to the collectors. Collection here runs only
at `entry/2` safe points, so a `call` between the paired routines would be a
hazard. In the shipped library the paired callers (`'$ clause *1 *2 3'/3`,
`'$ instance'/3`, `'$ assert 1 *2'/4`) have only straight-line code between
the two calls; `'$ record 1 *3'/4`, `'$ recorded *1 *2 3'/3`,
`'$ copy_term *2'/2` and `portray_clause/1` make a single `make_*` call.

## Calling conventions for hand-written programs

Compiled callers satisfy each library entry's mode (the `% mode(...)` lines
of `library.b.Z`), e.g. `mode(write(A),deref(A),...)`: the caller passes a
dereferenced argument. Hand-written test programs must do the same; passing
a bound variable reference to `write/1` prints it as a variable.

## Verification (tests/llvm_suite/link.pl)

Each case is linked with the complete library and run at `-O0` and `-O2`,
normally and with ASan/UBSan, under a 256 KiB C stack and a 30 s limit.
Standard output, standard error and the exit status are compared exactly:

- start-up alone; `write/1` of an atom and of a structure with lists and a
  negative integer; `X is 3+4*5` (23) and `X is 10/2` (5.0);
- `X is foo+1`: the `errors.cpp` message 155 on standard error, then failure;
- `setof/3` over clauses of a program predicate reached through `call/1`
  (`[a,b,c]`), and over 3,000 backtracking solutions;
- `findall/3` of structures with fresh variables (firm-heap copies);
- 6,000 new atoms through `atom_chars/2`, which grows the atom table, system
  heap and firm heap and collects the heap and firm heap; a final lookup
  finds the first atom through the relocated name hash table;
- `garbage_collect/0`, `halt/0` and global failure.

## Not covered at checkpoint C

`arithmetic_error_check` needs no special lowering: the compiler option only
adds operand type tests that jump to error routines such as
`'$ fadd_error'/2`, all ordinary BAM. The shipped library was compiled with
it on (a compiler default), and these paths are linked and tested (`is_error`).
No 1.0 component detects integer overflow (`docs/configuration.md`).
Floating-point exceptions still exit with an embedding error. The interactive top level, signal handling, `-aP...`
manager options and arbitrary foreign code are not linked. Library-mode
chain output (`output_chain`) is not needed until the stage-2 compiler.
