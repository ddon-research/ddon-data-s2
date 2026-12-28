# `cShopGoods`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cShopGoods : MtObject` |
| Size | 96 bytes (0x60), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rShopGoods.h` |
| Reached from | [`rShopGoods`](../../resource-classes/game-data-tables/rShopGoods.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mCategory` | `u8` |  | The goods' category, `cShopGoods::CATEGORY`: item, weapon, armour, element or job (0 to 4). *(enumerators)* |
| 0xc | `mID` | `u32` |  | The item sold, an item id. *(inferred: the field name)* |
| 0x10 | `mPrice` | `u64` |  | The price of one piece, which `sItemManager::buyGoodsFunc` multiplies by the number bought; 0 in 78 of 104 sampled. |
| 0x18 | `mGoldType` | `u8` |  | The currency, 0 or 3. *(inferred: the field name; the currency kinds are not resolved)* |
| 0x1c | `mGoodsIndex` | `u32` |  | The goods' index; not read from the file. *(the load does not read it)* |
| 0x20 | `mSaleType` | `u8` |  | `SALE_NORMAL`, `SALE_LIMITED` or `SALE_FAVORITE`; every record sampled is normal. *(enumerators)* |
| 0x22 | `mRequiedFavorite` | `u16` |  | The favour needed with the shopkeeper; 0 in every record. *(inferred: the field name; `Requied` is DWARF's spelling)* |
| 0x28 | `mStartDate` | `cShopGoods::rDate` | 16 | The first day of sale. *(inferred: the field name)* |
| 0x38 | `mEndDate` | `cShopGoods::rDate` | 16 | The last day of sale (1 January 2000, or 0, in every record sampled). *(inferred: the field name)* |
| 0x48 | `mStockNum` | `u8` |  | The stock. *(inferred: the field name)* |
| 0x49 | `mMaxStockNum` | `u8` |  | The most stock: 0, 50 or 99. *(inferred: the field name)* |
| 0x4a | `mReplenishRate` | `u8` |  | How much is restocked: 0, 1, 3 or 5. *(inferred: the field name)* |
| 0x4b | `mReplenishType` | `u8` |  | When it is restocked, `REPLENISH_GAME_DAYS` or `REPLENISH_REAL_DATE`; game days in every record. *(enumerators)* |
| 0x4c | `mInGameDays` | `u16` |  | The in-game days between restocks: 0, 1 or 3. *(inferred: the field name)* |
| 0x50 | `mRealDate` | `cShopGoods::rDate` | 16 | A real-world restock date. *(inferred: the field name)* |

## Enums

### `cShopGoods::CATEGORY_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `CATEGORY_ITEM` | 0 | Consumables and materials. *(the enumerator)* |
| `CATEGORY_WEAPON` | 1 | Weapons. *(the enumerator)* |
| `CATEGORY_ARMOR` | 2 | Armour. *(the enumerator)* |
| `CATEGORY_ELEMENT` | 3 | Crests (element items). *(inferred: the enumerator)* |
| `CATEGORY_JOB` | 4 | Job items. *(the enumerator)* |
| `CATEGORY_NUM` | 5 | The count of categories. *(the enumerator)* |

### `cShopGoods::REPLENISH_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `REPLENISH_GAME_DAYS` | 0 | Restocked after in-game days. *(the enumerator)* |
| `REPLENISH_REAL_DATE` | 1 | Restocked on a real date. *(the enumerator)* |
| `REPLENISH_NUM` | 2 | The count of restock kinds. *(the enumerator)* |

### `cShopGoods::SALE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SALE_NORMAL` | 0 | Always on sale. *(the enumerator)* |
| `SALE_LIMITED` | 1 | On sale for a limited time. *(the enumerator)* |
| `SALE_FAVORITE` | 2 | On sale from a favour level. *(inferred: the enumerator)* |
| `SALE_NUM` | 3 | The count of sale kinds. *(the enumerator)* |

## Values

The reconstruction's own `load` ran over 7 files of the resource classes that hold `cShopGoods`; no value of `cShopGoods` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rShopGoods::loadData` (`recompilation/src/DD_ONLINE/prog/rShopGoods.cpp`)
- `rShopGoods::saveData` (`recompilation/src/DD_ONLINE/prog/rShopGoods.cpp`)
- `sItemManager::buyGoodsFunc` (`recompilation/src/DD_ONLINE/prog/sItemManager.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rShopGoods`](../../resource-classes/game-data-tables/rShopGoods.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Shops, the bazaar, the gacha and GP](../../../explanation/features/shops.md).

## Sample

A file of [`rShopGoods`](../../resource-classes/game-data-tables/rShopGoods.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/sg300000/etc/goods_general.spg_tbl.json`](/client/02030004-v2/sg300000/etc/goods_general.spg_tbl.json).
