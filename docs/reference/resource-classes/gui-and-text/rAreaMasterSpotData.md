---
status: reconstructed
---

# rAreaMasterSpotData

The spots an area's Area Master menu shows on the map: per spot its id, category, message, map stage and position, image, recommended level, key and mask type, and whether its position is hidden; one file per area *(inferred from the members and the file names `am_spot_NN`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ams` |
| Version | 7: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 7 in 17 of 17 files |
| DTI id | `0x4b214954` |
| Base chain | `rAreaMasterSpotData : rTbl2<cAreaMasterSpotData> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rAreaMasterSpotData.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 17 loose; 17 archive entries, each with a loose twin |
| Load and save code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 17 of 17 |
| Save | own 0; derived 17 of 17 |
| Status | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table. `loadData` (0x645b10, a recorded body) reads each `cAreaMasterSpotData` member by member with `nDDOIO::readData`: `mSpotId`, `mCategoryNo`, `mMessageId` (`u32`), `mStageNoMap` (`s32`), `mPosX`, `mPosY`, `mPosZ` (`f32`), `mImageId` (`u16`), `mRecommendLevel`, `mKeyType`, `mMaskType` (`u8`) and `mPosHide` (`bool`). The class has no `save`; the round trip uses the reconstruction's derived save.

## Sample values

`nativePC/rom/ui/uGUIAreaMaster/ui/00_param/master/am_spot_01.ams` (722 bytes): 21 records of `cAreaMasterSpotData` (48 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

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

The first 8 of 12 members. ddon-extractor's JSON agrees on all 252 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 17 loaded by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 17 in `ala/ala/15.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 12 in `lng_jpn.lrc` |

What each spot holds is in [rAreaMasterSpotDetailData](rAreaMasterSpotDetailData.md); the ranks in [rAreaMasterRankData](rAreaMasterRankData.md).

## Algorithms

The rTbl2 family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/uGUIAreaMaster/ui/00_param/master/am_spot_01.ams` | 722 | `ui/uGUIAreaMaster/ui/00_param/master` |
| `nativePC/rom/ui/uGUIAreaMaster/ui/00_param/master/am_spot_12.ams` | 450 | `ui/uGUIAreaMaster/ui/00_param/master` |
| `ui/uGUIAreaMaster.arc:ui\00_param\master\am_spot_03` | 368 packed, 620 unpacked | `ui` |
