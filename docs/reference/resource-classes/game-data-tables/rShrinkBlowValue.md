---
status: reconstructed
---

# rShrinkBlowValue

The motion of a character knocked back: per damage type and level, a horizontal speed and acceleration and a vertical speed and gravity *(the purpose is [inferred](../../glossary.md#inferred) from the member and class names; the class sits in the damage calculation's header, `rCalcDamage.h`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sbv` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cShrinkBlowValue::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x2979ff46` |
| [Base chain](../../glossary.md#base-chain) | `rShrinkBlowValue : rTbl2<cShrinkBlowValue> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCalcDamage.h`](/recompilation/src/DD_ONLINE/prog/rCalcDamage.h) |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cShrinkBlowValue>::load` (0x1a78530), the default `loadCore` (0x1a78640), then `rShrinkBlowValue::loadData` (0x64b3e0) per record, which reads each field with `nDDOIO::readData` at its [DWARF](../../glossary.md#dwarf) width, 24 bytes on disk (`shrinkBlowValue.sbv`: 48 records, 1,160 bytes):

| Field | Type | Offset in `cShrinkBlowValue` |
| --- | --- | --- |
| `mDamageType` | `u32` | 0x8 |
| `mLv` | `u32` | 0xc |
| `mSpeedXZ` | `f32` | 0x10 |
| `mAccelerateXZ` | `f32` | 0x14 |
| `mSpeedY` | `f32` | 0x18 |
| `mGravityY` | `f32` | 0x1c |

The header holds the other damage tables, among them [rCalcDamageLvAdj](rCalcDamageLvAdj.md). No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/etc/shrinkBlowValue.sbv` (1,160 bytes): 48 records of `cShrinkBlowValue` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mDamageType` | `mLv` | `mSpeedXZ` | `mAccelerateXZ` | `mSpeedY` | `mGravityY` |
| --- | --- | --- | --- | --- | --- |
| 0 | 1 | 14.5 | -3.25 | 0 | -3.25 |
| 0 | 2 | 35.75 | -3.25 | 0 | -3.25 |
| 0 | 3 | 47.75 | -3.25 | 0 | -3.25 |
| 1 | 1 | 14.5 | -3.25 | 0 | -3.25 |
| 1 | 2 | 35.75 | -3.25 | 0 | -3.25 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 288 values compared.

## Data model

How far a hit character flies: 48 [`cShrinkBlowValue`](../../data-classes/game-data-tables/cShrinkBlowValue.md) motions per damage type (blow, launch, slam, collapse and their air forms) and level (low to very high), with horizontal and vertical speed and gravity. See [Combat](../../../explanation/features/combat.md).

<!-- data-model:generated begin -->
The classes `rShrinkBlowValue` holds its data in: 2 types with 6 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rShrinkBlowValue.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cShrinkBlowValue`](../../data-classes/game-data-tables/cShrinkBlowValue.md) | 48 knock-back motions, per damage type and level. | `MtObject` | 6 |
| `rShrinkBlowValue::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rShrinkBlowValue`

No data members.

### Nested types

#### `rShrinkBlowValue::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cShrinkBlowValue` | 6 | 32 | [`cShrinkBlowValue`](../../data-classes/game-data-tables/cShrinkBlowValue.md) |

### Readers

- `sObjCollision::createResource` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- `sObjCollision::getShBlValue` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rShrinkBlowValue`, which the export leaves out
- `uCharacter::makeDamageVec` (`recompilation/src/DD_ONLINE/prog/uCharacter.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 48 records of `cShrinkBlowValue` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 288 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 48 | 48 | 48 | 48 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/*.sbv` | 1 | 48 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mDamageType` | 0x8 | 48 | 13 | `0` | `261` | `2` (4), `258` (4), `259` (4) |
| `mLv` | 0xc | 48 | 4 | `1` | `4` | `1` (13), `2` (13), `3` (13) |
| `mSpeedXZ` | 0x10 | 48 | 12 | `0` | `68.3` | `3` (14), `0` (13), `22.2` (6) |
| `mAccelerateXZ` | 0x14 | 48 | 3 | `-3.25` | `0` | `-0.1` (26), `0` (13), `-3.25` (9) |
| `mSpeedY` | 0x18 | 48 | 14 | `-100` | `68.25` | `0` (18), `15` (6), `24.9` (6) |
| `mGravityY` | 0x1c | 48 | 2 | `-4` | `-3.25` | `-3.25` (36), `-4` (12) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/etc/shrinkBlowValue.sbv`.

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
| `nativePC/rom/game_common/etc/shrinkBlowValue.sbv` | 1,160 | `game_common/etc` |
| `game_common.arc:etc\shrinkBlowValue` | 272 packed, 1,160 unpacked | rom root |

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/etc/shrinkBlowValue.sbv.json`](/client/02030004-v2/game_common/etc/shrinkBlowValue.sbv.json).
