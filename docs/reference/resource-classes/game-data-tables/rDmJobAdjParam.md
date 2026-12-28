---
status: reconstructed
---

# rDmJobAdjParam

The damage formula's per-job adjustments for players: for each job, action-rate, damage, stamina, enchant, blow, ailment, fatigue and chance adjustments, the attack-to-damage rate caps, and the healing factors *([inferred](../../glossary.md#inferred) from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.dja` |
| Version | `u32` at 0x0 = 9 (`getDataVersion()`, `cDmJobAdjParam::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x18aaf296` |
| [Base chain](../../glossary.md#base-chain) | `rDmJobAdjParam : rTbl2<cDmJobAdjParam> : rTbl2Base : cResource : MtObject` |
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
| [Status](../../glossary.md#whole) | whole; every load method proven |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cDmJobAdjParam>::load` (0x1a78220), the default `loadCore` (0x1a78330), then `rDmJobAdjParam::loadData` (0x64ac50) per record, 64 bytes on disk (the sample: 10 records, one per job, 648 bytes). The fields are read in member order:

| Field | Type | Offset in `cDmJobAdjParam` |
| --- | --- | --- |
| `mJobType` | `u32` | 0x8 |
| `mActionRateAdj`, `mDamageAdj`, `mStaminaDamageAdj`, `mEnchantDamageAdj`, `mAbilityBlowAdj`, `mHumanEmOcdAdj`, `mTiredDamageAdj`, `mChanceDamageAdj` | `f32` each | 0xc to 0x28 |
| `mAtDmRateMaxPhys`, `mAtDmRateMaxMagic` | `f32` | 0x2c, 0x30 |
| `mHealBaseMagicAdjAdd`, `mHealBaseMagicAdjMulti`, `mHealWepMagicAdjAdd`, `mHealWepMagicAdjMulti` | `f32` | 0x34 to 0x40 |
| `mShrinkBlowSaveAdj` | `f32` | 0x44 |

No `save` of its own; the reconstruction's derived save inverts `loadData`. The [pawn](../../glossary.md#pawn) counterpart is [rDmJobPawnAdjParam](rDmJobPawnAdjParam.md).

## Sample values

`nativePC/rom/game_common/obj/pl/pl000000/param/etc/dmJobAdj.dja` (648 bytes): 10 records of `cDmJobAdjParam` (72 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mJobType` | 1 | 2 | 3 | 4 | 5 |
| `mActionRateAdj` | 1 | 1 | 1 | 1 | 1 |
| `mDamageAdj` | 1 | 1 | 1 | 1 | 1 |
| `mStaminaDamageAdj` | 1.2 | 1 | 1 | 1 | 1 |
| `mEnchantDamageAdj` | 1 | 1 | 1 | 1 | 1 |
| `mAbilityBlowAdj` | 1 | 0.5 | 1 | 1 | 1.25 |
| `mHumanEmOcdAdj` | 0.5 | 0.5 | 0.5 | 0.5 | 0.5 |
| `mTiredDamageAdj` | 1 | 0.5 | 1 | 0.75 | 1.5 |

The first 8 of 16 members.

## Data model

An `rDmJobAdjParam` (`dmJobAdj.dja`) holds one row per job (Fighter to Spirit Lancer, `nHuman::JOB_ENUM`) with that job's multipliers on damage, stamina damage, knock-back by abilities, conditions on human enemies, damage to tired targets and in openings, the caps of its attack-to-defence rate, the healing terms and the level-based knock-back resistance. `sObjCollision::getDmJobAdjParam(jobID)` finds the row, and `calcDamagePrepare` takes it first ([combat](../../../explanation/features/combat.md#how-a-hit-resolves)); [jobs](../../../explanation/features/jobs.md).

<!-- data-model:generated begin -->
The classes `rDmJobAdjParam` holds its data in: 2 types with 16 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rDmJobAdjParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cDmJobAdjParam`](../../data-classes/game-data-tables/cDmJobAdjParam.md) | One job's damage adjustments. | `MtObject` | 16 |
| `rDmJobAdjParam::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rDmJobAdjParam`

No data members.

### Nested types

#### `rDmJobAdjParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cDmJobAdjParam` | 16 | 72 | [`cDmJobAdjParam`](../../data-classes/game-data-tables/cDmJobAdjParam.md) |

### Readers

- `cBlowShrinkDmInfo::calcSaveShrinkBlowAttack` (`recompilation/src/DD_ONLINE/prog/cBlowShrinkDmInfo.cpp`)
- `cpHpDamageCtrl::calcDamagePrepare` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `cpHpDamageCtrl::callbackHealedAfter_calc` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `rTbl2<cDmJobAdjParam>::allocData` (`recompilation/src/DD_ONLINE/prog/rCalcDamage.cpp`)
- `sObjCollision::createResource` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- `sObjCollision::getDmJobAdjParam` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rDmJobAdjParam`, which the export leaves out
- `uDDOModel::calcGuard` (`recompilation/src/DD_ONLINE/prog/uDDOModel.cpp`)
- `uHuman::calcStaminaDamage` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHuman::callbackDamageAfter_calcEnd` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHuman::makeAdjustDownChanceCommon` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHumanEnemy::makeOcdAttackInfo` (`recompilation/src/DD_ONLINE/prog/uHumanEnemy.cpp`)
- `uHumanEnemy::makeOcdAttackInfoShl` (`recompilation/src/DD_ONLINE/prog/uHumanEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 10 records of `cDmJobAdjParam` in 1 file. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 10 | 10 | 10 | 10 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/obj/pl/pl#/param/etc/*.dja` | 1 | 10 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mJobType` | 0x8 | 10 | 10 | `1` | `10` | `1` (1), `10` (1), `2` (1) |
| `mActionRateAdj` | 0xc | 10 | 1 | `1` | `1` | `1` (10) |
| `mDamageAdj` | 0x10 | 10 | 1 | `1` | `1` | `1` (10) |
| `mStaminaDamageAdj` | 0x14 | 10 | 2 | `1` | `1.2` | `1` (9), `1.2` (1) |
| `mEnchantDamageAdj` | 0x18 | 10 | 1 | `1` | `1` | `1` (10) |
| `mAbilityBlowAdj` | 0x1c | 10 | 4 | `0.5` | `1.5` | `1` (7), `0.5` (1), `1.25` (1) |
| `mHumanEmOcdAdj` | 0x20 | 10 | 1 | `0.5` | `0.5` | `0.5` (10) |
| `mTiredDamageAdj` | 0x24 | 10 | 5 | `0.5` | `2` | `0.75` (3), `1` (3), `1.5` (2) |
| `mChanceDamageAdj` | 0x28 | 10 | 5 | `0.5` | `2` | `0.75` (3), `1` (3), `1.5` (2) |
| `mAtDmRateMaxPhys` | 0x2c | 10 | 9 | `1` | `4.375` | `1` (2), `1.2` (1), `1.25` (1) |
| `mAtDmRateMaxMagic` | 0x30 | 10 | 6 | `1` | `4.375` | `1` (5), `1.5` (1), `2.16` (1) |
| `mHealBaseMagicAdjAdd` | 0x34 | 10 | 2 | `-30` | `0` | `0` (7), `-30` (3) |
| `mHealBaseMagicAdjMulti` | 0x38 | 10 | 2 | `1` | `5` | `1` (8), `5` (2) |
| `mHealWepMagicAdjAdd` | 0x3c | 10 | 2 | `-30` | `0` | `0` (9), `-30` (1) |
| `mHealWepMagicAdjMulti` | 0x40 | 10 | 2 | `1` | `5` | `1` (8), `5` (2) |
| `mShrinkBlowSaveAdj` | 0x44 | 10 | 5 | `0.5` | `1.75` | `1` (4), `0.75` (2), `1.5` (2) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/obj/pl/pl000000/param/etc/dmJobAdj.dja`.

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
| `nativePC/rom/game_common/obj/pl/pl000000/param/etc/dmJobAdj.dja` | 648 | `game_common/obj/pl/pl000000/param/etc` |
| `game_common.arc:obj\pl\pl000000\param\etc\dmJobAdj` | 160 packed, 648 unpacked | rom root |

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/obj/pl/pl000000/param/etc/dmJobAdj.dja.json`](/client/02030004-v2/game_common/obj/pl/pl000000/param/etc/dmJobAdj.dja.json).
