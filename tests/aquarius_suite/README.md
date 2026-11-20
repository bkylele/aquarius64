# Aquarius 1.0 regression suite under SWI-Prolog

Findings from running the Aquarius 1.0 test programs
(`aquarius-1.0/src/tests/sources/`) under SWI-Prolog 10.0.2, to judge their
use as a corpus for differential testing.

## The suite

- `Prolog/test_{sm,md,lg}_NNN.pl`: 197 programs (157 small, 31 medium, 9 large).
  Each defines `main/0`. `test.pl` is not a test; it has no expected output.
- `Output/`: expected output. It is mostly stdout, but `test_lg_001` and
  `test_lg_005` also write files (`.output.9100`..`.9109`, `.output.1`, `.output.2`).
- `Input/`: stdin for `lg_000`, `lg_002`, `lg_003` (two inputs) and `sm_153`.
- `misc/check_engine.cpp`: the original driver (csh). It compiles each test with
  `apc` and runs the binary, then runs it again in the interpreter, and diffs
  both against `Output/`.

**Where the expected outputs come from.** `misc/make_expected_output.cpp` runs
each test in `$API`, the **Aquarius top-level interpreter**. It does not run
Quintus Prolog, despite a comment in `misc/aqtest.cpp` saying it does. So the
outputs record Aquarius behaviour, including its machine-level arithmetic.
`test_lg_001` proves this: its expected output can only be reproduced with
28-bit integer overflow (see below). `library/notes/integer_overflow`, a
developer note about this same test, shows Quintus and Aquarius giving
different results.

## Harness

`run.sh` repeats the `check_engine` protocol with `swipl` in place of the
Aquarius binary. It loads each test, runs `main/0` with stdin from each input
file (or `/dev/null`), and compares every expected output file.

```sh
SWIPL=swipl PRELUDE="prelude.pl dec10_setof.pl aquarius_dcg.pl" \
  tests/aquarius_suite/run.sh OUTDIR --traditional
# per-test result in OUTDIR/summary.txt
SWIPL=swipl tests/aquarius_suite/repro_lg_001.sh     # test_lg_001, see below
```

| File | Purpose |
|---|---|
| `prelude.pl` | Dialect settings. Turns off `\` character escapes, makes `` ` `` a symbol character, makes double quotes read as code lists, defines `option/1`, `notoption/1` and `entry/1` as no-ops (they are directives for the Aquarius compiler), and removes SWI's `as` and `$` operators. |
| `dec10_setof.pl` | Replaces `setof/3` and `bagof/3` with versions that use the Aquarius free-variable rules (`test_lg_000`). |
| `aquarius_dcg.pl` | Replaces SWI's DCG translation with a port of Aquarius's (`test_lg_002`). |
| `aquarius_arith.pl` | `wrap28/2` and `f20/2`, which emulate Aquarius integers and floats (`test_lg_001`). |
| `repro_lg_001.sh` | Patches `test_lg_001`'s random number generator to use `aquarius_arith.pl` and checks all 11 output files. |

## Results

| Configuration | Pass / 196 |
|---|---|
| `swipl`, no prelude | 176 |
| `swipl --traditional`, no prelude | 185 |
| `--traditional` + `prelude.pl` (without the `$` line) | 186 |
| + `dec10_setof.pl` | 187 |
| + `aquarius_dcg.pl`, `$` operator removed | 187 (`lg_002` down to 1 differing line, from 557) |
| `test_lg_001` with `repro_lg_001.sh` | 11/11 files match |

Each emulation layer was checked on the whole suite, and none of them breaks a
test that passed before. With all layers applied, every large test except
`lg_003`, which is only too slow, reproduces its expected output exactly or up
to one printing difference.

### Remaining failures (full configuration)

