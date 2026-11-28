# `cSpotEnemyData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cSpotEnemyData : cUIResource : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAreaMasterSpotData.h` |
| Held by | `cAreaMasterSpotDetailData::mEnemyArray` |
| Reached from | [`rAreaMasterSpotDetailData`](../../resource-classes/gui-and-text/rAreaMasterSpotDetailData.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mEnemyGroupId` | `u32` |  |  |
| 0xc | `mEnemyNamedId` | `u32` |  |  |
| 0x10 | `mLevel` | `u16` |  |  |
| 0x12 | `mRank` | `u8` |  |  |

## Where the code reads it

- `cSpotEnemyData::MyDTI::newInstance` (`shared/rAreaMasterSpotData.cpp`)
- `nDDOIO::readMtArray` (`shared/rAreaMasterSpotData.cpp`)
- `save` (`derived/rAreaMasterSpotDetailData.save.cpp`)
- `~MtTypedArray` (`shared/rAreaMasterSpotData.cpp`)

## Related

- Base: [`cUIResource`](../shared/cUIResource.md)
- The resource: [`rAreaMasterSpotDetailData`](../../resource-classes/gui-and-text/rAreaMasterSpotDetailData.md)

<!-- data-model:generated end -->
