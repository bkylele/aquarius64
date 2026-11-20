# BAM to LLVM progress

## Initialization (2026-11-19)

Read BAM_LLVM_PROMPT.md, tests/aquarius_suite/README.md and FURTHER_WORK.md.
There was no existing Git repository or progress report. Initialized Git.
The original sources are immutable; the checksum check compares file membership
as well as contents. Removed the thesis compiler package/check from the flake
and added the LLVM toolchain and Ghostscript to the development shell.

No checkpoints have been reached. Next: extract Appendix C using the word
position reconstruction in tools/extract.py, make it runnable under SWI,
and build instruction-level differential checks for checkpoint A. Stop at
checkpoints B and D as requested. No out-of-scope work is authorized.