| Test | Cause | Status |
|---|---|---|
| `sm_030`, `sm_039`, `sm_040` | They test nonstandard Aquarius behaviour: `X is [2]+[[3]]`, `X =.. [3,A]`, `functor(X,3,1)`. SWI raises type errors. | Not portable. Leave out. |
| `sm_152` | `X is 10/2` gives `5.0` in Aquarius (`/` always returns a float) but `5` in SWI. | Arithmetic semantics. |
| `lg_007` | `/` as in `sm_152`. Float printing differs (`2.83421` vs `2.834207764952781`), which fits Aquarius's 20-bit float mantissa. Also uses `op(740,xfy,'\|')`, which SWI does not allow. | Fix by normalising output. |
| `md_016` | `writeq` style only: `=< /2` vs `(=<)/2`. | Fix by normalising output. |
| `lg_001` | Aquarius integer and float arithmetic in a random number generator. | Diagnosed. Passes with `repro_lg_001.sh`. |
| `lg_002` | One line: SWI writes `dynamic$set_access/2`, Aquarius `dynamic $set_access/2`. | Diagnosed. Fix by normalising output. |
| `lg_003` | A BAM simulator. Times out at 60s. With the first input it gives the expected output after 14m40s (7m57s user, 6m39s system). The second input was not run without the time limit. | Passes, but too slow for routine runs. |

## Semantic differences between Aquarius 1.0 and SWI-Prolog

The expected outputs record what the Aquarius interpreter did. Every difference
from SWI found so far falls into one of these groups:

### 1. Dialect and syntax (fixed by `prelude.pl`)

| Aquarius / Quintus | SWI default | Setting |
|---|---|---|
| No `\` escapes in quoted atoms (`'\='` is two characters) | `\` starts an escape, so `'\='` is a syntax error | `character_escapes=false` |
| `` ` `` is an ordinary symbol character (Chat-80 uses it as an operator) | `` `...` `` is a code-list literal | `back_quotes=symbol_char` |
| `"abc"` is a code list | `"abc"` is a string object | `double_quotes=codes` (also set by `--traditional`) |
| `as` and `$` are not operators | `op(…, xfx, as)` (tabling), `op(1, fx, $)` | `op(0, …)` |
| `option/1`, `notoption/1`, `entry/1` are compiler directives | Unknown procedures | Defined as no-ops |

### 2. Library semantics (fixed by porting Aquarius library code)

- **`setof/3` and `bagof/3` free variables** (`sets.cpp`). Aquarius walks the
  whole goal term. A `V^G` subterm anywhere binds `V`, and `\+ G` and the
  templates of nested `findall`/`bagof`/`setof` contribute no free variables.
  ISO and SWI only honour a leading `V^Goal`. Fixed by `dec10_setof.pl`; see
  `test_lg_000`.
- **DCG translation** (`grammar.cpp`). Aquarius turns body terminals into
  `'C'/3` calls, while SWI folds them into head unification. The clauses are
  equivalent but differ under `expand_term/2` and when compiled. Fixed by
  `aquarius_dcg.pl`; see `test_lg_002`.

### 3. Machine arithmetic (not emulated in general)

Aquarius stores every number as an immediate 32-bit word with a type tag
(`include/tags.h`). There are no bignums and no boxed doubles.

| | Aquarius 1.0 | SWI-Prolog |
|---|---|---|
| Integer width | **Fixed: 28-bit signed** (4-bit tag), −2²⁷ … 2²⁷−1 | Unbounded |
| Integer overflow | **Silent wraparound** | Cannot overflow |
| Float format | IEEE single precision with the low 3 mantissa bits used for the tag: **about 20 mantissa bits**, 6 significant digits | IEEE double, 52 bits |
| `integer(F)` | Truncates toward zero | Rounds to nearest |
| `X is 10/2` | `5.0` (`/` always returns a float) | `5` |
| Float printing | About 6 significant digits (`2.83421`) | Shortest exact representation (`2.834207764952781`) |

The compiler option `arithmetic_error_check` (on by default) adds overflow
checks to inline arithmetic. The test driver turns it off
(`check_engine.cpp`), and the expected outputs show silent wraparound.
`library/notes/integer_overflow` describes the same effect.

`repro_lg_001.sh` emulates this model only in the two expressions of
`test_lg_001`'s random number generator, using `aquarius_arith.pl`:

