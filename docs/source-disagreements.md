# Ground-truth disagreements

## 1. Negative operands in Appendix C arithmetic (awaiting direction)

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

The prompt says to follow 1.0 behavior, but also explicitly says to stop and
ask when ground-truth sources disagree in a way that changes behavior.
No semantic repair has been made. Proposed resolution for review: preserve
the extracted Appendix C listing verbatim, and adapt arithmetic operand
decoding (and conditional numeric comparisons) in a separately documented
runnable reference to preserve the integer sign. Keep the absolute-value
helper for tag/value decomposition where the thesis's tneg representation
requires it. Add focused tests showing both the original discrepancy and
the 1.0-compatible behavior; do not weaken LLVM differential tests.
