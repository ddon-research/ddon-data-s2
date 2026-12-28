"""The export totals' cases, one row per class: the paragraph a record gives, and the check
against a missing, stale or current file.

Run from the repository's root:
    uv run --project tools/docs --locked python -m unittest tools.docs.test_export_totals
"""

import contextlib
import copy
import io
import json
import tempfile
import unittest
from pathlib import Path

from tools.docs import export_totals as et

MODULE = "tools.docs.export_totals"
RECORD = {
    "verification": {"date": "2026-01-02"},
    "progress": {
        "binary": {"functions": 79232},
        "functions": {"proven": 61967, "written": 154, "stub": 16536, "missing": 575},
        "resources": {"roots": 290},
    },
}


def run(root: Path, argv: list[str]) -> int:
    with contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(io.StringIO()):
        return et.main(argv, root, MODULE)


class Paragraph(unittest.TestCase):
    def test_states_every_figure_of_the_record(self):
        text = et.render(et.totals(RECORD), MODULE)
        for figure in ("2026-01-02", "61,967", "79,232", "(78%)", "154", "16,536", "575", "290"):
            with self.subTest(figure=figure):
                self.assertIn(figure, text)

    def test_the_roots_sentence_by_resources(self):
        for name, resources, expected in (
            ("roots", {"roots": 290, "roots_tested": None}, "from 290 resource classes"),
            ("null", None, None),
        ):
            with self.subTest(name):
                record = copy.deepcopy(RECORD)
                record["progress"]["resources"] = resources
                text = et.render(et.totals(record), MODULE)
                if expected is None:
                    self.assertNotIn("*roots*", text)
                    self.assertTrue(text.endswith("are missing.\n"))
                else:
                    self.assertIn(expected, text)

    def test_percent_rounds(self):
        for proven, functions, percent in ((1, 3, 33), (2, 3, 67), (0, 5, 0), (5, 5, 100)):
            with self.subTest(proven=proven, functions=functions):
                record = copy.deepcopy(RECORD)
                record["progress"]["functions"].update(proven=proven)
                record["progress"]["binary"].update(functions=functions)
                self.assertEqual(et.totals(record).percent, percent)

    def test_a_missing_field_is_malformed(self):
        for path in (("verification", "date"), ("progress", "functions"), ("progress", "resources")):
            with self.subTest(path=path):
                record = copy.deepcopy(RECORD)
                del record[path[0]][path[1]]
                with self.assertRaises(et.Malformed):
                    et.totals(record)


class Check(unittest.TestCase):
    def setUp(self):
        self.root = Path(tempfile.mkdtemp())
        (self.root / et.DATA).mkdir(parents=True)
        (self.root / "includes").mkdir()
        self.write(RECORD["progress"], {"verification": RECORD["verification"]})

    def write(self, progress: dict, provenance: dict) -> None:
        for name, record in ((et.PROGRESS, progress), (et.PROVENANCE, provenance)):
            (self.root / name).write_text(json.dumps(record), encoding="utf-8")

    def test_the_check(self):
        cases = (
            ("missing", None, 1),
            ("stale", "written by hand\n", 1),
            ("current", et.render(et.totals(RECORD), MODULE), 0),
        )
        for name, written, code in cases:
            with self.subTest(name):
                output = self.root / et.OUTPUT
                output.unlink(missing_ok=True)
                if written is not None:
                    output.write_text(written, encoding="utf-8")
                self.assertEqual(run(self.root, ["--check"]), code)

    def test_write_then_check_passes(self):
        self.assertEqual(run(self.root, []), 0)
        self.assertEqual(run(self.root, ["--check"]), 0)

    def test_a_malformed_record_fails(self):
        for name, progress, provenance in (
            ("no counts", {}, {"verification": RECORD["verification"]}),
            ("not verified", RECORD["progress"], {}),
        ):
            with self.subTest(name):
                self.write(progress, provenance)
                self.assertEqual(run(self.root, ["--check"]), 1)


if __name__ == "__main__":
    unittest.main()
