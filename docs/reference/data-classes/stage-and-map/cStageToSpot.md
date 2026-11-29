# `cStageToSpot`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cStageToSpot : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rStageToSpot.h` |
| Reached from | [`rStageToSpot`](../../resource-classes/stage-and-map/rStageToSpot.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStageNo` | `u32` |  | The stage, a stage-list number: 158 stages, 110 (Bloodbane Isle) to 952. |
| 0xc | `mSpotId` | `u32` |  | The map spot the stage is shown at, 450 to 825 *(inferred: the name; the same ids as `cWarpLocation::mSpotId`, which ddon-extractor resolves to spot names)*. |
| 0x10 | `mRecommendLevel` | `u8` |  | The recommended level, 1 to 79. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cStageToSpot` records: 191 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mStageNo` | 0x8 | 191 | 158 | `110` | `952` | `121` (7), `123` (6), `110` (4) |
| `mSpotId` | 0xc | 191 | 190 | `450` (The White Dragon Temple) | `825` (The Rift's Inner Depths) | `480` (Mergoda Ruins) (2), `450` (The White Dragon Temple) (1), `456` (Hobolic Cave) (1) |
| `mRecommendLevel` | 0x10 | 191 | 63 | `1` | `79` | `60` (13), `70` (12), `72` (9) |

Names from [`names.tsv`](../../names/names.tsv), the game's message files: `ui/gui_cmn/ui/00_message/common/spot_name.gmd` (`SPOT_NAME_450`, `SPOT_NAME_456`, `SPOT_NAME_480`, `SPOT_NAME_825`).

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cStageToSpot::MyDTI::newInstance` (`rStageToSpot/rStageToSpot.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rStageToSpot/rStageToSpot.cpp`)
- `getDataNum` (`rStageToSpot/rStageToSpot.cpp`)
- `load` (`rStageToSpot/rStageToSpot.cpp`)
- `loadCore` (`rStageToSpot/rStageToSpot.cpp`)
- `rStageToSpot::loadData` (`rStageToSpot/rStageToSpot.cpp`)
- `sGame::getStageToSpot` (`shared/sGame.cpp`)
- `save` (`derived/rStageToSpot.save.cpp`)
- `~rTbl2` (`rStageToSpot/rStageToSpot.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rStageToSpot`](../../resource-classes/stage-and-map/rStageToSpot.md)

<!-- data-model:generated end -->
