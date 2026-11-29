---
status: reconstructed
---

# rAreaMasterSpotDetailData

What each Area Master spot holds: per spot id, the items found there (whether featured, whether [pawns](../../glossary.md#pawn) cannot take them) and the enemies (group, named id, level, rank) *([inferred](../../glossary.md#inferred) from the members and the file names `am_spot_detail_NN`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.amsd` |
| Version | 4: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 4 in 17 of 17 files |
| [DTI](../../glossary.md#dti) id | `0x24edcc30` |
| [Base chain](../../glossary.md#base-chain) | `rAreaMasterSpotDetailData : rTbl2<cAreaMasterSpotDetailData> : rTbl2Base : cResource : MtObject` |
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

A default [rTbl2](../../formats/rtbl2.md) table. `loadData` (0x645cd0) reads each `cAreaMasterSpotDetailData`: `mSpotId` (`u32`), then two counted arrays with `nDDOIO::readMtArray`, `mItemArray` (0x10) of `cSpotItemData` (`mItemId`, `mIsFeature`, `mIsCannotPawnTake`) and `mEnemyArray` (0x30) of `cSpotEnemyData` (`mEnemyGroupId`, `mEnemyNamedId`, `mLevel`, `mRank`). The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/ui/uGUIAreaMaster/ui/00_param/master/am_spot_detail_01.amsd` (1,693 bytes): 17 records of `cAreaMasterSpotDetailData` (80 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| `mSpotId` | `mItemArray` † | `mEnemyArray` † |
| --- | --- | --- |
| 460 | [7 entries] | [22 entries] |
| 486 | [7 entries] | [8 entries] |
| 487 | [5 entries] | [7 entries] |
| 488 | [6 entries] | [8 entries] |
| 517 | [1 entry] | [9 entries] |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 17 values compared.

## Data model

What each spot holds: the items found there and the enemies met, by item and enemy group id. In area 1, spot 460 "Hidell Plains" lists Clear Water and Thin Wood, Goblins and Goblin Fighters.

<!-- data-model:generated begin -->
The classes `rAreaMasterSpotDetailData` holds its data in, from the DWARF layout records: 5 types with 10 fields, 2 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rAreaMasterSpotDetailData.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cAreaMasterSpotDetailData`](../../data-classes/gui-and-text/cAreaMasterSpotDetailData.md) | What a spot holds: the items found and the enemies met there. *(inferred)* | `cUIResource` | 3 |
| `rAreaMasterSpotDetailData::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rAreaMasterSpotDetailData`

No data members.

### Nested types

#### `rAreaMasterSpotDetailData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cAreaMasterSpotDetailData` | 3 | 80 | [`cAreaMasterSpotDetailData`](../../data-classes/gui-and-text/cAreaMasterSpotDetailData.md) |
| `cSpotEnemyData` | 4 | 24 | [`cSpotEnemyData`](../../data-classes/gui-and-text/cSpotEnemyData.md) |
| `cSpotItemData` | 3 | 16 | [`cSpotItemData`](../../data-classes/gui-and-text/cSpotItemData.md) |
| `cUIResource` | 0 | 8 | [`cUIResource`](../../data-classes/shared/cUIResource.md) |

### Readers

- `allocData` (`shared/rAreaMasterSpotData.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cAreaMasterSpotDetailData::MyDTI::newInstance` (`shared/rAreaMasterSpotData.cpp`)
- `cSpotEnemyData::MyDTI::newInstance` (`shared/rAreaMasterSpotData.cpp`)
- `cSpotItemData::MyDTI::newInstance` (`shared/rAreaMasterSpotData.cpp`)
- `cUIResource::MyDTI::newInstance` (`shared/cUIObject.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rAreaMasterSpotData.cpp`)
- `getDataNum` (`shared/rAreaMasterSpotData.cpp`)
- `load` (`shared/rAreaMasterSpotData.cpp`)
- `loadCore` (`shared/rAreaMasterSpotData.cpp`)
- `nDDOIO::readMtArray` (`shared/rAreaMasterSpotData.cpp`)
- `save` (`derived/rAreaMasterSpotDetailData.save.cpp`)
- `~MtTypedArray` (`shared/rAreaMasterSpotData.cpp`)
- `~rTbl2` (`shared/rAreaMasterSpotData.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 246 records of `cAreaMasterSpotDetailData` in 17 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 246 values compared in 17 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 17 | 246 | 10 | 15 | 20 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/ui/uGUIAreaMaster/ui/#_param/master/*.amsd` | 17 | 246 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mSpotId` | 0x8 | 246 | 246 | `460` (Hidell Plains) | `953` (円形舞踊場 *(JP)*) | `460` (Hidell Plains) (1), `461` (Breya Coast) (1), `462` (Betland Plains) (1) |

Names from [`names.tsv`](../../names/names.tsv), the game's message files: `ui/gui_cmn/ui/00_message/common/spot_name.gmd` (`SPOT_NAME_460`, `SPOT_NAME_461`, `SPOT_NAME_462`, `SPOT_NAME_953`).

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/ui/uGUIAreaMaster/ui/00_param/master/am_spot_detail_01.amsd`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 17 loaded by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 17 in `ala/ala/15.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 12 in `lng_jpn.lrc` |

The spots themselves are in [rAreaMasterSpotData](rAreaMasterSpotData.md).

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/uGUIAreaMaster/ui/00_param/master/am_spot_detail_01.amsd` | 1,693 | `ui/uGUIAreaMaster/ui/00_param/master` |
| `nativePC/rom/ui/uGUIAreaMaster/ui/00_param/master/am_spot_detail_12.amsd` | 865 | `ui/uGUIAreaMaster/ui/00_param/master` |
| `ui/uGUIAreaMaster.arc:ui\00_param\master\am_spot_detail_02` | 440 packed, 1,076 unpacked | `ui` |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).
