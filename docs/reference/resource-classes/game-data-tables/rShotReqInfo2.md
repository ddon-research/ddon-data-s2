---
status: reconstructed
---

# rShotReqInfo2

Where an enemy fires its shots from, three requests per record: each request says whether it is used, carries shot flags, a shot group and index, a target mode, a joint, an offset position and direction, and adds a live-region number, an enchant element, an absolute-position switch and two HP-rate limits *(the purpose is [inferred](../../glossary.md#inferred) from the member names)*. The one-request table is [rShotReqInfo](rShotReqInfo.md).

## At a glance

| | |
| --- | --- |
| Extension | `.sri2` |
| Version | `u32` at 0x0 = 9 (`getDataVersion()`; `cShotReqInfo2::DATA_VERSION` is a `u16` 9) |
| [DTI](../../glossary.md#dti) id | `0x607320f8` |
| [Base chain](../../glossary.md#base-chain) | `rShotReqInfo2 : rTbl2<cShotReqInfo2> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rShotReqInfo2.h`](/recompilation/src/DD_ONLINE/prog/rShotReqInfo2.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 27 loose files; 27 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 27 of 27 files |
| Save | own 0; derived 27 of 27 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cShotReqInfo2>::load` (0x1aa6210), the default `loadCore` (0x1aa6320), then `rShotReqInfo2::loadData` (0x6bbc70, a [recorded body](../../glossary.md#recorded-body)) per record. A record holds `mData` (0x10), an `nDDOUtility::cArray<cShotReqInfo2::stShotReq2Param, 3>`, and `loadData` loops `MAX_REQ_NUM` (3) times, reading each `stShotReq2Param` with `nDDOIO::readData` at each field's [DWARF](../../glossary.md#dwarf) width, 64 bytes on disk. A record is 192 bytes (`em010155.sri2`: 3 records, 584 bytes; `em015720.sri2`: 20 records, 3,848 bytes). The read order differs from the member order: the shot fields come before `mIsConst` and `mIsLockOnTarget`.

| Order | Field of `stShotReq2Param` | On disk | Offset in the element |
| --- | --- | --- | --- |
| 1 | `mIsUse` | `bool` (1 byte) | 0x0 |
| 2 | `mShotFlag`, `mShotGroup`, `mShotIndex`, `mSetTarget`, `mJointNo` | `u32` each | 0x4 to 0x14 |
| 3 | `mIsConst` | `bool` | 0x2 |
| 4 | `mOffsetPos`, `mOffsetDir` | `MtVector3` (`readV3`, 12 bytes each) | 0x20, 0x30 |
| 5 | `mIsLockOnTarget` | `bool` | 0x1 |
| 6 | `mLiveRegionNo` | `u32` | 0x40 |
| 7 | `mEnchantElementType` | `s32` | 0x44 |
| 8 | `mUseAbsolutePos` | `bool` | 0x48 |
| 9 | `mHpRateLimit1`, `mHpRateLimit2` | `f32` | 0x4c, 0x50 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010155/obj/em/em010155/params/em010155.sri2` (584 bytes): 3 records of `cShotReqInfo2` (304 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

Every member (1) is a type the dump does not print, and no extractor JSON names them: no value to show.

## Data model

The same with three requests per shot and conditions on each: [`cShotReqInfo2`](../../data-classes/game-data-tables/cShotReqInfo2.md)'s `SHOT_REQ_TYPE_*` flags fire a request only when enraged, at an [erosion](../../glossary.md#erosion) [stage](../../glossary.md#stage), with a part alive, or within HP limits. 27 enemies carry a file. See [Enemy behaviour tables](../../../explanation/resources/enemy-behaviour-tables.md).

<!-- data-model:generated begin -->
The classes `rShotReqInfo2` holds its data in: 2 types with 1 field; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rShotReqInfo2.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cShotReqInfo2`](../../data-classes/game-data-tables/cShotReqInfo2.md) | The shots of one enemy, three requests each, 27 files. | `MtObject` | 1 |
| `rShotReqInfo2::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rShotReqInfo2`

No data members.

### Nested types

#### `rShotReqInfo2::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cShotReqInfo2` | 1 | 304 | [`cShotReqInfo2`](../../data-classes/game-data-tables/cShotReqInfo2.md) |

### Readers

- `cpShlShotCtrl::setShotReqInfo2` (`recompilation/src/DD_ONLINE/prog/cpShlShotCtrl.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rShotReqInfo2`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 695 records of `cShotReqInfo2` in 27 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 0 values compared in 27 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 27 | 695 | 1 | 21 | 57 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.sri2` | 27 | 695 |

#### Field values

No field holds a printed value.

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010155/obj/em/em010155/params/em010155.sri2`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 27 entries in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010155/obj/em/em010155/params/em010155.sri2` | 584 | `EM/EM010155/obj/em/em010155/params` |
| `nativePC/rom/EM/EM015720/obj/em/em015720/params/em015720.sri2` | 3,848 | `EM/EM015720/obj/em/em015720/params` |
| `EM/EM010155.arc:obj\em\em010155\params\em010155` | 48 packed, 584 unpacked | `EM` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010155/obj/em/em010155/params/em010155.sri2.json`](/client/02030004-v2/EM/EM010155/obj/em/em010155/params/em010155.sri2.json).
