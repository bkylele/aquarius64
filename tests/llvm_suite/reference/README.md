# Appendix C reference

`appendix_c.pl` is extracted from ThesisAppendix.pdf, PDF pages 17-35
(printed pp. 189-207), using the same Courier word-position reconstruction
as the existing Appendix G extractor:

```
nix develop --command python3 tools/extract.py semantics ThesisAppendix.pdf tests/llvm_suite/reference
```

Only layout and the extractor's existing typesetter-to-ASCII substitutions
are applied. This is not yet a runnable SWI-Prolog interpreter: it needs
the Extended DCG expander and compatibility setup. No semantic correction
has been applied. See `docs/source-disagreements.md` before adapting it.
