# `cSpotItemData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cSpotItemData : cUIResource : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAreaMasterSpotData.h` |
| Held by | `cAreaMasterSpotDetailData::mItemArray` |
| Reached from | [`rAreaMasterSpotDetailData`](../../resource-classes/gui-and-text/rAreaMasterSpotDetailData.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mItemId` | `u32` |  |  |
| 0xc | `mIsFeature` | `bool` |  |  |
| 0xd | `mIsCannotPawnTake` | `bool` |  |  |

## Where the code reads it

- `cSpotItemData::MyDTI::newInstance` (`shared/rAreaMasterSpotData.cpp`)
- `nDDOIO::readMtArray` (`shared/rAreaMasterSpotData.cpp`)
- `save` (`derived/rAreaMasterSpotDetailData.save.cpp`)
- `~MtTypedArray` (`shared/rAreaMasterSpotData.cpp`)

## Related

- Base: [`cUIResource`](../shared/cUIResource.md)
- The resource: [`rAreaMasterSpotDetailData`](../../resource-classes/gui-and-text/rAreaMasterSpotDetailData.md)

<!-- data-model:generated end -->
