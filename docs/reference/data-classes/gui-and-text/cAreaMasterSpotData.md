# `cAreaMasterSpotData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAreaMasterSpotData : cUIResource : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAreaMasterSpotData.h` |
| Reached from | [`rAreaMasterSpotData`](../../resource-classes/gui-and-text/rAreaMasterSpotData.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mSpotId` | `u32` |  | The spot's id, the `SPOT_NAME_<id>` key of `spot_name.gmd`. *(inferred: the extractor's lookup)* |
| 0xc | `mCategoryNo` | `u32` |  | The spot's category, message `mCategoryNo - 1` of `spot_category.gmd` (1 is "General"). *(inferred: the extractor's lookup)* |
| 0x10 | `mMessageId` | `u32` |  | The spot's description, a message index into `area<n>_spot_info.gmd` of the file's area. *(inferred: the extractor's lookup)* |
| 0x14 | `mStageNoMap` | `s32` |  | The stage whose map shows the spot, a stage number of the stage list. *(inferred: the name and the extractor's lookup)* |
| 0x18 | `mPosX` | `f32` |  | The spot's x position on the stage. *(inferred: the name)* |
| 0x1c | `mPosY` | `f32` |  | The spot's y position. *(inferred: the name)* |
| 0x20 | `mPosZ` | `f32` |  | The spot's z position. *(inferred: the name)* |
| 0x24 | `mImageId` | `u16` |  | The spot's picture. *(inferred: the name)* |
| 0x26 | `mRecommendLevel` | `u8` |  | The recommended level. *(inferred: the name)* |
| 0x27 | `mKeyType` | `u8` |  | What unlocks the spot. *(inferred: the name)* |
| 0x28 | `mMaskType` | `u8` |  | How the spot is masked on the map until found. *(inferred: the name)* |
| 0x29 | `mPosHide` | `bool` |  | Whether the spot's place is hidden: the area master's screen then draws no map for it (`uGUIAreaMaster::isDrawMap`). |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cAreaMasterSpotData` records: 289 records in 17 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mSpotId` | 0x8 | 289 | 289 | `450` (The White Dragon Temple) | `959` (イヴァノスの塔 *(JP)*) | `450` (The White Dragon Temple) (1), `451` (Tel) (1), `452` (Rotes) (1) |
| `mCategoryNo` | 0xc | 289 | 4 | `1` | `4` | `4` (135), `3` (96), `2` (38) |
| `mMessageId` | 0x10 | 289 | 24 | `0` | `23` | `0` (17), `1` (17), `10` (17) |
| `mStageNoMap` | 0x14 | 289 | 10 | `100` (Lestania) | `418` (Mergoda Ruins: Royal Palace Level) | `100` (Lestania) (182), `120` (Farana Plains) (24), `121` (Elan Water Grove) (18) |
| `mPosX` | 0x18 | 289 | 262 | `-280677` | `112189` | `-10618` (6), `-146592` (3), `-220959` (3) |
| `mPosY` | 0x1c | 289 | 261 | `-2092` | `41602` | `1285` (6), `0` (3), `10210` (3) |
| `mPosZ` | 0x20 | 289 | 263 | `-361707` | `197784` | `-35606` (6), `-261172` (3), `-52284` (3) |
| `mImageId` | 0x24 | 289 | 1 | `0` | `0` | `0` (289) |
| `mRecommendLevel` | 0x26 | 289 | 63 | `1` | `80` | `70` (32), `75` (19), `73` (12) |
| `mKeyType` | 0x27 | 289 | 5 | `0` | `4` | `0` (265), `2` (8), `1` (6) |
| `mMaskType` | 0x28 | 289 | 2 | `1` | `2` | `1` (226), `2` (63) |
| `mPosHide` | 0x29 | 289 | 2 |  |  | `false` (285), `true` (4) |

The names come from the game's message files (`spot_name.gmd`, `stage_list.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

## Where the code reads it

- `rAreaMasterSpotData::loadData` (`recompilation/src/DD_ONLINE/prog/rAreaMasterSpotData.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rAreaMasterSpotData`, which the export leaves out
- `uGUIAreaMaster::createSpotList` (`recompilation/src/DD_ONLINE/prog/uGUIAreaMaster.cpp`)
- `uGUIAreaMaster::evCtrlCheck` (`recompilation/src/DD_ONLINE/prog/uGUIAreaMaster.cpp`)
- `uGUIAreaMaster::isDrawMap` (`recompilation/src/DD_ONLINE/prog/uGUIAreaMaster.cpp`)
- `uGUIAreaMaster::setupLargeMap` (`recompilation/src/DD_ONLINE/prog/uGUIAreaMaster.cpp`)
- `uGUIAreaMaster::setupSpotMap` (`recompilation/src/DD_ONLINE/prog/uGUIAreaMaster.cpp`)

## Related

- Base: [`cUIResource`](../shared/cUIResource.md)
- The resource class: [`rAreaMasterSpotData`](../../resource-classes/gui-and-text/rAreaMasterSpotData.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

## Sample

A file of [`rAreaMasterSpotData`](../../resource-classes/gui-and-text/rAreaMasterSpotData.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/uGUIAreaMaster/ui/00_param/master/am_spot_01.ams.json`](/client/02030004-v2/ui/uGUIAreaMaster/ui/00_param/master/am_spot_01.ams.json).
