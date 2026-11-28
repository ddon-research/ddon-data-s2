# Shop goods tables

The seven `rShopGoods` tables of the client dump (build 02030004), every record, from [ddon-extractor](../glossary.md#ddon-extractor)'s JSON, joined to the item catalogue (`itemlist.ipa`) by item id. The columns are the extractor's names: `Category` is `cShopGoods::mCategory` (a `CATEGORY_TYPE`), `GoldType` `mGoldType`, `Id` `mID`. Why the client of build 02020005 builds its shops from the server's list instead: [the shops page](../../explanation/features/shops.md#the-goods-files).


| File | Records | Category (CATEGORY_TYPE) | GoldType | SaleType | ReplenishType | Item ids | Item categories (ITEM_CATEGORY) | Price range |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| `goods_dogma01.spg_tbl` | 8 | 3 CATEGORY_ELEMENT: 8 | 3: 8 | SALE_NORMAL: 8 | REPLENISH_GAME_DAYS: 8 | 1075 to 1082 | None: 8 | 10 to 15 |
| `goods_dogma02.spg_tbl` | 17 | 3 CATEGORY_ELEMENT: 17 | 3: 17 | SALE_NORMAL: 17 | REPLENISH_GAME_DAYS: 17 | 1293 to 1311 | None: 17 | 5 to 10 |
| `goods_dogma03.spg_tbl` | 1 | 3 CATEGORY_ELEMENT: 1 | 3: 1 | SALE_NORMAL: 1 | REPLENISH_GAME_DAYS: 1 | 53 to 53 | None: 1 | 1 to 1 |
| `goods_equip.spg_tbl` | 30 | 1 CATEGORY_WEAPON: 8, 2 CATEGORY_ARMOR: 22 | 0: 30 | SALE_NORMAL: 30 | REPLENISH_GAME_DAYS: 30 | 62 to 516 | 3: 30 | 0 to 0 |
| `goods_general.spg_tbl` | 21 | 0 CATEGORY_ITEM: 5, 1 CATEGORY_WEAPON: 8, 2 CATEGORY_ARMOR: 4, 3 CATEGORY_ELEMENT: 4 | 0: 21 | SALE_NORMAL: 21 | REPLENISH_GAME_DAYS: 21 | 34 to 1069 | 1: 5, 3: 12, None: 4 | 0 to 0 |
| `goods_item.spg_tbl` | 10 | 0 CATEGORY_ITEM: 10 | 0: 10 | SALE_NORMAL: 10 | REPLENISH_GAME_DAYS: 10 | 34 to 59 | 1: 10 | 0 to 0 |
| `goods_material.spg_tbl` | 17 | 3 CATEGORY_ELEMENT: 17 | 0: 17 | SALE_NORMAL: 17 | REPLENISH_GAME_DAYS: 17 | 1054 to 1072 | 2: 1, None: 16 | 0 to 0 |

104 records in all. The goods' Category against the item's ITEM_CATEGORY (None: the id is not in the catalogue):

| Goods Category | Item ITEM_CATEGORY | Records |
| --- | --- | --- |
| 0 | 1 | 15 |
| 1 | 3 | 16 |
| 2 | 3 | 26 |
| 3 | 2 | 1 |
| 3 | None | 46 |
