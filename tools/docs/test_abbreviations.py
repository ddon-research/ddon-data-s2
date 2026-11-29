"""The hover abbreviations' cases, one row per class: the forms and hovers a glossary gives, and
the check against a stale file.

Run from the repository's root:
    uv run --project tools/docs --locked python -m unittest tools.docs.test_abbreviations
"""

import contextlib
import io
import tempfile
import unittest
from pathlib import Path

import markdown

from tools.docs import abbreviations as ab

MODULE = "tools.docs.abbreviations"
GLOSSARY = """# Glossary

| Term | Meaning |
| --- | --- |
| <a id="stub"></a>stub | a refused body: its declaration and `DDON_STUB("Q::f")`. More text |
| <a id="tier"></a>tier | what a body's evidence is: [proven](#proven) or **refused** ([Evidence](../x.md#y)) |
| <a id="dwarf"></a>DWARF | the debugging-information format the ELF carries |
| <a id="round-trip"></a>Round trip | a file loaded and saved again that comes out byte for byte the same |
| <a id="family"></a>family | a class template and its instances |
| <a id="root"></a>root | one of the 291 resource classes |
| <a id="area"></a>Area | one of the 17 regions of the map |
| <a id="area-scene"></a>Area, scene | an `sArea` scene, the application's top-level mode |
| <a id="process-line"></a>`process:` line | the last stderr line of every CLI command |
| <a id="archive"></a>Archive (`.arc`) | a file that holds many resource files |
| <a id="long"></a>long | {long} |
"""
LONG = "a meaning " + "of many words, " * 12 + "and its end"


def generated(exclude=None) -> dict[str, str]:
    return ab.abbreviations(GLOSSARY.replace("{long}", LONG), exclude or {})


class Forms(unittest.TestCase):
    """Each class of glossary row, with the forms it gives and the forms it must not."""

    CASES = [
        ("a plain term", "stub", ["stub", "stubs", "Stub", "Stubs"], ["STUB"]),
        ("a term with links in its meaning", "tier", ["tier", "tiers", "Tier"], []),
        ("an acronym keeps its case", "DWARF", ["DWARF", "DWARFs"], ["dWARF", "dwarf"]),
        (
            "a capitalized two-word term, its plural and hyphenated forms",
            "Round trip",
            ["Round trip", "round trip", "round trips", "Round-trip", "round-trip", "round-trips"],
            [],
        ),
        ("a plural in -ies", "family", ["families", "Families"], ["family" + "s"]),
        ("a qualifier is dropped", "Archive", ["Archive", "archive", "archives"], ["Archive (.arc)"]),
        ("a second name of a row", "scene", ["scene", "scenes", "Scene"], []),
    ]

    def test_forms(self):
        found = generated()
        for name, row, present, absent in self.CASES:
            with self.subTest(name):
                for form in present:
                    self.assertIn(form, found, f"{row}: {form}")
                for form in absent:
                    self.assertNotIn(form, found, f"{row}: {form}")


class LeftOut(unittest.TestCase):
    """The forms the file leaves out: excluded, claimed by two rows, or holding code."""

    CASES = [
        ("an excluded term", {"root": "plain English"}, ["root", "roots", "Root"], ["stub"]),
        ("an excluded form alone", {"Stub": "a heading"}, ["Stub"], ["stub", "Stubs"]),
        ("a form two rows claim", {}, ["Area", "area", "Areas"], ["scene"]),
        ("a term holding code", {}, ["process: line", "`process:` line", "line"], []),
    ]

    def test_left_out(self):
        for name, exclude, absent, present in self.CASES:
            with self.subTest(name):
                found = generated(exclude)
                for form in absent:
                    self.assertNotIn(form, found)
                for form in present:
                    self.assertIn(form, found)

    def test_an_exclusion_the_glossary_does_not_name_fails(self):
        with self.assertRaisesRegex(ab.Stale, "rooot"):
            generated({"rooot": "a typo"})


