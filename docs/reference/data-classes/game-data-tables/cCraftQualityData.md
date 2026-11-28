# `cCraftQualityData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCraftQualityData : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCraftQuality.h` |
| Reached from | [`rCraftQuality`](../../resource-classes/game-data-tables/rCraftQuality.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mItemNo` | `u32` |  | The upgrade item, an id of `itemlist.ipa`: 8035 "Attack Upgrade Rock", 8036 "Quality Attack Upgrade Rock", 8052 "White Dragon Attack Upgrade Rock", 8067, 8068 and 8084 the defence ones. `cCraftPlusItem::getQualityResource(itemID)` finds the row by it. |
| 0xc | `mBonus` | `u32` |  | The bonus the item adds; 0 in every row *(inferred from the name)*. |
| 0x10 | `mRankLimit` | `u16` |  | The highest rank it applies to; 255 (no limit) in every row *(inferred from the name)*. |
| 0x12 | `mLv` | `u8` |  | The item's quality level, 1 or 2 (the "Quality" and White Dragon rocks are 2) *(inferred: the names beside the values)*. |

## Enums

### `cCraftQualityData::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 | The file version: `load` fails unless the `u32` at offset 0 equals it (`getDataVersion()`, [rTbl2](../../formats/rtbl2.md)). |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cCraftPlusItem::getQualityResource` (`shared/cCraftPlusItem.cpp`)
- `cCraftQualityData::MyDTI::newInstance` (`rCraftQuality/rCraftQuality.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rCraftQuality/rCraftQuality.cpp`)
- `getDataNum` (`rCraftQuality/rCraftQuality.cpp`)
- `load` (`rCraftQuality/rCraftQuality.cpp`)
- `loadCore` (`rCraftQuality/rCraftQuality.cpp`)
- `rCraftQuality::loadData` (`rCraftQuality/rCraftQuality.cpp`)
- `save` (`derived/rCraftQuality.save.cpp`)
- `~rTbl2` (`rCraftQuality/rCraftQuality.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCraftQuality`](../../resource-classes/game-data-tables/rCraftQuality.md)

<!-- data-model:generated end -->
