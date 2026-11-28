---
status: reconstructed
---

# rAreaMasterRankData

The ranks of one area's Area Master: per rank the message group, the points it needs and the bonus it gives; one file per area (`am_rank_NN`) *(inferred from the members and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.amr` |
| Version | 4: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 4 in 17 of 17 files |
| DTI id | `0x6fce0d46` |
| Base chain | `rAreaMasterRankData : rTbl2<cAreaMasterRankData> : rTbl2Base : cResource : MtObject` |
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

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (15 in every file), then the records. `loadData` (0x645c50) reads each `cAreaMasterRankData`: `mMsgGroupSerial` and `mPoint` (`u32`), `mBonusType` (`u8`). The class has no `save`; the round trip uses the reconstruction's derived save.

## Sample values

`nativePC/rom/ui/uGUIAreaMaster/ui/00_param/master/am_rank_01.amr` (143 bytes): 15 records of `cAreaMasterRankData` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mMsgGroupSerial` | `mPoint` | `mBonusType` |
| --- | --- | --- |
| 13816 | 100 | 3 |
| 13814 | 200 | 1 |
| 13817 | 350 | 2 |
| 13823 | 0 | 1 |
| 13819 | 500 | 1 |

ddon-extractor's JSON agrees on all 45 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 17 loaded by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 17 in `ala/ala/15.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 12 in `lng_jpn.lrc` |

Its siblings in the same header: [rAreaMasterSpotData](rAreaMasterSpotData.md) and [rAreaMasterSpotDetailData](rAreaMasterSpotDetailData.md).

## Algorithms

The rTbl2 family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/uGUIAreaMaster/ui/00_param/master/am_rank_01.amr` | 143 | `ui/uGUIAreaMaster/ui/00_param/master` |
| `nativePC/rom/ui/uGUIAreaMaster/ui/00_param/master/am_rank_12.amr` | 143 | `ui/uGUIAreaMaster/ui/00_param/master` |
| `ui/uGUIAreaMaster.arc:ui\00_param\master\am_rank_06` | 104 packed, 143 unpacked | `ui` |
