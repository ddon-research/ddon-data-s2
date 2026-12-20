"""Synthetic family tests. No client files or game installation required."""

import contextlib
import io
import tomllib
import unittest

from workshop import families, furniture, sword_lines


class SwordTest(unittest.TestCase):
    def test_sword_identity_and_order(self):
        item = {"ItemCategory": 3, "Category": 1, "Grade": 0, "Rank": 2, "Price": 50}
        mat = {"ItemCategory": 2, "Category": 4, "Rank": 1, "Price": 10}
        catalog = {1: item, 2: mat, 3: mat, 62: item}
        mats = [
            {"ItemID": i, "Num": i, "SortNo": 4 - i, "unk_bool": False} for i in [2, 3]
        ]
        row = {
            "ItemID": 1,
            "RecipeID": 7,
            "Time": 21,
            "Num": 1,
            "Cost": 4,
            "Exp": 9,
            "NeedRank": 1,
            "NpcAct": 1,
            "IsHide": False,
            "CraftMaterialList": {"count": 2, "entries": mats},
        }
        rows = [
            row,
            dict(row, ItemID=62, RecipeID=221),
            dict(row, ItemID=99, RecipeID=8),
        ]
        packet = {
            "Error": 0,
            "Category": 1,
            "RecipeList": {"count": 3, "entries": rows},
        }
        output = tomllib.loads("\n".join(sword_lines(packet, catalog, catalog)))[
            "craft_recipe"
        ]
        self.assertEqual(list(output), ["7"])
        self.assertEqual(
            output["7"]["materials"], [{"item": 3, "num": 3}, {"item": 2, "num": 2}]
        )
        for late in [
            catalog | {1: dict(item, Rank=3)},
            {1: item},
            catalog | {2: dict(mat, Category=5)},
        ]:
            with self.subTest(late=late), self.assertRaises(ValueError):
                list(sword_lines(packet, catalog, late))


class FurnitureTest(unittest.TestCase):
    def test_light_meal_set_preserves_quantities_in_march_display_order(self):
        pages = {
            "クラフト/特殊/家具": "<tr><td>食事</td><td>8</td><td>10000</td><td>00:30:00</td>"
            "<td>サラダ×2 肉×2 茸×2 銀×2</td></tr>",
            "アチーブメント/家具レシピ": "<tr><td>食事</td><td>達成</td><td>条件</td></tr>",
        }
        result = furniture(
            pages,
            {13245: {"LayoutId": 19, "OmId": 502949}},
            {"達成": 2308},
            {13245: "食事", 13366: "レシピ:食事"},
            {13245: {"ItemCategory": 6}, 13366: {"ItemCategory": 7}},
            {"サラダ": [9414], "肉": [9416], "茸": [9415], "銀": [7857]},
        )
        self.assertEqual(result[13245][3], ((7857, 2), (9414, 2), (9415, 2), (9416, 2)))

    def test_require_complete_unambiguous_materials_and_unlock(self):
        for text, ids, goal, accepted in (
            ("木 ×2<br>水 ×1", [3], 90, True),
            ("木 ×2 未知 ×1", [3], 90, False),
            ("木 ×0", [3], 90, False),
            ("木 ×2", [3, 5], 90, False),
            ("木 ×2", [3], None, False),
        ):
            with self.subTest(text=text, ids=ids, goal=goal):
                pages = {
                    "クラフト/特殊/家具": f"<tr><td>机</td><td>8</td><td>100</td><td>24:00:00</td><td>{text}</td></tr>",
                    "アチーブメント/家具レシピ": "<tr><td>机</td><td>達成</td><td>条件</td></tr>",
                }
                result = furniture(
                    pages,
                    {1: {"LayoutId": 2, "OmId": 10}},
                    {"達成": goal},
                    {1: "机", 2: "レシピ:机"},
                    {1: {"ItemCategory": 6}, 2: {"ItemCategory": 7}},
                    {"木": ids, "水": [4]},
                )
                self.assertEqual(
                    result,
                    {1: (8, 100, 86400, ((3, 2), (4, 1)), 90, 2, 2, 10)}
                    if accepted
                    else {},
                )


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
