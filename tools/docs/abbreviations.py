"""The hover abbreviations, generated from the site's glossary: one list, the glossary's table.

Every glossary row, `| <a id="anchor"></a>term | meaning | ... |`, gives the forms a reader meets
of each of its names (the row's term split at ", ", a trailing "(...)" dropped): the name, its
plural, the name with its first letter's case flipped, and a two-word name's hyphenated spelling.
Each form becomes a Python-Markdown `abbr` definition, `*[form]: hover`, whose hover is the row's
meaning flattened to plain text (links to their text, code marks and emphasis dropped) and cut to
its first sentence, at most `LIMIT` characters. The build's `abbr` reads the written file as its
`glossary` option, through this module's `makeExtension` (zensical.toml names the module in
`abbr`'s place), so `abbr` marks each form on every page, case-sensitively and outside code, with
its hover. The file was appended to every page by `pymdownx.snippets` before (031 B1335), and
the parse of its 380 definitions on each of the client docs' 905 pages, in the build's one Python
thread, took the fastest build from 48 s to 68 s; given as the glossary, it builds in 44 s
(031 GLOSSARY-HOVER-2).

A name holding code is left out (`abbr` matches no code), and so is a form two rows claim (its
hover would name one of two meanings). The site's `abbreviations.toml`, beside this module, names
the glossary, the output, and the names or forms left out on purpose, each with its reason: a
term whose plain-English use outnumbers its glossary sense. A key that names no name or form of
the glossary fails, so the list cannot go stale. Every term left out keeps its glossary link.

Run from the repository's root:

    python -m <module>            writes the abbreviations file from the glossary
    python -m <module> --check    fails, naming the file, when it differs from the glossary's
                                  (the docs check runs it)
    "<module>" = {}               in zensical.toml's [project.markdown_extensions], in abbr's
                                  place: abbr with the written file as its glossary

The twin of this file is the other site's copy (the reconstructor's
`tools/documentation/abbreviations.py`, the client docs' `tools/docs/abbreviations.py`); a change
to one goes to both. Only `abbreviations.toml` differs between them.
"""

from __future__ import annotations

import re
import sys
import tomllib
from dataclasses import dataclass
from pathlib import Path

from markdown.extensions.abbr import AbbrExtension

# The hover's length at most, in characters, before the cut adds an ellipsis.
LIMIT = 150
# A cut shorter than this keeps words up to the limit instead of ending at a clause.
SHORTEST_CLAUSE = 60

# A written definition, `*[form]: hover`, as abbr's block processor reads one.
DEFINITION = re.compile(r"^[*]\[(?P<form>[^\\]*?)\][ ]?:[ ]*(?P<hover>.*)$", re.MULTILINE)
ROW = re.compile(r'^\|\s*<a id="(?P<anchor>[^"]+)"></a>')
CELL_SPLIT = re.compile(r"(?<!\\)\|")
ANCHOR = re.compile(r'<a id="[^"]*"></a>')
LINK = re.compile(r"!?\[(?P<text>(?:[^\[\]]|\[[^\[\]]*\])*)\](?:\([^()\s]*(?:\([^()]*\))?[^()\s]*(?:\s+\"[^\"]*\")?\)|\[[^\]]*\])")
CODE = re.compile(r"`+([^`]*)`+")
EMPHASIS = re.compile(r"(\*{1,2}|(?<!\w)_{1,2})(?=\S)(.+?)(?<=\S)\1")
TAG = re.compile(r"</?[a-zA-Z][^>]*>")
# A sentence ends at a full stop followed by a capital or an opening mark.
SENTENCE_END = re.compile(r"(?<=[.!?])\s+(?=[A-Z(\"'])")
QUALIFIER = re.compile(r"\s*\([^()]*\)$")

HEADER = (
    '[//]: # "Generated from {glossary} by `python -m {module}`; do not edit by hand. '
    'The names left out, with their reasons: {config}."'
)


