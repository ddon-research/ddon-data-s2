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

The reconstruction's own `load` ran over 17 files of the resource classes that hold `cSpotItemData`; no value of `cSpotItemData` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- the reconstruction's [derived save](../../glossary.md#derived-save) of `rAreaMasterSpotDetailData`, which the export leaves out
- `uGUIAreaMaster::createSpotList` (`recompilation/src/DD_ONLINE/prog/uGUIAreaMaster.cpp`)

## Related

- Base: [`cUIResource`](../shared/cUIResource.md)
- The resource class: [`rAreaMasterSpotDetailData`](../../resource-classes/gui-and-text/rAreaMasterSpotDetailData.md)

<!-- data-model:generated end -->

## Sample

A file of [`rAreaMasterSpotDetailData`](../../resource-classes/gui-and-text/rAreaMasterSpotDetailData.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/uGUIAreaMaster/ui/00_param/master/am_spot_detail_01.amsd.json`](/client/02030004-v2/ui/uGUIAreaMaster/ui/00_param/master/am_spot_detail_01.amsd.json).
