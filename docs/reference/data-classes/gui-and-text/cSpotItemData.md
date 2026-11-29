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
| 0x8 | `mItemId` | `u32` |  | The item, an id of the item list (7824 is "Clear Water" through the extractor's lookup). *(inferred)* |
| 0xc | `mIsFeature` | `bool` |  | Whether the item is a feature of the spot, shown first. *(inferred: the name)* |
| 0xd | `mIsCannotPawnTake` | `bool` |  | Whether pawns cannot gather it. *(inferred: the name)* |

## Values

No `cSpotItemData` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cSpotItemData::MyDTI::newInstance` (`shared/rAreaMasterSpotData.cpp`)
- `nDDOIO::readMtArray` (`shared/rAreaMasterSpotData.cpp`)
- `save` (`derived/rAreaMasterSpotDetailData.save.cpp`)
- `~MtTypedArray` (`shared/rAreaMasterSpotData.cpp`)

## Related

- Base: [`cUIResource`](../shared/cUIResource.md)
- The resource: [`rAreaMasterSpotDetailData`](../../resource-classes/gui-and-text/rAreaMasterSpotDetailData.md)

<!-- data-model:generated end -->
