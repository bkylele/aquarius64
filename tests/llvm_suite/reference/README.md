# Appendix C reference

`appendix_c.pl` is extracted from ThesisAppendix.pdf, PDF pages 17-35
(printed pp. 189-207), using the same Courier word-position reconstruction
as the existing Appendix G extractor:

```
nix develop --command python3 tools/extract.py semantics ThesisAppendix.pdf tests/llvm_suite/reference
```

Only layout and the extractor's existing typesetter-to-ASCII substitutions
are applied to that file. `semantics.pl` is the runnable adapted copy, with
the approved signed-arithmetic correction documented in
`docs/source-disagreements.md`. `load.pl` uses the original 1.0 Extended DCG
expander and allows the thesis's own `ground/1` definition under SWI-Prolog.

Run the reference tests:

```
nix develop --command swipl --traditional -q -s tests/llvm_suite/reference/test_reference.pl -g run_tests -t halt
```

The runnable reference also restores TR after failure, following the approved
1.0 correction. `probe_trail.pl` reports the restored trail pointer.
