---
status: reconstructed
---

# rCaughtDamageRateRefTbl

An index table that maps each case to a row of [rCaughtDamageRateTbl](rCaughtDamageRateTbl.md), the damage rates applied while a character is caught *([inferred](../../glossary.md#inferred) from the names and the one `u32` field)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cdrr` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cCaughtDamageRateReference::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x2ec2e88a` |
| [Base chain](../../glossary.md#base-chain) | `rCaughtDamageRateRefTbl : rTbl2<cCaughtDamageRateReference> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCaughtDamageRateRefTbl.h`](/recompilation/src/DD_ONLINE/prog/rCaughtDamageRateRefTbl.h) |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCaughtDamageRateReference>::load` (0x1a7b4b0), the default `loadCore` (0x1a7b5c0), then `rCaughtDamageRateRefTbl::loadData` (0x651170) per record, which returns false for a null record. The sample holds 22 records of 4 bytes (96 bytes):

| Field | Type | Offset in `cCaughtDamageRateReference` |
| --- | --- | --- |
| `mReferenceIndex` | `u32` | 0x8 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/param/caughtdamageratereftbl.cdrr` (96 bytes): 22 records of `cCaughtDamageRateReference` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| `mReferenceIndex` |
| --- |
| 1 |
| 2 |
| 1 |
| 1 |
| 1 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 22 values compared.

## Data model

An `rCaughtDamageRateRefTbl` (`caughtdamageratereftbl.cdrr`) maps each of the 22 catch types to a row of [rCaughtDamageRateTbl](rCaughtDamageRateTbl.md); `sObjCollision::getCaughtDamageRate` reads both. Two catch types point elsewhere than row 1: `HUMAN_BEARDOWN` (row 2, 1.1) and `BIND_ANCHOR` (row 3, 1.5).

<!-- data-model:generated begin -->
The classes `rCaughtDamageRateRefTbl` holds its data in, from the DWARF layout records: 2 types with 1 field, 2 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCaughtDamageRateRefTbl.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cCaughtDamageRateReference`](../../data-classes/game-data-tables/cCaughtDamageRateReference.md) | For one catch type, which row of the caught-damage table applies. | `MtObject` | 1 |
| `rCaughtDamageRateRefTbl::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rCaughtDamageRateRefTbl`

No data members.

### Nested types

#### `rCaughtDamageRateRefTbl::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCaughtDamageRateReference` | 1 | 16 | [`cCaughtDamageRateReference`](../../data-classes/game-data-tables/cCaughtDamageRateReference.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cCaughtDamageRateReference::MyDTI::newInstance` (`rCaughtDamageRateRefTbl/rCaughtDamageRateRefTbl.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rCaughtDamageRateRefTbl/rCaughtDamageRateRefTbl.cpp`)
- `getDataNum` (`rCaughtDamageRateRefTbl/rCaughtDamageRateRefTbl.cpp`)
- `load` (`rCaughtDamageRateRefTbl/rCaughtDamageRateRefTbl.cpp`)
- `loadCore` (`rCaughtDamageRateRefTbl/rCaughtDamageRateRefTbl.cpp`)
- `sObjCollision::createResource` (`shared/sObjCollision.cpp`)
- `save` (`derived/rCaughtDamageRateRefTbl.save.cpp`)
- `~rTbl2` (`rCaughtDamageRateRefTbl/rCaughtDamageRateRefTbl.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 22 records of `cCaughtDamageRateReference` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 22 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 22 | 22 | 22 | 22 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/param/*.cdrr` | 1 | 22 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mReferenceIndex` | 0x8 | 22 | 3 | `1` | `3` | `1` (20), `2` (1), `3` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/param/caughtdamageratereftbl.cdrr`.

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
| `nativePC/rom/game_common/param/caughtdamageratereftbl.cdrr` | 96 | `game_common/param` |
| `game_common.arc:param\caughtdamageratereftbl` | 32 packed, 96 unpacked | rom root |

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).
