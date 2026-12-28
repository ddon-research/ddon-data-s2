"""The reconstruction's totals on the Home and About pages, generated from the export they describe.

The export's records hold the reconstruction's counts (`recompilation/data/progress.json`, the
states that `recompilation/data/functions.tsv` gives each function) and its date
(`recompilation/data/provenance.json`, `verification`). This module writes them as one
paragraph,
`includes/export-totals.md`, which the Home and About pages include through `pymdownx.snippets`
(`--8<-- "export-totals.md"`), so no page carries a total by hand. The paragraph names a date, so
only the pages that may carry one include it (`validate_internals.py`'s `DATED`).

Run from the repository's root:

    python -m <module>            writes the paragraph from the export's record
    python -m <module> --check    fails, naming the file, when it differs from what the record
                                  gives (the docs check runs it), so a new export cannot leave
                                  the pages' totals stale
"""

from __future__ import annotations

import json
import sys
from dataclasses import dataclass
from pathlib import Path

DATA = "recompilation/data"
PROGRESS = f"{DATA}/progress.json"
PROVENANCE = f"{DATA}/provenance.json"
OUTPUT = "includes/export-totals.md"

HEADER = '[//]: # "Generated from {record} by `python -m {module}`; do not edit by hand."'
TEXT = (
    "The reconstruction these pages describe was exported on {date} to "
    "[`recompilation/`](/recompilation/). The game's debug information describes {functions} "
    "functions with machine code. {proven} of them ({percent}%) have a "
    "[body](reference/glossary.md#body) proven equivalent to that code, {written} a body that is "
    "not proven, {stubs} are [stubs](reference/glossary.md#stub), and {missing} are missing."
)
ROOTS = " Its resource side starts from {roots} resource classes, its *roots*."


class Malformed(Exception):
    """The record lacks a field the paragraph needs."""


@dataclass(frozen=True)
class Totals:
    """The figures the paragraph states, as the export's record gives them."""

    date: str
    functions: int
    proven: int
    written: int
    stubs: int
    missing: int
    # None when the record's `resources` is null: an export from before the reconstructor kept
    # the root classes without a harness run (golden/040-t1487); the sentence is left out.
    roots: int | None

    @property
    def percent(self) -> int:
        """The share of functions with a proven body, in whole percent."""
        return round(100 * self.proven / self.functions)


def totals(record: dict) -> Totals:
    """The paragraph's figures from the export's records (`read`)."""
    try:
        states = record["progress"]["functions"]
        resources = record["progress"]["resources"]
        return Totals(
            date=record["verification"]["date"],
            functions=record["progress"]["binary"]["functions"],
            proven=states["proven"],
            written=states["written"],
            stubs=states["stub"],
            missing=states["missing"],
            roots=None if resources is None else resources["roots"],
        )
    except (KeyError, TypeError) as error:
        raise Malformed(f"{DATA} lacks {error}") from error


def read(root: Path) -> dict:
    """The two records as one: the counts and the run they were taken from."""
    progress = json.loads((root / PROGRESS).read_text(encoding="utf-8"))
    provenance = json.loads((root / PROVENANCE).read_text(encoding="utf-8"))
    return {"progress": progress, "verification": provenance.get("verification")}


def render(figures: Totals, module: str) -> str:
    """The included file: the generated header, then the paragraph."""
    text = TEXT.format(
        date=figures.date,
        functions=f"{figures.functions:,}",
        proven=f"{figures.proven:,}",
        percent=figures.percent,
        written=f"{figures.written:,}",
        stubs=f"{figures.stubs:,}",
        missing=f"{figures.missing:,}",
    )
    if figures.roots is not None:
        text += ROOTS.format(roots=f"{figures.roots:,}")
    return HEADER.format(record=DATA, module=module) + "\n\n" + text + "\n"


def main(argv: list[str], root: Path, module: str) -> int:
    """Writes the paragraph, or with `--check` fails when the written one is stale."""
    if argv not in ([], ["--check"]):
        print(f"usage: python -m {module} [--check]", file=sys.stderr)
        return 2
    try:
        expected = render(totals(read(root)), module)
    except (OSError, ValueError, Malformed) as error:
        print(f"export totals: {error}", file=sys.stderr)
        return 1
    output = root / OUTPUT
    if argv == ["--check"]:
        current = output.read_text(encoding="utf-8") if output.exists() else None
        if current != expected:
            print(f"export totals: {OUTPUT} is stale against {DATA}; run `python -m {module}`", file=sys.stderr)
            return 1
        print(f"export totals: {OUTPUT} matches {DATA}")
        return 0
    output.write_bytes(expected.encode("utf-8"))
    print(f"export totals: wrote {OUTPUT}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:], Path.cwd(), __spec__.name if __spec__ else "export_totals"))
