"""The pages speak in the reader's terms: no trace of how the reconstruction project organizes its work.

The docs are for readers of the game's data, so a page, a diagram source and the README never name
the project's work packages (FEATURES-0), backlog items (B1176), its private spec paths
(specs/031-…/research/…) or scripts (`x.py`), or a reconstruction bundle's directory
(output_<date>_…); and a date appears only on the Home and About pages, which say once which
reconstruction the numbers come from. Each hit is printed with its fix.

The allowlists below take the standard names the package-id pattern also matches, and the files a
running rewrite still holds, each with its reason.

Run: uv run --project tools/docs --locked python tools/docs/validate_internals.py
"""

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
DOCS = ROOT / "docs"
FIX = "say it in the reader's terms, or mark the section *This section is under construction.*"

PATTERNS = [
    ("a spec path", re.compile(r"specs/0\d\d")),
    ("a research path", re.compile(r"research/(?:scripts|briefs)/")),
    ("a bundle directory", re.compile(r"output_20\d\d-")),
    ("a backlog id", re.compile(r"\bB\d{3,4}\b")),
    ("a package id", re.compile(r"\bplan-[A-Z]|\b[A-Z][A-Z0-9]{2,}(?:-[A-Z0-9]+)*-\d+\b")),
    ("a script name", re.compile(r"\b[\w-]+\.(?:py|rs)\b")),
    ("a date", re.compile(r"\b20\d\d-\d\d-\d\d\b")),
]

# Standard names the package-id pattern also matches.
ALLOWED_TOKENS = {
    "CRC-32": "the checksum's standard name",
    "UTF-8": "the text encoding's standard name",
    "UTF-16": "the text encoding's standard name",
    "SHA-1": "the hash's standard name",
    "SHA-256": "the hash's standard name",
}
ALLOWED_PREFIXES = {
    "ISO-": "an ISO standard's number (ISO-8601, ISO-8859-1)",
}

# Pages that may carry a date: they say once which reconstruction the numbers come from.
DATED = {
    "docs/index.md": "Home names the reconstruction the numbers come from",
    "docs/about.md": "About gives the reconstruction's sources and their date",
    "readme.adoc": "the README points to Home for the numbers and may give the same date",
}

# Files a running rewrite still holds; each entry goes when that rewrite lands.
PENDING = {
    "docs/explanation/": "the explanation pages' style rewrite removes these mentions",
    "docs/reference/data-classes/": "the data-model pages' generator rewrite removes these mentions",
    "docs/reference/resource-classes/stage-and-map/rLayout.md": "its Data model section names the decoder's "
    "private path; the data-model rewrite removes it",
}


def sources():
    yield ROOT / "readme.adoc"
    for suffix in ("*.md", "*.mmd", "*.drawio"):
        yield from DOCS.rglob(suffix)


def allowed(name, token):
    if name == "a package id":
        return token in ALLOWED_TOKENS or token.startswith(tuple(ALLOWED_PREFIXES))
    return False


def findings(path, text):
    rel = path.relative_to(ROOT).as_posix()
    if rel.startswith(tuple(PENDING)):
        return []
    found = []
    for number, line in enumerate(text.splitlines(), 1):
        for name, pattern in PATTERNS:
            if name == "a date" and rel in DATED:
                continue
            for match in pattern.finditer(line):
                if not allowed(name, match.group(0)):
                    found.append(f"{rel}:{number}: {name}, `{match.group(0)}`: {FIX}")
    return found


def main():
    found = []
    for path in sorted(sources()):
        if path.is_file():
            found.extend(findings(path, path.read_text(encoding="utf-8")))
    for line in found:
        print(line, file=sys.stderr)
    if found:
        print(f"validate_internals: {len(found)} project-internal mention(s) in the docs", file=sys.stderr)
        return 1
    print("validate_internals: no project-internal mention in the docs")
    return 0


if __name__ == "__main__":
    sys.exit(main())
