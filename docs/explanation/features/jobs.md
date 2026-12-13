# Jobs, skills and abilities

A character in Dragon's Dogma Online plays one of ten [vocations](../../reference/glossary.md#job), and each has its own moves, skills, abilities and dogma orb boards. The client knows what every job is and how it plays; the server knows which jobs a character has, at which level, and what has been learned. This page explains how the two fit together: where a character's job state lives in memory, what a job number names, how a job advances from the server's data to a skill being used, the files each job reads, and two jobs file by file. It assumes the [game logic](../architecture/game-logic.md) and the [network layers](../architecture/network/index.md).

!!! warning "Partial"
    The classes, members, enums and parameter names come from the [ELF](../../reference/glossary.md#elf)'s debug information ([DWARF](../../reference/glossary.md#dwarf)), so they are facts. The job units of the reconstruction (every class whose unit names a job, a skill, an ability, an orb, magic, a chant or an acquirement, and `cNetGameServer`'s methods that do) hold 1,226 methods with code in 85 classes: 834 have a [*rendered*](../../reference/glossary.md#rendered-body) body (code the reconstruction recovered) and 392 are [*stubs*](../../reference/glossary.md#stub) (a body not recovered). The action components are the bulk: `cpJob09` 99 (49 rendered), `cpJob04` 73 (43), `cpJob02` 57 (39), `cpJob06` 54 (37), `cpJob05` 50 (21), `cpJob03` 42 (20); the skill menu `uGUISkill` 127 (49); `cNetGameServer`'s job and skill methods 83 (61). The job change itself is a stub (`sItemManager::changeJob`, `changeJobFunc`); where this page tells what it does, it cites its parameters and the [packets](../../reference/glossary.md#packet).

## At a glance

| | Client side (files) | Server side (packets) |
| --- | --- | --- |
| Which jobs exist, their names | `job_name.gmd` (`JOB_NAME_1` to `JOB_NAME_10`), [rJobMasterCtrl](../../reference/resource-classes/game-data-tables/rJobMasterCtrl.md) | |
| A job's level, experience, job points | the curves: [rPlayerExpTable](../../reference/resource-classes/game-data-tables/rPlayerExpTable.md), [rJobLevelUpTbl2](../../reference/resource-classes/game-data-tables/rJobLevelUpTbl2.md), [rJobBaseParam](../../reference/resource-classes/game-data-tables/rJobBaseParam.md) | `CCharacterJobData` (`m_ucJob`, `m_unExp`, `m_unJobPoint`, ...), `S2C_CHARACTER_JOB_EXP_UP_NOTICE`, `..._LEVEL_UP_NOTICE` |
| Which job is current | | `S2C_CHANGE_JOB_RES` |
| What each skill and ability is: name, icon, cost, levels | [rAcquirement](../../reference/resource-classes/gui-and-text/rAcquirement.md)'s `.csd`, `.nsd`, `.abd`, `.aad`; [rAbilityList](../../reference/resource-classes/game-data-other/rAbilityList.md) | |
| Which a character has learned and set | | `GET_LEARNED_*_LIST_RES`, `GET_SET_*_LIST_RES`, `CDataSetAcquirementParam`, `CDataLearnedAcquirementParam` |
| The dogma orb boards | [rGUIDogmaOrb](../../reference/resource-classes/gui-and-text/rGUIDogmaOrb.md) (40 boards) | `GET_RELEASE_ORB_ELEMENT_LIST_RES`, `RELEASE_ORB_ELEMENT_RES`, `CDataJobOrbDevoteElement` |
| How a job fights | the archive `job%02d`: [shells](../../reference/glossary.md#shell), jumps, stamina, adjustment, chants | |

So the client holds what each job, skill and ability is and how it plays; the server holds which a character has: the levels, points, learned and set skills and abilities, and the released orbs.

## The construction

A job lives in two places. The character's data keeps its state, the levels, points and learned skills the server sent, while a component on the character's unit plays it, with the moves and stamina of that vocation. The diagram shows both and how they meet. A filled diamond is ownership, the plain arrow a pointer, the empty triangle inheritance, the dotted arrow a use; the members named are DWARF's.

```mermaid
--8<-- "diagrams/feature-jobs-classes.mmd"
```

Unlike [quests](../../reference/glossary.md#quest) or items, **the jobs have no manager**: no `s*` singleton holds them. A character's job state is part of its character data instead. `cCharacterData::stCharacterData` has one [`nJobParam::cJobInfo`](../../reference/data-classes/game-data-tables/nJobParam.cJobInfo.md) per job (`mJobInfo : nJobParam::cJobInfo[10]`), the values that do not depend on the job (`mBaseInfo : nJobParam::cHumanBaseInfo`), the current job (`mCurrentJob : u8`), the ability cost limit (`mMaxAbilityCost`), the orb cards (`mCardDogmaOrb`, `mCardJobOrbTree`) and `mJobMasterInfo`. A [pawn](../../reference/glossary.md#pawn)'s `stPawnData` adds its own skill levels (`mCustomSkillLv`, `mNormalSkillLv`), palettes and abilities (`mAbilityInfoList`).

The two parts of that state split what changes with the job from what does not. A **`nJobParam::cJobInfo : MtObject`** is one job's numbers: its level, experience and job points (`mLv_pri`, `mExp_pri`, `mJobPoint_pri`), its attack and defence (`mAtk_pri`, `mDef_pri`, `mMAtk_pri`, `mMDef_pri`), `mStrength_pri`, `mDownPower_pri`, `mShakePower_pri` and `mStanPower_pri`, its constitution and guts (`mConstitution_pri`, `mGuts_pri`), and the element and status resistances. `rJobBaseParam : rTbl2<nJobParam::cJobInfo>` is a file of them, one row per job: the starting values. A **`nJobParam::cHumanBaseInfo`** holds what stays when the job changes: HP, stamina, the lost (white) HP, the ability capacity (`mAbilityCapacity_pri`, `mAbilityCapaLv_pri`) and the gains (`mGainHp_pri`, `mGainAtk_pri`, ...).

The job's state is also kept in **`cContextPlayerInfo : cContext`**, the player's synchronised context. It carries `mBaseInfo`, the levels of the custom skills (`mCustomSkillLv_pri : HM_SKILL_LV[10][20]`: ten jobs, up to twenty skills each) and of the core skills (`mNormalSkillLv_pri[10][10]`), the two skill palettes (`mCustomSkillPalletL`, `mCustomSkillPalletR : CUSTOM_SKILL_ENUM[2][2]`) with the one in use (`mCurrentSkillPallet`), the abilities set (`mAbilityInfoList`) and `mAbilityLevelList[471]`.

Playing a job is a component's work. **`cpJobBase : cpComponent`** (`mpHuman : uHuman*`) is the base, and each vocation has its own action component, `cpJob01` to `cpJob09` and `cpJob10` (in the unit `cpjob10`), which holds how that vocation moves and fights. Their enums are each vocation's own mechanics ([job enums](../../reference/jobs/enums.md)).

The skills themselves come from files, which **`cAcquirement`** (`cAcquirementData.h`) wraps: a `cSkillDataBase` (`mJobId`, `mTicket`, `mTag`) and a `cNormalSkillData` (`mpData : rAcquirement::rNormalSkillData*`, `mpMsgInfo`, `mpMsgCommand`), that is the skill's data and its two message packages.

## The job number

A job is one number, `nHuman::JOB_ENUM`: `JOB_ID_01` 1 to `JOB_ID_10` 10 (`JOB_ID_NUM` 10, `JOB_ID_ERROR` 0, `JOB_ID_NONE` 255). DWARF names them by number only; the names come from the message package `job_name.gmd`, whose keys `JOB_NAME_1` to `JOB_NAME_10` carry them, and from [rJobMasterCtrl](../../reference/resource-classes/game-data-tables/rJobMasterCtrl.md), whose rows pair `mJobId` with the vocation's tutorial quests *(the key-to-number pairing is [inferred](../../reference/glossary.md#inferred) from the keys' digits; the master table's `mJobId` agrees for all ten)*:

| Job | Name | Weapons (`nWeapon::WEAPON_CATEGORY`) | Its master's quest, area |
| --- | --- | --- | --- |
| 1 | Fighter | `SWORD`, `SHIELD` | 60000050, Hidell Plains |
| 2 | Seeker | `DAGGER` | 60000054, Dowe Valley |
| 3 | Hunter | `BOW` | 60000052, Volden Mines |
| 4 | Priest | `WAND` | 60000051, Mysree Forest |
| 5 | Shield Sage | `SHIELD_L`, `MACE` | 60000053, Breya Coast |
| 6 | Sorcerer | `WAND_DX` | 60000055, Mysree Forest |
| 7 | Warrior | `GSWORD` | 60000057, Eastern Zandora |
| 8 | Element Archer | `BOW_MG` | 60000056, Deenan Woods |
| 9 | Alchemist | `GUN` | 60000058, Mergoda Ruins |
| 10 | Spirit Lancer | `LANCE` | 60200051, Farana Plains |

The weapons are measured: each weapon kind's pieces in the item catalogue carry one job's bit in `mIsUseJob` ([weapons and jobs](../../reference/items/ids.md#weapons-and-jobs)). The number names files in five formats, from the ELF's strings: the archive `job%02d`, the tables `RES_ID_JOB%02d_JLT2`, the skill archives `custom_skill_data_%02d` and `normal_skill_data_%02d` with their messages `RES_ID_CUSTOM_SKILL_%02d_GMD` and `RES_ID_NORMAL_SKILL_%02d_GMD`, and `job%02d_cs%02d` (a job's custom skill, `RES_ID_JOB%02d_CS%02d_SRQR` *(a sound request, inferred from the suffix)*). The [job files reference](../../reference/jobs/files.md) has every file per job.

The `pl000000` in the job paths is the player's model number: every job and equipment file of the dump whose path names a model names `pl000000`, whatever the job, so the job is in the file name and the archive, never in the model number *(that `pl` is the player and `pl000000` its one model is inferred from the prefix and the uniform paths)*.

## How a job advances

This section follows a job from the data the server sends at login to a skill the player uses. In the diagram, boxes are the client's state, the external ones the packets.

```mermaid
--8<-- "diagrams/feature-jobs-life.mmd"
```

1. **The tables.** The client loads what each job, skill and ability is: the level curve `PlayerExpTable.exp` (80 rows, `Level` 0 to 79, with the job points each level grants), the per-job gains `job%02d.jlt2` (22 breakpoints from level 0 to 999 of attack, defence, magic attack and defence), the skills of each job (`custom_skill_data_%02d`, `normal_skill_data_%02d`) and the abilities (`ability_data.abd`, `ability_add_data.aad`, `abilityinfo.abl`).
2. **The state.** The server sends the character's jobs (`CCharacterJobData`: `m_ucJob`, `m_unExp`, `m_unJobPoint`, ...), and the learned and set skills and abilities (`GET_LEARNED_SKILL_LIST_RES`, `GET_SET_SKILL_LIST_RES`, `GET_LEARNED_ABILITY_LIST_RES`, `GET_SET_ABILITY_LIST_RES`, and the pawns' twins), held in `stCharacterData::mJobInfo` and `cContextPlayerInfo`.
3. **A job change.** The player asks through `sItemManager::changeJobReq(cChangeJob*)`, `cChangeJob` holding `mPawnId` and `mJob`; a job change is an item request because the equipment changes with it. `S2C_CHANGE_JOB_RES` answers with the new job's data (`m_CharacterJobData`), its equipment (`m_CharacterEquipList`), the items moved (`m_AddItemList`, `m_BagItemList`, `m_StorageItemList`), its set skills, abilities and core skills (`m_SetAcquirementParamList`, `m_SetAbilityParamList`, `m_LearnNormalSkillParamList`), its job items and its play points. `uHuman` then runs the job's component `cpJobNN` with the archive `job%02d` *(inferred from the archive's contents and the components' names; `changeJob` is a stub)*.
4. **Experience.** `S2C_CHARACTER_JOB_EXP_UP_NOTICE` (`m_ucJob`, `m_unAddExp`, `m_unExtraBonusExp`, `m_unTotalExp`) and `S2C_CHARACTER_JOB_LEVEL_UP_NOTICE` (`m_ucJob`, `m_unLevel`, `m_unAddJobPoint`) move one job; `UPDATE_CHARACTER_JOB_POINT_NOTICE` its points. A pawn has the same notices (`PAWN_JOB_EXP_UP_NOTICE`, `PAWN_JOB_LEVEL_UP_NOTICE`).
5. **Skills and abilities.** Learning spends job points: `S2C_LEARN_SKILL_RES` answers with `m_ucJob`, `m_unNewJobPoint` and `m_unSkillID`; a skill's levels come from its file (`LvArray`: each level's `NeedLv` and `NeedJp`) and the server's `CDataSkillParam` (`m_unSkillNo`, `m_ucJob`, `m_Param : CDataSkillLevelParam[]` with `m_unRequireJobLevel`, `m_unRequireJobPoint`, `m_bIsRelease`). Setting one on a palette is `SET_SKILL_RES`; an ability is set within the ability cost (`mMaxAbilityCost`, `GET_ABILITY_COST_RES`), each ability's cost in `ability_data.abd`.
6. **Dogma orbs.** Orbs are spent on a board's elements: `S2C_RELEASE_ORB_ELEMENT_RES` answers with `m_unRestOrb` and the gained parameter (`m_ucGainParamType`, `m_unGainParamValue`), which matches a board entry's `mParamType`, `mParamValue` and `mRequireOrb` ([dogma orbs](#dogma-orbs)). The job orb tree of season 2 adds `CDataJobOrbDevoteElement` (`m_unElementID`, `m_ucJobID`, `m_unRequireOrb`, `m_ucOrbRewardType`, `m_unPosX`, `m_unPosY`, `m_RequireElementIDList`, `m_RequireQuestList`), whose board the server sends whole: no file of the dump holds it.

### Job points and their cap

The client caps job points with a value the server sends, not one of its own files. `sGame::mLimitJobPoint` starts at 200,000 in `sGame`'s constructor (0x780FCD); `aMenu::move` (0x4A03) then copies `GET_GAME_SETTING`'s `m_GameSetting.m_unJobPointMax` over it. Each of the four notices that carry a total of job points, the character's and the pawn's level-up and job-point notices, passes that total to `sGame::dispLimitJobPointLog` (0x782EF0). At or past the cap it writes system log 226, "You have reached the maximum amount of job points and cannot earn any more." (228 for a pawn); from 85 % of the cap it writes 225 or 227, the count against the cap. A setting of 0 therefore shows the maximum message at the first level-up. A real 2.3 client, given a cap of 200,000, showed "Gained 200 JP." at its first level-up and no maximum message.

### Stats at a level-up

The client computes no level's stats: the server sends them. `sGame::createHumanParam` (0x7866C0) loads the job base table `base.jobbase` (`rJobBaseParam`, jobs 1 to 9) and each job's gains `job%02d.jlt2` (`rJobLevelUpTbl2`), but nothing reads the gains after loading, and the base table serves only a new character's defaults (`nJobParam::cJobInfo::initJobStatus` 0x6B1F0).

Three answers carry a job's stats. At login, `DECIDE_CHARACTER_ID`'s `CDataCharacterJobData`; at a job change, `CHANGE_JOB_RES`'s; at a level-up, `JOB_LEVEL_UP_NTC`'s `CDataCharacterLevelParam`: attack, defence, magick attack and defence, strength, down, shake and stun power, constitution and guts. Only the level-up notice changes the live character: its handler (`OnPacket_S2C_CHARACTER_JOB_LEVEL_UP_NOTICE` 0x30D2E0) copies the stats and the total job points into the job's entry, recalculates the shown status (`cContextPlayerInfo::calcStatus` 0x64E00: the job's values plus equipment and abilities), and, while the character is alive, cures bad status, refills HP and sets stamina to its maximum. The base maximum HP and stamina come from the status the server sends; a level adds none. `GET_CHARACTER_STATUS_NTC` (0x306FE0) writes only the custom character data, not the live character, and no server notice sets HP to a value or kills the character: death is the client's own (`cPlDeadFlow`), which it reports to the server.

A real 2.3 client confirmed the level-up: a Fighter's Status panel went from level 1 to 2 with Strength 27 to 31, Physical Defense 34 to 37, Magick Defense 30 to 32 and Magick 0 to 2.

## The resources

Each job has an archive of its own, and the skills, abilities and orb boards come from shared tables. The table gives every class the jobs read, with its path; the counts are files of the [PC client](../../reference/glossary.md#pc-client), build 02030004.

| Class | Files | Path in the archive | Who loads it |
| --- | --- | --- | --- |
| [rJobLevelUpTbl2](../../reference/resource-classes/game-data-tables/rJobLevelUpTbl2.md) | 9 | `base: obj\pl\pl000000\param\jobleveluptbl\job<2>.jlt2`, jobs 1 to 9 | `RES_ID_JOB%02d_JLT2` |
| [rJobBaseParam](../../reference/resource-classes/game-data-tables/rJobBaseParam.md) | 1 (9 rows) | `base: ...\jobleveluptbl\base.jobbase` | the starting `cJobInfo` per job |
| [rPlayerExpTable](../../reference/resource-classes/game-data-tables/rPlayerExpTable.md) | 1 (80 rows) | `game_common: param\PlayerExpTable.exp` | the level curve |
| [rJobMasterCtrl](../../reference/resource-classes/game-data-tables/rJobMasterCtrl.md) | 1 (10 rows) | `game_common: etc\jobMasterCtrl.jmc` | `RES_ID_JOBMASTER_CTRL`; `cQuestResourceManager::mpJobMasterCtrl` |
| [rCustomSkillData](../../reference/resource-classes/gui-and-text/rAcquirement-rCustomSkillData.md) | 10 | `custom_skill_data_<2>: ui\00_param\skill_ability\costom_skill_data_<2>.csd` (the file name's spelling) | `RES_ID_CUSTOM_SKILL` |
| [rNormalSkillData](../../reference/resource-classes/gui-and-text/rAcquirement-rNormalSkillData.md) | 10 | `normal_skill_data_<2>: ui\00_param\skill_ability\normal_skill_data_<2>.nsd` | `RES_ID_NORMAL_SKILL_DATA_NSD`; `cAcquirement::cNormalSkillData` |
| [rAbilityData](../../reference/resource-classes/gui-and-text/rAcquirement-rAbilityData.md) | 1 | `gui_cmn: ui\00_param\skill_ability\ability_data.abd` | `RES_ID_ABILITY_DATA_ABD` |
| [rAbilityAddData](../../reference/resource-classes/gui-and-text/rAcquirement-rAbilityAddData.md) | 3 | `uGUISkill`, `uGUICharacter`, `uGUIWarehouseSelect: ui\00_param\skill_ability\ability_add_data.aad` | `RES_ID_ABILITY_ADD_DATA_AAD` |
| [rAbilityList](../../reference/resource-classes/game-data-other/rAbilityList.md) | 1 | `base: obj\pl\pl000000\param\etc\abilityinfo.abl` | `RES_ID_ABILITYINFO_ABL` |
| [rGUIDogmaOrb](../../reference/resource-classes/gui-and-text/rGUIDogmaOrb.md) | 40 | `uGUIDogmaOrb: ui\00_param\orb_devote\dgmorbres_{pl,pawn}_<n>_{tr,br<n>}.dgm` | `RES_ID_DGMORBRES_PL_1_TR_DGM` and the 39 others, one name each |
| [rMagicChantParam](../../reference/resource-classes/game-data-tables/rMagicChantParam.md) | 23 | `job04`, `job05`, `job06: obj\pl\pl000000\param\magicchantparam\job<2>.chant`; 20 more for the human enemies, `EM\EM<6>\obj\hmem\magic_chant\job<2>.chant` | `RES_ID_JOB04_CHANT` to `JOB06_CHANT` |
| [rMagicCommandList](../../reference/resource-classes/game-data-other/rMagicCommandList.md), [rMagicCommandWord](../../reference/resource-classes/game-data-tables/rMagicCommandWord.md) | 1, 1 | `job06: obj\pl\pl000000\param\chantcommand\chantcommand.mgcc`, `magicword.mcw` | `RES_ID_CHANTCOMMAND_MGCC`, `RES_ID_MAGICWORD_MCW` |
| [rDmJobAdjParam](../../reference/resource-classes/game-data-tables/rDmJobAdjParam.md), [rDmJobPawnAdjParam](../../reference/resource-classes/game-data-tables/rDmJobPawnAdjParam.md) | 1, 1 (no extractor JSON) | `game_common: obj\pl\pl000000\param\etc\dmJobAdj.dja`, `dmJobPawnAdj.dja_pawn` | the damage adjustment per job *(inferred from the names)* |
| [rAdjustParam](../../reference/resource-classes/game-data-tables/rAdjustParam.md), [rJumpParamTbl](../../reference/resource-classes/game-data-tables/rJumpParamTbl.md), [rShlParamList](../../reference/resource-classes/game-data-other/rShlParamList.md), [rStaminaDecTbl](../../reference/resource-classes/game-data-other/rStaminaDecTbl.md) | 1 each per job | `job<2>: obj\pl\pl000000\param\{adjustparam\job<2>param, jump\job<2>jmpparam, shellparam\job<2>, stamina\job<2>}` | `RES_ID_JOB01PARAM_AJP`, `RES_ID_JOB01JMPPARAM_JMP`, `RES_ID_JOB01_SHL`, `RES_ID_JOB01_SDT` and their siblings |

Who loads what is the ELF's strings (the `RES_ID_` names) and DWARF's members; the archive `job%02d` holds besides its tables the job's effects, textures, models and sounds (92 to 195 entries).

**Data classes.** The classes these files hold are under [Game data tables](../../reference/data-classes/game-data-tables/index.md) ([`cMagicChantParam`](../../reference/data-classes/game-data-tables/cMagicChantParam.md), [`cDmJobAdjParam`](../../reference/data-classes/game-data-tables/cDmJobAdjParam.md), [`cJobMasterCtrl`](../../reference/data-classes/game-data-tables/cJobMasterCtrl.md)), [Game data (other)](../../reference/data-classes/game-data-other/index.md) ([`cAbilityParam`](../../reference/data-classes/game-data-other/cAbilityParam.md), [`cMagicCommandList`](../../reference/data-classes/game-data-other/cMagicCommandList.md), [`cAbilityParam::cParamData`](../../reference/data-classes/game-data-other/cAbilityParam.cParamData.md)) and [GUI and text](../../reference/data-classes/gui-and-text/index.md) ([`cGUIDogmaOrbRes`](../../reference/data-classes/gui-and-text/cGUIDogmaOrbRes.md)).

## Dogma orbs

Dogma orbs are how a character buys the elements of a job's boards, and the board files show how steeply the price grows. The 40 boards are `dgmorbres_<who>_<n>_<part>`: `who` is `pl` (the player) or `pawn`, `n` 1 to 4, and `part` `tr` or `br1` to `br4`. Every `tr` board has 5 elements and every `br` board 8, and the orbs a board asks for grow steeply with `n` (the player's `br1`: 300, 1,360, 5,170 and 17,600 orbs for `n` 1 to 4), so `n` is a tier and `tr` and `br` are a trunk and four branches *(inferred from the counts and the names)*. A pawn's branches ask for fewer orbs than the player's; the trunks cost the same. An element (`cGUIDogmaOrbRes`) has `mElementId`, `mParamType`, `mParamId`, `mParamValue`, `mRequireOrb` and `mIconNo`; `mParamType` takes 17 values over the 296 elements. The [job files reference](../../reference/jobs/files.md#dogma-orb-boards) has every board's counts.

## Types and categories

The enums are DWARF's ([the 28 of the feature, with their values and the code that names each](../../reference/jobs/enums.md)):

- **`nHuman::JOB_ENUM`**, the job number (above), and **`nHuman::HUMAN_JOB_ROLE`**: `JOB_ROLE_TANKER` 0, `ATTACKER` 1, `HEALER` 2.
- **`nHuman::ACT_NO_JOB`**, 298 action numbers, the jobs' moves.
- **The skills:** a core skill (`rNormalSkillData`: `Index`, `SkillNo`, `Category`, `NeedLv`, `NeedJp`, `PreSkillIndex`, the skill it improves on) and a custom skill (`rCustomSkillData`: `Id`, `IconId`, `LvArray` of up to ten levels with `NeedLv` and `NeedJp`). Per job, 14 custom skills for jobs 1 to 8, 10 for the Alchemist and 8 for the Spirit Lancer, and 7 to 14 core skills ([counts](../../reference/jobs/files.md#skills-and-abilities)).
- **The abilities** (augments): 452 in `ability_data.abd` (ids 1 to 460, costs 1 to 15, 32 the pawns may not use), each with its levels in `ability_add_data.aad` and its effect in `abilityinfo.abl` (461 entries: per level a parameter, added or a rate, `CORRECT_TYPE_ADD` 243, `CORRECT_TYPE_RATE` 355). The abilities' file carries no job: which job an ability belongs to is the server's (`CDataAbilityParam::m_ucJob`).
- **The skill menu**'s guide bits (`uGUISkill::SKL_GUIDE_BIT`, 9) and the job select's routines (`uGUIJobSelect`), and each action component's own enums.

## Client side and server side

Putting the pieces together, each side decides its own part of a job, as far as the evidence reaches.

- **The client decides** what a job is and how it plays: its moves, shells, jumps and stamina (the archive `job%02d`, the component `cpJobNN`), what each skill and ability is and what it costs in levels and job points, the boards' elements and their prices, and the curves of experience and stats.
- **The server decides** a character's jobs: their levels, experience and points, the current job and the equipment that goes with a change, which skills and abilities are learned and set, the ability cost, the orbs and the released elements, and which job an ability belongs to. The feature has 62 server-to-client and 8 client-to-server packet classes, and 17 `CData` classes in `JobMaster.h`, `JobOrbTree.h` and `Skill.h`. The ELF holds no server code: everything said of the server is *inferred* from the packets' fields.
- **Where the evidence stops:** the job change and the skill requests are stubs or in the server handlers (`cNetGameServer`, 61 of 83 job methods rendered), and the season 2 job orb tree's board is not in the files.

## Two jobs, file by file

Two jobs make the rest concrete, each through the files that define it.

### Job 1, the Fighter

- **Its archive** `job01.arc` (104 entries): its adjustment (`job01param`, rAdjustParam), jumps (`job01jmpparam`, rJumpParamTbl), shells (`job01`, rShlParamList) and stamina (`job01`, rStaminaDecTbl), with 34 textures, 17 sounds, 12 effect animations and 10 effect lists.
- **Its tables:** `job01.jlt2`, 22 rows to level 999 (attack 500, defence 690, magic attack 200, magic defence 110 at the top); its `base.jobbase` row (attack 27).
- **Its skills:** `costom_skill_data_01.csd`, 14 custom skills ("Blink Strike", id 1, ten levels from 0 JP to 300 JP at level 3, 600 at 6, 1,000 at 9, 1,500 at 12, ...; "Tusk Toss", "Skyward Lash", ...); `normal_skill_data_01.nsd`, 11 core skills ("Onslaught", then "Dire Onslaught" at level 9 for 700 JP, "Strong Guard Break" at level 13 for 1,200 JP after "Guard Break").
- **Its master:** `jobMasterCtrl.jmc` row 1: trial quest 60000003, master quest 60000050 "Seeking the Master: Fighter", area 1 (Hidell Plains), start level 18.
- **Its equipment:** `equip_preset_job01` (the character editor's preset: the Benefit Sword, Shield and armour, [Items](items.md#a-weapon-62-bronze-sword)); its weapons, 488 swords and 336 shields.

### Job 6, the Sorcerer

- **Its archive** `job06.arc` (156 entries) holds, besides the four tables every job has, the three of the chanted magic: `magicchantparam\job06` (rMagicChantParam, 20 rows), `chantcommand\chantcommand` (rMagicCommandList, 27 entries, each with an easy, normal and hard sequence of stick directions, `MagicCommand::Degree`) and `chantcommand\magicword` (rMagicCommandWord, 15 entries). Only job 6 has a chant command list; jobs 4 and 5 have a chant table and no command.
- **Its skills:** 14 custom skills and 7 core skills, the fewest core skills of the ten.
- **Its master:** trial 60000008, master quest 60000055, Mysree Forest at area rank 5.
- **In the world:** the human enemies of the dump reuse the chant tables: 20 `EM\EM011xxx\obj\hmem\magic_chant\job0{4,5,6}.chant` files, the enemy as a Priest, a Shield Sage or a Sorcerer: jobs 4, 5 and 6 in `job_name.gmd` ([job names](../../reference/names/jobs.md)).

## Sources and method

- The classes, members, enums and parameter names: the exported headers, [`recompilation/src/DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) (`cCharacterData.h`, `nJobParam.h`, `cContextPlayerInfo.h`, `cpJobBase.h`, `cpJob01.h` to `cpjob10.h`, `cAcquirementData.h`, `rAcquirement.h`, `rGUIDogmaOrb.h`, `rJobMasterCtrl.h`, `rJobLevelUpTbl.h`, `sItemManager.h`, `Protocol/PacketData/JobMaster.h`, `JobOrbTree.h`, `Skill.h`, `Protocol/UserSession/S2C.h`), and [`generated/shared/nHuman.h`](/recompilation/src/generated/shared/nHuman.h).
- The bodies and their counts: the reconstruction the [Home](../../index.md) page names.
- The files: the PC client's files (build 02030004) through [ddon-extractor](../../reference/glossary.md#ddon-extractor)'s JSON. The names of jobs, skills and abilities are the dump's messages.
- The ELF's strings: the `RES_ID_` names and the formats `job%02d`, `custom_skill_data_%02d`, `normal_skill_data_%02d`, `job%02d_cs%02d`.
