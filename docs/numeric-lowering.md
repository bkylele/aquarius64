# Numeric lowering toward C

Integer payloads remain signed and unchecked integer operations wrap when
retagged. The existing integer slice is not yet complete: division,
remainder and checked arithmetic remain unsupported.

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

## Shifts: approved 1.0 semantics

`sll(ti/nt,...)` and `sra(ti/nt,...)` follow MIPS `arithmetic.cpp`.
Signed counts choose direction before taking their magnitude:

- `sll` with a nonnegative count shifts left; a negative count shifts right
  logically (zero filling), even for a negative input.
- `sra` with a nonnegative count shifts right arithmetically (sign extending);
  a negative count shifts left.

The developer explicitly approved this 1.0 behavior over the signed thesis
reference. Thus `sll(-1,-5)` yields `2^59-1` with the current representation,
while `sra(-1,5)` yields -1. Tagged operands are decoded with sign extension;
untagged operations use the complete word. Tagged results wrap on retagging.

Count magnitude is masked with `AQ_WORD_BITS-1`, modeling the MIPS
variable-count operation at the selected word width. The original instruction
uses the low five bits of the count ([MIPS instruction manual, SLLV/SRAV/SRLV](https://s3-eu-west-1.amazonaws.com/downloads-mips/documents/MD00086-2B-MIPS32BIS-AFP-05.04.pdf));
the widened operation uses six. Literal counts use the same rule here rather
than depending on an assembler's handling of out-of-range immediate counts.
This is the explicit native-width adaptation, not a claim that all historical
assemblers accepted such immediates. Negation uses wrapping word subtraction,
so even the most negative untagged count is safe. Every LLVM shift receives
a count below the word width, avoiding poison at O0 and O2.

The native cases check both destination aliases, literal/register inputs,
direction/sign combinations, zero, full-width and oversized counts, and the
most negative count. They are 1.0-derived tests, not thesis differential tests.
Checkpoint C is not complete.
