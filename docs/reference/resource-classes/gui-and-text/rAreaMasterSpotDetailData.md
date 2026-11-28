---
status: reconstructed
---

# rAreaMasterSpotDetailData

What each Area Master spot holds: per spot id, the items found there (whether featured, whether pawns cannot take them) and the enemies (group, named id, level, rank) *(inferred from the members and the file names `am_spot_detail_NN`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.amsd` |
| Version | 4: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 4 in 17 of 17 files |
| DTI id | `0x24edcc30` |
| Base chain | `rAreaMasterSpotDetailData : rTbl2<cAreaMasterSpotDetailData> : rTbl2Base : cResource : MtObject` |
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

A default [rTbl2](../../formats/rtbl2.md) table. `loadData` (0x645cd0) reads each `cAreaMasterSpotDetailData`: `mSpotId` (`u32`), then two counted arrays with `nDDOIO::readMtArray`, `mItemArray` (0x10) of `cSpotItemData` (`mItemId`, `mIsFeature`, `mIsCannotPawnTake`) and `mEnemyArray` (0x30) of `cSpotEnemyData` (`mEnemyGroupId`, `mEnemyNamedId`, `mLevel`, `mRank`). The class has no `save`; the round trip uses the reconstruction's derived save.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entries, 17 loaded by the harness |
| loaded or held by | `rArchiveListArray` ([Archive and container](../archive-and-container/index.md)) | DTI in files: 17 in `ala/ala/15.ala` |
| loaded or held by | `rLanguageResIDConverter` ([Archive and container](../archive-and-container/index.md)) | DTI in files: 12 in `lng_jpn.lrc` |

The spots themselves are in [rAreaMasterSpotData](rAreaMasterSpotData.md).

## Algorithms

The rTbl2 family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/uGUIAreaMaster/ui/00_param/master/am_spot_detail_01.amsd` | 1,693 | `ui/uGUIAreaMaster/ui/00_param/master` |
| `nativePC/rom/ui/uGUIAreaMaster/ui/00_param/master/am_spot_detail_12.amsd` | 865 | `ui/uGUIAreaMaster/ui/00_param/master` |
| `ui/uGUIAreaMaster.arc:ui\00_param\master\am_spot_detail_02` | 440 packed, 1,076 unpacked | `ui` |
