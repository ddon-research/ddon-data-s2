---
status: reconstructed
---

# rCalcDamageAtdmAdjRate

A short key-to-rate table that scales the [rCalcDamageAtdmAdj](rCalcDamageAtdmAdj.md) adjustment, one file in `game_common/etc` *([inferred](../../glossary.md#inferred) from the names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cdarate` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cCalcDamageAtdmAdjRate::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x5ac4b200` |
| [Base chain](../../glossary.md#base-chain) | `rCalcDamageAtdmAdjRate : rTbl2<cCalcDamageAtdmAdjRate> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCalcDamage.h`](/recompilation/src/DD_ONLINE/prog/rCalcDamage.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCalcDamageAtdmAdjRate>::load` (0x1a77e60), the default `loadCore` (0x1a77f70), then `rCalcDamageAtdmAdjRate::loadData` (0x649d70) per record, 8 bytes on disk (the sample: 4 records, 40 bytes):

| Field | Type | Offset in `cCalcDamageAtdmAdjRate` |
| --- | --- | --- |
| `mKeyValue` | `f32` | 0x8 |
| `mAtdmAdjRate` | `f32` | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/etc/calcDamageAtdmAdjRate.cdarate` (40 bytes): 4 records of `cCalcDamageAtdmAdjRate` (16 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mKeyValue` | `mAtdmAdjRate` |
| --- | --- |
| 100 | 1 |
| 200 | 1 |
| 300 | 1 |
| 400 | 1 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 8 values compared.

## Data model

An `rCalcDamageAtdmAdjRate` (`calcDamageAtdmAdjRate.cdarate`) holds four rows, keys 100 to 400, each with rate 1: a scale on [rCalcDamageAtdmAdj](rCalcDamageAtdmAdj.md)'s curve that changes nothing in this build *(inferred from the names)*.

<!-- data-model:generated begin -->
The classes `rCalcDamageAtdmAdjRate` holds its data in: 2 types with 2 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCalcDamageAtdmAdjRate.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cCalcDamageAtdmAdjRate`](../../data-classes/game-data-tables/cCalcDamageAtdmAdjRate.md) | A key and the scale of the attack-to-defence adjustment there. | `MtObject` | 2 |
| `rCalcDamageAtdmAdjRate::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rCalcDamageAtdmAdjRate`

No data members.

### Nested types

#### `rCalcDamageAtdmAdjRate::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCalcDamageAtdmAdjRate` | 2 | 16 | [`cCalcDamageAtdmAdjRate`](../../data-classes/game-data-tables/cCalcDamageAtdmAdjRate.md) |

### Readers

- `sObjCollision::createResource` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCalcDamageAtdmAdjRate`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 4 records of `cCalcDamageAtdmAdjRate` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 8 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 4 | 4 | 4 | 4 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/*.cdarate` | 1 | 4 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mKeyValue` | 0x8 | 4 | 4 | `100` | `400` | `100` (1), `200` (1), `300` (1) |
| `mAtdmAdjRate` | 0xc | 4 | 1 | `1` | `1` | `1` (4) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/etc/calcDamageAtdmAdjRate.cdarate`.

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
| `nativePC/rom/game_common/etc/calcDamageAtdmAdjRate.cdarate` | 40 | `game_common/etc` |
| `game_common.arc:etc\calcDamageAtdmAdjRate` | 32 packed, 40 unpacked | rom root |

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/etc/calcDamageAtdmAdjRate.cdarate.json`](/client/02030004-v2/game_common/etc/calcDamageAtdmAdjRate.cdarate.json).
