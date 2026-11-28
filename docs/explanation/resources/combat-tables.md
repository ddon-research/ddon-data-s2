# Combat tables

The numbers a hit is computed from: each attack's own parameters, the struck body region's resistances, the job, [pawn](../../reference/glossary.md#pawn), level and weight adjustments, and the clamps on all of them. For readers who know [how a hit resolves](../features/combat.md#how-a-hit-resolves), which follows the code; this page follows the files, and says which table feeds which step.

!!! note "Evidence"
    The classes, fields and enums are [DWARF](../../reference/glossary.md#dwarf)'s; the readers are the reconstructed bodies in `recompilation/` (`cBlowShrinkDmInfo::calcBaseShrinkAttack`, `calcBaseBlowAttack`, `calcSaveShrinkBlowAttack`, `cpHpDamageCtrl::makeDamageAdj`, `uEnemy::makeDamageStatusAdj`, `cChildRegionStatus::setParamFromRes`, the `sObjCollision::get*` lookups). The values are the [PC client](../../reference/glossary.md#pc-client) 02030004's files, decoded the way each class's load reads them; job names are `job_name.gmd`'s. What rests on a member's name only is marked *[inferred](../../reference/glossary.md#inferred)* on the class pages.

## Three kinds of table

| Kind | Tables | Files | Read when |
| --- | --- | --- | --- |
| **The attack** | [rAttackParam](../../reference/resource-classes/game-data-tables/rAttackParam.md) | 1,305 `.atk`, 19,892 attacks | a hit node is created from an attack number (`cHitNode::getAttackParamFromAttackNo`) |
| **The struck unit** | [rChildRegionStatusParam](../../reference/resource-classes/game-data-tables/rChildRegionStatusParam.md), [rChildRegionStatusParamList](../../reference/resource-classes/game-data-tables/rChildRegionStatusParamList.md), [rEmLvUpParam](../../reference/resource-classes/game-data-tables/rEmLvUpParam.md), [rEmStatusAdj](../../reference/resource-classes/game-data-tables/rEmStatusAdj.md) | per enemy or human enemy | the unit is set up, changes status or rages |
| **The rules** | [rDmJobAdjParam](../../reference/resource-classes/game-data-tables/rDmJobAdjParam.md), [rDmJobPawnAdjParam](../../reference/resource-classes/game-data-tables/rDmJobPawnAdjParam.md), [rDmLvPawnAdjParam](../../reference/resource-classes/game-data-tables/rDmLvPawnAdjParam.md), [rCalcDamageAtdmAdj](../../reference/resource-classes/game-data-tables/rCalcDamageAtdmAdj.md), [rCalcDamageAtdmAdjRate](../../reference/resource-classes/game-data-tables/rCalcDamageAtdmAdjRate.md), [rCalcDamageLvAdj](../../reference/resource-classes/game-data-tables/rCalcDamageLvAdj.md), [rDamageSaveEmLvParam](../../reference/resource-classes/game-data-tables/rDamageSaveEmLvParam.md), [rBlowSaveEmLvParam](../../reference/resource-classes/game-data-tables/rBlowSaveEmLvParam.md), [rDamageSpecialAdj](../../reference/resource-classes/game-data-tables/rDamageSpecialAdj.md), [rDmVecWeightParam](../../reference/resource-classes/game-data-tables/rDmVecWeightParam.md), [rEmDamageDirInfo](../../reference/resource-classes/game-data-tables/rEmDamageDirInfo.md), [rCaughtDamageRateTbl](../../reference/resource-classes/game-data-tables/rCaughtDamageRateTbl.md), [rCaughtDamageRateRefTbl](../../reference/resource-classes/game-data-tables/rCaughtDamageRateRefTbl.md), [rAdjLimitParam](../../reference/resource-classes/game-data-tables/rAdjLimitParam.md), [rAdjustParam](../../reference/resource-classes/game-data-tables/rAdjustParam.md) | one file each, in `game_common/etc/` and beside it | every hit, through `sObjCollision`'s lookups |

## The attack

An attack is one flat `cAttackParam` record of 95 fields, and the families of fields follow the reactions a hit can cause:

- **Power**: a physical and a magic rate on the attacker's stats, an element (`nDDOGame::ELEMENT_TYPE`: 1 none in 18,177 attacks, 2 fire, 3 ice, 4 thunder, 5 holy, 6 dark) and its power.
- **Reactions**: a rate each for stagger (shrink), knock-back (blow), knock-down and shake, a level each for a standing and an airborne target, and the motion each gives the target: a speed and acceleration forward (z), a speed and gravity up (y). The base stagger is `mShrinkRate × (power + the weapon's shrink value)`, plus a pawn's bonus when it is positive (`calcBaseShrinkAttack`); knock-back is the same with `mBlowRate`.
- **Conditions**: up to five, each an `nOcdMsg` id and a power toward the condition's endurance. Over all files the first slot holds 4100 `OCD_BAD_FAINT` in 633 attacks, then `_SLOW`, `_EROSION_LV1` and `_SLEEP`; slots 3 to 5 are almost always empty.
- **Climbing and catching**: bit 0 of `mClimbAttackFlag2` makes the five climbing bonuses count on a region marked `mIsClimbBonus`; bit 0 of `mCatchFlag2` adds the caught-damage rate when the target is caught (`makeDamageAdj`). `mCatchType` (`nCatch::CATCH_TYPE`) is the catch the attack itself starts, set in 70 attacks.
- **Guard, stop, effect and sound**: the guard angle (`GUARD_ANGLE_TYPE`: normal, all range, not guardable), the hit stop's time and the hit slow's rate, the hit effect's kind and angle, the sound's kind and size.

## The struck region

A unit's body is cut into child regions, each tied to up to two parent regions (`mParentNo`); the damage goes to a parent region (`applyDamageToHp`'s local `cParentRegionStatus* pRegion`, [combat](../features/combat.md#how-a-hit-resolves) step 3). A region record carries resistances in two shapes: four values per physical attack type and seven per element (`ELEMENT_TYPE_NUM`), for the plain resistance, for stagger, knock-back and knock-down damage, and for shake. The list file says which region set an enemy uses in which status (`REGION_C_STATUS_TYPE`: 711 of the 760 list entries are the script status), so an enemy can harden or soften its regions when it rages. `setParamFromRes` copies every field of the record into the live `cChildRegionStatus`.

## The rules

The rule tables are small and searched by a key:

| Table | Key | How the code finds the row |
| --- | --- | --- |
| `dmJobAdj.dja`, `dmJobPawnAdj.dja_pawn` | job, `nHuman::JOB_ENUM` 1 to 10 | equal `mJobType` |
| `dmLvPawnAdj.cdl_pawn` | pawn level 1 to 80 | equal `mKeyLv` |
| `DamageSaveEm.damage_save`, `BlowDamageSave.blow_save` | enemy level | the first row with `mKeyLv` ≤ the level |
| `dmWeightParam.dvw` | the unit's weight | the last row whose `mWeight` is below it |
| `damageSpAdj.damage_spAdj` | `DAMAGE_SPECIAL_ADJ` | the row number |
| `calcDamageAdjLv.cdl` | the level difference | the band (`getLvAdjData`, a stub; its local `s32 diff`) |

The job table reads like a design sheet. The Fighter takes 1.2 times the stamina damage; the Warrior reaches an attack-to-defence rate of 4.375 on the physical side and the Sorcerer on the magic side; the Priest, Element Archer and Spirit Lancer heal with -30 on the base magick and the latter two multiply it by 5; the level-based knock-back resistance an enemy gets is halved against the Seeker and raised by 1.75 against the Warrior (`calcSaveShrinkBlowAttack`).

The clamps come last: [rAdjLimitParam](../../reference/resource-classes/game-data-tables/rAdjLimitParam.md) holds a minimum and a maximum for every slot of every adjustment, and the largest damage one hit can deal, 9999. The slots are the same in every adjustment enum: ability, item, [quest](../../reference/glossary.md#quest), status and their sum, and for HP damage also physical and magic (`HP_DAMAGE_ATTACK_ADJ_TYPE_NUM_MAX` = 7).

## Catches

A catch involves three tables: the catcher's [rCatchInfoParam](../../reference/resource-classes/game-data-tables/rCatchInfoParam.md) (which catch, the action table, the joint that holds, the loop time and the struggle points to escape), and the two caught-damage tables. `getCaughtDamageRate(CATCH_TYPE)` (a stub; its locals name both tables) looks the catch type up in the reference table's 22 rows and takes the rate the reference names: 1 for 20 catch types, 1.1 for `HUMAN_BEARDOWN` and 1.5 for `BIND_ANCHOR` *(the indexing: inferred from the locals and the counts)*.
