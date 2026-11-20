# Numeric lowering toward C

Integer payloads remain signed and unchecked integer operations wrap when
retagged. The existing integer slice is not yet complete: division,
remainder, shifts and checked arithmetic remain unsupported.

## Immediate floats

The representation header now names the IEEE exponent/fraction widths as
well as the word/tag widths and asserts the host format. The current format
is an IEEE double with three low fraction bits replaced by the float tag,
leaving 49 explicit fraction bits. `aq_box_float`, an internal transparent
LLVM helper, is the single rounding definition used by float constants,
integer conversion and float arithmetic. It removes the tag bits by rounding
to nearest, with ties to even. Signs are preserved, including signed zero.

Source: `manager/sources/Assembly/support.cpp`, `single_to_29`, whose comment
explicitly specifies halfway cases to even and whose MIPS lowering checks
the discarded bits and the least retained bit. The old SWI regression
README's half-up rule was an inferred 32-bit model, not an audit of that
routine. The original source is authoritative here. No 64-bit expected-output
exception or replacement test output has been added.

The translator supports `add/sub/mul/div(tf,...)`, ordered float comparisons
(inequality is unordered-or-not-equal), `i2f`, and `f2i`. Float-to-integer
conversion truncates toward zero, as MIPS `trunc.w.s` does before retagging.
Conversion is guarded against NaN and values outside the native signed-word
range before LLVM `fptosi`; LLVM poison must not escape into BAM state.
The current embedding boundary returns error status 2 for invalid conversion.
That is **not** a completed port of the original fatal SIGFPE diagnostics or
language-level checked arithmetic errors. Floating exception/trap behavior
remains work for full runtime support.

Native tests cover negative conversions, signed fractional division and
truncation, arithmetic/comparisons, halfway-even/halfway-odd rounding on both
signs, rounding above halfway, and invalid conversion. The full native matrix
is compiled at O0/O2 normally and with ASan/UBSan. These are source-derived
1.0 numeric tests, not claimed as matches to the thesis's float model.

## Pending shift decision

See `source-disagreements.md` item 4. Shift instructions remain rejected
until the developer resolves the negative-count logical-versus-arithmetic
right-shift conflict. Checkpoint C is not complete.
