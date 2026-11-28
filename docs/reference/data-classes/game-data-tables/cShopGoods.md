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
| 0x8 | `mCategory` | `u8` |  |  |
| 0xc | `mID` | `u32` |  |  |
| 0x10 | `mPrice` | `u64` |  |  |
| 0x18 | `mGoldType` | `u8` |  |  |
| 0x1c | `mGoodsIndex` | `u32` |  |  |
| 0x20 | `mSaleType` | `u8` |  |  |
| 0x22 | `mRequiedFavorite` | `u16` |  |  |
| 0x28 | `mStartDate` | `cShopGoods::rDate` | 16 |  |
| 0x38 | `mEndDate` | `cShopGoods::rDate` | 16 |  |
| 0x48 | `mStockNum` | `u8` |  |  |
| 0x49 | `mMaxStockNum` | `u8` |  |  |
| 0x4a | `mReplenishRate` | `u8` |  |  |
| 0x4b | `mReplenishType` | `u8` |  |  |
| 0x4c | `mInGameDays` | `u16` |  |  |
| 0x50 | `mRealDate` | `cShopGoods::rDate` | 16 |  |

## Enums

### `cShopGoods::CATEGORY_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `CATEGORY_ITEM` | 0 |  |
| `CATEGORY_WEAPON` | 1 |  |
| `CATEGORY_ARMOR` | 2 |  |
| `CATEGORY_ELEMENT` | 3 |  |
| `CATEGORY_JOB` | 4 |  |
| `CATEGORY_NUM` | 5 |  |

### `cShopGoods::REPLENISH_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `REPLENISH_GAME_DAYS` | 0 |  |
| `REPLENISH_REAL_DATE` | 1 |  |
| `REPLENISH_NUM` | 2 |  |

### `cShopGoods::SALE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SALE_NORMAL` | 0 |  |
| `SALE_LIMITED` | 1 |  |
| `SALE_FAVORITE` | 2 |  |
| `SALE_NUM` | 3 |  |

## Where the code reads it

- `cShopGoods::MyDTI::newInstance` (`shared/rShopGoods.cpp`)
- `rShopGoods::loadData` (`shared/rShopGoods.cpp`)
- `rShopGoods::saveData` (`shared/rShopGoods.cpp`)
- `~MtTypedArray` (`shared/sItemManager.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rShopGoods`](../../resource-classes/game-data-tables/rShopGoods.md)

<!-- data-model:generated end -->
