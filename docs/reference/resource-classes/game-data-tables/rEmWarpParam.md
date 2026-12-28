---
status: reconstructed
---

# rEmWarpParam

Warp distances for an enemy that teleports: three warp distances, the distance of the ground check at the landing point, and whether that check is extended *([inferred](../../glossary.md#inferred) from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ewp` |
| Version | `u32` at 0x0 = 3 (`getDataVersion()`, `cEmWarpParam::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x16e3f85f` |
| [Base chain](../../glossary.md#base-chain) | `rEmWarpParam : rTbl2<cEmWarpParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEmWarpParam.h`](/recompilation/src/DD_ONLINE/prog/rEmWarpParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 5 loose files; 5 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 5 of 5 files |
| Save | own 0; derived 5 of 5 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEmWarpParam>::load` (0x1a89330), the default `loadCore` (0x1a89440), then `rEmWarpParam::loadData` (0x66a3d0) per record, 17 bytes on disk (`em020700.ewp`: 2 records, 42 bytes; `em020403.ewp`: 1 record, 25 bytes):

| Field | Type | Offset in `cEmWarpParam` |
| --- | --- | --- |
| `mWarpDist[0..2]` | `f32` x 3 (`readF32`) | 0x8 |
| `mGroundCheckDist` | `f32` (`nDDOIO::readData`) | 0x14 |
| `mIsGroundCheckExtend` | `bool`, one byte (`nDDOIO::readData`) | 0x18 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM020403/obj/em/em020403/params/em020403.ewp` (25 bytes): 1 record of `cEmWarpParam` (32 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 |
| --- | --- |
| `mWarpDist` † | [3000, 100, 0] |
| `mGroundCheckDist` | 0 |
| `mIsGroundCheckExtend` | false |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 2 values compared.

## Data model

An `rEmWarpParam` (`.ewp`, the two warping enemies em020700 and em020403) holds three warp distances and how far the warp looks for ground *(inferred from the names)*.

<!-- data-model:generated begin -->
The classes `rEmWarpParam` holds its data in: 2 types with 3 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEmWarpParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEmWarpParam`](../../data-classes/game-data-tables/cEmWarpParam.md) | An enemy's warp distances and ground check. | `MtObject` | 3 |
| `rEmWarpParam::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rEmWarpParam`

No data members.

### Nested types

#### `rEmWarpParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEmWarpParam` | 3 | 32 | [`cEmWarpParam`](../../data-classes/game-data-tables/cEmWarpParam.md) |

### Readers

- `cpEmWarpCtrl::setResource` (`recompilation/src/DD_ONLINE/prog/cpEmWarpCtrl.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEmWarpParam`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 9 records of `cEmWarpParam` in 5 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 18 values compared in 5 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 5 | 9 | 1 | 2 | 2 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.ewp` | 5 | 9 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mGroundCheckDist` | 0x14 | 9 | 2 | `0` | `800` | `800` (8), `0` (1) |
| `mIsGroundCheckExtend` | 0x18 | 9 | 2 |  |  | `true` (8), `false` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM020403/obj/em/em020403/params/em020403.ewp`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 5 entries in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM020403/obj/em/em020403/params/em020403.ewp` | 25 | `EM/EM020403/obj/em/em020403/params` |
| `nativePC/rom/EM/EM020700/obj/em/em020700/params/em020700.ewp` | 42 | `EM/EM020700/obj/em/em020700/params` |
| `EM/EM020403.arc:obj\em\em020403\params\em020403` | 32 packed, 25 unpacked | `EM` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM020403/obj/em/em020403/params/em020403.ewp.json`](/client/02030004-v2/EM/EM020403/obj/em/em020403/params/em020403.ewp.json).
