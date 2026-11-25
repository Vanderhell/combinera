"""Regenerate the Combinera public API declaration and test index."""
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
    legacy = "pc_" + symbol[len("combinera_") :]
    comments = list(re.finditer(r"/\*.*?\*/", content[: match.start()], re.S))
    description = ""
    if comments:
        block = re.sub(r"^/\*|\*/$", "", comments[-1].group(0), flags=re.S)
        description = " ".join(line.strip().lstrip("*").strip() for line in block.splitlines()).strip()
    hits = set()
    for base in (ROOT / "tests", ROOT / "modules"):
        if base.exists():
            for test in base.rglob("*.c"):
                if "legacy_compat" in test.parts:
                    continue
                text = test.read_text(encoding="utf-8", errors="ignore")
                if re.search(r"\b(?:" + re.escape(symbol) + r"|" + re.escape(legacy) + r")\s*\(", text):
                    hits.add(test.as_posix())
    entries.append((symbol, header.relative_to(ROOT), declaration, description, len(hits)))

if len(entries) != 25:
    raise SystemExit(f"expected 25 callable APIs, found {len(entries)}")
lines = [
    "# Combinera API Reference",
    "",
    "## Scope",
    "",
    "This index lists the installed public function declarations. Signatures and any adjacent header comments come from the current headers. Where the public header does not describe ranges, invalid inputs, output preservation, or aliasing, that contract remains to be documented after implementation/oracle review; it must not be inferred from the function name.",
    "",
    "**Callable public APIs: 25.** All public functions use the `combinera_` namespace.",
    "",
    "## Functions",
    "",
]
for symbol, header, declaration, description, hits in entries:
    lines.extend(
        [
            f"### `{symbol}`",
            "",
            f"- Header: `{header.as_posix()}`",
            f"- Declaration: `{declaration}`",
            "- Header description: " + (description or "No function-specific contract comment is present in the header."),
            f"- Test-source inventory: direct call located in {hits} retained source file(s); this does not establish oracle independence or semantic completeness.",
            "",
        ]
    )
(ROOT / "docs" / "API_REFERENCE.md").write_text("\n".join(lines), encoding="utf-8")
print(f"generated index for {len(entries)} callable APIs")