@dataclass(frozen=True)
class Row:
    """One glossary row: its anchor, the names its term cell lists, and its meaning cell."""

    anchor: str
    names: tuple[str, ...]
    meaning: str


@dataclass(frozen=True)
class Config:
    """The site's `abbreviations.toml`: the glossary, the output, and the names or forms left out."""

    glossary: str
    output: str
    exclude: dict[str, str]


class Stale(Exception):
    """An exclusion that names no name or form of the glossary."""


def rows(glossary: str) -> list[Row]:
    """Every row of every table of the glossary, in page order."""
    found = []
    for line in glossary.splitlines():
        match = ROW.match(line)
        if not match:
            continue
        cells = [cell.strip() for cell in CELL_SPLIT.split(line)]
        term = ANCHOR.sub("", cells[1]).strip()
        names = tuple(name.strip() for name in QUALIFIER.sub("", term).split(", ") if name.strip())
        found.append(Row(anchor=match["anchor"], names=names, meaning=cells[2]))
    return found


def plain(markdown: str) -> str:
    """The Markdown text as plain text: links to their text, code marks, emphasis and tags dropped."""
    text = ANCHOR.sub("", markdown.replace("\\|", "|"))
    # A code span's text stays as written: it is set aside before the tags and marks go.
    spans: list[str] = []
    text = CODE.sub(lambda match: spans.append(match[1]) or f"\0{len(spans) - 1}\0", text)
    previous = None
    while previous != text:
        previous, text = text, LINK.sub(lambda match: match["text"], text)
    text = TAG.sub("", EMPHASIS.sub(lambda match: match[2], text))
    text = re.sub("\0(\\d+)\0", lambda match: spans[int(match[1])], text)
    return " ".join(text.split())


def hover(meaning: str) -> str:
    """The meaning's first sentence as plain text, cut at a clause or a word to `LIMIT` characters."""
    # The glossary's cells end without a full stop, and so does a hover cut at its first one.
    text = SENTENCE_END.split(plain(meaning), maxsplit=1)[0].removesuffix(".")
    if len(text) <= LIMIT:
        return text
    head = text[: LIMIT - 1]
    clause = max(head.rfind(mark) for mark in ("; ", ": ", ", ", " ("))
    cut = head[:clause] if clause >= SHORTEST_CLAUSE else head[: head.rfind(" ")]
    # A cut inside a parenthesis ends before it opened.
    while cut.count("(") > cut.count(")"):
        cut = cut[: cut.rfind("(")]
    return cut.rstrip(" ,;:") + "…"


def keeps_case(name: str) -> bool:
    """Whether the name is spelled one way only: an acronym, a class name, a name with a digit."""
    return any(char.isupper() or char.isdigit() or char == "_" for char in name[1:])


def plural(name: str) -> str | None:
    """The name's plural, or None where its last word takes none: a letter alone, or a word that
    ends in s, a digit, -ed or -ing."""
    last = re.split(r"[ -]", name)[-1]
    if len(last) < 2 or not last[-1].isalpha() or last.endswith(("s", "ed", "ing")):
        return None
    if last.endswith(("x", "sh", "ch")):
        return name + "es"
    if last.endswith("y") and last[-2:-1] not in "aeiou":
        return name[:-1] + "ies"
    return name + "s"


def forms(name: str) -> list[str]:
    """The spellings of the name a reader meets: itself, the other case of its first letter (at a
    sentence's start, or a capitalized row's term in running text), and a two-word name's
    hyphenated spelling, each with its plural."""
    spellings = [name]
    if not keeps_case(name):
        spellings.append((name[0].lower() if name[0].isupper() else name[0].upper()) + name[1:])
    if len(name.split(" ")) == 2 and not keeps_case(name):
        spellings += [spelling.replace(" ", "-") for spelling in spellings]
    found = []
    for spelling in spellings:
        found.append(spelling)
        if (many := plural(spelling)) is not None:
            found.append(many)
    return list(dict.fromkeys(found))