class Hover(unittest.TestCase):
    """The hover text: the meaning's first sentence, plain, and cut to the limit."""

    CASES = [
        ("the first sentence, code marks dropped", "stub", 'a refused body: its declaration and DDON_STUB("Q::f")'),
        ("links to their text, emphasis dropped", "tier", "what a body's evidence is: proven or refused (Evidence)"),
        ("an acronym's meaning", "DWARF", "the debugging-information format the ELF carries"),
    ]

    def test_hover(self):
        found = generated()
        for name, form, text in self.CASES:
            with self.subTest(name):
                self.assertEqual(found[form], text)

    def test_a_long_meaning_is_cut_at_a_clause(self):
        text = generated()["long"]
        self.assertLessEqual(len(text), ab.LIMIT)
        self.assertTrue(text.endswith("words…"), text)

    def test_a_cut_never_leaves_a_parenthesis_open(self):
        text = ab.hover("a meaning " + "word " * 20 + "(and a parenthesis " + "word " * 30 + ")")
        self.assertNotIn("(", text)


class Check(unittest.TestCase):
    """`--check` against the written file: current, stale, absent."""

    def run_main(self, root: Path, argv: list[str]) -> tuple[int, str]:
        err = io.StringIO()
        with contextlib.redirect_stderr(err), contextlib.redirect_stdout(io.StringIO()):
            code = ab.main(argv, root, MODULE)
        return code, err.getvalue()

    def site(self, directory: str) -> Path:
        root = Path(directory)
        (root / "docs").mkdir()
        (root / "docs/glossary.md").write_text(GLOSSARY, encoding="utf-8")
        config = root / ab.config_path(MODULE)
        config.parent.mkdir(parents=True)
        config.write_text(
            'glossary = "docs/glossary.md"\noutput = "abbreviations.md"\n\n[exclude]\nroot = "plain"\n',
            encoding="utf-8",
        )
        return root

    CASES = [
        ("a current file passes", None, 0),
        ("a stale file fails", "*[stub]: an old hover\n", 1),
        ("an absent file fails", "", 1),
    ]

    def test_check(self):
        for name, edit, code in self.CASES:
            with self.subTest(name), tempfile.TemporaryDirectory() as directory:
                root = self.site(directory)
                self.assertEqual(self.run_main(root, [])[0], 0)
                output = root / "abbreviations.md"
                if edit == "":
                    output.unlink()
                elif edit is not None:
                    output.write_text(edit, encoding="utf-8")
                found, err = self.run_main(root, ["--check"])
                self.assertEqual(found, code, err)
                if code:
                    self.assertIn("abbreviations.md is stale", err)

    def test_the_written_file_names_its_source_and_every_form(self):
        with tempfile.TemporaryDirectory() as directory:
            root = self.site(directory)
            self.run_main(root, [])
            text = (root / "abbreviations.md").read_text(encoding="utf-8")
            self.assertIn("do not edit by hand", text.splitlines()[0])
            self.assertIn("*[stubs]: a refused body", text)
            self.assertNotIn("*[root]", text)


class Build(unittest.TestCase):
    """The build's abbr: the written file as its glossary marks a page's terms, outside code."""

    CASES = [
        ("a term", "A stub here.", '<abbr title="a refused body: its declaration and DDON_STUB(&quot;Q::f&quot;)">stub</abbr>'),
        ("a plural and an acronym", "Stubs in DWARF.", ">Stubs</abbr> in <abbr"),
        ("no hover inside code", "The `stub` call.", "<code>stub</code>"),
        ("an excluded term", "A root.", "<p>A root.</p>"),
        ("a page's own definition joins them", "A WIP.\n\n*[WIP]: work in progress", '<abbr title="work in progress">WIP</abbr>'),
    ]

    def test_build(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Check().site(directory)
            with contextlib.redirect_stdout(io.StringIO()):
                ab.main([], root, MODULE)
            for name, page, html in self.CASES:
                with self.subTest(name):
                    found = markdown.markdown(page, extensions=[ab.extension(root, MODULE)])
                    self.assertIn(html, found)

    def test_the_build_reads_every_written_definition(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Check().site(directory)
            with contextlib.redirect_stdout(io.StringIO()):
                ab.main([], root, MODULE)
            written = (root / "abbreviations.md").read_text(encoding="utf-8")
            self.assertEqual(ab.definitions(written), ab.abbreviations(GLOSSARY, {"root": "plain"}))


if __name__ == "__main__":
    unittest.main()
