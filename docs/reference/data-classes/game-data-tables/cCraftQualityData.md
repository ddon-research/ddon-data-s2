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
| 0x8 | `mItemNo` | `u32` |  |  |
| 0xc | `mBonus` | `u32` |  |  |
| 0x10 | `mRankLimit` | `u16` |  |  |
| 0x12 | `mLv` | `u8` |  |  |

## Enums

### `cCraftQualityData::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 |  |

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
