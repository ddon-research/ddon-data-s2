---
status: reconstructed
---

# rErosionSmallInfoRes

The [erosion](../../glossary.md#erosion) settings of a small enemy: one record of cancel and cancel-wait timers and the scale rates while the erosion is active and inactive *([inferred](../../glossary.md#inferred) from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.eroSmall_info` |
| Version | `u32` at 0x0 = 4 (`getDataVersion()`, `cErosionSmallInfoRes::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x68b68e59` |
| [Base chain](../../glossary.md#base-chain) | `rErosionSmallInfoRes : rTbl2<cErosionSmallInfoRes> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rErosionRegion.h`](/recompilation/src/DD_ONLINE/prog/rErosionRegion.h) (shared with the other erosion tables) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 14 loose files; 14 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 14 of 14 files |
| Save | own 0; derived 14 of 14 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cErosionSmallInfoRes>::load` (0x1a8dbf0), the default `loadCore` (0x1a8dd00), then `rErosionSmallInfoRes::loadData` (0x671e70) per record, 20 bytes on disk (every file: 1 record, 28 bytes): five `f32` through `nDDOIO::readData`, in member order:

| Field | Offset in `cErosionSmallInfoRes` |
| --- | --- |
| `mCancelTimer` | 0x8 |
| `mCancelWaitTimer` | 0xc |
| `mScaleActiveRate` | 0x10 |
| `mScaleInActiveMax` | 0x14 |
| `mScaleInActiveMin` | 0x18 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010160/obj/em/em010160/params/em010160.eroSmall_info` (28 bytes): 1 record of `cErosionSmallInfoRes` (32 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 |
| --- | --- |
| `mCancelTimer` | 480 |
| `mCancelWaitTimer` | 480 |
| `mScaleActiveRate` | 1.14 |
| `mScaleInActiveMax` | 0.92 |
| `mScaleInActiveMin` | 0.85 |

## Data model

A smaller infected enemy's erosion in one [`cErosionSmallInfoRes`](../../data-classes/game-data-tables/cErosionSmallInfoRes.md) record: when it is cancelled and how much the enemy grows while eroded (14% to 30%) and shrinks back. Its 14 files all belong to infected kinds, from em010160, the Infected Hobgoblin, to em015910, the Severely Infected Demon. See [Erosion](../../../explanation/resources/erosion.md).

<!-- data-model:generated begin -->
The classes `rErosionSmallInfoRes` holds its data in: 2 types with 5 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rErosionSmallInfoRes.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cErosionSmallInfoRes`](../../data-classes/game-data-tables/cErosionSmallInfoRes.md) | One record per small eroded enemy, 14 files. | `MtObject` | 5 |
| `rErosionSmallInfoRes::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rErosionSmallInfoRes`

No data members.

### Nested types

#### `rErosionSmallInfoRes::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cErosionSmallInfoRes` | 5 | 32 | [`cErosionSmallInfoRes`](../../data-classes/game-data-tables/cErosionSmallInfoRes.md) |

### Readers

- `cpErosionEnemySmall::setErosionSmallInfoRes` (`recompilation/src/DD_ONLINE/prog/cpErosionEnemySmall.cpp`)
- `cpErosionEnemySmall::setupBeforeContext` (`recompilation/src/DD_ONLINE/prog/cpErosionEnemySmall.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rErosionSmallInfoRes`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 14 records of `cErosionSmallInfoRes` in 14 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 14 | 14 | 1 | 1 | 1 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.eroSmall_info` | 14 | 14 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mCancelTimer` | 0x8 | 14 | 3 | `360` | `600` | `480` (6), `600` (5), `360` (3) |
| `mCancelWaitTimer` | 0xc | 14 | 3 | `360` | `600` | `480` (6), `600` (5), `360` (3) |
| `mScaleActiveRate` | 0x10 | 14 | 6 | `1.14` | `1.3` | `1.14` (6), `1.22` (3), `1.18` (2) |
| `mScaleInActiveMax` | 0x14 | 14 | 5 | `0.88` | `1.07` | `0.92` (6), `0.88` (3), `0.9` (3) |
| `mScaleInActiveMin` | 0x18 | 14 | 5 | `0.77` | `1` | `0.85` (6), `0.77` (3), `0.8` (3) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010160/obj/em/em010160/params/em010160.eroSmall_info`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 14 entries in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010160/obj/em/em010160/params/em010160.eroSmall_info` | 28 | `EM/EM010160/obj/em/em010160/params` |
| `nativePC/rom/EM/EM010614/obj/em/em010614/params/em010614.eroSmall_info` | 28 | `EM/EM010614/obj/em/em010614/params` |
| `EM/EM010160.arc:obj\em\em010160\params\em010160` | 32 packed, 28 unpacked | `EM` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010160/obj/em/em010160/params/em010160.eroSmall_info.json`](/client/02030004-v2/EM/EM010160/obj/em/em010160/params/em010160.eroSmall_info.json).
