# `cAreaMasterSpotDetailData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAreaMasterSpotDetailData : cUIResource : MtObject` |
| Size | 80 bytes (0x50), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAreaMasterSpotData.h` |
| Reached from | [`rAreaMasterSpotDetailData`](../../resource-classes/gui-and-text/rAreaMasterSpotDetailData.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mSpotId` | `u32` |  | The spot, by `cAreaMasterSpotData::mSpotId` (460 is "Hidell Plains" in `spot_name.gmd`). *(inferred)* |
| 0x10 | `mItemArray` | `MtTypedArray<cSpotItemData>` | 32 | The items found at the spot. |
| 0x30 | `mEnemyArray` | `MtTypedArray<cSpotEnemyData>` | 32 | The enemies met at the spot. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cAreaMasterSpotDetailData` records: 246 records in 17 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mSpotId` | 0x8 | 246 | 246 | `460` (Hidell Plains) | `953` (円形舞踊場 *(JP)*) | `460` (Hidell Plains) (1), `461` (Breya Coast) (1), `462` (Betland Plains) (1) |

The names come from the game's message files (`spot_name.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

## Where the code reads it

- `rAreaMasterSpotDetailData::loadData` (`recompilation/src/DD_ONLINE/prog/rAreaMasterSpotData.cpp`)
- `rTbl2<cAreaMasterSpotDetailData>::allocData` (`recompilation/src/DD_ONLINE/prog/rAreaMasterSpotData.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rAreaMasterSpotDetailData`, which the export leaves out
- `uGUIAreaMaster::createSpotList` (`recompilation/src/DD_ONLINE/prog/uGUIAreaMaster.cpp`)

## Related

- Base: [`cUIResource`](../shared/cUIResource.md)
- The resource class: [`rAreaMasterSpotDetailData`](../../resource-classes/gui-and-text/rAreaMasterSpotDetailData.md)

<!-- data-model:generated end -->

## Sample

A file of [`rAreaMasterSpotDetailData`](../../resource-classes/gui-and-text/rAreaMasterSpotDetailData.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/uGUIAreaMaster/ui/00_param/master/am_spot_detail_01.amsd.json`](/client/02030004-v2/ui/uGUIAreaMaster/ui/00_param/master/am_spot_detail_01.amsd.json).
