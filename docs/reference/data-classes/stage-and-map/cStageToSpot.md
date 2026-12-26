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

The names come from the game's message files (`spot_name.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

## Where the code reads it

- `cpOmWarp::getStageName` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- `cpOmWarp::setup` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- `rStageToSpot::loadData` (`recompilation/src/DD_ONLINE/prog/rStageToSpot.cpp`)
- `sAreaExt::getRecommendLevel` (`recompilation/src/DD_ONLINE/prog/sAreaExt.cpp`)
- `sGame::getStageToSpot` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rStageToSpot`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rStageToSpot`](../../resource-classes/stage-and-map/rStageToSpot.md)

<!-- data-model:generated end -->

## Sample

A file of [`rStageToSpot`](../../resource-classes/stage-and-map/rStageToSpot.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/param/stage_to_spot.sts.json`](/client/02030004-v2/game_common/param/stage_to_spot.sts.json).
