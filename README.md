# Aquarius Prolog compiler

This is the source code of the Aquarius Prolog compiler. The code comes from
Appendix G of Peter Van Roy's 1990 thesis, *Can Logic Programming Execute as
Fast as Imperative Programming?* (`ThesisAppendix.pdf`, Volume 2). The compiler
reads Prolog on stdin and writes Berkeley Abstract Machine (BAM) code on stdout.
Appendix A of the thesis is the user manual.

## Layout

```
aquarius-1.0/src/  Aquarius Prolog 1.0 distribution (read-only, checksummed)
translator/  BAM -> LLVM IR translator, chain and system tables (Prolog)
runtime/     ported 64-bit runtime (C), runtime BAM, entry/exit glue
aquarius64/  the 1.0 compiler under SWI-Prolog, 64-bit build, aqpc driver
tests/llvm_suite/  checks for every stage, suite harness, expected differences
docs/        pipeline, instruction table, configuration, disagreements, ...
Benchmarks/  Appendix F: tak, fib, hanoi, quicksort, each as NAME.c and NAME.pl
Compiler/    thesis compiler (Appendix G), reference only, not tracked
swi/, tests/run.sh, tools/  thesis-compiler extraction and its SWI glue (historical)
flake.nix    package (aqpc, aquarius), checks and dev shell
```

## Usage

The repository now builds a native-code Aquarius Prolog: the Aquarius 1.0
compiler (running under SWI-Prolog) compiles Prolog to BAM, a new translator
turns BAM into LLVM IR, and clang links it with the ported 64-bit runtime and
library. See `docs/pipeline.md`.

```sh
nix build                               # result/bin/aqpc, result/bin/aquarius
result/bin/aqpc -o tak Benchmarks/tak.pl && ./tak
result/bin/aquarius                     # interactive top level
nix flake check                         # all checks, including the 1.0 regression suite
nix develop                             # swipl, clang 23, gcc, ...
```

Status, decisions and open questions are in `PROGRESS.md`; the task is
`BAM_LLVM_PROMPT.md`. The sections below describe the original extraction
of the 1990 thesis compiler (`Compiler/`), which is kept as a reference only.

## How the sources were extracted

`tools/extract.py` reads the word bounding boxes from `pdftotext -bbox`:
PDF pages 60 to 317 for Appendix G, and pages 55 to 58 for Appendix F.

```sh
python3 tools/extract.py compiler   ThesisAppendix.pdf Compiler
python3 tools/extract.py benchmarks ThesisAppendix.pdf Benchmarks
```

The listing is set in Courier at 6 pt per column,
so each word's original column is recovered from its x position. That keeps
the indentation and the alignment of comments. Page numbers and the
per-file title lines are removed. Blank lines are recovered from the line
spacing, including across page breaks.

The only character changes are from typeset glyphs back to ASCII:

| PDF glyph | Source |
|-----------|--------|
| `’` (right quote) | `'` |
| `ˆ` (modifier circumflex) | `^` |
| `˜` (small tilde, one comment) | `~` |

Verification:

- The PDF has 61,496 code words on those pages. The extracted files also have exactly 61,496 whitespace-separated tokens.
- All 24 files parse with SWI-Prolog `read_term/2`, with no syntax errors.
- Running the extractor again produces identical files.
- In Appendix F, each benchmark lies between lines of `%` characters. A line of `-` characters separates its C and Prolog versions. These separator lines are not part of either program, so they are not in the files. Apart from them, the PDF has 344 code words on pages 55 to 58, and the 8 benchmark files have 344 tokens.

The original tab characters cannot be recovered from the PDF, so the files use spaces.

## Benchmarks

`tests/run.sh`, which the Nix build runs, tests the Appendix F benchmarks in two ways:

- The Aquarius compiler compiles each Prolog version, with and without `analyze`.
- Each C version is compiled with `cc -std=gnu89` and run. Each Prolog version is run in SWI-Prolog. Both results must equal the correct answer: tak(24,16,8) = 9, fib(30) = 1346269, hanoi prints nothing, and quicksort prints the 50 numbers in sorted order.

The C sources are K&R C, so they need `-std=gnu89`. Their `main()` functions end without a `return`, so the exit status is undefined, and the test ignores it.

There is no BAM emulator, so the compiled BAM code itself is not run.

## Running on SWI-Prolog

No file in `Compiler/` was changed. All adaptations are in `swi/`:

- **`--traditional`.** The code uses `'.'/2` as the list constructor and `[]` as an atom, as in pre-version-7 SWI-Prolog.
- **Flags.** `double_quotes=codes` and `character_escapes=false` are set, as Edinburgh Prolog expects. Without them, `'\='` and `'\/'` do not parse.
- **Load order.** The loader loads `accumulator.pl` first, because it defines the `term_expansion/2` for the extended DCG `-->>` notation (Appendix E). Next it loads `compiler.pl`, which declares the operators, then the other files.
- **`accumulator_cleanup.pl`.** This file is included verbatim but is not loaded: it is Quintus-only, and it uses `abolish/1` on a list. The loader gets the same effect another way. Before each file, it clears `pred_info/3`, `acc_info/5,7` and `pass_info/1,2`, so that each file sees only its own declarations of hidden parameters.
- **`ground/1` and `compound/1`.** `utility.pl` defines its own versions. `redefine_system_predicate/1` lets these definitions replace the SWI built-ins.
- **`arg/3`.** On a non-compound term, `arg/3` fails in C-Prolog and Quintus Prolog, but SWI-Prolog raises a type error. The compiler depends on the failure (for example, `expand/7` in `conditions.pl`), so a shim gives `arg/3` the old behavior.
- **`save/2`.** `qmain` calls `creator/1`, which calls `save(compiler, 1)`. Under Quintus, that call succeeds only in a restarted saved state. The shim always succeeds, so the piped compiler starts directly.
- **`gc/0`, `nogc/0`.** These directives map to the SWI `gc` flag.

There is no SWI saved state. A `qsave_program/2` state loses the `--traditional`
setting and the system-predicate overrides. Loading the sources takes about 0.2 s.

## Notes on the original sources

These are properties of the Appendix G code as printed. They were not changed:

- `new_head/4` is defined identically in `segment.pl` and `utility.pl`. The second definition replaces the first. The loader suppresses only that one warning.
- Calls to some predicates have no definition in the listing: `mutex2/3` (only `mutex2/4` exists), `unify/10`, `selection/2`, `peep_inst/2`, `error/4`, `ex/3`, and `global_copy/1`. No test reaches them, and compiling six of the compiler's own files does not reach them either. Some are in debug helpers that nothing calls: `ul/6` calls `unify_list/9`, which calls `unify/10`, and `s/3` (marked "Debug hook") calls `selection/2`. Others look like defects on error paths. For example, `init_code_block/4` in `clause_code.pl` calls `error/2` inside a DCG body without `{}`, which makes it a call to `error/4`. `copy1/2` is an unused alternative to `copy/2`, which uses `copyB/2`.
- `compiler.pl` refers to `_INFORMATION`, `_GLOBAL_CHANGES`, `_LOCAL_CHANGES`, and `output_language.pl`. None of these files is in the thesis.
- The Appendix A section 7 output uses a hash table. The listed compiler has `default_option(hash_size(5))`, so with default options it emits an `equal/3` chain for the two-clause example. With `:- o(hash_size(2)).` it emits `hash(atomic,r(0),2,...)` and `pragma(hash_length(2))`, as in the manual. One difference remains: the manual's example prints `pair(a,...)`, while this version prints tagged `pair(tatm^a,...)`. This suggests the manual example came from a slightly different compiler version.
