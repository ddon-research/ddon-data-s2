# `cDmJobAdjParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDmJobAdjParam : MtObject` |
| Size | 72 bytes (0x48), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCalcDamage.h` |
| Reached from | [`rDmJobAdjParam`](../../resource-classes/game-data-tables/rDmJobAdjParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mJobType` | `u32` |  | The job, `nHuman::JOB_ENUM` 1 to 10 (job_name.gmd: Fighter, Seeker, Hunter, Priest, Shield Sage, Sorcerer, Warrior, Element Archer, Alchemist, Spirit Lancer); `getDmJobAdjParam(jobID)` finds the row by it. |
| 0xc | `mActionRateAdj` | `f32` |  | The job's multiplier on the action's own attack rate, physical and magick (`cpHpDamageCtrl::calcFinalAttack`); 1 for every job. |
| 0x10 | `mDamageAdj` | `f32` |  | The job's damage multiplier; 1 for every job *(inferred from the name)*. |
| 0x14 | `mStaminaDamageAdj` | `f32` |  | The job's multiplier on stamina damage; 1.2 for the Fighter, 1 for the others *(inferred from the name)*. |
| 0x18 | `mEnchantDamageAdj` | `f32` |  | The job's multiplier on the enchantment's attack (`cpHpDamageCtrl::calcFinalAttack`); 1 for every job. |
| 0x1c | `mAbilityBlowAdj` | `f32` |  | The job's multiplier on ability knock-back; 0.5 to 1.5 *(inferred from the name)*. |
| 0x20 | `mHumanEmOcdAdj` | `f32` |  | The multiplier on conditions the job inflicts on human enemies; 0.5 for every job *(inferred from the name)*. |
| 0x24 | `mTiredDamageAdj` | `f32` |  | The job's multiplier on shake power, 0.5 to 2: `uHuman::makeAdjustDownChanceCommon` adds what it has over 1 to the attack's shake adjustment. It does not apply to the player's own shaking (attack id 8). |
| 0x28 | `mChanceDamageAdj` | `f32` |  | The job's multiplier on down (knock-down) power, added the same way and with the same exception; the same values as `mTiredDamageAdj` per job. |
| 0x2c | `mAtDmRateMaxPhys` | `f32` |  | The highest physical attack-to-defence rate the job reaches; 1 (Priest, Element Archer) to 4.375 (Warrior) (`cpHpDamageCtrl::calcDamagePrepare` caps the rate at it). |
| 0x30 | `mAtDmRateMaxMagic` | `f32` |  | The highest magic attack-to-defence rate; 1 for the physical jobs to 4.375 (Sorcerer). |
| 0x34 | `mHealBaseMagicAdjAdd` | `f32` |  | Added to the base magick when the job heals (`cpHpDamageCtrl::callbackHealedAfter_calc`); -30 for the Priest, Element Archer and Spirit Lancer. |
| 0x38 | `mHealBaseMagicAdjMulti` | `f32` |  | The multiplier on the base magick for healing; 5 for the Element Archer and Spirit Lancer. |
| 0x3c | `mHealWepMagicAdjAdd` | `f32` |  | Added to the weapon's part of the healing (`cpHpDamageCtrl::callbackHealedAfter_calc`); -30 for the Priest. The name says the weapon's magick, but the function reads its blow (knock-back) power, `mBlowWep`. |
| 0x40 | `mHealWepMagicAdjMulti` | `f32` |  | The multiplier on that same part; 5 for the Element Archer and Spirit Lancer. |
| 0x44 | `mShrinkBlowSaveAdj` | `f32` |  | The job's factor in the level-based knock-back resistance: `calcSaveShrinkBlowAttack` multiplies it in. 0.5 (Seeker) to 1.75 (Warrior). |

## Enums

### `cDmJobAdjParam::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 9 | The file version: `load` fails unless the `u32` at offset 0 equals it (`getDataVersion()`, [rTbl2](../../formats/rtbl2.md)). |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cDmJobAdjParam` records: 10 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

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

## Where the code reads it

- `cBlowShrinkDmInfo::calcSaveShrinkBlowAttack` (`recompilation/src/DD_ONLINE/prog/cBlowShrinkDmInfo.cpp`)
- `cpHpDamageCtrl::calcDamagePrepare` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `cpHpDamageCtrl::callbackHealedAfter_calc` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `rDmJobAdjParam::loadData` (`recompilation/src/DD_ONLINE/prog/rCalcDamage.cpp`)
- `rTbl2<cDmJobAdjParam>::allocData` (`recompilation/src/DD_ONLINE/prog/rCalcDamage.cpp`)
- `sObjCollision::getDmJobAdjParam` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rDmJobAdjParam`, which the export leaves out
- `uDDOModel::calcGuard` (`recompilation/src/DD_ONLINE/prog/uDDOModel.cpp`)
- `uHuman::calcStaminaDamage` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHuman::callbackDamageAfter_calcEnd` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHuman::makeAdjustDownChanceCommon` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHumanEnemy::makeOcdAttackInfo` (`recompilation/src/DD_ONLINE/prog/uHumanEnemy.cpp`)
- `uHumanEnemy::makeOcdAttackInfoShl` (`recompilation/src/DD_ONLINE/prog/uHumanEnemy.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rDmJobAdjParam`](../../resource-classes/game-data-tables/rDmJobAdjParam.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md) and [Combat](../../../explanation/features/combat.md).

## Sample

A file of [`rDmJobAdjParam`](../../resource-classes/game-data-tables/rDmJobAdjParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/obj/pl/pl000000/param/etc/dmJobAdj.dja.json`](/client/02030004-v2/game_common/obj/pl/pl000000/param/etc/dmJobAdj.dja.json).
