"""Regenerate the Combinera public API declaration index."""
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
entries = []
for header in sorted((ROOT / "include" / "combinera").glob("*.h")):
    content = header.read_text(encoding="utf-8")
    match = re.search(
        r"(?m)^\s*([^\n;]+?\bcombinera_[A-Za-z0-9_]+\s*\([^;]*\);)",
        content,
        re.S,
    )
    if not match:
        continue
    declaration = " ".join(match.group(1).split())
    symbol = re.search(r"\b(combinera_[A-Za-z0-9_]+)\s*\(", declaration).group(1)
    comments = list(re.finditer(r"/\*.*?\*/", content[: match.start()], re.S))
    description = ""
    if comments:
        block = re.sub(r"^/\*|\*/$", "", comments[-1].group(0), flags=re.S)
        description = " ".join(line.strip().lstrip("*").strip() for line in block.splitlines()).strip()
    entries.append((symbol, header.relative_to(ROOT), declaration, description))

if len(entries) != 25:
    raise SystemExit(f"expected 25 callable APIs, found {len(entries)}")
lines = [
    "# Combinera API Reference",
    "",
    "## Scope",
    "",
    "This index lists the installed public function declarations. Signatures and adjacent comments are sourced from the public headers.",
    "",
    "**Callable public APIs: 25.** All public functions use the `combinera_` namespace.",
    "",
    "## Functions",
    "",
]
for symbol, header, declaration, description in entries:
    lines.extend(
        [
            f"### `{symbol}`",
            "",
            f"- Header: `{header.as_posix()}`",
            f"- Declaration: `{declaration}`",
            "- Header description: " + (description or "Refer to the public header for the function declaration and parameter types."),
            "",
        ]
    )
(ROOT / "docs" / "API_REFERENCE.md").write_text("\n".join(lines), encoding="utf-8")
print(f"generated index for {len(entries)} callable APIs")
