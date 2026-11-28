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
| Header | `recompilation/src/DD_ONLINE/prog/rAreaMasterSpotData.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 17 loose; 17 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 17 of 17 |
| Save | own 0; derived 17 of 17 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table. `loadData` (0x645b10, a [recorded body](../../glossary.md#recorded-body)) reads each `cAreaMasterSpotData` member by member with `nDDOIO::readData`: `mSpotId`, `mCategoryNo`, `mMessageId` (`u32`), `mStageNoMap` (`s32`), `mPosX`, `mPosY`, `mPosZ` (`f32`), `mImageId` (`u16`), `mRecommendLevel`, `mKeyType`, `mMaskType` (`u8`) and `mPosHide` (`bool`). The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/ui/uGUIAreaMaster/ui/00_param/master/am_spot_01.ams` (722 bytes): 21 records of `cAreaMasterSpotData` (48 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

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
The classes `rAreaMasterSpotData` holds its data in, from the DWARF layout records: 3 types with 12 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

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

- `allocData` (`shared/rTbl2.cpp`)
- `cAreaMasterSpotData::MyDTI::newInstance` (`shared/rAreaMasterSpotData.cpp`)
- `cUIResource::MyDTI::newInstance` (`shared/cUIObject.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rAreaMasterSpotData.cpp`)
- `getDataNum` (`shared/rAreaMasterSpotData.cpp`)
- `load` (`shared/rAreaMasterSpotData.cpp`)
- `loadCore` (`shared/rAreaMasterSpotData.cpp`)
- `save` (`derived/rAreaMasterSpotData.save.cpp`)
- `~rTbl2` (`shared/rAreaMasterSpotData.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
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
