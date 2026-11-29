---
status: reconstructed
---

# rCaughtDamageRateTbl

A list of damage rates for a character that is caught or held, indexed through [rCaughtDamageRateRefTbl](rCaughtDamageRateRefTbl.md) *([inferred](../../glossary.md#inferred) from the names and the one `f32` field)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cdrt` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cCaughtDamageRate::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x7daa553d` |
| [Base chain](../../glossary.md#base-chain) | `rCaughtDamageRateTbl : rTbl2<cCaughtDamageRate> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCaughtDamageRateTbl.h`](/recompilation/src/DD_ONLINE/prog/rCaughtDamageRateTbl.h) |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCaughtDamageRate>::load` (0x1a7b9f0), the default `loadCore` (0x1a7bb00), then `rCaughtDamageRateTbl::loadData` (0x6514e0) per record, which returns false for a null record. The sample holds 11 records of 4 bytes (52 bytes):

| Field | Type | Offset in `cCaughtDamageRate` |
| --- | --- | --- |
| `mDamageRate` | `f32` | 0x8 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/param/caughtdamageratetbl.cdrt` (52 bytes): 11 records of `cCaughtDamageRate` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| `mDamageRate` |
| --- |
| 1 |
| 1 |
| 1.1 |
| 1.5 |
| 1 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 11 values compared.

## Data model

An `rCaughtDamageRateTbl` (`caughtdamageratetbl.cdrt`) holds 11 damage multipliers that a hit with `cAttackParam::mCatchFlag2` adds on a caught unit (`cpHpDamageCtrl::makeDamageAdj`); the reference table chooses the row per catch type.

<!-- data-model:generated begin -->
The classes `rCaughtDamageRateTbl` holds its data in, from the DWARF layout records: 2 types with 1 field, 2 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCaughtDamageRateTbl.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cCaughtDamageRate`](../../data-classes/game-data-tables/cCaughtDamageRate.md) | One damage multiplier for caught units. | `MtObject` | 1 |
| `rCaughtDamageRateTbl::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rCaughtDamageRateTbl`

No data members.

### Nested types

#### `rCaughtDamageRateTbl::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCaughtDamageRate` | 1 | 16 | [`cCaughtDamageRate`](../../data-classes/game-data-tables/cCaughtDamageRate.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cCaughtDamageRate::MyDTI::newInstance` (`rCaughtDamageRateTbl/rCaughtDamageRateTbl.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rCaughtDamageRateTbl/rCaughtDamageRateTbl.cpp`)
- `getDataNum` (`rCaughtDamageRateTbl/rCaughtDamageRateTbl.cpp`)
- `load` (`rCaughtDamageRateTbl/rCaughtDamageRateTbl.cpp`)
- `loadCore` (`rCaughtDamageRateTbl/rCaughtDamageRateTbl.cpp`)
- `sObjCollision::createResource` (`shared/sObjCollision.cpp`)
- `save` (`derived/rCaughtDamageRateTbl.save.cpp`)
- `~rTbl2` (`rCaughtDamageRateTbl/rCaughtDamageRateTbl.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 11 records of `cCaughtDamageRate` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 11 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 11 | 11 | 11 | 11 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/param/*.cdrt` | 1 | 11 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mDamageRate` | 0x8 | 11 | 3 | `1` | `1.5` | `1` (9), `1.1` (1), `1.5` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/param/caughtdamageratetbl.cdrt`.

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
| `nativePC/rom/game_common/param/caughtdamageratetbl.cdrt` | 52 | `game_common/param` |
| `game_common.arc:param\caughtdamageratetbl` | 32 packed, 52 unpacked | rom root |

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).
