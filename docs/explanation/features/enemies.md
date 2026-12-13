# Enemies and spawning

An enemy appears on a [stage](../../reference/glossary.md#stage) in two halves. The stage's layout says where something may spawn, and the server says what: which enemy, at which level. The client joins them, loads the enemy's archive and lets it act. This page explains that journey: the classes that turn a spawn point into an enemy unit, the files each enemy reads, what its six-digit id means, its kinds, and which side decides what. Damage, conditions and death are on the [combat](combat.md) page. It assumes the [game logic](../architecture/game-logic.md), the [network layers](../architecture/network/index.md) and the [stage layouts](../resources/stage-layouts.md).

!!! warning "Partial"
    The classes, members, enums, parameter names and the enemy table are [DWARF](../../reference/glossary.md#dwarf)'s and the [ELF](../../reference/glossary.md#elf)'s. The enemy units of the reconstruction (`sEnemyManager`, `uEnemy`, `uHumanEnemy`, `uControlEnemy`, `cLayoutSetEnemy`, the `nEnemy` and [erosion](../../reference/glossary.md#erosion) units, the enemy resources and components, 100 classes) hold 1,019 methods with code: 777 have a [*rendered*](../../reference/glossary.md#rendered-body) body (code the reconstruction recovered) and 242 are [*stubs*](../../reference/glossary.md#stub) (a body not recovered). The drivers are stubs: `sEnemyManager::createUnit` and `createResource`, `cLayoutSetEnemy::setLayoutUnitSever`, `createUnitEnemy` and `createControl`, `cGroupParam::setEnemySetList` and `addEmSetInfo`, `uEnemy::setup` and `registResource`. Where this page tells what a driver does, it cites the driver's DWARF locals or [IDA](../../reference/glossary.md#ida)'s decompilation of the ELF (corroboration only), and says so.

## At a glance

| | Client side (files and the ELF) | Server side ([packets](../../reference/glossary.md#packet)) |
| --- | --- | --- |
| Which enemy stands at a spawn point | | `S2C_GET_ENEMY_SET_LIST_RES`: per position a `CDataLayoutEnemyData`, whose `m_EnemyInfo.m_unEnemyID` names the enemy |
| Its level, scale, boss flags, erosion, repops | | the same entry: `m_usLv`, `m_usScale`, `m_bIsBossGauge`, `m_bIsAreaBoss`, `m_ucInfectionType`, `m_ucRepopNum`, `m_ucRepopCount` |
| Stat rates of a named enemy | | `m_NamedparamList : CDataNamedEnemyParamClient[]` (HP, attack, defence and condition rates in hundredths) |
| Where spawn points are, their group and sub-group | `rLayout` `_e` files: `cSetInfoEnemy` records | which sub-group appears (`S2C_ENEMY_SUB_GROUP_APPEAR_NOTICE`) |
| The id to kind table | the ELF: `nEnemy::EM_BASIC_INFO[386]` (id, class, hang type, flags) | |
| The ids the layouts may name | `base/param/preset.lop` ([rLayoutPreset](../../reference/resource-classes/stage-and-map/rLayoutPreset.md)), 386 enemy presets | |
| The enemy's body, motions, AI, stats, conditions, sounds | the archive `EM%06X` (374 archives, 84,624 entries), about 19 tables under `params\` | |
| Names, groups, categories | [rEnemyGroup](../../reference/resource-classes/game-data-tables/rEnemyGroup.md), [rEmBaseInfoSv](../../reference/resource-classes/game-data-tables/rEmBaseInfoSv.md) | |
| Kills, deaths, repops | the client reports a kill | `S2C_ENEMY_KILL_RES`, `S2C_ENEMY_DIE_NTC`, `S2C_ENEMY_GROUP_DESTROY_NTC`, `S2C_ENEMY_REPOP_NOTICE` |

So the client holds what every enemy is (its model, motions, AI, stats and condition tables) and where enemies may stand; the server holds which enemy stands where, at which level, and when it comes back.

## The construction

A spawn point does not know which enemy it holds. The diagram shows the objects that turn it into an enemy unit, and where the enemy's identity comes from on the way. A filled diamond is ownership, the plain arrow a pointer or a call, the dotted arrow a lookup, the empty triangle inheritance; the members are DWARF's.

```mermaid
--8<-- "diagrams/feature-enemy-classes.mmd"
```

**`sEnemyManager : sUnitManager`** (`sEnemyManager.h`) is the singleton, and it holds what every enemy shares. Its tables are the base information (`mpEmBaseInfoSv : rEmBaseInfoSv*`), the groups (`mpEnemyGroup : rEnemyGroup*`), the human enemies' presets, equipment and custom skills (`mprHumanEmPriset`, `mprHumanEmEquip`, `mprHumanEmCustomSkill`) and two adjustment tables (`mpEnemyAdjustParam`, `mprShakeChanceAdj : rAdjustParam*`); beside them it keeps the nearest-enemy distances (`mEnemyDistanceInfo`). `createResource` loads the tables by name from two archives: `RES_EM_BASEINFO`, `RES_ID_SHAKE_CHANCE_AJP` and `RES_ID_EM_ADJUST` from `em_common`, and `RES_ID_PRESET_HMPRE`, `RES_ID_EQUIPLIST_HMEQ`, `RES_ID_CUSTOMLIST_HMCS` and `RES_ID_ENEMY_GROUP` from `game_common`. This is IDA's decompilation; its counterpart `releaseResource`, which releases the same seven, is a rendered body proven equivalent to the ELF's code. Two rendered lookups, `getEnemyGroupId(em_id)` and `getMsgIndexFromEnemyId(em_id)`, walk the groups for the one whose `mEmList` holds an id.

An enemy's identity comes from a table compiled into the program, not from a file. **`nEnemy::EM_BASIC_INFO[386]`** is a constant table in the ELF, indexed by `nEnemy::ENEMY_ID`, that gives per enemy its id (`id : u32`), its hang type (`EM_HANG_TYPE`: whether it can be climbed), its class (`EM_CLASS_TYPE`) and its flags (`EM_FLAG`). `nEnemy::findEnemyEnumID(u32 id)` turns an id into an `ENEMY_ID` by searching it (IDA; DWARF types the table and names the function). The whole table is the [enemy ids reference](../../reference/enemies/ids.md).

The class decides which unit is made. **`sEnemyManager::createUnit(unique_id, enemyID)`** gives a few `ENEMY_ID`s a class of their own, and every other enemy the class its `classType` names: one each for 2-leg, large 2-leg, flying, 4-leg, large 4-leg, flying large 4-leg, floating, peaceful, weak, human and object enemies. A human enemy also gets `uHumanEnemy::setEnemyEnumID` (IDA; DWARF gives the locals `isCreateOrgClass`, `uEnemy* pEnemy`, `uHumanEnemy* p_hm`).

The unit that results is a **`uEnemy`**, or a `uHumanEnemy` for the human enemies (`EM_CLASS_HUMAN`, 57 ids). It is driven by a **`uControlEnemy : uControl`**, the layout's controller of one enemy, which holds what the server said about it: its level and scale (`mLv`, `mSetScale`), its think table (`mThinkTbl_Select`), its target type (`mTargetType`), whether it is an area boss with a big gauge (`mIsAreaBoss`, `mIsBigUI`), its raid boss and erosion mode (`mRaidBossID`, `mErosionMode`), its named parameters (`mNamedEnemyParam : CNamedEnemyParamClient`) and, for a scripted enemy, its FSM's path (`mFsmPath`).

The layout side has three classes. **`cLayoutSetEnemy : cLayoutSet`** places the enemies of one layout file, either locally (`setLayoutUnit`) or as the server fills them (`setLayoutUnitSever`), through `createUnitEnemy(psi, preset, pesi)` and `createControl(EmId, pUniqueId, pSetInfoEm, pContext)`. **[`cGroupParam`](../../reference/data-classes/stage-and-map/cGroupParam.md)** (`rLayoutGroupParam.h`) is a layout group with its spawn data: its `mSetInfoList` holds one **`cGroupParam::EmSetInfo`** per entry the server sent, with the position (`mID`), the packet's entry copied whole (`mPresetInfo : CStageLayoutEnemyPresetEnemyInfoClient`), the preset's index (`mTblIndex`), and `mSubGroupId`, `mLayerNo`, `mRepopTimer`, `mHmRandom` and `mMontageRandom`. The group also keeps the random seed (`mRandomSeed`), the [quest](../../reference/glossary.md#quest) (`mGroupQuestId`) and the kill area (`mKillAreaType : KILL_AREA_TYPE`, all or a shape). The records themselves are **`cSetInfoEnemy : cSetInfoCharacter`** ([page](../../reference/data-classes/stage-and-map/cSetInfoEnemy.md)): position and rotation from its bases, and `mPresetKind`, `mGroup`, `mEmReactNo`, `mSubGroupNo` and `mReturnPoint2nd`. A preset is a **[`cLayoutPreset`](../../reference/data-classes/stage-and-map/cLayoutPreset.md)** (`rLayoutPreset.h`): `mKeyword`, `mCtrlType`, `mID`.

## How an enemy spawns

This section follows one enemy from the moment a player enters a part of a stage to the enemy standing there, and on to its death. In the diagram, boxes are the client's steps, the external ones the packets, the data shapes the files.

```mermaid
--8<-- "diagrams/feature-enemy-spawn.mmd"
```

1. **The spawn points.** A stage's layout loads per split, and its `_e` files hold only `cSetInfoEnemy` records (14,442 in 2,259 files). They place a unit called `em010100` in 14,439 of them, which is the keyword of the first preset, the Goblin's ([stage layouts](../resources/stage-layouts.md)): the name is a placeholder, and nothing in the file says which enemy will stand there *([inferred](../../reference/glossary.md#inferred): the server's entry replaces it, step 3)*.
2. **The request.** The client asks for a layout group's enemies (`cNetGameServer::getEnemySetList`, `C2S_GET_ENEMY_SET_LIST_REQ`; the export declares the request but defines no members).
3. **The answer.** `S2C_GET_ENEMY_SET_LIST_RES` carries the layout id (`m_LayoutId : CStageLayoutID`: stage, layer, group), the sub-group, a random seed, a quest id, and the list `m_EnemyList : CDataLayoutEnemyData[]`, each a position index (`m_ucPositionIndex`) and an enemy (`m_EnemyInfo`: `m_unEnemyID`, `m_unNamedEnemyParamsId`, `m_unRaidBossID`, `m_usScale`, `m_usLv`, `m_usHmPresetNo`, `m_ucStartThinkTblNo`, `m_ucRepopNum`, `m_ucRepopCount`, `m_ucEnemyTargetTypesId`, `m_ucSetType`, `m_ucInfectionType`, the boss gauge, boss music, manual set, area boss and blood flags), with the drop sets and the named parameters beside it.
4. **Into the group.** `sSetManager::setEnemySetList` finds the `cGroupParam` whose group number is `m_unGroupID`, and `cGroupParam::setEnemySetList` seeds an `MtRandom` with `m_unRandomSeed` and adds one `EmSetInfo` per entry through `addEmSetInfo(posID, ...)`, whose `mTblIndex` is `cLayoutSetEnemy::getEnemySetTblIndex(m_unEnemyID)`: the index of the preset with `mCtrlType` 32 and that id (IDA; `getEnemySetTblIndex` is a rendered body). An entry with `m_ucSetType` 2 is marked to wait for a gathering point (`mIsWaitGather`) *(inferred from the member's name)*.
5. **Placing.** For each record of the file, `setLayoutUnitSever` asks `getEmSetInfo(record id)` (rendered): the record whose id matches the entry's position gets that enemy. It builds the unit's id with `nLayout::createUniqueID(U_ENEMY, group, record id, repop count % 31, stage)`, calls `createUnitEnemy`, and copies the entry onto the controller: level (1 when 0), scale (`m_usScale / 100`), think table, named parameters, boss gauge, boss music, area boss, target type, manual set, blood enemy, raid boss, and the erosion mode, 1 to 4 from `m_ucInfectionType` (IDA; DWARF gives the locals `pesi`, `pPresetTbl`, `uniqueId`, `regData`, `scale`, `Lv`).
6. **Which enemy.** `createUnitEnemy` takes the preset's `mID`, turns it into an `ENEMY_ID` by the search of `EM_BASIC_INFO`, asks for a context (type 12 for the human enemies, `ENEMY_ID` 149 to 205, else 9) and calls `createControl`, which makes the `uControlEnemy`, applies the record (`cSetInfoEnemy::applyInfo`) and, for an enemy flagged `EM_FLAG_NOT_COMMUNICATE`, turns off its network sync (IDA).
7. **The unit and its files.** The controller's unit goes through `sSetManager::createUnit` to `sEnemyManager::createUnit` (IDA's cross-reference). `uEnemy::registResource` names the archive with `nEnemy::makeAltPath(enemyId)`, `sprintf("EM%06X")`, and asks it for each of the 122 resources by name (`RES_ID_MODEL`, `RES_ID_MOTION_CO`, ..., `RES_ID_CHARA_PARAM`, `RES_ID_OCD_STATUS_PARAM`, ..., `RES_ID_EROSION_SUPER_SOUND`), the names of `nEnemy::RESOURCE_TYPE`, loading those the archive has; of the three voice entries it picks one at random (IDA; the body is a stub, and the name list is a string table of the ELF). It also gives the condition controller the common status table of its size (`sObjCondition::getOcdStatusCommonRes`, `OCD_COMMON_EM` or `OCD_COMMON_BIG_EM` by class).
8. **Death and return.** A killed enemy is reported with `C2S_ENEMY_KILL_REQ` (`cNetGameServer::enemyKilled(setId, innerId, posX, posY, posZ, ...)`: the layout id, the set id, the drop position, a no-reward flag and the region flags; IDA, with the packet's DWARF member names). The server answers `S2C_ENEMY_KILL_RES` (`m_unEnemyID`, `m_unKillNum`), tells the others `S2C_ENEMY_DIE_NTC` (`m_LayoutId`, `m_unSetId`), ends a group with `S2C_ENEMY_GROUP_DESTROY_NTC` (`m_bIsAreaBoss`) or a stage boss with `S2C_ENEMY_STAGE_BOSS_ANNIHILATE_NTC`, and brings an enemy back with `S2C_ENEMY_REPOP_NOTICE` (`m_EnemyData : CLayoutEnemyData`, `m_unWaitSecond`). A repop's entry is added like the others: `addEmSetInfo` replaces the entry at the same position unless its repop count is the same, and the repop count enters the unit's id, so the new enemy is a new unit (IDA).

What the server does with a kill (experience, drops, the quests' kill counts) is outside the client; the client's part is the report and, for quests, `sQuestManagerExt::killedEnemy`.

## A kill, packet by packet

The diagram follows one kill in a party of a player and three of the player's own pawns, as the season 3 captures show it in 308 of 390 kills. Arrows are packets in time order; the notes say what each side does in between. The client reports the kill; everything after it is the server's answer.

```mermaid
--8<-- "diagrams/feature-enemy-kill.mmd"
```

The player's experience notice always comes before the pawns', one notice for each of the player's own pawns in the party, and every kill notice has the type 1 and no extra amount. When the last enemy of a layout group falls, the group's destroy notice follows; when a group comes back, the repop notice adds it again (step 8 above).

## Experience for a kill

No experience value for an enemy reaches the client. The spawn entry (`CDataStageLayoutEnemyPresetEnemyInfoClient`) gives the level, the boss gauge and the named parameters, and the client's tables give the level curve, but the amount itself is computed by the server and arrives in the experience notice. The season 3 captures fit one rule with no exception over 774 kill notices: the base is the experience from the enemy's level to the next, from the client's own experience table `PlayerExpTable.exp`, divided by 1,000; it falls by 2% for each level the enemy stands below the character, is five times as much for an enemy with a boss gauge, and is scaled by the named variant's experience rate (`rNamedParam`'s `mExperience`, a percentage: 100, 0 or 200 in most of the 1,174 records of `named_param.ndp`). A character at level 99 thus gets 3,780 for a level-94 enemy, 4,200,000 / 1,000 × 0.90, and 18,900 when that enemy has a boss gauge.

The 2.3 table has the same steps as season 3's for every level it holds, 0 to 79, so the rule's inputs exist in the 2.3 client. What the captures do not settle is listed under [What is still open](#what-is-still-open-about-kills).

## When an enemy counts as found

Quests can wait on an enemy being *found* rather than killed (checks 36 and 68, `checkIsEnemyFound` and its order variant). In IDA's decompilation, the check looks on the given stage and layout group for an enemy whose quest number is the quest's own, and passes on the first that is:

- **in battle**: its think mode is `EM_THINK_MODE_BATTLE`, which only its own AI sets, when it notices the player and turns to fight;
- **dead in its model**: its HP controller says so, after real damage;
- **dead in its context**: every context of that enemy's unique id is marked dead and carries the quest's number. A context is the record of an enemy the party shares; it is marked dead by damage, by a peer's kill message, or by the server's context notices (`S2C_SET_CONTEXT_NOTICE`, `SET_CONTEXT_BASE_NOTICE`) with an HP of 0 or less.

The two notices a server sends for a kill do not count. `ENEMY_DIE_NTC` only sets a flag on the enemy's controller that nothing reads, and `ENEMY_GROUP_DESTROY_NTC` only marks the group in the lot manager and may show an announcement. A real 2.3 client showed the consequence: a quest step that waited on finding the enemies of a cellar stayed open after the enemies were removed by those notices before the player had seen them. The enemy's quest number comes from the spawn's group (`cLayoutSetEnemy::setLayoutUnitSever`) or the context notice, so an enemy spawned without it never satisfies a quest's check ([What a quest's author gives the client](quest-authoring.md#the-rules-that-make-a-quest-stall)).

### What is still open about kills

- Three boss kills in the captures gave 25 times the base, two of them quest targets; another boss quest target gave the base once. The rule is not settled.
- When the enemy stands 25 to 32 levels below the character, the captures give 4% to 8% of the base, not what the 2% rule gives; the rule for gaps of 7 to 24 levels is not in the captures.
- In 30 kills the pawns got more than the player, an extra that shrank by about 14% each kill, like a pool being paid out. Its source is unknown.
- Every capture is season 3's; that a 2.3 server used the same rule is unproven, only the curve is.

## The resources

Each enemy has one archive, `EM` and its id in six hexadecimal digits (`nEnemy::makeAltPath`), and the enemies share a few tables. Over the 374 archives, the per-enemy tables sit under `obj\em\em<id>\params\` (`obj\hmem\em<id>\params\` for 56 human enemies), 1 to 32 entries there per archive, 19 in the middle one. Not every archive holds its own: 311 archives mix their own id with another's and 26 hold only another's, a variant reusing its base enemy's files (the Goblin variant `em010821` holds `em010820`'s, the human enemies `em011068` to `em011073` hold `em011000`'s). The classes in every archive, with their path patterns: [enemy files](../../reference/enemies/files.md).

| Class | Files | Path in the archive | Who loads it |
| --- | --- | --- | --- |
| [rCharParamEnemy](../../reference/resource-classes/game-data-other/rCharParamEnemy.md) | 318 | `obj\em\em<id>\params\em<id>.cpe` | `RES_ID_CHARA_PARAM`: attack, defence, guard, weight, power |
| [rParentRegionStatusParam](../../reference/resource-classes/game-data-tables/rParentRegionStatusParam.md), [rChildRegionStatusParamList](../../reference/resource-classes/game-data-tables/rChildRegionStatusParamList.md) | 373, 317 | `...\em<id>.prs`, `.rsl` | `RES_ID_P_REGION`, `RES_ID_C_REGION`: the body's regions, their HP (`HpForEdit`) and reactions |
| [rOcdStatusParamRes](../../reference/resource-classes/game-data-tables/rOcdStatusParamRes.md), [rOcdImmuneParamRes](../../reference/resource-classes/game-data-tables/rOcdImmuneParamRes.md) | 376, 315 | `...\em<id>_status.osp`, `.oIp` | `RES_ID_OCD_STATUS_PARAM`, `RES_ID_OCD_IMMUNE_PARAM` ([combat](combat.md)) |
| [rEnemyStatusChange](../../reference/resource-classes/game-data-tables/rEnemyStatusChange.md) | 295 | `...\em<id>.est` | `RES_ID_STATUS_CHANGE` |
| [rAIPawnEmParam](../../reference/resource-classes/ai-and-fsm/rAIPawnEmParam.md) | 356 | `...\em<id>.pep` | `RES_ID_AIPAWNEM_PARAM`: how [pawns](../../reference/glossary.md#pawn) fight it *(inferred from the name)* |
| [rkThinkData](../../reference/resource-classes/ai-and-fsm/rkThinkData.md) | 370 | `obj\em\emParams\think<id>.pen` | `RES_ID_THINK`: the AI |
| [rEmLvUpParam](../../reference/resource-classes/game-data-tables/rEmLvUpParam.md) | 316 | `obj\em\EmLvUp\s_phy_b_ma_c.lup` (shared curves) | `RES_ID_LV_UP_PARAM`: per level, factors on HP, attack, defence and the condition values |
| [rEmDmgTimerTbl](../../reference/resource-classes/game-data-tables/rEmDmgTimerTbl.md), [rEnemyMaterialTable](../../reference/resource-classes/game-data-tables/rEnemyMaterialTable.md), [rEnemyLocalEst](../../reference/resource-classes/game-data-tables/rEnemyLocalEst.md), [rRageTable](../../reference/resource-classes/game-data-tables/rRageTable.md), [rEnemyReactResEx](../../reference/resource-classes/game-data-tables/rEnemyReactResEx.md) | 302, 203, 224, 105, 69 | `...\em<id>.dtt`, `.ema`, `.ele`, `.rag`, `_<2>.era` | `RES_ID_EM_DMG_TIMER_TBL`, `RES_ID_TABLE_MATERIAL`, `RES_ID_LOCAL_EST`, `RES_ID_TABLE_RAGE`, `RES_ID_EM_REACT_RES00`-`07` |
| [rErosionRegion](../../reference/resource-classes/game-data-tables/rErosionRegion.md), [rErosionInfoRes](../../reference/resource-classes/game-data-tables/rErosionInfoRes.md), [rErosionSmallInfoRes](../../reference/resource-classes/game-data-tables/rErosionSmallInfoRes.md), [rErosionSuperInfoRes](../../reference/resource-classes/game-data-tables/rErosionSuperInfoRes.md) | 8, 8, 14, 3 | `...\em<id>.reg_ersion`, `.reg_info`, `.eroSmall_info`, `.eroSuper_info` | the erosion entries (`RES_ID_EM_EROSION_REGON`, `RES_ID_EROSION_INFO`, `RES_ID_EROSION_SMALL_INFO`, `RES_ID_EROSION_SUPER_INFO`) |
| [rHumanEnemyParam](../../reference/resource-classes/game-data-tables/rHumanEnemyParam.md) | 76 in 57 archives | `obj\hmem\em<id>\params\em<id>.hmeparam` | `RES_ID_HM_EM_PARAM` |
| [rEmBaseInfoSv](../../reference/resource-classes/game-data-tables/rEmBaseInfoSv.md) | 1 | `em_common`: `obj\em\emParams\emBaseInfo.ebi_sv` | `sEnemyManager::createResource` (`RES_EM_BASEINFO`): id to category, 388 entries |
| [rEnemyGroup](../../reference/resource-classes/game-data-tables/rEnemyGroup.md) | 1 | `game_common`: `param\enemy_group.emg` | `RES_ID_ENEMY_GROUP`: 292 groups, each a name index and its ids |
| [rHumanEnemyPreset](../../reference/resource-classes/game-data-tables/rHumanEnemyPreset.md), [rHumanEnemyEquip](../../reference/resource-classes/game-data-tables/rHumanEnemyEquip.md), [rHumanEnemyCustomSkill](../../reference/resource-classes/game-data-tables/rHumanEnemyCustomSkill.md) | 1 each | `game_common`: `param\hmem\preset.hmpre`, `equiplist.hmeq`, `customlist.hmcs` | `createResource`; read by `m_usHmPresetNo` (`getHumanEnemyEquipData(presetId)`) |
| [rAdjustParam](../../reference/resource-classes/game-data-tables/rAdjustParam.md) | 2 here | `em_common`: `obj\em\emParams\emAdjustParam.ajp`, `shake_chance.ajp` | `RES_ID_EM_ADJUST`, `RES_ID_SHAKE_CHANCE_AJP` (`getEmAdjustParam(EM_ADJUST_PARAM)`) |
| [rLayoutPreset](../../reference/resource-classes/stage-and-map/rLayoutPreset.md) | 1 | `base`: `param\preset.lop` | `sSetManager::mpLotPreset`: 386 presets, all `CtrlType` 32, one per id |
| [rLayout](../../reference/resource-classes/stage-and-map/rLayout.md) | 2,259 `_e` files | `stage\st<4>\lot\...\_e<2>.lot` | the stage's layout ([stage layouts](../resources/stage-layouts.md)) |

Beyond the tables, an archive holds the enemy's models, textures and motions (`RES_ID_MODEL`, `RES_ID_MOTION_*`), its collisions, effects, sounds (`sound\se\em\<id>\`), camera and IK, so the 374 archives hold 84,624 entries in 70 classes, from [`rSoundSourceMSADPCM`](../../reference/resource-classes/sound/rSoundSourceMSADPCM.md) (27,464) down.

**Data classes.** The classes these files hold are under [Stage and map](../../reference/data-classes/stage-and-map/index.md) ([`cSetInfoOm`](../../reference/data-classes/stage-and-map/cSetInfoOm.md), [`cSetInfoNpc`](../../reference/data-classes/stage-and-map/cSetInfoNpc.md), [`cSetInfoOmBowlOfLife`](../../reference/data-classes/stage-and-map/cSetInfoOmBowlOfLife.md)), [Game data tables](../../reference/data-classes/game-data-tables/index.md) ([`cParentRegionStatusParam`](../../reference/data-classes/game-data-tables/cParentRegionStatusParam.md), [`cEmLvUpParam`](../../reference/data-classes/game-data-tables/cEmLvUpParam.md), [`cErosionRegionRes`](../../reference/data-classes/game-data-tables/cErosionRegionRes.md)) and [AI and FSM](../../reference/data-classes/ai-and-fsm/index.md) ([`kTHINKDATA`](../../reference/data-classes/ai-and-fsm/kTHINKDATA.md), [`cAIPawnEmNode`](../../reference/data-classes/ai-and-fsm/cAIPawnEmNode.md), [`nDDOUtility::cBitSet<64>`](../../reference/data-classes/ai-and-fsm/nDDOUtility.cBitSet-64.md)), with classes in 2 more categories.

## Enemy ids

Every enemy file is found through the enemy's id, so the id's format is the key to the enemy's archive. An enemy is one number, `m_unEnemyID` in the packets and `id` in `EM_BASIC_INFO`, and the client writes it in hexadecimal: `makeAltPath` formats `EM%06X`, so the archive `EM010100` is the enemy `0x010100`, which the table lists as `ENEMY_ID` 0, `EM_GOBLIN`. All 386 ids of the table have a preset of that id in `preset.lop`, 372 have an archive in the PC build 02030004 (the 14 without are listed in the [ids reference](../../reference/enemies/ids.md)), and two archives of that build, `EM011068` and `EM011069`, have no id in this ELF's table.

The six digits are three bytes. Over the 386 ids, the first byte groups them:

| First byte | Ids | What the enumerators name *(inferred from the names)* |
| --- | --- | --- |
| `01` | 302 | the enemies of the field; the second byte is the species (`0101` goblins, `0110` human enemies, `0150`-`0159` the large ones), the third the variant |
| `02` | 12 | bosses: `EM_BEAST` (Zuhl), `EM_WHITE_DRAGON`, `EM_SPIRIT_DRAGON`, `EM_BLACK_KNIGHT`, ... |
| `03` | 4 | enemies that are objects (`EM_CLASS_OM`): the meat bolus, the dragon crystals |
| `07`, `08` | 34, 30 | extra variants, `*_EXVAR_n`, of field enemies and bosses |
| `10` | 4 | NPC and demo copies: `EM_NON_WING_NPC`, `EM_BEAST_NPC`, `EM_BLACK_KNIGHT_DEMO`, `EM_SPIRIT_DRAGON_NPC_2` |

The client decodes none of these bytes. It searches the table for the id and from then on uses the `ENEMY_ID`: no rendered body and no read in IDA compares an id by its bytes. The one numeric test is `createUnitEnemy`'s: an id up to `0x100FF` is taken as an `ENEMY_ID` already (IDA), so a preset may name an enemy by its index. The grouping above is the enumerators', checked against the families of `ENEMY_ID` (24 ranges, `EM_GOBLIN_START` to `EM_OM_END`), which put every `07` and `08` id among the variants of a family (61 of the 64 are named `_EXVAR_n`; the others are `EM_KAKASHI_GOBLINE`, `EM_RARE_TARASUK_2` and `EM_EROSION_BAPHOMET_NORA`); the families with their ranges and classes are in the [ids reference](../../reference/enemies/ids.md#families).

## Types and categories

The enums are DWARF's ([all of them, with their values and the code that names each](../../reference/enemies/enums.md)):

- **`nEnemy::ENEMY_ID`** (437 enumerators: 386 enemies, the families' `_START` and `_END` markers, `EM_INVALID_ID` -1) is the client's own numbering, the index of `EM_BASIC_INFO`. Its families are `EM_GOBLIN`, `EM_WOLF`, `EM_SKELTON`, `EM_SAURIAN`, `EM_UNDEAD`, `EM_HARPY`, `EM_WORM`, `EM_SLIME`, `EM_HUMAN` (149-205), `EM_KILLER`, `EM_MANDRAGORA`, `EM_CYCLOPS`, `EM_GOLEM`, `EM_CHIMERA`, `EM_GRIFFIN`, `EM_BILE_EYE`, `EM_OGRE`, `EM_WIGHT`, `EM_DRAGON`, `EM_ORC`, `EM_DEMON`, `EM_RABBIT`, `EM_BOSS` (357-381) and `EM_OM` (382-385).
- **`EM_CLASS_TYPE`** picks the unit class: `2LEG` (110 ids), `2LEGL` (70), `HUMAN` (57), `4LEG_FLYL` (39), `WEAK_AGGRESSIVE` (21), `4LEGL` (19), `PEACE` (15), `FLOAT` (13), `4LEG` (12), `2LEG_FLYL` (11), `2LEG_FLYS` (10), `WEAK` (5), `OM` (4). **`EM_HANG_TYPE`** says whether it can be climbed (`HANG_TYPE_CLIMBED`, 153 ids). **`EM_FLAG`** marks the rest: `USE_FLIGHT` (75), `NOT_COMMUNICATE` (20, no network sync), `EST_EX` (18), `USE_KEYFRAME_BLEND` (17), and the erosion kinds below.
- **`ENEMY_GROUP`** (20 groups, `EM_GRP_GOBLIN` to `EM_GRP_OM`) and **`ENEMY_CATEGORY`** (16, `DEMI_HUMAN` to `EROSION`, which `isCategoryActive(category, enemyID)` tests, a stub whose one local is `const cEmBaseInfoSv* pData`: against the base information's `mEmCategory`, *inferred*) are kinds of kind; the files' groups are another thing, the 292 entries of `rEnemyGroup`, each a name (`mMsgIndex`) shared by its ids: the 11 ids of group 2 are all "Goblin Fighter" *(the names: [ddon-extractor](../../reference/glossary.md#ddon-extractor)'s reading of the message files)*.
- **Erosion.** `EM_FLAG_EROSION`, `_SMALL`, `_SUPER`, `_SUPER_SMALL` and `_INIT_ZERO` mark the enemies that carry an erosion (22 ids), whose components are `cpErosionEnemy`, `cpErosionEnemySmall` and their base, with `nErosionEnemy::EROSION_TYPE`, `EROSION_MODE` (`NONE`, `WAIT`, `ACTIVE`) and `nErosionEnemyBase::EROSION_LEVEL` (`NONE`, 1 to 4). The server can infect any spawn: `m_ucInfectionType` 1 to 4 becomes `uControlEnemy::mErosionMode` (step 5). The erosion files are in 8 archives (large), 14 (small) and 3 (super); the condition side is `OCD_BAD_EROSION_LV1` to `LVMAX` ([combat](combat.md)). That this is the game's "corrupted" enemy is *inferred* from the names.
- **`RESOURCE_TYPE`**, the 122 resources an enemy's archive may hold, in the order of the ELF's name table: models and motions first, then think, collisions, regions, the character parameters, the [shells](../../reference/glossary.md#shell), the catch tables, sounds and effects, the condition tables, the level table, IK, the human-enemy tables, the reactions, erosion last.
- **`E_ENEMY_TARGET_TYPE`** (`NONE`, `AREA_BOSS`, `STAGE_BOSS`) is the packet's `m_ucEnemyTargetTypesId` *(inferred from the controller's `mTargetType`)*; `ENEMY_MODE` is `NORMAL` or `NPC`.

## Client side and server side

Putting the pieces together, each side decides its own part of an enemy, as far as the evidence reaches.

- **The client decides** what each enemy is and does: its model, motions, AI (`.pen`), its stats and their level curves, its body regions and their HP, its reactions, its conditions and immunities, its catches, its sounds and effects, all from its archive, and which unit class runs it (`EM_BASIC_INFO`). It decides where enemies may stand (the `_e` files) and which areas they keep to (the `_t` general points) *(inferred: [stage layouts](../resources/stage-layouts.md))*.
- **The server decides** which enemy stands at each position, at which level and scale, whether it is a boss, an area boss, a raid boss or a named enemy with its own rates, whether it is infected, how often it comes back, and in which sub-group; it counts kills and owns their rewards. The export defines every enemy packet, the [S2C](../../reference/glossary.md#packet-direction) answers and notices and the C2S requests, with their members ([enemy packets](../../reference/enemies/packets.md)).
- **Where the evidence stops:** the server's spawn tables are outside the client. Community servers keep their own (DDOn-Tools' `EnemySpawn.json`); this page uses none of their content. How the server picks a level or an infection is not in the ELF.

## Two enemies, file by file

Two enemies make the rest concrete, each through its archive and the tables that name it.

### A field enemy: `0x010100`, the Goblin

`EM_BASIC_INFO[0]`: id `0x010100`, `EM_CLASS_2LEG`, not climbable, no flags; family `EM_GOBLIN` (0-55); preset 0 (`em010100`, `PresetKind` 0); group 1 (one id, message 0, "Goblin"); base category `EM_CATEGORY_DEMI_HUMAN`. Its archive `EM\EM010100.arc` holds 255 entries; the tables under `obj\em\em010100\params\` are 19:

| Entry | Class | Unpacked bytes |
| --- | --- | --- |
| `em010100.cpe` | rCharParamEnemy | 289 |
| `em010100.prs`, `.rsl` | rParentRegionStatusParam, rChildRegionStatusParamList | 106, 676 |
| `em010100_status.osp`, `.oIp`, `.eoc` | rOcdStatusParamRes, rOcdImmuneParamRes, [rOcdElectricParam](../../reference/resource-classes/game-data-tables/rOcdElectricParam.md) | 2,228, 896, 12 |
| `em010100.est`, `.dtt`, `.ema`, `.ele` | rEnemyStatusChange, rEmDmgTimerTbl, rEnemyMaterialTable, rEnemyLocalEst | 298, 24, 71, 116 |
| `em010100_at00.era` | rEnemyReactResEx | 211 |
| `em010100.pep`, `em0101.sn2` | rAIPawnEmParam, [rAISensor](../../reference/resource-classes/ai-and-fsm/rAISensor.md) | 364, 236 |
| `em010100_jnt.jnt_info`, `.jnt_order` | [rJointInfo](../../reference/resource-classes/animation-and-motion/rJointInfo.md), [rJointOrder](../../reference/resource-classes/animation-and-motion/rJointOrder.md) | 52, 123 |
| `collisionBit`, `localbit`, `montageBit`, `syncBit` `.btb` | [rBitTable](../../reference/resource-classes/game-data-tables/rBitTable.md) | 68, 44, 20, 20 |

- **Its stats** (`em010100.cpe`): base attack 40 physical and 40 magic, weapon attack 120 and 120, base defence 120 physical and 90 magic, guard attack 50; the file has no HP. The HP is the main region's: `em010100.prs` gives region 0 `HpForEdit` 180 *(the field: ddon-extractor's name)*; the server's named-enemy rates (`m_usRateHp`) and the level curve (`obj\em\EmLvUp\s_phy_b_ma_c.lup`, `Hp_Cor` per level) scale it *(inferred from the names)*.
- **Its conditions:** `em010100_status.osp` has the same 74 condition ids as the common table `em_common\obj\em\emParams\ocdCommonParam.osp` ([combat](combat.md#status-conditions)).
- **Its catch:** `obj\catchparam\em_goblin_s.caip` ([rCaughtInfoParam](../../reference/resource-classes/game-data-other/rCaughtInfoParam.md)), shared with 40 other archives.
- **On a stage:** a `cSetInfoEnemy` record of an `_e` file, unit `em010100`, becomes a Goblin when the server's entry for its position names `0x010100`; any other entry at that position makes it another enemy.

### A human enemy: `0x011000`, `EM_HUMAN_THIEF_FIGHTER`

`EM_BASIC_INFO[149]`, the first of `EM_HUMAN`: `EM_CLASS_HUMAN`, so `createUnit` makes a `uHumanEnemy` and sets its `ENEMY_ID`, and `createUnitEnemy` asks for a context of type 12. Group 67, "Rogue Fighter" *(extractor)*. Its archive holds 128 entries, its own tables under `obj\hmem\`: `obj\hmem\em011000\params\em011000.hmeparam` (rHumanEnemyParam, 1,296 bytes), `em011000.pep`, the shared regions `obj\hmem\region\hmem_child_region.crs` and `hmem_parent_region.prs`, its conditions `obj\hmem\ocd\status_em011000.osp`, the think table `obj\em\emParams\thinkhm_fighter.pen` (40,420 bytes) and the human catch `obj\catchparam\humanenemy.caip` (in 52 archives). What it wears and which skills it uses come from the shared lists in `game_common` by the server's `m_usHmPresetNo` (`getHumanEnemyEquipData(presetId)`, `getHumanEnemyCustomSkill(presetId)`, rendered bodies), with `mHmRandom` from the spawn seed choosing among the preset's options *(inferred from `setEnemySetList`'s `hm_seed`)*.

How the enemies near the player choose the battle music, by their rank and distance, is on [Music](../architecture/sound/music.md#the-battles-music).

## Sources and method

- The classes, members, enums and parameter names: the exported headers [`recompilation/src/DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) (`sEnemyManager.h`, `uEnemy.h`, `uControlEnemy.h`, `cLayoutSetEnemy.h`, `cSetInfoEnemy.h`, `rLayoutGroupParam.h`, `rLayoutPreset.h`, `nEnemyID.h`, `Protocol/PacketData/Stage.h` and `Enemy.h`, `Protocol/UserSession/S2C.h` and `C2S.h`) and [`generated/shared/nEnemy.h`](/recompilation/src/generated/shared/nEnemy.h).
- The ELF: the table `nEnemy::EM_BASIC_INFO[386]` (386 entries of 16 bytes at 0x1befe40, read from the file), the strings `EM%06X` and the 122 `RES_ID_*` names. The bodies: the reconstruction the [Home](../../index.md) page names.
- Corroboration only: IDA's decompilation of the PS4 ELF (`createResource`, `createUnit`, `findEnemyEnumID`, `makeAltPath`, `registResource`, `setLayoutUnitSever`, `createUnitEnemy`, `createControl`, `setEnemySetList`, `addEmSetInfo`, `getEnemySetTblIndex`, `enemyKilled`).
- The files: the dump's index of every archive entry (`02030004.csv`) and ddon-extractor's JSON of the tables, PC build 02030004. Names of enemies are the extractor's reading of the message files, marked so.
