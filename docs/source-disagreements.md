# Ground-truth disagreements

## 1. Negative operands in Appendix C arithmetic (resolved)

Thesis Appendix C, printed p. 200, `arith/4`, calls
`extract_value/2` on both operands before `arith_operation/4`. Printed p. 204
defines `extract_value(N, M) :- int(N), N<0, !, M is -N.` Thus
`add(-3,1,r(0))` computes 4. The same conversion appears in conditional
`jump/4` (p. 195). This is a source-level derivation; the complete extracted
interpreter has not yet been made runnable or tested.

Aquarius 1.0 `back_end/sources/Prolog/arithmetic.cpp`, MIPS `add/4`
(lines 290-319), adds tagged integer operands with `addu`, subtracting one
integer tag. `include/tags.h`, `tagged_integer` (line 86), encodes a signed
integer by shifting it and adding TINT; it does not take its absolute value.
For inputs -3 and 1, the resulting tagged integer therefore represents -2.

The developer resolved this on 2026-11-19: "Arithmetic should preserve the
signs." The extracted listing remains unchanged. The runnable copy
`tests/llvm_suite/reference/semantics.pl` preserves signed operands in
`arith/4` and `instr(jump/4)`. The original absolute-value helper is retained
for tag/value decomposition, where the thesis's tneg representation needs it.
The reference tests verify negative addition, subtraction, multiplication,
division, arithmetic shift and conditional comparison, as well as the
unchanged tag/value decomposition.

## 2. Failure does not restore the trail pointer in Appendix C (resolved)

Appendix C p. 195, `instr(fail)`, reads the choicepoint's saved trail index,
then calls `detrail_rtn/2`. On p. 202 that helper resets the trailed heap cells
but never writes `r(tr)`. Its recursive index is a local Prolog argument.
Neither retry nor final `choice` updates the trail pointer either.

Aquarius 1.0 `manager/sources/Assembly/support.cpp`, MIPS `procedure(fail)`
(lines 1388-1410), loads the saved trail pointer and decrements `tr` itself
by one word (two with BDA) while restoring cells, until it equals the saved value.
`back_end/sources/Prolog/conditional.cpp`, MIPS `fail` (2164), jumps here.

Reproduction with the runnable extracted interpreter:

```
nix develop --command swipl --traditional -q -s tests/llvm_suite/reference/probe_trail.pl -g probe -t halt
```

The program allocates one variable, creates a choicepoint at trail index 0,
trails and binds the variable, then fails and takes the final alternative.
Before the correction it reported `trail_pointer_after_fail=1; saved_trail_pointer=0`.
The 1.0 failure routine leaves TR at the saved index (0 in this model).
This affects later trailing and repeated backtracking, independently of
the approved signed-arithmetic correction.

The developer approved restoring the saved trail pointer on 2026-11-19.
After detrailing, the runnable reference now stores `OldTR` in `r(tr)`.
Tests check cell and pointer restoration, repeated failures reusing a trail
slot, and restoration to a nonzero mark without undoing older bindings.
The diagnostic now reports TR=0. The verbatim extraction remains unchanged.

Standing developer direction: prefer the 1.0 solution when it is clearly
a fix. Document these corrections and test them without asking again.

## 3. Unification operand registers and atomic assignment

Appendix C `instr(unify/5)` reads both operands and updates heap/trail state
without replacing an operand register. In 1.0 `unification.cpp`, MIPS
`unify(nonvar,var,...)`, the final `move(Source2Register,Source1Register)`
also replaces the variable operand register with the nonvariable value
(the source comment dates the fix 1/12/93). The LLVM implementation now
preserves this observable 1.0 behavior. It applies only to explicit register
operands: original permanent/memory operands load into temporary registers.
`unify_updates_register` checks the resulting tag without dereferencing.

The thesis `unify_atomic` calls its general unifier, including conditional
trailing. The 1.0 MIPS primitive instead writes through a variable operand
without reading that cell or trailing; otherwise it compares atomic words.
The shipped compiler output explicitly splits out conditional trailing:
`'$ =.._args'/3`, `'$ c_strings_to_prolog_names'/2` and
`'$ chars_to_number_2'/4` test for a variable and execute `trail` before
`unify_atomic`. Thus adding the thesis's implicit trail would duplicate
the 1.0 compiler's work; this is a dialect boundary, not permission to
remove the surrounding trail instructions.
The new lowering follows that explicit primitive, not the general C unifier.
Tests cover an uninitialized destination, equality and mismatch. The runnable
Appendix C model remains a thesis reference for these instructions; these
new 1.0 cases are checked against the original lowering, not claimed as
Appendix C differential matches. No original source or oracle was changed.

## 4. Negative-count left shift (awaiting developer decision)

The signed runnable Appendix C `arith_operation(sll,VA,VB,VC)` computes
`VC is VA<<VB`. With the developer-approved sign-preserving operand decoding,
`sll(-1,-5)` evaluates to -1: a negative count reverses direction using an
arithmetic right shift. Reproduced with:

```
nix develop -c swipl --traditional -q -s tests/llvm_suite/reference/load.pl -g "bam_reference:run([procedure(test/0),move(-1,r(0)),sll(r(0),-5,r(0)),return],Rs),bam_reference:get(Rs,r(0),V),writeln(V)" -t halt
```

The 1.0 `back_end/sources/Prolog/arithmetic.cpp`, MIPS `sll(ti,...)`
(lines 2091–2155), explicitly negates a negative count and emits `srl`,
not `sra`, on the decoded signed native word. For -1 and count -5 this
produces 134217727 on its original 32-bit word. Applying the same lowering
to the selected 64-bit word produces 576460752303423487 (`2^59-1`), which
fits the 60-bit integer payload. It does not produce -1.

This appears intentional (the SPARC path also uses `srl`), not an obvious
1.0 bug fix. The standing permission to prefer clear fixes does not settle
it, and the earlier request to preserve arithmetic signs makes choosing
silently inappropriate. No shift lowering or reference change has been made.
Decision requested: preserve the signed-reference result, or follow the
1.0 logical reverse-shift behavior? This blocks claiming full checkpoint C;
do not narrow C or start stage 2 to bypass it.
