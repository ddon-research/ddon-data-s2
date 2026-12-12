---
status: reconstructed
---

# rAdjLimitParam

The upper and lower bounds of the damage formula's adjustments (guard, stamina, HP damage, shrink, blow, shake, down, status ailments, healing), kept in one table `dmAdjLimitParam.alp` *([inferred](../../glossary.md#inferred) from the member names; the owner is `rCalcDamage.h`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.alp` |
| Version | `u32` at 0x0 = 5 (`getDataVersion()`, `cAdjLimitParam::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x4e5da7ff` |
| [Base chain](../../glossary.md#base-chain) | `rAdjLimitParam : rTbl2<cAdjLimitParam> : rTbl2Base : cResource : MtObject` |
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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cAdjLimitParam>::load` (0x1a788b0), the default `loadCore` (0x1a789c0), then `rAdjLimitParam::loadData` (0x64b630, 3,564 bytes) per record. Each array is read pairwise, Max then Min for index 0, then for index 1, and so on:

| Fields | Type | Count each | Offsets in `cAdjLimitParam` |
| --- | --- | --- | --- |
| `mGuardAtkAdjMax/Min`, `mGuardDefAdjMax/Min`, `mStaminaDamageAdjMax/Min` | `f32[5]` | 5 | 0x8 to 0x6c |
| `mHpDamageAtkAdjMax/Min`, `mHpDamageDefAdjMax/Min` | `f32[7]` | 7 | 0x80 to 0xd4 |
| `mShrink…`, `mBlow…`, `mShake…`, `mDown…`, `mOcd…`, `mHpHeal…`, `mStaminaHeal…` (`Atk` and `Def`, `Max` and `Min`) | `f32[5]` | 5 | 0xf0 to 0x30c |
| `mHolyAbsorpMax`, `mHolyAbsorpMin` | `u16` | 1 | 0x320, 0x322 |
| `mDamageMax`, `mDamageMin` | `f32` | 1 | 0x324, 0x328 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/etc/dmAdjLimitParam.alp` (812 bytes): 1 record of `cAdjLimitParam` (816 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 |
| --- | --- |
| `mGuardAtkAdjMax` † | [10, 0, 10, -10, …] (5) |
| `mGuardAtkAdjMin` † | [-10, 10, -10, 10, …] (5) |
| `mGuardDefAdjMax` † | [10, -10, 10, -10, …] (5) |
| `mGuardDefAdjMin` † | [-10, 10, -10, 10, …] (5) |
| `mStaminaDamageAdjMax` † | [10, -10, 10, -10, …] (5) |
| `mStaminaDamageAdjMin` † | [-10, 10, -10, 10, …] (5) |
| `mHpDamageAtkAdjMax` † | [10, -10, 10, -10, …] (7) |
| `mHpDamageAtkAdjMin` † | [-10, 10, -10, 10, …] (7) |
| `mHpDamageDefAdjMax` † | [10, -10, 10, -10, …] (7) |
| `mHpDamageDefAdjMin` † | [-10, 10, -10, 10, …] (7) |
| `mShrinkAtkAdjMax` † | [10, -10, 10, -10, …] (5) |
| `mShrinkAtkAdjMin` † | [-10, 10, -10, 10, …] (5) |

The first 12 of 42 members. † [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 4 values compared.

## Data model

An `rAdjLimitParam` (`game_common/etc/dmAdjLimitParam.alp`) holds one `cAdjLimitParam` record: for each kind of combat adjustment (guard, stamina damage, HP damage, stagger, knock-back, shake, knock-down, status condition, HP and stamina healing; attacker's side and defender's side), a maximum and a minimum per slot. The slots are the `nObjCollision::*_ADJ_TYPE` enums: ability, item, [quest](../../glossary.md#quest), status and their sum, and for HP damage also physical and magic. The record ends with the holy-absorption bounds and the damage cap of one hit (9999). The whole family is described in [Combat tables](../../../explanation/resources/combat-tables.md).

<!-- data-model:generated begin -->
The classes `rAdjLimitParam` holds its data in: 2 types with 42 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rAdjLimitParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cAdjLimitParam`](../../data-classes/game-data-tables/cAdjLimitParam.md) | The clamps of every combat adjustment: a minimum and a maximum per adjustment slot, and the damage cap. | `MtObject` | 42 |
| `rAdjLimitParam::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rAdjLimitParam`

No data members.

### Nested types

#### `rAdjLimitParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cAdjLimitParam` | 42 | 816 | [`cAdjLimitParam`](../../data-classes/game-data-tables/cAdjLimitParam.md) |

### Readers

- `sObjCollision::createResource` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rAdjLimitParam`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 1 record of `cAdjLimitParam` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 4 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 1 | 1 | 1 | 1 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/*.alp` | 1 | 1 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mHolyAbsorpMax` | 0x320 | 1 | 1 | `3000` | `3000` | `3000` (1) |
| `mHolyAbsorpMin` | 0x322 | 1 | 1 | `0` | `0` | `0` (1) |
| `mDamageMax` | 0x324 | 1 | 1 | `9999` | `9999` | `9999` (1) |
| `mDamageMin` | 0x328 | 1 | 1 | `0` | `0` | `0` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/etc/dmAdjLimitParam.alp`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row: `u32` version, `u32` record count, then the records ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/dmAdjLimitParam.alp` | 812 | `game_common/etc` |
| `game_common.arc:etc\dmAdjLimitParam` | 40 packed, 812 unpacked | rom root |

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/etc/dmAdjLimitParam.alp.json`](/client/02030004-v2/game_common/etc/dmAdjLimitParam.alp.json).
