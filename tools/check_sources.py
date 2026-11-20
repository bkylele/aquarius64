"""Verify membership and SHA-256 contents of the immutable 1.0 sources."""
import hashlib
from pathlib import Path
import sys

root = Path(__file__).resolve().parent.parent
expected = {}
for line in (root / "checksums/aquarius-1.0-src.sha256").read_text().splitlines():
    digest, name = line.split("  ", 1)
    expected[name] = digest
actual = {
    str(path.relative_to(root)): hashlib.sha256(path.read_bytes()).hexdigest()
    for path in (root / "aquarius-1.0/src").rglob("*") if path.is_file()
}
errors = []
for name in sorted(expected.keys() - actual.keys()):
    errors.append(f"removed: {name}")
for name in sorted(actual.keys() - expected.keys()):
    errors.append(f"added: {name}")
for name in sorted(expected.keys() & actual.keys()):
    if expected[name] != actual[name]:
        errors.append(f"changed: {name}")
if errors:
    print("\n".join(errors), file=sys.stderr)
    sys.exit(1)
print(f"Verified {len(expected)} immutable Aquarius source files")
