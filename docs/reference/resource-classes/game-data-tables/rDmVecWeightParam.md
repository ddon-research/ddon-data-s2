---
status: reconstructed
---

# rDmVecWeightParam

Weight classes for the knock-back vectors of damage reactions: per class, a weight and its adjustments to horizontal and vertical speed and acceleration *([inferred](../../glossary.md#inferred) from the member names; [rEmDamageDirInfo](rEmDamageDirInfo.md) has flags of the same four names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.dvw` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cDmVecWeightParam::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x1668faf1` |
| [Base chain](../../glossary.md#base-chain) | `rDmVecWeightParam : rTbl2<cDmVecWeightParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rDmVecWeightParam.h`](/recompilation/src/DD_ONLINE/prog/rDmVecWeightParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file (all-roots run t649) |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cDmVecWeightParam>::load` (0x1a84aa0), the default `loadCore` (0x1a84bb0), then `rDmVecWeightParam::loadData` (0x65fe00) per record, 20 bytes on disk (the sample: 3 records, 68 bytes):

| Field | Type | Offset in `cDmVecWeightParam` |
| --- | --- | --- |
| `mWeight` | `f32` | 0x8 |
| `mWeightAdjSpeedXZ`, `mWeightAdjSpeedY` | `f32` | 0xc, 0x10 |
| `mWeightAdjAccXZ`, `mWeightAdjAccY` | `f32` | 0x14, 0x18 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/etc/dmWeightParam.dvw` (68 bytes): 3 records of `cDmVecWeightParam` (32 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| `mWeight` | `mWeightAdjSpeedXZ` | `mWeightAdjSpeedY` | `mWeightAdjAccXZ` | `mWeightAdjAccY` |
| --- | --- | --- | --- | --- |
| 0 | 1 | 1 | 1 | 1 |
| 40 | 1 | 1.02 | 1.1 | 1.1 |
| 90 | 1 | 1.05 | 1.2 | 1.2 |

## Data model

An `rDmVecWeightParam` (`dmWeightParam.dvw`) holds three weight classes (from 0, 40 and 90) with multipliers on the speed and acceleration a knocked unit flies with, horizontal and vertical: a heavier unit flies a little differently. `getDmVecWeightParam(weight)` picks the class.

<!-- data-model:generated begin -->
The classes `rDmVecWeightParam` holds its data in, from the DWARF layout records: 2 types with 5 fields, 2 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rDmVecWeightParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cDmVecWeightParam`](../../data-classes/game-data-tables/cDmVecWeightParam.md) | A weight class and how it scales a knocked unit's motion. | `MtObject` | 5 |
| `rDmVecWeightParam::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rDmVecWeightParam`

No data members.

### Nested types

#### `rDmVecWeightParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cDmVecWeightParam` | 5 | 32 | [`cDmVecWeightParam`](../../data-classes/game-data-tables/cDmVecWeightParam.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cDmVecWeightParam::MyDTI::newInstance` (`rDmVecWeightParam/rDmVecWeightParam.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rDmVecWeightParam/rDmVecWeightParam.cpp`)
- `getDataNum` (`rDmVecWeightParam/rDmVecWeightParam.cpp`)
- `load` (`rDmVecWeightParam/rDmVecWeightParam.cpp`)
- `loadCore` (`rDmVecWeightParam/rDmVecWeightParam.cpp`)
- `sObjCollision::createResource` (`shared/sObjCollision.cpp`)
- `sObjCollision::getDmVecWeightParam` (`shared/sObjCollision.cpp`)
- `save` (`derived/rDmVecWeightParam.save.cpp`)
- `~rTbl2` (`rDmVecWeightParam/rDmVecWeightParam.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 3 records of `cDmVecWeightParam` in 1 file. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 3 | 3 | 3 | 3 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/*.dvw` | 1 | 3 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mWeight` | 0x8 | 3 | 3 | `0` | `90` | `0` (1), `40` (1), `90` (1) |
| `mWeightAdjSpeedXZ` | 0xc | 3 | 1 | `1` | `1` | `1` (3) |
| `mWeightAdjSpeedY` | 0x10 | 3 | 3 | `1` | `1.05` | `1` (1), `1.02` (1), `1.05` (1) |
| `mWeightAdjAccXZ` | 0x14 | 3 | 3 | `1` | `1.2` | `1` (1), `1.1` (1), `1.2` (1) |
| `mWeightAdjAccY` | 0x18 | 3 | 3 | `1` | `1.2` | `1` (1), `1.1` (1), `1.2` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/etc/dmWeightParam.dvw`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/dmWeightParam.dvw` | 68 | `game_common/etc` |

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).
