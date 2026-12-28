---
status: reconstructed
---

# rShotReqInfo

Where an enemy fires its shots from: each record picks a shot by group and index, a target mode, a joint to fire from, an offset position and direction, and whether the offset is constant and the shot locks on *(the purpose is [inferred](../../glossary.md#inferred) from the member names)*. [rShotReqInfo2](rShotReqInfo2.md) holds three requests per record.

## At a glance

| | |
| --- | --- |
| Extension | `.sri` |
| Version | `u32` at 0x0 = 9 (`getDataVersion()`; `cShotReqInfo::DATA_VERSION` is a `u16` 9) |
| [DTI](../../glossary.md#dti) id | `0x26c9e638` |
| [Base chain](../../glossary.md#base-chain) | `rShotReqInfo : rTbl2<cShotReqInfo> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rShotReqInfo.h`](/recompilation/src/DD_ONLINE/prog/rShotReqInfo.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 138 loose files; 138 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line, every load body proven; save: absent |
| Load | 138 of 138 files |
| Save | own 0; derived 138 of 138 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cShotReqInfo>::load` (0x1ab14a0), the default `loadCore` (0x1ab15b0), then `rShotReqInfo::loadData` (0x6e7ab0) per record, which reads each field with `nDDOIO::readData` at its [DWARF](../../glossary.md#dwarf) width in member order, 42 bytes on disk with no padding (`em010103.sri`: 26 records, 1,100 bytes; `em015830.sri`: 3 records, 134 bytes):

| Field | Type | Offset in `cShotReqInfo` |
| --- | --- | --- |
| `mShotGroup` | `u32` | 0x8 |
| `mShotIndex` | `u32` | 0xc |
| `mSetTarget` | `u32` | 0x10 |
| `mJointNo` | `u32` | 0x14 |
| `mIsConst` | `bool` (1 byte) | 0x18 |
| `mOffsetPos` | `MtVector3` (`readV3`, 12 bytes) | 0x20 |
| `mOffsetDir` | `MtVector3` | 0x30 |
| `mIsLockOnTarget` | `bool` | 0x40 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010103/obj/em/em010103/params/em010103.sri` (1,100 bytes): 26 records of `cShotReqInfo` (80 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mShotGroup` | `mShotIndex` | `mSetTarget` | `mJointNo` | `mIsConst` | `mOffsetPos` † | `mOffsetDir` † | `mIsLockOnTarget` |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 255 | false | {X: 0, Y: 0, Z: 0} | {X: 0, Y: 0, Z: 0} | false |
| 0 | 0 | 0 | 255 | false | {X: 0, Y: 0, Z: 0} | {X: 0, Y: 0, Z: 0} | false |
| 0 | 0 | 0 | 255 | false | {X: 0, Y: 0, Z: 0} | {X: 0, Y: 0, Z: 0} | false |
| 0 | 0 | 0 | 255 | false | {X: 0, Y: 0, Z: 0} | {X: 0, Y: 0, Z: 0} | false |
| 0 | 0 | 0 | 255 | false | {X: 0, Y: 0, Z: 0} | {X: 0, Y: 0, Z: 0} | false |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 156 values compared.

## Data model

Where an enemy fires each shot from: [`cShotReqInfo`](../../data-classes/game-data-tables/cShotReqInfo.md) records of a shot (group and index), a joint and offsets. 138 enemies carry a file. See [Enemy behaviour tables](../../../explanation/resources/enemy-behaviour-tables.md).

<!-- data-model:generated begin -->
The classes `rShotReqInfo` holds its data in: 2 types with 8 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rShotReqInfo.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cShotReqInfo`](../../data-classes/game-data-tables/cShotReqInfo.md) | The shots of one enemy, 138 files. | `MtObject` | 8 |
| `rShotReqInfo::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rShotReqInfo`

No data members.

### Nested types

#### `rShotReqInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cShotReqInfo` | 8 | 80 | [`cShotReqInfo`](../../data-classes/game-data-tables/cShotReqInfo.md) |

### Readers

- `cpShlShotCtrl::requestShotShellFromResource` (`recompilation/src/DD_ONLINE/prog/cpShlShotCtrl.cpp`)
- `cpShlShotCtrl::setShotReqInfo` (`recompilation/src/DD_ONLINE/prog/cpShlShotCtrl.cpp`)
- `rTbl2<cShotReqInfo>::allocData` (`recompilation/src/DD_ONLINE/prog/rShotReqInfo.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rShotReqInfo`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 2,940 records of `cShotReqInfo` in 137 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 17,640 values compared in 137 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 137 | 2,940 | 1 | 24 | 93 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.sri` | 137 | 2,940 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mShotGroup` | 0x8 | 2,940 | 2 | `0` | `1` | `0` (2,634), `1` (306) |
| `mShotIndex` | 0xc | 2,940 | 92 | `0` | `120` | `0` (1,737), `1` (126), `6` (81) |
| `mSetTarget` | 0x10 | 2,940 | 2 | `0` | `1` | `0` (2,832), `1` (108) |
| `mJointNo` | 0x14 | 2,940 | 28 | `0` | `255` | `255` (2,329), `4` (225), `8` (82) |
| `mIsConst` | 0x18 | 2,940 | 2 |  |  | `false` (2,845), `true` (95) |
| `mIsLockOnTarget` | 0x40 | 2,940 | 1 |  |  | `false` (2,940) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010103/obj/em/em010103/params/em010103.sri`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 138 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 17 hits in 9 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 76 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010103/obj/em/em010103/params/em010103.sri` | 1,100 | `EM/EM010103/obj/em/em010103/params` |
| `nativePC/rom/EM/EM015830/obj/em/em015830/params/em015830.sri` | 134 | `EM/EM015830/obj/em/em015830/params` |
| `EM/EM010103.arc:obj\em\em010103\params\em010103` | 48 packed, 1,100 unpacked | `EM` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010103/obj/em/em010103/params/em010103.sri.json`](/client/02030004-v2/EM/EM010103/obj/em/em010103/params/em010103.sri.json).
