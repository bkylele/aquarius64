# Stage 2: the 1.0 compiler under SWI-Prolog (checkpoint D)

`aquarius64/stage2.sh` (flake check `stage2-mips`) builds the Aquarius 1.0
compiler from `compiler/sources/Prolog/*.cpp` and runs it under SWI-Prolog
10 with the shipped MIPS/ULTRIX settings. It compiles the library and checks
every stage against the shipped artifacts in `*/preliminary/MIPS,ULTRIX/`.
It takes about 2.5 minutes, nearly all of it compiling the library.

## Pipeline (as `include/Makefile.m4`, `compiler/sources/misc/Makefile.m4`, `library/sources/misc/Makefile.m4` and `apc`)

1. **C preprocessing** (`aquarius64/preprocess.sh`): the ULTRIX `/lib/cpp` was
   a K&R preprocessor. GNU `cpp -traditional-cpp -undef -P` with
   `-DLANGUAGE_PROLOG -DVERSION_preliminary -DMIPS -DULTRIX` and
   `-I aquarius-1.0/src/include`, followed by the `simplify` filter (drop
   empty lines and lines starting with `%`), reproduces byte for byte:
   - the 28 per-file compiler `.pl` files;
   - every library `.pl` file and `library.pl` (option header, mode files,
     preprocessed files in `make_pl(library)` order);
   - `modal_entries.pl`;
   - the 11 hand-written runtime `.b` files.

   clang's traditional mode leaves blank lines with spaces and does not match.
2. **Extended DCG preprocessing** (`aquarius64/preprocessor.pl`): an SWI port
   of the driver `preprocessor/sources/Prolog/preprocessor.pl`, using the
   unchanged `accumulator.pl` and clearing the hidden-parameter declarations
   before each file. Quintus `expand_term/2` also translated ordinary grammar
   rules; `aquarius64/dcg.pl` adapts the library's own `grammar.cpp`
   translation, which matches Quintus. SWI's DCG translation does not (for
   example, it adds `S=S0` after `{}` goals). The 3,917 resulting clauses
   equal the shipped `compiler.pl` clause by clause as variants. Quintus
   `portray_clause` prints `H :- true` as `H`.
3. **Loading** (`aquarius64/compiler.pl`): `QUINTUS3_comp_head.pl`, then the
   expanded clauses compiled into module `user`, as Quintus consulted
   `QUINTUS3_comp_head.pl + compiler.pl`.
4. **Compiling the library**: `modal_entries.pl`, `apc`'s `init_directives`
   and `library.pl` are piped through the compiler's `main/0`
   (`set_default_options, pipe, halt`), as `apc -tb library.pl` did.

## SWI-Prolog compatibility (aquarius64/compat.pl)

- `--traditional`: `'.'/2` lists, `[]` as an atom.
- Reading: `double_quotes=codes`, `character_escapes` off (the Quintus
  default, and the library's `prolog_flag` default).
- Quintus standard prefix operators missing in SWI: `mode`, `public`
  (1150 fx), `spy`, `nospy` (900 fy).
- `arg/3` fails on a non-compound term, as in Quintus; the compiler relies
  on this.
- `op(1000, xfy, ',')`, which the library's `init.cpp` issues to restate the
  standard operators, is accepted as a no-op. SWI forbids any `op/3` on `','`.
- Quintus `prolog_flag/3` for `character_escapes`.
- Grammar rules in compiled programs use the `grammar.cpp` translation
  (the compiler's `expand_term/2`).
- Constant folding (`expression.cpp` `arith_one_tab/2`) uses Aquarius
  run-time arithmetic (`aquarius64/folding.pl`); see `docs/configuration.md`.
  The library BAM is unchanged by this.

## Result

The compiled library equals the shipped `library.b.Z` as Prolog terms:
65,019 lines on both sides, 62,177 instruction terms and 633 procedures in
the same order. Of the 633 procedures, 595 are identical. The remaining 38
differences are listed with their causes in
`aquarius64/library_differences.pl`. The check fails on any difference not
listed, and on any listed difference that disappears.

1. **Label numbering (37 procedures).** `peephole.cpp` `inst_labl/3` numbers
   a procedure's label variables in the order `sort/2` gives them
   (`utility.cpp` `varset/2`). The standard order of unbound variables is
   implementation-defined, so Quintus and SWI-Prolog number some labels
   differently. Each of these procedures is identical up to a one-to-one
   renaming of its own `l(Procedure, N)` labels. For example,
   `'$ =.. *1'/2` has its label 40 numbered 36.
2. **Source revision (1 procedure).** In `'$ statistics_memory'/3` the shipped
   BAM writes `'   '` where the source writes `''`. RCS revision 1.3 of
   `library/sources/Prolog/garbage_collect.cpp` (1993-03-30, "Fixed minor
   format problem in statistics/0 (three unwanted spaces ...)") made exactly
   this change. The shipped BAM was compiled from revision 1.2. We compile
   the distributed 1.3 source. Running the shipped library's `read/1`
   natively confirmed that this is not a reader quirk.

Textual differences that are not differences in meaning:

- `writeq` spacing and quoting of the host Prolog, for example
  `tatm^ ((:-)/2)` against `tatm^((:-)/2)` and `(=.. /2)` against
  `((=..)/2)`. The files are compared as terms.
- The `% mode(...)` comment lines (1,569) are equal as terms. One exception:
  Quintus printed one of them as `B==' ('','` (the atom `' ('` directly
  followed by the quoted comma), which cannot be read back. It is listed
  as unreadable.

## Not covered

- The 64-bit configuration plan is in `docs/configuration.md`. It
  preprocesses to the same compiler and library sources as the verified MIPS
  build. Stage 3 will regenerate and link the library BAM from this
  compiler.
- Not rebuilt from source here: the compiler's own BAM
  (`compiler.MIPS,ULTRIX,AQUARIUS.b.Z`), the back end, the top level and the
  preprocessor. Stage 3 needs the top level and the runtime `.b` files; the
  hand-written `.b` files are already verified byte for byte.
- Compiler performance: the library takes about 2.5 minutes under SWI-Prolog.
