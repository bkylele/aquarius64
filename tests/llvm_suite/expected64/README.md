# Derived 64-bit expected outputs

`tests/llvm_suite/run.sh` uses a file here instead of the original
`aquarius-1.0/src/tests/sources/Output/<name>` with the same name. Every file
here is **derived**, not produced by Aquarius 1.0. Each needs the
developer's review. The originals remain the reference for the 32-bit
configuration. Entries and evidence: `../expected_differences.md`.

| Files | Derived by | Status |
|---|---|---|
| `test_lg_001.output.9100` .. `.9109` | `tests/llvm_suite/derive_lg_001_64.sh tests/llvm_suite/expected64` | Required by the prompt; needs review |
| `test_lg_007.output` | the original with the two `1.75506` lines changed to `1.75507`, the value `tests/llvm_suite/evidence/lg_007_float_print.pl` computes with 64-bit arithmetic: `sed 's/^\(Raw speed-up is: \|Average parallelism for this run: \)1\.75506$/\11.75507/' Output/test_lg_007.output` | **Pending developer approval** |
