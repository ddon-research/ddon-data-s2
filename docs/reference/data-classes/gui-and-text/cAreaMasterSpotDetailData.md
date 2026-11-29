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

Names from [`names.tsv`](../../names/names.tsv), the game's message files: `ui/gui_cmn/ui/00_message/common/spot_name.gmd` (`SPOT_NAME_460`, `SPOT_NAME_461`, `SPOT_NAME_462`, `SPOT_NAME_953`).

## Where the code reads it

- `allocData` (`shared/rAreaMasterSpotData.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cAreaMasterSpotDetailData::MyDTI::newInstance` (`shared/rAreaMasterSpotData.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rAreaMasterSpotData.cpp`)
- `getDataNum` (`shared/rAreaMasterSpotData.cpp`)
- `load` (`shared/rAreaMasterSpotData.cpp`)
- `loadCore` (`shared/rAreaMasterSpotData.cpp`)
- `rAreaMasterSpotDetailData::loadData` (`shared/rAreaMasterSpotData.cpp`)
- `save` (`derived/rAreaMasterSpotDetailData.save.cpp`)
- `~rTbl2` (`shared/rAreaMasterSpotData.cpp`)

## Related

- Base: [`cUIResource`](../shared/cUIResource.md)
- The resource: [`rAreaMasterSpotDetailData`](../../resource-classes/gui-and-text/rAreaMasterSpotDetailData.md)

<!-- data-model:generated end -->
