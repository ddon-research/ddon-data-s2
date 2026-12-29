# Combat: damage, conditions, catches and death

Combat is the part of the game the client decides almost alone. When an attack lands, the client computes the damage from its own tables, builds up status conditions such as poison, and decides when an enemy dies; no [packet](../../reference/glossary.md#packet) carries a damage number. The server enters at the edges: it learns of a kill, and it handles a player's death, revival and its penalty. This page explains how a hit resolves, how conditions build up and wear off, how catches work and what happens when a player dies, with the classes and tables behind each. Which enemy stands where is on the [enemies](enemies.md) page. It assumes the [game logic](../architecture/game-logic.md) and the [network layers](../architecture/network/index.md).

!!! warning "Partial"
    Most functions of this part of the client have a [rendered body](../../reference/glossary.md#rendered-body), C++ that the reconstruction recovered, in [`recompilation/src/`](/recompilation/src/). [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives the state of each by its name and address. Without a body ([stubs](../../reference/glossary.md#stub)): `uGUIRetry::initRevive`, `uEnemy::registResource` and `uHuman::setup`.

    The names of classes, members, enums and parameters are facts: they come from the [ELF](../../reference/glossary.md#elf)'s debug information ([DWARF](../../reference/glossary.md#dwarf)). A statement that cites [IDA](../../reference/glossary.md#ida)'s decompilation or is marked *[inferred](../../reference/glossary.md#inferred)* was not compared with the bodies; where the two differ, a body whose state is `proven` is right.

## At a glance

| | Client side (files and code) | Server side (packets) |
| --- | --- | --- |
| A hit's damage | `cpHpDamageCtrl`: the attack (`rAttackParam`), the stats (`.cpe`), the adjustment tables of `game_common\etc\` and `em_common` | the named enemy's rates ([`CDataNamedEnemyParamClient`](../../reference/data-classes/stage-and-map/CDataNamedEnemyParamClient.md): `m_usRateHp`, `m_usRatePhyAttackBase`, ...) and the enemy's level |
| Where it lands, what breaks | the body's regions (`.prs`, `.rsl`), their HP and reactions | a broken region is reported (`C2S_ENEMY_BREAK_REGION_NTC`) and echoed (`S2C_ENEMY_BREAK_REGION_NTC`: `m_unSetId`, `m_unRegionNo`) |
| Status conditions | `cpOcdCtrl` per unit; per enemy `_status.osp` and `.oIp`; the common tables of `em_common` and `Human` | the death penalty and the lantern apply a condition on the server's word |
| Catching and being caught | `cpCatchCtrl`; `obj\catchparam\*.cip`, `*.caip`; the caught damage rates | |
| An enemy's death | the client sees the region at 0 and reports | `C2S_ENEMY_KILL_REQ`, `S2C_ENEMY_KILL_RES`, `S2C_ENEMY_DIE_NTC` ([enemies](enemies.md#how-an-enemy-spawns)) |
| A player's death and revival | `cPlDeadFlow`, the retry screen `uGUIRetry` | revive points, the three ways to revive, the death penalty: 22 [S2C](../../reference/glossary.md#packet-direction) packets, 27 with the lantern's ([combat packets](../../reference/combat/packets.md)) |

So the client computes every hit, every condition and every catch itself; the server holds the stakes: the enemy's level and rates, whether a death costs a revive point or gold, and the penalty that follows.

## The construction

Combat is spread over a few components on each unit and one system that tracks conditions. This section describes them in the order a hit meets them: the damage component first, then the conditions.

A hit first reaches **`cpHpDamageCtrl : cpComponent`** (`cpHpDamageCtrl.h`), the damage component every fighting unit carries. For each hit it fills a `cHpDamageInfo`, kept in the hit's record as `cHitInfoAfter::mHpDamageInfo`. That record is the hit's whole result: the weapon's and the enchantment's share of the damage (`mNormalDamage`, `mEnchantDamage`), the total and the number shown on screen (`mDamage`, `mDamageGui`), the [pawns](../../reference/glossary.md#pawn)' adjustment (`mPawnAdjFinalDamage`), whether the hit did nothing (`mIsRelustNoDamage`) and how the struck unit reacts (`mAttackReactionType`). The component also needs to know who hit whom, and names the sides by `ATTACKER_TYPE` (`PLAYER_MYSELF`, `PLAYER_OTHER`, `POWN`, `HUMAN_ENEMY`, `ENEMY`, `NPC`, `SHELL`); the hit's effect and sound travel with it (`cDamageEffInfo`, `cDamageSeInfo`).

The numbers the component calculates with are shared by every unit, so they live in one system, **`sObjCollision`**. Its `createResource` loads the damage tables: `RES_ID_CALC_DM_PARAM`, `RES_ID_DM_ADJ_LIMIT`, `RES_ID_DM_WEIGHT_PARAM`, `RES_ID_DAMAGESAVEEM_DAMAGE_SAVE`, `RES_ID_BLOWDAMAGESAVE_BLOW_SAVE`, `RES_ID_DAMAGESPADJ_DAMAGE_SPADJ`, `RES_ID_CAUGHTDAMAGERATETBL_CDRT` and `RES_ID_CAUGHTDAMAGERATEREFTBL_CDRR` (IDA's cross-references of those strings). It also gives the bounds every hit is clamped to (`getHpDamageMin`, `getHpDamageMax`). The records of those tables are declared in `rCalcDamage.h`: the limits on each adjustment (`cAdjLimitParam`, with `mHpDamageAtkAdjMax[7]`, `mHpDamageDefAdjMin[7]`, `mGuardAtkAdjMax[5]`, `mShrinkAtkAdjMax[5]`, ...), the adjustments by level and by attack ([`cCalcDamageLvAdj`](../../reference/data-classes/game-data-tables/cCalcDamageLvAdj.md), [`cCalcDamageAtdmAdj`](../../reference/data-classes/game-data-tables/cCalcDamageAtdmAdj.md)), the special adjustments ([`cDamageSpecialAdj`](../../reference/data-classes/game-data-tables/cDamageSpecialAdj.md)), the shrink and blow values ([`cShrinkBlowValue`](../../reference/data-classes/game-data-tables/cShrinkBlowValue.md)) and the save tables.

What the damage is taken from is a **region**. An enemy's body is a parent region with child regions under it (`cParentRegionStatus`, `cChildRegionStatus`, `nRegionStatus`). Each region has its own HP, its shrink, blow, down and shake points (`ShPMax`, `BlPMax`, `DownPMax` in the files), the reaction it plays when it breaks (`mBreakReactionNo`) and its regeneration *(the file's field names: [ddon-extractor](../../reference/glossary.md#ddon-extractor)'s)*.

Conditions, such as poison, run beside the damage in a second component, **`cpOcdCtrl : cpComponent`**, the unit's condition controller. A hit adds condition damage with `addOcdDamage(OcdUID, damage, OCD_REASON, cacheTime)`, and anything that wants to start a condition outright calls `reqOcdApply(OcdUID, reason, cacheTime, option, invThroughType)`; `getObjCondition(OcdUID) : cOcdBase*` answers the condition itself. The controller is given the unit's status and immunity tables (`setStatusParamRes`, `setImmuneParamRes`, `setStatusCommonParamRes`) and a list of conditions for each bank of ids (`setOcdList(bank, pList, length)`).

Each condition on a unit is a **`cOcdBase`**. It carries its parameters (`cOcdStatusParam`: endurance, accumulation, active time, cure wait and cure value, and `isMultiApply`) and the unit's immunity to it (`cOcdImmuneParam`: `mImmuneRate`, `mImmuneLv`, `mImmuneLvMax`). The kinds of condition derive from it, the bad ones in `cOcdBadStatus.h` (`cOcdHolyAbsorp`, ...) and the good ones as `cOcdGoodStatus` and `cOcdGoodStatusHuman`. What a hit brings to them travels in a `cOcdDamageInfo`, which holds the condition damage per kind (`mOcdBadData[31] : stDamageData`: the weapon, enchant and skill attack) and the attack's and defence's adjustments (`mOcdAttackAdj[4]`, `mOcdDefenceAdj[4]`).

As with the damage, the condition tables every unit shares sit in one system, **`sObjCondition`**. Its `createResource` loads `RES_ID_OCDCOMMONPARAM_OSP`, `RES_ID_OCDCOMMONPARAM_BIG_OSP`, `RES_ID_OCDIRADJ_IR_ADJ`, `RES_ID_OCDIRADJ_IR_ADJ_PL` and `RES_ID_OCD_PRIORITY` (IDA's cross-references), and `getOcdStatusCommonRes(OCD_COMMON_PATAM_TYPE)` answers the table for one kind of unit: `OCD_COMMON_EM`, `BIG_EM`, `HMEM` or `PL_PAWN`.

Two components handle what a hit can lead to beyond damage. A catch, where an enemy holds a player at one of its joints or a player holds an enemy, is **`cpCatchCtrl`**'s. The catcher keeps a `cCatchInfo` (`mCatchType`, `mJointNo`, `mReleaseType`, `mCatchUid`, `mHitPos`) and the caught unit a `cCaughtInfo` (`mCatchType`, `mJointNo`, `mEscapeType`, ...); both are typed by `nCatch::CATCH_TYPE`, `RELEASE_TYPE` and `ESCAPE_TYPE`. A player's death is **`cPlDeadFlow`**, a small state machine of four states (`FlowState`: `STATE_ALIVE`, `STATE_INJURED`, `STATE_LOST`, `STATE_GAMEOVER`) with a step function for each (`moveAlive`, `moveInjured`, `moveLost`, `moveWait`); `isMovePwanReviveMenu` tells whether the pawns' revive menu is open.

## How a hit resolves

This section follows one hit from the moment it lands to the damage the player sees, and shows where conditions, catches and death branch off on the way. In the diagram, boxes are the client's steps, the external ones the packets.

```mermaid
--8<-- "diagrams/feature-combat-hit.mmd"
```

1. **Prepare.** `calcDamagePrepare` takes the adjustment for the attacker's job, when the attacker is a human (a player, a pawn, an NPC or a human enemy; [`cDmJobAdjParam`](../../reference/data-classes/game-data-tables/cDmJobAdjParam.md)), the one for the two levels, and a rate for the weapon's attack against the defence, once for physical and once for magick damage. The rate is a constant raised to a power that grows with the attack and falls with the defence, both first scaled by the two levels (`calcAtdmRate`). The power and the rate are kept within bounds from the damage tables (-30 to 30 and 0.1 to 9 in the shipped file), and the job's adjustment can cap the rate further. `calcFinalAttack(pHitInfo, isEnchant)` then computes the attack twice, for the weapon and for the enchantment, which counts only when its element is the one the hit ends with:
    - the base attack, times that rate, the adjustment for the levels, the action's own rate (`mPhysAttackRate` or `mMgcAttackRate`) and the job's (`mActionRateAdj`), plus the action's fixed part (`mPhysAttack2` or `mMgcAttack2`; not for the enchantment);
    - of the physical and the magick value, the larger one counts, and for the weapon decides whether the hit is a physical one (`mIsPhysDamage`). A general factor of the damage tables (`VISUAL_PARAM`) multiplies it, and for the enchantment the job's `mEnchantDamageAdj` too. These two and `mActionRateAdj` are 1 in the shipped files;
    - against an enemy, a correction for its level, `mSaveParamA / (mSaveParamB × level + mSaveParamC)` ([`cDamageSaveEmLvParam`](../../reference/data-classes/game-data-tables/cDamageSaveEmLvParam.md)), and one for its kind ([`cDamageSpecialAdj`](../../reference/data-classes/game-data-tables/cDamageSpecialAdj.md));
    - last the struck region's tolerance: for the weapon the larger of its tolerance to the kind of attack and its tolerance to the element, for the enchantment the one to the element alone, times the enchantment's own rate (`mEnchantRate`). When the hit takes the weapon's own element, that rate is `CREST_DAMAGE_ADJ` (`uHuman::decideAttacklElemnt`), which is 0 in the shipped file.
2. **The damage.** `calcDamage` puts the two attacks together:
    - `mNormalDamage = attackNormal × attackAdj × defenceAdj × pawnAdj` and `mEnchantDamage` the same with the enchant attack, where `attackAdj` and `defenceAdj` are `cHpDamageInfo::calcAttackAdjWithType` and `calcDefenceAdjWithType`, and `pawnAdj` is `mPawnAdjFinalDamage`;
    - the total `(attackNormal + attackEnchant) × attackAdj × defenceAdj × pawnAdj`, times what the [GP](../../reference/glossary.md#gp) course's damage cut leaves (`GP_COURSE_EFFECT_INCOMING_DAMAGE_CUT_OFF`: a parameter of 80 leaves 80 per cent) when the struck unit is a human, outside end and cycle contents;
    - at least the attack's own floor (`cAttackParam::mDamageMin2`); at or below `sObjCollision::getHpDamageMin` the hit is "no damage" (`mIsRelustNoDamage`, reaction type 4); at most `getHpDamageMax`. The result is `mDamage` and the number shown, `mDamageGui`.
3. **Apply.** `applyDamageToHp` takes it off the struck region and the main region (its locals `cParentRegionStatus* pRegion`, `pMainRegion`, `uEnemy* pEnemy`, `u32 enemyID`); `checkShrinkBlow` decides the reaction (`isCalcShrink`, `isCalcBlow`, `isCalcDown`, `isCalcShake`, `isCalcRageShrink`, `nObjCollision::REACTION_TYPE reactionType`).
4. **Conditions.** The same hit feeds `cpOcdCtrl::calcOcdDamage`: each condition the attack carries accumulates toward its endurance, and the condition starts when it is full (*[inferred](../../reference/glossary.md#inferred)* from `cOcdStatusParam`'s members: `Endurance`, `getAccumulationValue`, `ActiveTime`, `CureWaitTime`, `CureValue`, `IsTimeRecover`), scaled by the unit's immunity, which can rise with each application (`mImmuneLv` to `mImmuneLvMax`, `IMMUNE_BOOST_LV`). `rOcdPriorityParam` orders conditions that exclude each other *(inferred from the name)*.
5. **Catches.** An enemy whose attack catches (`CATCH_TYPE_CYCLOPS`, `_OGRE`, `_GOLEM`, `_HARPY`, `_ORC`, ..., `_HUMAN_BEARDOWN`) holds the player at a joint until a release (`RELEASE_TYPE`); a player can catch an enemy in turn, which escapes by `ESCAPE_TYPE`; `rCaughtDamageRateTbl` and its reference table scale the damage a caught unit takes *(inferred from the names)*.
6. **Death.** An enemy whose main region reaches 0 is reported to the server ([enemies](enemies.md#how-an-enemy-spawns), step 8). A player goes into `cPlDeadFlow`: injured, then lost, with the retry screen's revive (`uGUIRetry::initRevive`) *(the order: inferred from the states' order and names)*.

## Death, revival and the penalty

A player's death is where combat hands over to the server: the client reports it, and the server decides the revival and its cost. The packets are DWARF's classes ([all of them](../../reference/combat/packets.md)), the client's handlers IDA's:

- **Reviving** costs one of three things: a revive point (`C2S_CHARACTER_POINT_REVIVE_REQ` → `S2C_CHARACTER_POINT_REVIVE_RES`, `m_ucRevivePoint` left), GP (`..._GOLDEN_REVIVE_RES`, `m_unGP`), or a penalty (`..._PENALTY_REVIVE_RES`). The points refill on the server's clock (`S2C_GET_REVIVE_POINT_RES`, `S2C_GET_REVIVE_CHARGEABLE_TIME_RES` with `m_unRemainTime`, `S2C_CHARGE_REVIVE_POINT_RES`, `S2C_UPDATE_REVIVE_POINT_NOTICE`). The party learns of it from `S2C_CHARACTER_REVIVE_NOTICE`; pawns have the same three (`S2C_PAWN_POINT_REVIVE_RES`, `..._GOLDEN_...`, `S2C_PAWN_REVIVE_NOTICE`), and a pawn lost for good the "lost pawn" ones, with a wallet option (`S2C_LOST_PAWN_WALLET_REVIVE_RES`: `m_ucType`, `m_unValue`).
- **The death penalty** is a condition the server switches on: `OnPacket_S2C_START_DEATH_PENALTY_NOTICE` reads `m_unRemainTime` and, if it is not 0, applies condition `0x3006` to the player (`cpOcdCtrl::reqOcdApply(0x3006, OCD_REASON_NONE, ...)`, or `cContextInterface::setOcdActiveData` when the unit is not on the [stage](../../reference/glossary.md#stage)), unless the death flow is still running (IDA). `S2C_FINISH_DEATH_PENALTY_NOTICE` ends it; the `_OTHER_` notices carry another character's id. An inn stay heals it for a price (`S2C_GET_PENALTY_HEAL_STAY_PRICE_RES`, `S2C_STAY_PENALTY_HEAL_INN_RES`: `m_ucPointType`, `m_unPoint`).
- **The lantern** works the same way: `OnPacket_S2C_START_LANTERN_NOTICE` applies condition `0x3003` for `m_unRemainTime` (IDA); `S2C_FINISH_LANTERN_NOTICE` ends it, and `UPDATE_HIDE_*_LANTERN` only hides its model.

Both conditions sit in bank 3 of the condition ids (next section); that the client gives their duration no file of its own, and takes it from the server, is the packets' reading *(inferred from `m_unRemainTime` being the only member)*.

## Status conditions

Conditions such as poison or sleep are numbered, and the numbering shows how the tables share them between enemies. A condition is an `OcdUID`, and the tables number them in five banks of `0x1000`. Of the 376 status tables (`.osp`, the per-enemy ones and the common ones), 307 list the same 74 ids and the other 69 the same 75, one more in bank 1, which then has 31 ids, as many as `OCD_BAD_TYPE` has values; 313 of the 315 immunity tables (`.oIp`) list the 74. A table so gives every condition its parameters, even where the enemy never suffers it:

| Bank | Ids | Count | Named |
| --- | --- | --- | --- |
| `0x0000` | 1-27 | 27 | `uGUIGaugeEnemyBoss::OCD_GOOD_NUM = 27` *(inferred: the good conditions, the enhancements)* |
| `0x1000` | 4097-4126 | 30 | `nObjCondition::OCD_BAD_TYPE`: `OCD_BAD_POISON` 4097, `SLOW`, `SLEEP`, `FAINT`, `WET`, `OIL`, `SEAL`, `CURSE`, `SOFT_BODY`, `STONE`, `GOLD`, `SPREAD`, `FREEZE`, `ELECTRIC`, `HOLY_ABSORP`, `BLIND`, the five element defence downs, the four attack and defence downs, `SLEEP_CHANCE_TIME`, `EROSION_LV1` to `LVMAX` 4126; `ITEM_SEAL` 4127 is, *inferred*, the 75th id of 69 tables |
| `0x2000` | 8193-8197 | 5 | none in DWARF |
| `0x3000` | 12289-12297 | 9 | none in DWARF; the client applies `0x3003` for the lantern and `0x3006` for the death penalty |
| `0x4000` | 16385-16387 | 3 | none in DWARF |

Each id's row holds `Endurance`, `ActiveTime`, `CureWaitTime`, `CureValue`, `IsEffective`, `IsTimeRecover` and two free parameters *(the field names: ddon-extractor's, which match `cOcdStatusParam`'s getters)*; the `.oIp` row of an id holds its immunity (`ImmuneRate`, `ImmuneNum`). `uEnemy::registResource` gives a small enemy the common table `OCD_COMMON_EM` and a large one `OCD_COMMON_BIG_EM`, by its class (IDA), before its own table.

## The resources

Combat reads per-enemy tables from each enemy's archive and a few common ones. The table gives every class it reads, with its path and the code that loads it.

| Class | Files | Path | Who loads it |
| --- | --- | --- | --- |
| [rOcdStatusParamRes](../../reference/resource-classes/game-data-tables/rOcdStatusParamRes.md) | 376 | `obj\em\em<id>\params\em<id>_status.osp`; common: `em_common` `obj\em\emParams\ocdCommonParam.osp`, `_Big.osp`, `obj\hmem\ocd\status_common.osp`; `Human` `obj\pl\pl000000\param\ocdparam\status_common.osp` | the enemy's `RES_ID_OCD_STATUS_PARAM`; `sObjCondition::createResource` |
| [rOcdImmuneParamRes](../../reference/resource-classes/game-data-tables/rOcdImmuneParamRes.md) | 315 | `...\em<id>.oIp` | `RES_ID_OCD_IMMUNE_PARAM` |
| [rOcdElectricParam](../../reference/resource-classes/game-data-tables/rOcdElectricParam.md) | 191 | `...\em<id>.eoc` | `RES_ID_OCD_ELECTRIC` |
| [rOcdIrAdj](../../reference/resource-classes/game-data-tables/rOcdIrAdj.md), [rOcdIrAdjPL](../../reference/resource-classes/game-data-tables/rOcdIrAdjPL.md) | 1, 1 | `em_common` `obj\em\emParams\ocdIrAdj.ir_adj`, `ocdIrAdjPl.ir_adj_pl` | `sObjCondition::createResource` |
| [rOcdPriorityParam](../../reference/resource-classes/game-data-tables/rOcdPriorityParam.md) | 1 | `game_common` `etc\ocdPriority.opp` | `sObjCondition::createResource` |
| [rCalcDamageAtdmAdj](../../reference/resource-classes/game-data-tables/rCalcDamageAtdmAdj.md), [rCalcDamageAtdmAdjRate](../../reference/resource-classes/game-data-tables/rCalcDamageAtdmAdjRate.md), [rCalcDamageLvAdj](../../reference/resource-classes/game-data-tables/rCalcDamageLvAdj.md) | 2, 1, 1 | `game_common` `etc\calcDamageAdjAtDm.cda`, `calcDamageAdjAtDmEm.cda`, `calcDamageAtdmAdjRate.cdarate`, `calcDamageAdjLv.cdl` | the damage calculation *(inferred: `rCalcDamage.h`'s classes; no `RES_ID_` string of the ELF names them)* |
| [rAdjLimitParam](../../reference/resource-classes/game-data-tables/rAdjLimitParam.md), [rDmVecWeightParam](../../reference/resource-classes/game-data-tables/rDmVecWeightParam.md), [rAdjustParam](../../reference/resource-classes/game-data-tables/rAdjustParam.md) | 1 each | `game_common` `etc\dmAdjLimitParam.alp`, `dmWeightParam.dvw`, `calcDamageParam.ajp` | `sObjCollision::createResource` (`RES_ID_DM_ADJ_LIMIT`, `RES_ID_DM_WEIGHT_PARAM`, `RES_ID_CALC_DM_PARAM`) |
| [rDamageSpecialAdj](../../reference/resource-classes/game-data-tables/rDamageSpecialAdj.md), [rDamageSaveEmLvParam](../../reference/resource-classes/game-data-tables/rDamageSaveEmLvParam.md), [rBlowSaveEmLvParam](../../reference/resource-classes/game-data-tables/rBlowSaveEmLvParam.md) | 1 each | `em_common` `obj\em\emParams\damageSpAdj.damage_spAdj`, `DamageSaveEm.damage_save`, `BlowDamageSave.blow_save` | `sObjCollision::createResource` |
| [rShrinkBlowValue](../../reference/resource-classes/game-data-tables/rShrinkBlowValue.md) | 1 | `game_common` `etc\shrinkBlowValue.sbv` | the reactions *(inferred from the name)* |
| [rParentRegionStatusParam](../../reference/resource-classes/game-data-tables/rParentRegionStatusParam.md), [rChildRegionStatusParamList](../../reference/resource-classes/game-data-tables/rChildRegionStatusParamList.md) | 373, 317 | `...\em<id>.prs`, `.rsl`; `obj\hmem\region\` | `RES_ID_P_REGION`, `RES_ID_C_REGION` |
| [rAttackParam](../../reference/resource-classes/game-data-tables/rAttackParam.md) | 1,305 in 146 archives | `obj\pl\pl<6>\collision\job<2>\cs<2>\cs<2>_<2>.atk` (1,240), enemies' in 22 | the attack's collision (`cAttackParam::mDamageMin2`, ...) |
| [rCatchInfoParam](../../reference/resource-classes/game-data-tables/rCatchInfoParam.md) | 80 | `obj\catchparam\em<6>.cip` | `RES_ID_CATCH_INFO_PARAM` (enemy), `RES_ID_HM_CATCH_PARAM` (`uHuman::setup`) |
| [rCaughtInfoParam](../../reference/resource-classes/game-data-other/rCaughtInfoParam.md) | 197 | `obj\catchparam\humanenemy.caip` (52 archives), `em_goblin_s.caip` (41), ... | `RES_ID_CAUGHT_INFO_PARAM`, `RES_ID_HM_CAUGHT_PARAM` |
| [rCaughtDamageRateTbl](../../reference/resource-classes/game-data-tables/rCaughtDamageRateTbl.md), [rCaughtDamageRateRefTbl](../../reference/resource-classes/game-data-tables/rCaughtDamageRateRefTbl.md) | 1, 1 | `game_common` `param\caughtdamageratetbl.cdrt`, `caughtdamageratereftbl.cdrr` | `sObjCollision::createResource` |
| [rStatusCheck](../../reference/resource-classes/game-data-tables/rStatusCheck.md), [rReaction](../../reference/resource-classes/game-data-tables/rReaction.md), [rEmDmgTimerTbl](../../reference/resource-classes/game-data-tables/rEmDmgTimerTbl.md) | 41, 25, 302 | `...\em<id>.sck`, `.rac`, `.dtt` | `RES_ID_STATUSCHECK`, `RES_ID_REACTION_RES`, `RES_ID_EM_DMG_TIMER_TBL` |

Every combat root with its counts and paths: [combat files](../../reference/combat/files.md).

**Data classes.** The classes these files hold are under [Game data tables](../../reference/data-classes/game-data-tables/index.md) ([`cAttackParam`](../../reference/data-classes/game-data-tables/cAttackParam.md), [`cAdjLimitParam`](../../reference/data-classes/game-data-tables/cAdjLimitParam.md), [`cParentRegionStatusParam`](../../reference/data-classes/game-data-tables/cParentRegionStatusParam.md)) and [Game data (other)](../../reference/data-classes/game-data-other/index.md) ([`cCaughtInfoParam`](../../reference/data-classes/game-data-other/cCaughtInfoParam.md)).

## Types and categories

The enums are DWARF's ([all of them, with their values and the code that names each](../../reference/combat/enums.md)):

- **Conditions:** `OCD_BAD_TYPE` (above); `OCD_MODE` and `OCD_MODE_REQ_RESULT` (a condition's state and a request's answer); `OCD_REASON` (`NONE`, `HIT`, `SCROLL`: by a hit, or by an item *(inferred)*); `OCD_REQ_MODE`; `OCD_IMMUNE_MODE` and `IMMUNE_BOOST_LV`; `OCD_SYSTEM_FLAG`; `cOcdBase::OCD_CURE_MODE`; `cpOcdCtrl::OCD_EFFECT_CATEGORY` (`REST`, `D`, `C`, `B`, `A`); `cOcdDamageInfo::ELEMENT_FINAL_TYPE`.
- **Damage:** `cpHpDamageCtrl::ATTACKER_TYPE` (above), `ATDF_CALC_TYPE` (`ATDM_CALC_NORMAL`, `PL_SP_AT`, `PL_SP_DF`), `RESTRAINT_TYPE` (`SHRINK`, `BLOW`), `RESPAWN_OPTION`.
- **Regions:** `nRegionStatus::P_REGION_TYPE`, `P_REGION_CATEGORY`, `PARENT_REGION_TYPE`, `REGION_C_STATUS_TYPE`, `REGION_C_CHANGE_TYPE`, `REGION_REGENERATE_PRIORITY`, `CORE_POINT_TYPE` (18), `RESION_SURFACE_TYPE` (14), `HIT_STOP_DEFFENCE_ATTR`, `ENDURANCE_CURE_RATE_TYPE`.
- **Catches:** `nCatch::CATCH_TYPE` (`NOTHING`, `HUMAN_BEARDOWN`, `CYCLOPS`, `OGRE`, `BRING_OM`, `GOLEM`, `UNDEAD`, `HARPY`, `ORC`, ...), `RELEASE_TYPE`, `ESCAPE_TYPE`, `BEARDOWN_EFFECTIVE`, the last also a field of every `.cpe` (`BeardownEffective`).
- **Death:** `cPlDeadFlow::FlowState`.

## Client side and server side

Putting the pieces together, each side decides its own part of a fight, as far as the evidence reaches.

- **The client decides** a hit's damage, its reaction, its conditions and catches, from its own tables and the attack's; it decides when an enemy dies and tells the server. No packet carries a damage number.
- **The server decides** what scales the client's numbers (the enemy's level, its named rates), whether a player's death costs a point, GP or a penalty, how long the penalty and the lantern last, and how revive points refill. The export defines every death, revival and lantern packet, the requests the client sends (`C2S_CHARACTER_POINT_REVIVE_REQ`, ...) and the server's answers and notices ([the packets](../../reference/combat/packets.md)).
- **Where the evidence stops:** how a condition accumulates is told here from the names of DWARF's local variables only, not from the bodies of `cpOcdCtrl`. The banks `0x0000`, `0x2000`, `0x3000` and `0x4000` have no enum in DWARF, so their conditions are known by number.

## Two hits, table by table

Two hits make the rest concrete, each followed through the tables it reads.

### A Goblin strikes and poisons

- **The attacker's numbers:** `em010100.cpe`: base attack 40 physical and magic, weapon attack 120 ([enemies](enemies.md#two-enemies-file-by-file)), scaled per level by its `.lup` curve; the attack itself is a collision's `rAttackParam`.
- **The adjustments:** `game_common\etc\calcDamageAdjAtDmEm.cda` (3,216 bytes) and `calcDamageAdjLv.cdl`, bounded by `dmAdjLimitParam.alp` (`cAdjLimitParam`: `mHpDamageAtkAdjMax[7]`, `mHpDamageDefAdjMin[7]`, ...).
- **The poison:** condition 4097, `OCD_BAD_POISON`; the defender's row 4097 of its status table gives the endurance the hit's condition damage must fill and the active time, its `.oIp` row its immunity. For a player the table is `Human`'s `status_common.osp`.

### A player is struck by a Goblin

- **The defender's side:** the player's job adjustment ([`cDmJobAdjParam`](../../reference/data-classes/game-data-tables/cDmJobAdjParam.md)), the pawn adjustments for a pawn ([`cDmJobPawnAdjParam`](../../reference/data-classes/game-data-tables/cDmJobPawnAdjParam.md), [`cDmLvPawnAdjParam`](../../reference/data-classes/game-data-tables/cDmLvPawnAdjParam.md), `makePawnDamageAdj`), the GP course's damage cut; the result clamped by `getHpDamageMin` and `getHpDamageMax`.
- **If it dies:** `cPlDeadFlow` takes over; a revive spends a point (`S2C_CHARACTER_POINT_REVIVE_RES`, `m_ucRevivePoint`), GP or a penalty; a penalty revive is followed by `S2C_START_DEATH_PENALTY_NOTICE` and condition `0x3006` until `S2C_FINISH_DEATH_PENALTY_NOTICE` or an inn's cure *(the sequence: inferred from the packets' names; the condition: IDA)*.

How a motion times what happens during it, through its sequence flags, is on [Animation](../architecture/input-camera-physics-animation/animation.md#timing-what-happens-in-a-motion).

## Sources and method

- The classes, members, enums and parameter names: the exported headers [`recompilation/src/DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) (`cpHpDamageCtrl.h`, `rCalcDamage.h`, `cOcdBase.h`, `cOcdBadStatus.h`, `cOcdDamageInfo.h`, `cpOcdCtrl.h`, `nObjCondition.h`, `nOcdMsg.h`, `sObjCondition.h`, `cpCatchCtrl.h`, `cpCorePointCtrl.h` and the region headers for `nRegionStatus`, `cPlDeadFlow.h`, `Protocol/UserSession/S2C.h`).
- The bodies: the reconstruction the [Home](../../index.md) page names, and DWARF's locals of the drivers.
- Corroboration only: IDA's decompilation of the PS4 ELF (`cpHpDamageCtrl::calcDamage`, `uEnemy::registResource`, `OnPacket_S2C_START_DEATH_PENALTY_NOTICE`, `OnPacket_S2C_START_LANTERN_NOTICE`) and its cross-references of the `RES_ID_*` strings (`sObjCollision::createResource`, `sObjCondition::createResource`).
- The files: the dump's index (`02030004.csv`) and ddon-extractor's JSON, PC build 02030004.
