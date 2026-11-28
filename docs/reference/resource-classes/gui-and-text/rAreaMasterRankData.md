---
status: reconstructed
---

# rAreaMasterRankData

The ranks of one area's Area Master: per rank the message group, the points it needs and the bonus it gives; one file per area (`am_rank_NN`) *([inferred](../../glossary.md#inferred) from the members and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.amr` |
| Version | 4: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 4 in 17 of 17 files |
| [DTI](../../glossary.md#dti) id | `0x6fce0d46` |
| [Base chain](../../glossary.md#base-chain) | `rAreaMasterRankData : rTbl2<cAreaMasterRankData> : rTbl2Base : cResource : MtObject` |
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

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (15 in every file), then the records. `loadData` (0x645c50) reads each `cAreaMasterRankData`: `mMsgGroupSerial` and `mPoint` (`u32`), `mBonusType` (`u8`). The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/ui/uGUIAreaMaster/ui/00_param/master/am_rank_01.amr` (143 bytes): 15 records of `cAreaMasterRankData` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| `mMsgGroupSerial` | `mPoint` | `mBonusType` |
| --- | --- | --- |
| 13816 | 100 | 3 |
| 13814 | 200 | 1 |
| 13817 | 350 | 2 |
| 13823 | 0 | 1 |
| 13819 | 500 | 1 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 45 values compared.

## Data model

An [area master](../../glossary.md#area-master)'s ranks: for each rank, the area points needed, the bonus it unlocks (new strong enemies, support goods) and the talk the master gives. One file per area, 17 in all. *(inferred: the names and ddon-extractor's bonus names)*

<!-- data-model:generated begin -->
The classes `rAreaMasterRankData` holds its data in, from the DWARF layout records: 3 types with 3 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rAreaMasterRankData.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cAreaMasterRankData`](../../data-classes/gui-and-text/cAreaMasterRankData.md) | One rank of an area master: the points to reach it, its bonus and the master's words. *(inferred)* | `cUIResource` | 3 |
| `rAreaMasterRankData::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rAreaMasterRankData`

No data members.

### Nested types

#### `rAreaMasterRankData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cAreaMasterRankData` | 3 | 24 | [`cAreaMasterRankData`](../../data-classes/gui-and-text/cAreaMasterRankData.md) |
| `cUIResource` | 0 | 8 | [`cUIResource`](../../data-classes/shared/cUIResource.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cAreaMasterRankData::MyDTI::newInstance` (`shared/rAreaMasterSpotData.cpp`)
- `cUIResource::MyDTI::newInstance` (`shared/cUIObject.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rAreaMasterSpotData.cpp`)
- `getDataNum` (`shared/rAreaMasterSpotData.cpp`)
- `load` (`shared/rAreaMasterSpotData.cpp`)
- `loadCore` (`shared/rAreaMasterSpotData.cpp`)
- `save` (`derived/rAreaMasterRankData.save.cpp`)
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

Its siblings in the same header: [rAreaMasterSpotData](rAreaMasterSpotData.md) and [rAreaMasterSpotDetailData](rAreaMasterSpotDetailData.md).

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/uGUIAreaMaster/ui/00_param/master/am_rank_01.amr` | 143 | `ui/uGUIAreaMaster/ui/00_param/master` |
| `nativePC/rom/ui/uGUIAreaMaster/ui/00_param/master/am_rank_12.amr` | 143 | `ui/uGUIAreaMaster/ui/00_param/master` |
| `ui/uGUIAreaMaster.arc:ui\00_param\master\am_rank_06` | 104 packed, 143 unpacked | `ui` |
