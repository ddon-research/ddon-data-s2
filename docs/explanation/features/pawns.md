# Pawns

A pawn is a companion the player recruits into the party: another player's creation, or the player's own, that fights, thinks and talks on its own. The server knows which pawns exist and whose they are; the client gives a pawn its thinking and its voice. This page explains how: the classes that hold a pawn and its thinking, how a pawn comes into the party and acts there, the files the pawn system reads and how they are named, and which side decides what. It assumes the [game logic](../architecture/game-logic.md) and the [network layers](../architecture/network.md).

!!! warning "Partial"
    The classes, members, enums and parameter names come from the ELF's debug information (DWARF), so they are facts. The pawn units (every class whose unit names `Pawn` or `Partner`, the quest units aside) hold 999 methods with code in 108 classes: 557 have a *rendered* body (code the reconstruction recovered) and 442 are *stubs* (a body not recovered) ([glossary](../../reference/glossary.md)). The thinking component `cpPawnThink` has 107 methods with code and 24 rendered; `sAIPawnTalkMgr` 41 and 14; `sAIPawnSys` 32 and 17. The drivers are stubs: `sAIPawnSys::move`, `updatePawnOrder`, `receivePawnOrder`, `sendPawnOrder` and `reqPawnOrder`; `sAIPawnTalkMgr::move`, `updateSendPawnTalk`, `lotAIPawnTalkWord` and `reqPawnTalkCore`; `sAIPawnNotice::move`. Where this page tells what a driver does, it cites IDA's decompilation of the ELF (corroboration only, never a fact on its own), and says so. The ELF holds the client only: no line of server code is in it, so what the server decides is read from the packets it sends.

## At a glance

| | Client side (files and memory) | Server side (packets) |
| --- | --- | --- |
| Which pawns are mine, and their data | `cNetGameServer::mMyPawnList`, `mpMyPawnData : cCharacterData::stPawnData` | `S2C_GET_MYPAWN_LIST_RES` (`m_PawnList : CDataPawnList[]`, `m_PartnerInfo`), `S2C_GET_MYPAWN_DATA_RES` (`m_PawnInfo : CPawnInfo`) |
| Hiring support pawns | `mRegisterdPawnList`, `mRentedPawnList` | the registered, official, stray (`NORA`), legend and free lists (`CDataRegisterdPawnList`), `S2C_RENT_REGISTERED_PAWN_RES` (`m_unTotalRim`), `S2C_RETURN_RENTED_PAWN_RES` |
| A pawn in the party | `cContextInstHm` (`mPawnType`: `PAWN_TYPE_MAIN` or `SUPPORT`, `mPawnId`, `mMemberIndex`) | `S2C_JOIN_PARTY_PAWN_NOTICE` (`m_PartyMember`), `S2C_GET_PARTY_PAWN_DATA_RES` (`m_unCharacterId`, `m_unPawnId`, `m_PawnInfo`) |
| How a pawn fights | `pwact_tbl.paa`, `pw_act_sw_NN.pas`, `pw_skl_prm.aps`, every enemy's `.pep` | the pawn's skills and abilities (`S2C_SET_PAWN_SKILL_RES`, `S2C_PAWN_ABILITY_SET_NTC`, ...) |
| The player's orders | `pw_odr.pao` (43 orders) | none: the order goes to the party (`sGame::sendPawnOrder`) |
| What a pawn says | `talk_w.paw`, `talk_m.pam`, `pwtlkNN.mss`, the `pt_*` talk archives | `S2C_RELEASED_PAWN_TALK_LIST_GET_RES` (`CDataUnlockPawnTalk[]`) |
| The partner pawn | `PartnerPawnTalk.ppt`, `partnerReact.ppr` | likability, presents and rewards (`S2C_PAWN_LIKABILITY_UP_NTC`, `S2C_PRESENT_FOR_PARTNER_PAWN_RES`, ...) |
| Lost and revived pawns | `mLostPawnList`; the rescue pawns' NPCs 9000 to 9009 | `S2C_PAWN_LOST_NOTICE` (`m_bIsLost`), `S2C_GET_LOST_PAWN_LIST_RES`, the revive answers |
| Pawn expeditions, stats, history | NPC 7150's functions 55 and 56 | `S2C_PAWN_EXPEDITION_*`, `S2C_GET_PAWN_HISTORY_LIST_RES`, `S2C_GET_PAWN_TOTAL_SCORE_RES` |

