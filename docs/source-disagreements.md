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

## 4. Negative-count left shift (resolved: follow 1.0)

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

The developer explicitly resolved this conflict: "Let's keep 1.0's
implementation." The translator follows the logical reverse shift, while
ordinary `sra` sign-extends and negative `sra` counts reverse to left shift.
The runnable thesis reference remains unchanged for shifts; native regression
expectations come from the 1.0 lowering, not that reference. This is a narrow
exception to the earlier sign-preservation direction, recorded in the prompt.

Tests cover literal and register operands, destination aliasing either input,
positive/negative/zero counts, wrapping, native untagged words and count
masking at the configured word width. See `numeric-lowering.md` for the
machine-count rule. This resolves the semantic gate, not checkpoint C.

## 5. Constant-numerator integer division (resolved: correct operand order)

Continuing the arithmetic audit exposed a separate operand-order discrepancy.
In `back_end/sources/Prolog/arithmetic.cpp`, MIPS `div(ti,...)`'s first
clause (lines 1424–1434) matches `Source1 = tint^Integer1`, decodes **Source2**
into the destination, and emits `div(DestinationRegister,Integer1)`.
The second clause does the same when the constant is Source2, which is
correct for that case. The general register/register clause emits
`div(DestinationRegister,Temporary1,Temporary2)` in the original order.

This is not just an unfamiliar assembler operand convention:
`i2_to_i3.cpp` lines 94–96 explicitly rewrites `div(X,X,Y)` to `div(X,Y)`.
The MIPS output path writes arguments in order. Thus the constant-numerator
path for `12 // X` generates `X // 12`, whereas moving 12 into a BAM register
first generates `12 // X`. For X=3, these yield 0 and 4 respectively.
Appendix C `arith_operation(div,VA,VB,VC)` also computes `VA//VB`.
The original `div(nt,...)` constant-first clause has the same discrepancy.

The developer approved correcting the operand order rather than preserving
the inconsistency. The translator now implements numerator/divisor in both
literal and register forms. Native tests explicitly compare constant-first,
constant-second and all-register operands, including aliases and signs.
No original source or oracle was edited.
The six integer div sites in the shipped library have no constant numerator,
but this remains relevant to the general translator and later compiler stage.

The accompanying `mod` lowering follows the original MIPS `rem` operation:
the remainder has the dividend's sign, unlike SWI's `mod` in the runnable
thesis adaptation. This 1.0 rule was already established by the regression
suite README's `test_lg_001` reproduction and `library/notes/integer_overflow`.
The new native tests use that established 1.0 oracle; the thesis copy is not
silently changed to match it.

## 6. Portable structure copy result (resolved: follow MIPS)

`library/sources/Assembly/copy.cpp` has a portable BAM branch
(`#if PARISC || VLSI_BAM`) of `'@ continue_copy'/2`, which stage 1 translates
instead of rewriting the MIPS intermediate code. Its structure cases
`'@ copy_str'` and `'@ arg_copy_str'` end with
`sub(ti,r(u1),p(2),r(1))`: R(u1) is the address of the copy's last argument
(a `tstr` pointer plus the arity in words) and p(2) the arity. As a
tagged-integer subtraction (Appendix C `arith/4`, 1.0 `arithmetic.cpp`
`sub(ti,...)`) this decodes both operands and re-tags the result as an
integer, so it does not yield the copied structure.

The MIPS branch, which the shipped library was built against, ends the same
loop with `subu(r(1),t(2),t(1))`: the last argument's address minus the arity
in bytes, i.e. the copy's `tstr` pointer that p(1) holds. The firm-heap copy
in the same portable branch already uses `move(p(1),r(1))`.

`runtime/bam/copy.b` follows MIPS with `move(p(1),r(1))`, a clear fix under
the standing authorization. The original source is unchanged. The linked
`setof/3` tests (`tests/llvm_suite/link.pl`) copy structured terms through
this path.

## 7. Compiler error routine for xor/2 that the library lacks (open, recorded)

With `arithmetic_error_check` (a compiler default), `compiler/sources/Prolog/
conditions.cpp` `error_routine/3` (line 993) makes a type error in
`X is A xor B` jump to `'$ xor_error'/2`. No library source defines it and
`library.x` has no such entry, so in 1.0 such a program could not be linked
either; the regression suite compiles with `notoption(arithmetic_error_check)`
and never reaches it. Our link step reports it as an undefined reference
(`translator/link.pl`) rather than stubbing it. Not changed; the constant
folding test (`aquarius64/folding_test.sh`) uses the suite's options.
