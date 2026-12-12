---
status: reconstructed
---

# rErosionShakeConvert

Converts how hard a player shakes an eroded enemy's core into extra core time: each record pairs a key-shake rate with the time it adds. One file for every enemy, `erosionShakeConvert.ero_addTime` under `em_common` *([inferred](../../glossary.md#inferred) from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ero_addTime` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cErosionShakeConvert::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x2a4169e6` |
| [Base chain](../../glossary.md#base-chain) | `rErosionShakeConvert : rTbl2<cErosionShakeConvert> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCalcDamage.h`](/recompilation/src/DD_ONLINE/prog/rCalcDamage.h) (shared with the damage tables) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cErosionShakeConvert>::load` (0x1a7a090), the default `loadCore` (0x1a7a1a0), then `rErosionShakeConvert::loadData` (0x64dc70) per record, 8 bytes on disk (the one file: 9 records, 80 bytes), both through `nDDOIO::readData`:

| Field | Type | Offset in `cErosionShakeConvert` |
| --- | --- | --- |
| `mKeyShakesRate` | `f32` | 0x8 |
| `mAddCoreTime` | `f32` | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/em_common/obj/em/emParams/erosionShakeConvert.ero_addTime` (80 bytes): 9 records of `cErosionShakeConvert` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mKeyShakesRate` | `mAddCoreTime` |
| --- | --- |
| 0.5 | 60 |
| 1 | 120 |
| 1.5 | 180 |
| 2 | 240 |
| 2.5 | 300 |

## Data model

How the rate at which a player shakes the input turns into extra core time: nine [`cErosionShakeConvert`](../../data-classes/game-data-tables/cErosionShakeConvert.md) steps from 0.5 to 4.5, each adding 60 more, shared by every enemy (`erosionShakeConvert.ero_addTime`) *(inferred from the member names: what the core time does is not traced)*. See [Erosion](../../../explanation/resources/erosion.md).

<!-- data-model:generated begin -->
The classes `rErosionShakeConvert` holds its data in: 2 types with 2 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rErosionShakeConvert.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cErosionShakeConvert`](../../data-classes/game-data-tables/cErosionShakeConvert.md) | Nine rate steps shared by every enemy. | `MtObject` | 2 |
| `rErosionShakeConvert::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rErosionShakeConvert`

No data members.

### Nested types

#### `rErosionShakeConvert::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cErosionShakeConvert` | 2 | 16 | [`cErosionShakeConvert`](../../data-classes/game-data-tables/cErosionShakeConvert.md) |

### Readers

- `sObjCollision::createResource` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- `sObjCollision::findErosionCoreAddTime` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rErosionShakeConvert`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 9 records of `cErosionShakeConvert` in 1 file. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 9 | 9 | 9 | 9 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/*.ero_addTime` | 1 | 9 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mKeyShakesRate` | 0x8 | 9 | 9 | `0.5` | `4.5` | `0.5` (1), `1` (1), `1.5` (1) |
| `mAddCoreTime` | 0xc | 9 | 9 | `60` | `540` | `120` (1), `180` (1), `240` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/em_common/obj/em/emParams/erosionShakeConvert.ero_addTime`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an [ARCC](../../glossary.md#arcc) table |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/erosionShakeConvert.ero_addTime` | 80 | `em_common/obj/em/emParams` |
| `em_common.arc:obj\em\emParams\erosionShakeConvert` | 72 packed, 80 unpacked | `.` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/em_common/obj/em/emParams/erosionShakeConvert.ero_addTime.json`](/client/02030004-v2/em_common/obj/em/emParams/erosionShakeConvert.ero_addTime.json).