```prolog
% original
NewSeed is (Seed*601+66390) mod 314159,
I is Low+integer((High-Low)/314159.0*NewSeed+0.5), !.
% patched
P0 is Seed*601+66390, wrap28(P0, P1), NewSeed is P1 rem 314159,
D0 is High-Low, wrap28(D0, Dw),
A0 is Dw/314159.0, f20(A0, A), B0 is A*NewSeed, f20(B0, B),
C0 is B+0.5, f20(C0, C), I is Low+truncate(C), !.
```

`rem` matches C's sign rule for remainders. To emulate this arithmetic in
general, every `is/2` and arithmetic comparison would have to go through
`wrap28/2` and `f20/2`.

### 4. Nonstandard Aquarius behaviour (not portable)

`sm_030`, `sm_039` and `sm_040` rely on `X is [2]+[[3]]` (nested
one-element lists evaluate to their element) and on integers as functor names
(`X =.. [3,A]`, `functor(X,3,1)`). SWI raises type errors.

### 5. Output formatting (fix by normalising output)

- `writeq` of operator atoms: Aquarius writes `=< /2`, SWI `(=<)/2` (`md_016`).
- SWI writes `dynamic$set_access/2` with no space after a prefix operator
  before a `$` atom (`lg_002`).
- Float digits, as above (`lg_007`).

### 6. Performance

`lg_003`, a BAM simulator, takes about 15 minutes in SWI against a 60s limit.

## Diagnosis: `test_lg_000` (Chat-80)

### What the test is

`test_lg_000` is Chat-80 (Pereira and Warren, 1982): a natural-language
question-answering system over a world geography database. `main/0` reads
English questions from stdin until `Bye.`. For each question it:

1. parses the sentence with a DCG-style grammar (`sentence/5`),
2. translates it to logic and simplifies it (`i_sentence`, `clausify`, `simplify`),
3. reorders the goals for efficiency (`qplan`), and
4. evaluates the resulting query (`answer/1`) and prints the answer.

