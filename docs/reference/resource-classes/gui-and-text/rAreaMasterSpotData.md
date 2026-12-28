---
status: reconstructed
---

# rAreaMasterSpotData

The spots an area's Area Master menu shows on the map: per spot its id, category, message, map [stage](../../glossary.md#stage) and position, image, recommended level, key and mask type, and whether its position is hidden; one file per area *([inferred](../../glossary.md#inferred) from the members and the file names `am_spot_NN`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ams` |
| Version | 7: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 7 in 17 of 17 files |
| [DTI](../../glossary.md#dti) id | `0x4b214954` |
| [Base chain](../../glossary.md#base-chain) | `rAreaMasterSpotData : rTbl2<cAreaMasterSpotData> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rAreaMasterSpotData.h`](/recompilation/src/DD_ONLINE/prog/rAreaMasterSpotData.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 17 loose; 17 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 17 of 17 files |
| Save | own 0; derived 17 of 17 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table. `loadData` (0x645b10, a [recorded body](../../glossary.md#recorded-body)) reads each `cAreaMasterSpotData` member by member with `nDDOIO::readData`: `mSpotId`, `mCategoryNo`, `mMessageId` (`u32`), `mStageNoMap` (`s32`), `mPosX`, `mPosY`, `mPosZ` (`f32`), `mImageId` (`u16`), `mRecommendLevel`, `mKeyType`, `mMaskType` (`u8`) and `mPosHide` (`bool`). The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/ui/uGUIAreaMaster/ui/00_param/master/am_spot_01.ams` (722 bytes): 21 records of `cAreaMasterSpotData` (48 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mSpotId` | 460 | 450 | 451 | 503 | 614 |
| `mCategoryNo` | 1 | 2 | 2 | 2 | 3 |
| `mMessageId` | 0 | 1 | 2 | 3 | 4 |
| `mStageNoMap` | 100 | 100 | 100 | 100 | 100 |
| `mPosX` | -116268 | -151738 | -111300 | -104695 | -96625 |
| `mPosY` | 3713 | 6043 | 4045 | 3467 | 3316 |
| `mPosZ` | -88550 | -112188 | -62080 | -38742 | -63457 |
| `mImageId` | 0 | 0 | 0 | 0 | 0 |

The first 8 of 12 members. [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 252 values compared.

## Data model

The spots an [area master](../../glossary.md#area-master)'s map shows: each spot's id and name, category, stage and position, picture, recommended level and description. One file per area. *(inferred: the names and ddon-extractor's lookups)*

<!-- data-model:generated begin -->
The classes `rAreaMasterSpotData` holds its data in: 3 types with 12 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rAreaMasterSpotData.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cAreaMasterSpotData`](../../data-classes/gui-and-text/cAreaMasterSpotData.md) | One spot of an area's map: where it is, its category, picture, recommended level and text. *(inferred)* | `cUIResource` | 12 |
| `rAreaMasterSpotData::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rAreaMasterSpotData`

No data members.

### Nested types

#### `rAreaMasterSpotData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cAreaMasterSpotData` | 12 | 48 | [`cAreaMasterSpotData`](../../data-classes/gui-and-text/cAreaMasterSpotData.md) |
| `cUIResource` | 0 | 8 | [`cUIResource`](../../data-classes/shared/cUIResource.md) |

### Readers

- the reconstruction's [derived save](../../glossary.md#derived-save) of `rAreaMasterSpotData`, which the export leaves out
- `uGUIAreaMaster::createSpotList` (`recompilation/src/DD_ONLINE/prog/uGUIAreaMaster.cpp`)
- `uGUIAreaMaster::evCtrlCheck` (`recompilation/src/DD_ONLINE/prog/uGUIAreaMaster.cpp`)
- `uGUIAreaMaster::isDrawMap` (`recompilation/src/DD_ONLINE/prog/uGUIAreaMaster.cpp`)
- `uGUIAreaMaster::loadResource` (`recompilation/src/DD_ONLINE/prog/uGUIAreaMaster.cpp`)
- `uGUIAreaMaster::setupLargeMap` (`recompilation/src/DD_ONLINE/prog/uGUIAreaMaster.cpp`)
- `uGUIAreaMaster::setupSpotMap` (`recompilation/src/DD_ONLINE/prog/uGUIAreaMaster.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 289 records of `cAreaMasterSpotData` in 17 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 3,468 values compared in 17 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 17 | 289 | 13 | 16 | 24 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/ui/uGUIAreaMaster/ui/#_param/master/*.ams` | 17 | 289 |

#### Field values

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

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/ui/uGUIAreaMaster/ui/00_param/master/am_spot_01.ams`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 17 loaded by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 17 in `ala/ala/15.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 12 in `lng_jpn.lrc` |

What each spot holds is in [rAreaMasterSpotDetailData](rAreaMasterSpotDetailData.md); the ranks in [rAreaMasterRankData](rAreaMasterRankData.md).

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/uGUIAreaMaster/ui/00_param/master/am_spot_01.ams` | 722 | `ui/uGUIAreaMaster/ui/00_param/master` |
| `nativePC/rom/ui/uGUIAreaMaster/ui/00_param/master/am_spot_12.ams` | 450 | `ui/uGUIAreaMaster/ui/00_param/master` |
| `ui/uGUIAreaMaster.arc:ui\00_param\master\am_spot_03` | 368 packed, 620 unpacked | `ui` |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/uGUIAreaMaster/ui/00_param/master/am_spot_01.ams.json`](/client/02030004-v2/ui/uGUIAreaMaster/ui/00_param/master/am_spot_01.ams.json).
