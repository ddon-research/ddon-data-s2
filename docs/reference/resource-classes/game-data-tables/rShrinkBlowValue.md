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
| Header | `recompilation/src/DD_ONLINE/prog/rCalcDamage.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 files (all-roots run t649) |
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

`nativePC/rom/game_common/etc/shrinkBlowValue.sbv` (1,160 bytes): 48 records of `cShrinkBlowValue` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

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
The classes `rShrinkBlowValue` holds its data in, from the DWARF layout records: 2 types with 6 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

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

- `allocData` (`shared/rTbl2.cpp`)
- `cShrinkBlowValue::MyDTI::newInstance` (`shared/rCalcDamage.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rCalcDamage.cpp`)
- `getDataNum` (`shared/rCalcDamage.cpp`)
- `load` (`shared/rCalcDamage.cpp`)
- `loadCore` (`shared/rCalcDamage.cpp`)
- `sObjCollision::createResource` (`shared/sObjCollision.cpp`)
- `sObjCollision::getShBlValue` (`shared/sObjCollision.cpp`)
- `save` (`derived/rShrinkBlowValue.save.cpp`)
- `uCharacter::makeDamageVec` (`shared/uCharacter.cpp`)
- `~rTbl2` (`shared/rCalcDamage.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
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
