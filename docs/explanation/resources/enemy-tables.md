# Per-enemy status tables

The per-enemy files that make one enemy act differently from another: its name group and categories, its growth with level, the status script that changes it mid-fight, the speeds, effects, materials, [shells](../../reference/glossary.md#shell) and bits those changes switch, and its catches and counted reactions. For readers who know [how an enemy spawns](../features/enemies.md); the damage side of the same files is in [Combat tables](combat-tables.md).

!!! note "Evidence"
    The classes, fields and enums are [DWARF](../../reference/glossary.md#dwarf)'s; the readers are the reconstructed bodies in `recompilation/` (`cpStatusChange::repeat_ExecFunc`, `cEmWorkRateCtrl::changeWorkRateNo`, `cpEnemyLocalEst::checkStatusPartsNo`, `cpEnemyLocalShel::playResTableIdx`, `sEnemyManager::getEnemyGroupId`, `getMsgIndexFromEnemyId`, `uEnemy::makeDamageStatusAdj`). The values are the [PC client](../../reference/glossary.md#pc-client) 02030004's files, decoded the way each class's load reads them; enemy names are `enemy_group.emg`'s with its message text, as [ddon-extractor](../../reference/glossary.md#ddon-extractor)'s enrichment resolves them. Many of these tables have no reader beyond their load in `recompilation/`, and their class pages mark each meaning that rests on a member's name *[inferred](../../reference/glossary.md#inferred)*.

## Who an enemy is

Two common files name and classify every enemy. [rEnemyGroup](../../reference/resource-classes/game-data-tables/rEnemyGroup.md) (`game_common/param/enemy_group.emg`) holds 292 name groups: a group id, a message index into the enemy names, and the enemy ids that show that name, so group 2 "Goblin Fighter" holds 65793 and its ten variants 544784 to 544793. [rEmBaseInfoSv](../../reference/resource-classes/game-data-tables/rEmBaseInfoSv.md) lists the 388 enemy ids with their category bits, `1 << nEnemy::EM_CATEGORY`: demi-human (the goblins), beast, kizin (the ogres' and orcs' kind), zombie, skeleton, winged, giant, soft body, ghost, curse, art-evil (golems, machinae), human, alchemy, dragon, evil and [erosion](../../reference/glossary.md#erosion).

## One enemy's files

The rest are per enemy, named for its model number (`em015000`, `em010101`), and loaded with it:

| Table | Files | What it holds | Read by |
| --- | --- | --- | --- |
| [rEmLvUpParam](../../reference/resource-classes/game-data-tables/rEmLvUpParam.md) | 316 `.lup` | the growth curve: multipliers at 21 levels from 1 to 100 | `cpEmLvUpCtrl` |
| [rEnemyStatusChange](../../reference/resource-classes/game-data-tables/rEnemyStatusChange.md) | 295 `.est` | the status script: grouped steps, each a condition and a change | `cpStatusChange` |
| [rChildRegionStatusParamList](../../reference/resource-classes/game-data-tables/rChildRegionStatusParamList.md) | 317 `.rsl` | which region set applies in which status | the region setup |
| [rEmWorkRateTable](../../reference/resource-classes/game-data-tables/rEmWorkRateTable.md) | 165 `.ewk` | the speed in each status | `cEmWorkRateCtrl::changeWorkRateNo` |
| [rEnemyLocalEst](../../reference/resource-classes/game-data-tables/rEnemyLocalEst.md) | 224 `.ele` | effects played on a status or a part | `cpEnemyLocalEst` |
| [rEnemyMaterialTable](../../reference/resource-classes/game-data-tables/rEnemyMaterialTable.md) | 203 `.ema` | material changes of the model | |
| [rBitTable](../../reference/resource-classes/game-data-tables/rBitTable.md) | 1,237 `.btb` | bit commands on the collision, montage, sync, work-rate, local, scale and parts bits | |
| [rEmDmgTimerTbl](../../reference/resource-classes/game-data-tables/rEmDmgTimerTbl.md) | 302 `.dtt` | damage timers | |
| [rEmScaleTable](../../reference/resource-classes/game-data-tables/rEmScaleTable.md) | 95 `.esl` | joint scale changes | |
| [rEmWeakSafe](../../reference/resource-classes/game-data-tables/rEmWeakSafe.md) | 127 `.wallmaria` | a sphere on a joint | |
| [rEmStatusAdj](../../reference/resource-classes/game-data-tables/rEmStatusAdj.md) | 96 `.esa` | what raging adds to the attack | `uEnemy::makeDamageStatusAdj` |
| [rCatchInfoParam](../../reference/resource-classes/game-data-tables/rCatchInfoParam.md) | 80 `.cip` | the catches it makes | |
| [rEnemyReactResEx](../../reference/resource-classes/game-data-tables/rEnemyReactResEx.md) | 69 `.era` | counted reactions to attacks | |
| [rEnemyBloodStain](../../reference/resource-classes/game-data-tables/rEnemyBloodStain.md) | 4 `.ebs` | three blood-stain levels by HP | |
| [rEmWarpParam](../../reference/resource-classes/game-data-tables/rEmWarpParam.md) | 5 `.ewp` | warp distances | |
| [rEnemyLocalShelTable](../../reference/resource-classes/game-data-tables/rEnemyLocalShelTable.md) | 1 `.esh` | a shell it fires on its own | `cpEnemyLocalShel::playResTableIdx` |

## The status script drives the rest

An enemy's fight is scripted in its `.est`: rows grouped by `mGroupNo` and stepped by `mGroupSubNo`, each with a trigger from `nStatusEnemy::CHECK_STATUS_TYPE` *(the enum: inferred from the values)*. Over the 295 files the commonest triggers are 13 `TYPE_SETUP` (671 rows), 4 a region's HP at zero (657), 8 `TYPE_OST` (518) and 18 an HP percentage (516). When a step runs, `cpStatusChange::repeat_ExecFunc` does three things in order: it sets a status bit (`setChangeStatusBit(mChangeStatus, mSelectNo, mBitContrlCommand)`), sets the context (`setConText(mGroupNo, mGroupSubNo)`) and moves to the next step (`checkNextGroup(..., mNextGroupSubNo, mNextGroupSubOneGo)`).

The bit command is one of `BIT_COMMAND_TYPE`'s set, or, cut, and, not; 3,217 of the 3,786 steps use 4 (`COMMAND_NOT`). The other per-enemy tables are what those status bits and numbers select: the work-rate row `statusNo` sets the enemy's speed (`cpWorkRate::setSpeed`), a region set applies in its `REGION_C_STATUS_TYPE`, the local-effect rows with status 10 fire on a visible part's bit (`mPartsDisp`), and the bit tables switch collisions, models and parts *(the bit tables' link to the script: inferred from the shared command numbering and the file names)*.

## Rage

This section is what raging changes; when an enemy enrages, by bands of its HP, is on [Enemy behaviour tables](enemy-behaviour-tables.md#the-mind-rage-and-reactions).

Rage shows how the pieces meet. A raging enemy (`cpEnemyThink::mIsRage`) adds its `.esa` row to its attack: 0.2 to the status HP damage, stagger and knock-back adjustments of 87 of the 96 files, and 0.3 to each of the 31 conditions' attack adjustment (`makeDamageStatusAdj`). Its work-rate table may hold a `WORKRATE_STATUS_RAGE` row (6 of 329 rows) and its region list a rage set, so the same enemy can grow faster and harder at once.