So the client holds how a pawn behaves and what it says, and the server holds which pawns exist, what each one is (its job, level, equipment, skills, looks and owner), who has hired it and what has happened to it. The exported headers name 137 pawn packets, 123 of them S2C ([all of them, with their members](../../reference/pawns/files.md#the-packets)).

## The construction

A pawn in memory is three things at once: its data, which the server sent; its thinking, which decides what it does next; and its talk, which chooses what it says. The diagram shows which objects hold each and which files they read. A filled diamond is ownership (an array member or an embedded member), the plain arrow a pointer, the dotted arrow a lookup; the members named are DWARF's.

```mermaid
--8<-- "diagrams/feature-pawn-classes.mmd"
```

- **`sAIPawnSys`** (`DD_ONLINE/prog/sAIPawnSys.h`), the singleton of the pawns' shared tables: the orders (`mpAIPawnOrderRes : rAIPawnOrder*`), the skill parameters (`mpAIPawnSkillParamTbl`), a parameter table (`mpAIPawnParam : rFreeF32Tbl*`), and the order in flight (`mReqPawnOrder`, `mpPawnOrderTarget`, `mNetMsgPawnPartyIndex`, `mNetMsgPawnOrder`).
- **`sAIPawnTalkMgr`**, the talk: one `cAIPawnTalkInfo` per pawn in the party (`mTalkInfoStack[16]`), the word and motion tables (`mpAIPawnTalkWordTbl : rAIPawnAutoWordTbl*`, `mpAIPawnTalkMotionTbl : rAIPawnAutoMotionTbl*`), the queued requests (`mReqMsgNoStack`, `mReqPartyIndexStack`) and the talk waiting to be said (`mActiveNode`).
- **`cAIPawnTalkInfo`**, one speaking pawn: its party slot and stage (`mPawnMemberIndex`, `mPawnStageNo`), its personality, voice type and sex (`mPawnPersonality`, `mPawnVoiceType`, `mPawnSex`), whether the player owns it (`mPawnMaster`), and its message data (`mTalkMsgData : cTalkMsgData`, the class NPCs speak through too) and voice (`mVoiceArc`, `mpVoiceRes`).
- **`sAIPawnNotice`**, the pawns' noticing: a stack of 256 hit nodes (`mRefNodeStack`); `updateCheckNodeNotice` is rendered.
- **`cContextInstHm`**, the context of a human in the party, a pawn among them: `mPawnType` (`PAWN_TYPE_NONE` 0, `MAIN` 1, `SUPPORT` 2), the human type (`HM_TYPE_PLAYER`, `PAWN`, `HUMAN_ENEMY`), `mPawnId`, `mCharId`, `mMemberIndex`, its automatic motion (`mPawnAutoMotion`), whom it talks to (`mPawnTalkCharId`) and the talk situations already used (`mPawnTalkSituationFlag`, 46 bits), with getters for its personality and talk level.
- **`cpPawnThink`**, the pawn's thinking, a component of the pawn's unit: its targets (`mPartyList`, `mEnemyList`, `mOmList`), its action table (`mActInterTable : rPawnAIAction[]`) and current action interface (`mActInter : cPawnActInterface`), the switches (`mAIPawnActNoSwitchArray : rAIPawnActNoSwitch[]`), the orders it received (`mAIPawnOrderArray`, `mpAIPawnOrderTarget`), its talk resources (`mpMsgGmd`, `mpMsgMss`, `mpVoiceRes`) and the timers of the talk situations. The action interfaces (`cPawnActInter*`, a family of classes each with its option flags) are the moves it can make.
- **`cpAIPawnEmChecker`**, the reading of an enemy: `mpEmParam : rAIPawnEmParam*`, the enemy's `.pep`, loaded under the resource name `RES_ID_AIPAWNEM_PARAM` (the ELF's strings).
- **`cNetGameServer`**, the network side: the lists of my pawns, registered pawns, rented pawns and lost pawns (`mMyPawnList`, `mRegisterdPawnList`, `mRentedPawnList`, `mLostPawnList`) and two `cCharacterData::stPawnData`, my pawn's and a received one (`mpMyPawnData`, `mRecvPawnData`). Its pawn methods have 179 with code, 138 of them rendered (`getMyPawnList`, `joinPartyMyPawn`, `sendPawnDeadNotice`, the `Send_C2S_*` requests); of its 128 pawn `OnPacket_*` handlers, 12 are rendered.
- **`stPawnData`**, what the client holds of one pawn: `mLv`, `mStatus`, `mCurrentJob`, `mJobInfo[10]`, `mEquipData`, its skills and abilities, its craft rank and counts (`mAdventureCount`, `mCraftCount`), its looks (`mCharacterEdit`), `mAutoMotion`, its owner (`mOwnerInfo`), `mComment`, `mRentalCost`, `mLikability` and `mShareRange`. The packets' `CDataPawnInfo` (`Protocol/PacketData/Pawn.h`, one of its 21 CData classes) carries the same: `m_EditInfo`, `m_ucState`, HP and stamina, the job and equipment lists, the craft data, the reactions, the adventure and craft counts, the skills and abilities, `m_ucPawnType`, `m_ucShareRange` and `m_unLikability`.

There is no member for a pawn's *inclination*: the nearest DWARF has is the personality (`cAIPawnTalkInfo::mPawnPersonality`, 1 to 8; `CDataPartnerPawnData::m_ucPersonality`), which chooses what a pawn says, and the partner pawn's likability (`m_unLikability`).

## How a pawn joins and acts

This section follows a pawn from the server listing it to the pawn speaking in a fight. In the diagram, boxes are the client's states, the external ones the packets and the party.

```mermaid
--8<-- "diagrams/feature-pawn-life.mmd"
```

The order of the steps is *inferred* from the packets, the members and the rendered bodies, since the drivers are stubs:

1. **The lists.** The server sends the player's pawns (`S2C_GET_MYPAWN_LIST_RES`, one `CDataPawnList` each and the partner pawn's `CPartnerPawnData`) and, on request, the pawns to hire: registered, official, stray, legend and free (`CDataRegisterdPawnList`). `cNetGameServer` keeps them (`getMyPawnList` is rendered).
2. **Hiring.** `C2S_RENT_REGISTERED_PAWN_REQ` hires one; `S2C_RENT_REGISTERED_PAWN_RES` answers with the rim left (`m_unTotalRim`), and the pawn joins `mRentedPawnList`.
3. **Joining.** `C2S_JOIN_PARTY_MYPAWN_REQ` or `..._RENTED_PAWN_REQ` puts the pawn in the party; every member then gets `S2C_JOIN_PARTY_PAWN_NOTICE` (`m_PartyMember : CPartyMember`) and the pawn's data (`S2C_GET_PARTY_PAWN_DATA_RES`, a `CPawnInfo`), which becomes a `cContextInstHm` with `mPawnType` `MAIN` (the player's own) or `SUPPORT` (a hired one).
4. **Thinking.** Each frame `cpPawnThink` picks targets, chooses an action interface from `pwact_tbl.paa` under the switches of `pw_act_sw_NN.pas`, and reads the enemy's `.pep` for where to strike and with what (`cpAIPawnEmChecker::mpEmParam`).
5. **Orders.** The player's order (`sAIPawnSys::reqPawnOrder`) is looked up by its id in `pw_odr.pao` and sent with `sGame::sendPawnOrder`, carrying the player's character id in `mNetMsgPawnPartyIndex`; the next order waits 60 (`mNetMsgNgTimer`) (IDA's decompilation of `sendPawnOrder`; the reconstruction's body is a stub).
6. **Talk.** `sAIPawnTalkMgr::lotAIPawnTalkWord` picks one of the nodes `searchAIPawnTalkWordNode` finds for the situation (`talk_w.paw`), and `updateSendPawnTalk` sends the player's own pawns' lines to the party through `sChat::sendPawnMessage(pawnIndex, msgNo)` (IDA's decompilation). A member receiving it runs `receivePawnTalk`, which finds the speaking pawn (`findPawnTalkInfo(idx, msgNo != 25)`) and says the line (`reqPawnTalkCore`) (a rendered body): a pawn's words are chosen once, by its owner's client, and shown on every client.
7. **Lost, returned.** A pawn down too long is reported (`C2S_PAWN_LOST_REQ`, `sendPawnDeadNotice` is rendered); `S2C_PAWN_LOST_NOTICE` marks it (`m_bIsLost`) and the revive answers bring it back. A hired pawn goes home with `S2C_RETURN_RENTED_PAWN_RES`, and its owner learns of its adventures (`S2C_UPDATE_RENTAL_PAWN_ADVENTURE_COUNT_NOTICE`, `m_ucAdventureCount`).

## The resources

The pawn system reads mostly tables of thinking and talk, and a few files per enemy that tell a pawn how to fight it. The table gives every pawn file with its path ([the full table, with archives and counts](../../reference/pawns/files.md)):

| Class | Files | Path in the archive | Who loads it |
| --- | --- | --- | --- |
| [rAIPawnEmParam](../../reference/resource-classes/ai-and-fsm/rAIPawnEmParam.md) | 357 | `obj\em\em<6>\params\em<6>.pep`, the default `pw\pw_emprm_def.pep` | `cpAIPawnEmChecker::mpEmParam` (`RES_ID_AIPAWNEM_PARAM`) |
| [rPawnAIAction](../../reference/resource-classes/ai-and-fsm/rPawnAIAction.md) | 1 | `pw\pwact_tbl.paa` (`pawn.arc`) | `cpPawnThink::mActInterTable` |
| [rAIPawnActNoSwitch](../../reference/resource-classes/ai-and-fsm/rAIPawnActNoSwitch.md) | 11 | `pw\pw_act_sw_<2>.pas` (`pawn.arc`) | `cpPawnThink::mAIPawnActNoSwitchArray` |
| [rAIPawnOrder](../../reference/resource-classes/ai-and-fsm/rAIPawnOrder.md) | 1 | `pw\pw_odr.pao` | `sAIPawnSys::mpAIPawnOrderRes` |
| [rAIPawnSkillParamTbl](../../reference/resource-classes/ai-and-fsm/rAIPawnSkillParamTbl.md) | 1 | `pw\pw_skl_prm.aps` | `sAIPawnSys::mpAIPawnSkillParamTbl` |
| [rAIPawnAutoWordTbl](../../reference/resource-classes/ai-and-fsm/rAIPawnAutoWordTbl.md) | 1 | `pw\talk_w.paw` | `sAIPawnTalkMgr::mpAIPawnTalkWordTbl` |
| [rAIPawnAutoMotionTbl](../../reference/resource-classes/ai-and-fsm/rAIPawnAutoMotionTbl.md) | 1 | `pw\talk_m.pam` | `sAIPawnTalkMgr::mpAIPawnTalkMotionTbl` |
| [rDmJobPawnAdjParam](../../reference/resource-classes/game-data-tables/rDmJobPawnAdjParam.md), [rDmLvPawnAdjParam](../../reference/resource-classes/game-data-tables/rDmLvPawnAdjParam.md) | 1 each | `obj\pl\pl000000\param\etc\dmJobPawnAdj.dja_pawn`, `dmLvPawnAdj.cdl_pawn` | the damage adjustment for pawns *(inferred from the names)* |
| [rPartnerPawnTalk](../../reference/resource-classes/game-data-other/rPartnerPawnTalk.md), [rPartnerReactParam](../../reference/resource-classes/game-data-tables/rPartnerReactParam.md) | 1 each | `etc\npc\PartnerPawnTalk.ppt`, `partnerReact.ppr` (`MyRoom.arc`) | the partner pawn in the player's room *(inferred from the archive)* |
| [rPawnQuestTalk](../../reference/resource-classes/game-data-other/rPawnQuestTalk.md) | 58 | `quest\<8>\q<8>.pqt`, `etc\npc\PawnQuestTalk.pqt` | the pawn quests ([Quests](quests.md#the-resources)) |
| [rMsgSet](../../reference/resource-classes/gui-and-text/rMsgSet.md), [rGUIMessage](../../reference/resource-classes/gui-and-text/rGUIMessage.md) | 2,290 conversations | 9 of rMsgSet's 15 path patterns: `ui\00_message\pw\pwtlk<2>`, `...\pawn\talk\common\persona<2>`, `...\pawn\talk\stage\feature<4>\persona<2>`, `...\pawn\p<4>`, ... | `cAIPawnTalkInfo::loadPawnTalkMsgData`, `sNpcManager::initPawnTalkMsgDataCore`, `sTalkManager::createPawnTalkArcTag` ([the pawns' conversations](../../reference/pawns/files.md#the-pawns-conversations)) |

`cAIPawnTalkInfo::loadPawnTalkMsgData` switches on the pawn's personality, 1 to 8, and loads `RES_ID_TALK0<n>_GMD` and `RES_ID_TALK0<n>_MSS` from the tag `pawn_sys` (a rendered body); the eight `pwtlkNN.mss` of `game_common` are those files *(the tag-to-archive match is inferred)*. The stray pawns speak from `npc_common`'s `pNNNN` (`RES_ID_NORA_PAWN_TALK_GMD_%02d`, `sNpcManager::initPawnTalkMsgDataCore`, IDA's decompilation).

## Naming

| Pattern | Holds | Evidence |
| --- | --- | --- |
| `em<6>.pep` in `EM\EM<6>.arc` | the enemy's number; 212 archives carry their own number's file, 144 another's | the archive listings |
| `pwtlk<2>`, `persona<2>`, `p<4>`, `ppm<3>`, `ppo<3>` | the personality, `01` to `08` | `loadPawnTalkMsgData`'s switch over 1 to 8; `initPawnTalkMsgDataCore(pTalkData, Personality)` |
| `pt_common_persona%02d`, `pt_feature%04d_persona%02d` | a talk archive: common, or per feature (area, `1001`, ...) and personality | `sTalkManager::createPawnTalkArcTag(type, personality)`: type 0 common, 1 feature `1001`, 2 the current area (`sGame::getArea`) (IDA's decompilation) |
| `pawn_talk_st<4>_<2>`, `pawn_talk_area_<3>_<2>`, `pawn_talk_cmn_<2>` | a stage's or an area's talk by suffix `01` to `08` | no string of the PS4 ELF names them *(the PC build's, inferred)* |

## Types and categories

The enums are DWARF's ([all 28, with their values and the code that names each](../../reference/pawns/enums.md)). Most are the GUI's (the pawn list `uGUIPopPawnList`, the pawn points `uGUIPopPawnPoint`, the review `uGUIPawnReview`: their controls, buttons and input events) and the action interfaces' (`ACTINTER_CODERET` `END`, `BREAK`, `CONTINUE`, which 34, 4 and 2 rendered `initInter` and `updateInter` bodies return; each interface's `OPT_FLAG`; `cpPawnThink`'s request priorities `REQ_ACTINTER_PRIO_*`). The kinds that matter to the feature are anonymous enums: `cContextInstHm`'s `PAWN_TYPE_NONE`, `MAIN`, `SUPPORT` and `HM_TYPE_PLAYER`, `PAWN`, `HUMAN_ENEMY`, and the pawn quests' `cPawnQuestManager` `TYPE_BATTLE`, `DELIVER`, `PHOTO`.

The values the pawn files hold have no DWARF enum: the word situations of `talk_w.paw` (106 rows; the extractor names 43 families: greeting, quest success, level up, finding an enemy, pinch, rescue, order consent and refusal, ...), the order types and categories of `pw_odr.pao` (36 `NORMAL`, 5 `TARGET`, 1 `RELEASE`, 1 `NONE`; five categories) and the action groups of a `.pep` (`AIPAWN_ACT_GROUP_ATK_SLASH`, `_BLOW`, `_FIRE`, ...). Their names are ddon-extractor's, *inferred* for the numbers ([inside the tables](../../reference/pawns/files.md#inside-the-tables)).

## Client side and server side

Putting the pieces together, each side decides its own part of a pawn, as far as the evidence reaches:

- **The client decides** how a pawn moves and fights (its action table and switches, the enemy's weak points from its `.pep`), which order it obeys (the order table), and what it says and when (the situation table and its personality's messages). The owner's client chooses its pawn's lines and sends them to the party; the others only show them.
- **The server decides** which pawns a player owns and can hire, everything a pawn is (its `CDataPawnInfo`: level, jobs, equipment, skills, abilities, looks, owner, share range, likability), the hire and its price, whether a pawn is lost and how it is revived, which pawn talk is unlocked (`CDataUnlockPawnTalk`), the expeditions' rewards and the partner pawn's likability and presents. Its code is not in the ELF; the client only answers its packets.
- **Where the evidence stops:** of the 123 S2C names, 26 are only mentioned in the exported headers (a handler, a forward declaration) and not defined, since the export reaches 86 of DWARF's 528 C2S classes and part of the S2C ones ([Network](../architecture/network.md)); and the order's transport to the party (`sGame::sendPawnOrder`) is not read here.

## Two pawn files, file by file

Two files make the rest concrete, each showing what a pawn knows from its tables.

### An enemy as a pawn reads it: `em010100.pep`

`EM\EM010100.arc` carries `obj\em\em010100\params\em010100.pep` ([rAIPawnEmParam](../../reference/resource-classes/ai-and-fsm/rAIPawnEmParam.md), 364 bytes), and so do 14 other enemy archives (`EM010103` to `EM010105`, `EM011150`, `EM085010` to `EM085019`): those enemies, a Sling Goblin, a Goblin Leader, a Goblin Bomber and Goblin Fighters by their groups' names ([enemy names](../../reference/names/enemies.md)), are read as this Goblin *(inferred from the shared path)*. The file gives a distance of 450 and a range of 50, and four nodes, one per part to strike:

| Node | Added priority | Weak to (`WeakAttrFlag`, the extractor's names) | Target position flag |
| --- | --- | --- | --- |
| 0 | 4 | shot and fire (`AIPAWN_ACT_GROUP_ATK_SHOT`, `_FIRE`, bits 96) | 2 |
| 1 | 3 | none | 2 |
| 2 | 3 | fire (64) | 0 |
| 3 | 2 | slash (8) | 0 |

None has a special status (`SP_STATE_NONE`). A pawn fighting this enemy reads it through `cpAIPawnEmChecker::mpEmParam`; that the added priority ranks the nodes when the pawn picks one is *inferred* from the field names.

### What a personality-01 pawn says

- **The situation:** `talk_w.paw` row 1, `AIPAWN_AUTOWORD_SITUATION_GREET_00`, common situation 1, motion `AIPAWN_AUTOMOT_TYPE_GREET`, gives message and sound number 1 to all eight personalities (element 0 unused); 105 of the 106 rows give one number to every personality.
- **The words:** the personality picks the file. `pwtlk01.mss` (103 groups, 103 messages) opens with "Nice to meet you!" and "Let's go together!"; `pwtlk02.mss`, the same 103 groups, with "お役に立てるかどうか――" ("whether I can be of use"). Which group a message number selects is not read here.
- **The common and stage talk:** `pw_talk\pt_common_persona01.arc` holds `persona01.mss`, 10 groups (11 messages), the words of a personality-01 pawn anywhere; `pt_feature1001_persona01.arc` holds 5 groups for feature `1001` ("やはり、人の暮らす場所は落ち着きます", "a place where people live calms me after all").
- **In memory:** the pawn's `cAIPawnTalkInfo` holds `mPawnPersonality` 1 and the loaded `cTalkMsgData`; its owner's client picks the line and sends it with `sChat::sendPawnMessage`.

## Sources and method

- The classes, members, enums and parameter names: the exported headers, `recompilation/src/DD_ONLINE/prog/` (`sAIPawnSys.h`, `sAIPawnTalkMgr.h`, `sAIPawnNotice.h`, `cpPawnThink.h`, `cContextInstance.h`, `cNetGameServer.h`, `cCharacterData.h`, `Protocol/PacketData/Pawn.h`, `Protocol/UserSession/S2C.h` and `C2S.h`).
- The bodies and their counts: the reconstruction the [Home](../../index.md) page names.
- The files: every archive listing of the PC client's dump (build 02030004) and ddon-extractor's JSON, the packets. The extractor names the table values its own way; this page gives DWARF's names where both exist.
- Corroboration only: IDA's decompilation of the PS4 ELF (`sendPawnOrder`, `updateSendPawnTalk`, `lotAIPawnTalkWord`, `createPawnTalkArcTag`, `initPawnTalkMsgDataCore`) and the ELF's strings (`RES_ID_AIPAWNEM_PARAM`; no `pawn_talk`).
