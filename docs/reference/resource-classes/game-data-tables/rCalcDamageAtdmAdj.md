---
status: reconstructed
---

# rCalcDamageAtdmAdj

A curve for the damage formula: for each `mAtdmRate` key, the damage adjustment `mDamageAdj`, with one file for players (`calcDamageAdjAtDm`) and one for enemies (`calcDamageAdjAtDmEm`) *([inferred](../../glossary.md#inferred) from the names; what "Atdm" stands for is not in [DWARF](../../glossary.md#dwarf))*.

## At a glance

| | |
| --- | --- |
| Extension | `.cda` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cCalcDamageAtdmAdj::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x7bea8828` |
| [Base chain](../../glossary.md#base-chain) | `rCalcDamageAtdmAdj : rTbl2<cCalcDamageAtdmAdj> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCalcDamage.h`](/recompilation/src/DD_ONLINE/prog/rCalcDamage.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 2 loose files; 2 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 2 of 2 files |
| Save | own 0; derived 2 of 2 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCalcDamageAtdmAdj>::load` (0x1a77aa0), the default `loadCore` (0x1a77bb0), then `rCalcDamageAtdmAdj::loadData` (0x6499e0) per record, 8 bytes on disk (both samples: 401 records, 3,216 bytes):

| Field | Type | Offset in `cCalcDamageAtdmAdj` |
| --- | --- | --- |
| `mAtdmRate` | `f32` | 0x8 |
| `mDamageAdj` | `f32` | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/etc/calcDamageAdjAtDm.cda` (3,216 bytes): 401 records of `cCalcDamageAtdmAdj` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mAtdmRate` | `mDamageAdj` |
| --- | --- |
| -200 | 0.161506 |
| -199 | 0.162985 |
| -198 | 0.164477 |
| -197 | 0.165983 |
| -196 | 0.167503 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 802 values compared.

## Data model

An `rCalcDamageAtdmAdj` is a curve: the damage multiplier for each attack-to-defence balance from -200 to 200, 401 rows, rising from 0.16 to 6.19. Two files, `calcDamageAdjAtDm.cda` and `calcDamageAdjAtDmEm.cda` (the enemies' curve), hold identical values in this build.

<!-- data-model:generated begin -->
The classes `rCalcDamageAtdmAdj` holds its data in: 2 types with 2 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCalcDamageAtdmAdj.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cCalcDamageAtdmAdj`](../../data-classes/game-data-tables/cCalcDamageAtdmAdj.md) | A point of the attack-to-defence curve: the balance and the damage multiplier there. | `MtObject` | 2 |
| `rCalcDamageAtdmAdj::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rCalcDamageAtdmAdj`

No data members.

### Nested types

#### `rCalcDamageAtdmAdj::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCalcDamageAtdmAdj` | 2 | 16 | [`cCalcDamageAtdmAdj`](../../data-classes/game-data-tables/cCalcDamageAtdmAdj.md) |

### Readers

- `sObjCollision::createResource` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCalcDamageAtdmAdj`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 802 records of `cCalcDamageAtdmAdj` in 2 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 1,604 values compared in 2 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 2 | 802 | 401 | 401 | 401 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/*.cda` | 2 | 802 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mAtdmRate` | 0x8 | 802 | 401 | `-200` | `200` | `-1` (2), `-10` (2), `-100` (2) |
| `mDamageAdj` | 0xc | 802 | 401 | `0.161506` | `6.191736` | `0.161506` (2), `0.162985` (2), `0.164477` (2) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/etc/calcDamageAdjAtDm.cda`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 2 entries in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/calcDamageAdjAtDm.cda` | 3,216 | `game_common/etc` |
| `nativePC/rom/game_common/etc/calcDamageAdjAtDmEm.cda` | 3,216 | `game_common/etc` |
| `game_common.arc:etc\calcDamageAdjAtDmEm` | 2,320 packed, 3,216 unpacked | rom root |

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/etc/calcDamageAdjAtDm.cda.json`](/client/02030004-v2/game_common/etc/calcDamageAdjAtDm.cda.json).