def abbreviations(glossary: str, exclude: dict[str, str]) -> dict[str, str]:
    """Each form of the glossary's names with its hover, in the glossary's order; a name holding
    code, a form two rows claim and the excluded names and forms left out."""
    claims: dict[str, list[str]] = {}
    hovers: dict[str, str] = {}
    names: set[str] = set()
    for row in rows(glossary):
        text = hover(row.meaning)
        for name in row.names:
            names.add(name)
            if "`" in name or name in exclude:
                continue
            for form in forms(name):
                claims.setdefault(form, []).append(row.anchor)
                hovers.setdefault(form, text)
    stale = sorted(key for key in exclude if key not in names and key not in claims)
    if stale:
        raise Stale("abbreviations.toml excludes what the glossary does not name: " + ", ".join(stale))
    return {
        form: hovers[form]
        for form, anchors in claims.items()
        if len(set(anchors)) == 1 and form not in exclude
    }


def render(glossary: str, config: Config, module: str) -> str:
    """The abbreviations file: the generated header, then one `*[form]: hover` line per form."""
    header = HEADER.format(glossary=config.glossary, module=module, config=config_path(module))
    lines = [f"*[{form}]: {text}" for form, text in abbreviations(glossary, config.exclude).items()]
    # A blank line between definitions makes each its own block: one block of them all costs
    # the abbr block processor a copy of the rest of the block per definition, on every page.
    return "\n\n".join([header, *lines]) + "\n"


def config_path(module: str) -> str:
    """The configuration's path from the root, beside this module."""
    return module.rsplit(".", 1)[0].replace(".", "/") + "/abbreviations.toml"


def load_config(root: Path, module: str) -> Config:
    """The site's `abbreviations.toml`."""
    data = tomllib.loads((root / config_path(module)).read_text(encoding="utf-8"))
    return Config(glossary=data["glossary"], output=data["output"], exclude=dict(data.get("exclude", {})))


def definitions(written: str) -> dict[str, str]:
    """The written file's definitions, each form with its hover, in the file's order."""
    return {match["form"].strip(): match["hover"].strip() for match in DEFINITION.finditer(written)}


def extension(root: Path, module: str, **options) -> AbbrExtension:
    """abbr with the site's written file as its glossary: the definitions are read once per
    Markdown instance, never parsed again on each page."""
    config = load_config(root, module)
    glossary = definitions((root / config.output).read_text(encoding="utf-8"))
    return AbbrExtension(**{**options, "glossary": {**glossary, **options.get("glossary", {})}})


def makeExtension(**options) -> AbbrExtension:  # noqa: N802 (Python-Markdown's entry point)
    """The build's abbr, run from the repository's root as the build is."""
    return extension(Path.cwd(), __name__, **options)


def main(argv: list[str], root: Path, module: str) -> int:
    """Writes the abbreviations file, or with `--check` fails when it is stale."""
    if argv not in ([], ["--check"]):
        print(f"usage: python -m {module} [--check]", file=sys.stderr)
        return 2
    config = load_config(root, module)
    try:
        expected = render((root / config.glossary).read_text(encoding="utf-8"), config, module)
    except Stale as error:
        print(f"abbreviations: {error}", file=sys.stderr)
        return 1
    output = root / config.output
    if argv == ["--check"]:
        current = output.read_text(encoding="utf-8") if output.exists() else None
        if current != expected:
            print(
                f"abbreviations: {config.output} is stale against {config.glossary}; "
                f"run `python -m {module}`",
                file=sys.stderr,
            )
            return 1
        print(f"abbreviations: {config.output} matches {config.glossary}")
        return 0
    output.write_bytes(expected.encode("utf-8"))
    print(f"abbreviations: wrote {config.output} ({expected.count('*[')} forms)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:], Path.cwd(), __spec__.name if __spec__ else "abbreviations"))
