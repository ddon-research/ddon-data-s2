"""The reconstruction's totals on the Home and About pages, generated from the export they describe.

The export's records hold the reconstruction's counts (`recompilation/data/progress.json`) and its
tag and date (`recompilation/data/provenance.json`, `verification`). This module writes them as one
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
    "The reconstruction these pages describe is the reconstructor's `{golden}`, exported on {date} "
    "to [`recompilation/`](/recompilation/). It gives a body to {rendered} of its {defined} method "
    "definitions ({percent}%); {stubs} methods with code are [stubs](reference/glossary.md#stub), "
    "and {not_written} definitions are not written."
)
ROOTS = " Its resource side starts from {roots} resource classes, its *roots*."


class Malformed(Exception):
    """The record lacks a field the paragraph needs."""


@dataclass(frozen=True)
class Totals:
    """The figures the paragraph states, as the export's record gives them."""

    golden: str
    date: str
    rendered: int
    defined: int
    stubs: int
    not_written: int
    # None when the record's `resources` is null: an export from before the reconstructor kept
    # the root classes without a harness run (golden/040-t1487); the sentence is left out.
    roots: int | None

    @property
    def percent(self) -> int:
        """The share of definitions with a body, in whole percent, rounded as the export's
        README rounds it."""
        return round(100 * self.rendered / self.defined)


def totals(record: dict) -> Totals:
    """The paragraph's figures from the export's records (`read`)."""
    try:
        methods = record["progress"]["methods"]
        resources = record["progress"]["resources"]
        return Totals(
            golden=record["verification"]["golden"],
            date=record["verification"]["date"],
            rendered=methods["rendered"],
            defined=methods["defined"],
            stubs=methods["stubs"],
            not_written=methods["not_written"],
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
        golden=figures.golden,
        date=figures.date,
        rendered=f"{figures.rendered:,}",
        defined=f"{figures.defined:,}",
        percent=figures.percent,
        stubs=f"{figures.stubs:,}",
        not_written=f"{figures.not_written:,}",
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