The input has 23 questions, e.g. "Which countries have a population
exceeding 10 million?" and "What is the average area of the countries in
each continent?". It is a good stress test for parsing, operators
(`op(450,xfy,:)`, `` op(300,fx,`) ``, `op(359,xf,ject)`, …), deep
backtracking, and `setof/3`.

### Symptom

After the dialect fixes in `prelude.pl`, 17 of 23 answers matched. The six
that did not are questions 14, 17, 18, 20, 21 and 22. Each one returned
part of the expected answer:

```
expected: [africa,233--ksqmiles], [america,496--ksqmiles], ... and [europe,58--ksqmiles].
SWI:      [europe,58--ksqmiles].
expected: afghanistan, algeria, argentina, ... and zaire.
SWI:      venezuela.
```

### Cause

Chat-80 evaluates a query `answer(X) :- E` like this:

```prolog
seto(X,E,S) :- setof(X,satisfy(E),S), !.
```

For "Which countries have a population exceeding 10 million?" the planned query is

```prolog
answer([C]) :- P^(country(C), {population(C,P), {exceeds(P,10--million)}})
```

so the call is `setof(C, satisfy(P^(...)), S)`. The `^` that makes `P`
existential is *inside* the `satisfy(...)` term, not at the top of the goal.

- **ISO / SWI:** only a leading `V^Goal` counts as existential. `P` is a free
  variable, so `setof` returns one solution set per distinct population. The
  `!` in `seto/3` keeps the first of these sets, which gives one country.
- **Aquarius** (`library/sources/Prolog/sets.cpp`), like the DEC-10 library
  `setof`: it finds the free variables by walking the whole goal term. Any `V^G` subterm binds
  `V`, and `\+ G` and nested `setof`/`bagof` templates contribute no free
  variables. So `P` counts as bound, there is one solution set, and every
  country is returned.

A minimal reproduction in SWI:

```prolog
p(a,3). p(b,2). p(c,1).
w(_^G) :- call(G).
?- findall(S, setof(X, Y^p(X,Y), S), L).     % L = [[a,b,c]]
?- findall(S, setof(X, w(Y^p(X,Y)), S), L).  % L = [[c],[b],[a]]  (Aquarius: [[a,b,c]])
```

Question 14 ("... in each continent") fails the same way. There the free
variable is the inner solution set `S` in `S^(continent(C), setof(...,S), aggregate(...))`.

### Confirmation

`dec10_setof.pl` redefines `setof/3` and `bagof/3`. Each new version works out
the free variables with the DEC-10 algorithm, then calls the system `setof` or
`bagof` with every other variable quantified explicitly. With it,
`test_lg_000` matches the expected output byte for byte, and the rest of the
suite has no regressions (187/196).

### Relevance to Aquarius

Aquarius uses the same whole-term rule.
`aquarius-1.0/src/library/sources/Prolog/sets.cpp` (`'$ free_vars'/6` and
`'$ process_quantifier'/4`) walks the entire generator. Any `X^G` subterm binds
`X`, `\+ _` contributes nothing, and the templates of nested
`findall`/`bagof`/`setof` are bound. `dec10_setof.pl` follows the same rules,
including `findall`. So for differential testing against Aquarius, SWI should
always be run with `dec10_setof.pl` loaded. Plain SWI `setof`/`bagof` would
report false differences for any program that puts `^` below the top of a
`setof` or `bagof` goal.

## Diagnosis: `test_lg_001` (VLSI-BAM diagnostic generator)

### What the test is

This is a program by Peter Van Roy that generates hardware diagnostics for
register forwarding on the VLSI-BAM processor. `main/0` writes ten assembly
files (`.output.9100`..`.9109`), one for each pair of {load, arith} generating
instruction and {load, arith, store, cmp, branch} using instruction. Each file
holds instruction sequences (generate a value, optional filler instruction,
use the value, accumulate the result) and data blocks. Operands and data come
from a pseudo-random number generator that is reseeded for each file:

```prolog
r_range(Low, I, High) :-
	retract(r_seed(Seed)),
	NewSeed is (Seed*601+66390) mod 314159,
	assert(r_seed(NewSeed)),
	I is Low+integer((High-Low)/314159.0*NewSeed+0.5), !.
```

The output is extremely sensitive to integer and float arithmetic: one wrong
bit changes every later random number.

### Symptom

In SWI, stdout (`test_lg_001.output`) matched but all ten generated files
differed. The first differing lines were `ldi($(wordblock),r2)` vs
`ldi($wordblock,r2)` and `ldi(33934,r7)` vs `ldi(33936,r7)`. Later the expected
files contain negative offsets such as `ldd(r24-2,…)`, from `r_even`. That rule
computes 2× an integer in 0..4, so it can never be negative if arithmetic is
exact. The expected `.9100` also has 123 sequences where SWI produced 181.

### Causes

Each fix below was applied in turn, and the number of files differing was
counted after each:

| Fix | Files differing (of 11) |
|---|---|
| none (dialect prelude only) | 10 |
| remove SWI's `$` prefix operator (`op(1,fx,$)`) | 10 (printing of `$(x)` fixed) |
| + wrap integers to signed 28 bits in `Seed*601+66390` and `High-Low`, and use C remainder | 10 (lengths and structure now match) |
| + `integer/1` truncates instead of rounding | 2 (4 lines, each value off by one) |
| + floats rounded to 20 mantissa bits after each operation | 1 (1 line) |
| + floats rounded to single precision first, then to 20 bits | **0** |

1. **`$` operator.** SWI 7+ defines `$` as a prefix operator, so it writes
   `$(wordblock)` as `$wordblock`. Fixed in `prelude.pl`.
2. **28-bit integers.** Aquarius integers are immediate words with a 4-bit tag
   (`include/tags.h`, `BITS_PER_DENUMERABLE_TAG 4`), which leaves 28 signed
   bits. `Seed*601` reaches about 1.9×10⁸, more than 2²⁷, so it wraps to a
   negative number, and `mod` then gives a negative seed. Separately,
   `r_pos_28` asks for `r_range(0, I, 268435455)`, and 2²⁸−1 is −1 as a 28-bit
   value. That is why the expected data words are always 0 or 1.
   `library/notes/integer_overflow` is a developer note about exactly this
   test. It shows the generator's sequence in Quintus (`2242, 157196, …`) and
   in Aquarius (`-141428, -108908, …`). The 28-bit model reproduces the
   Aquarius column: 285825×601+66390 = 171847215 → −96588241 → rem 314159 =
   −141428.
3. **`integer/1` truncates.** In Aquarius, converting a float to an integer
   truncates toward zero. SWI's `integer/1` rounds to the nearest integer.
4. **20-bit floats.** Aquarius floats are immediate as well, with a 3-bit tag
   (`BITS_PER_FLOAT_TAG 3`). This model reproduces the output: IEEE single
   precision, with the low 3 of its 23 mantissa bits rounded away, leaving 20.
   The model fits all 11 files byte for byte, but it was not checked against
   Aquarius's float boxing code. The exact rounding (single-precision
   round-to-nearest, then round half up at bit 20) was inferred from the
   output. Truncating at bit 20 instead leaves 5 files differing, and rounding
   straight to 20 bits leaves 1.

### Confirmation

`repro_lg_001.sh` rewrites the two arithmetic lines of `r_range/3` to use
`wrap28/2` and `f20/2` from `aquarius_arith.pl` and `truncate` in place of
`integer`. All 11 expected files then match byte for byte.

### Relevance to Aquarius

This test checks Aquarius's machine arithmetic, not portable Prolog. Overflow
is silent and floats are low-precision. For differential testing, programs
whose integers stay within ±2²⁷ and that avoid floats compare cleanly. To
compare anything beyond that, SWI needs this arithmetic model, or a filter
should drop such programs. To handle it in general, every `is/2` and
comparison would need rewriting (for example with `goal_expansion`). That has
not been done; here only the test's generator was patched.

## Diagnosis: `test_lg_002` (PLM compiler)

### What the test is

This is Peter Van Roy's 1987 PLM compiler: it compiles Prolog to
WAM/PLM-style instructions (`get_structure`, `unify_variable`, `call`, …).
`main/0` reads clauses from stdin, passes each through `expand_term/2`, and
prints the compiled code of every procedure. The input is the compiler's own
source, so the test is the compiler compiling itself (15151 lines of output).

### Symptom

557 differing lines. The first difference is in `add_jt/3`, which is
generated from the grammar rule

```prolog
add_jt(jumptable(JLbl,_,JT)) --> [label(JLbl)], linkify(JT).
```

Expected code:

```
	allocate  3 … put_structure  label/1,X3 … call  C/3,3 … execute  linkify/3
```

SWI's code:

```
	get_structure  jumptable/3,X1 … get_list  X2 … get_structure  label/1,X5 … execute  linkify/3
```

### Cause

The compiler calls the host's `expand_term/2`, so the translation of DCG rules
is part of its input.

- **Aquarius** (`library/sources/Prolog/grammar.cpp`) translates a terminal
  list in the body to `'C'/3` calls:
  `add_jt(jumptable(J,_,JT),S0,S) :- 'C'(S0,label(J),S1), linkify(JT,S1,S).`
- **SWI** folds the terminal into head unification:
  `add_jt(jumptable(J,_,JT),[label(J)|S1],S) :- linkify(JT,S1,S).`

Both clauses mean the same thing, but they compile to different code. Every
DCG rule with a terminal in its body is affected.

### Confirmation

`aquarius_dcg.pl` is a port of `grammar.cpp` installed as a `term_expansion/2`
hook. With it, and with the `$` operator removed, the output matches except
for one line:

```
< /*** Non-existent directive dynamic $set_access/2 ***/
> /*** Non-existent directive dynamic$set_access/2 ***/
```

The remaining line comes from SWI's term writer. It omits the space between a
prefix operator and an atom beginning with `$`, and no operator or flag setting
changes this. On the full suite, `aquarius_dcg.pl` causes no regressions.

### Relevance to Aquarius

Any test program that calls `expand_term/2`, or whose behaviour depends on how
its own DCG rules were translated, needs `aquarius_dcg.pl` to match Aquarius.
`'C'/3` calls are also slower than head unification, which matters if test
timings are compared.
