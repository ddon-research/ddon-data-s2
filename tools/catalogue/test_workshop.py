"""Synthetic family tests. No client files or game installation required."""

import contextlib
import io
import unittest

from workshop import families


class FamilyTest(unittest.TestCase):
    def setUp(self):
        bases = (10, 20, 30)
        self.pairs = {i + j: i + j + 1 for i in bases for j in range(4)}
        self.items = {
            i + j: {"Category": 1, "Rank": 30, "Price": 40, "IsUseLv": 20, "Grade": j}
            for i in bases
            for j in range(5)
        }
        self.recipes = {k: (100, [(5, 2)], 6, "haig") for k in (10, 20, 21, 30, 31)}

    def infer(self, *, install=True, partial=None, unpriced=None):
        with contextlib.redirect_stdout(io.StringIO()):
            return families(
                self.pairs,
                self.items,
                self.recipes,
                unpriced or {},
                partial or {},
                install,
            )

    def test_withheld_grade_and_whole_item_are_distinct(self):
        report = self.infer(install=False)
        self.assertNotIn(11, self.recipes)
        self.assertEqual(report["candidates"][11]["donors"], [21, 31])
        self.assertEqual(report["validation"]["grade/sibling/medium"]["exact"], 4)
        self.assertEqual(report["validation"]["whole/metadata/low"]["exact"], 5)
        self.infer()
        self.assertEqual(
            self.recipes[11], (100, ((5, 2),), 6, "family-high-sibling-21,31")
        )

    def test_rank_evidence_never_installs_a_single_strict_match(self):
        self.items[30]["Category"] = 2
        for num, support, conflicts in ((2, [31], []), (3, [], [31])):
            with self.subTest(num=num):
                self.recipes[31] = (100, [(5, num)], 6, "fc2")
                guess = self.infer()["candidates"][11]
                self.assertEqual(guess["support"], support)
                self.assertEqual(guess["conflicts"], conflicts)
                self.assertNotIn(11, self.recipes)

    def test_missing_sibling_only_allows_qualified_armor(self):
        del self.recipes[10]
        self.assertEqual(self.infer()["candidates"][11]["confidence"], "low")
        self.assertNotIn(11, self.recipes)
        for item in self.items.values():
            item["Category"] = 4
        self.assertEqual(self.infer()["candidates"][11]["rule"], "armor")
        self.assertIn(11, self.recipes)

    def test_no_inferred_donors(self):
        for source in ("estimated", "peer-9", "family-high-sibling-1,2"):
            with self.subTest(source=source):
                self.recipes[31] = (100, [(5, 2)], 6, source)
                self.assertEqual(self.infer()["candidates"][11]["confidence"], "medium")
                self.assertNotIn(11, self.recipes)

    def test_conflicting_evidence_vetoes_prediction(self):
        for kwargs in (
            {"partial": {11: {None}}},
            {"partial": {11: {90}}},
            {"unpriced": {11: [(5, 3)]}},
        ):
            with self.subTest(kwargs=kwargs):
                self.assertNotIn(11, self.infer(**kwargs)["candidates"])
                self.assertNotIn(11, self.recipes)
        for fee, quantity in ((99, 2), (100, 3)):
            self.recipes[31] = (fee, [(5, quantity)], 6, "fc2")
            self.assertNotIn(11, self.infer()["candidates"])
            self.assertNotIn(11, self.recipes)
