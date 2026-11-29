# NPCs and dialogue

The game's people, from the shopkeepers to the [quest](../../reference/glossary.md#quest) givers, are built and voiced by the client alone: no [packet](../../reference/glossary.md#packet) names an NPC. Each NPC is a number that recurs across the files, in a ledger, in its conversations and in its voice. This page explains how an NPC and a conversation are held in memory, how a talk advances from the player's touch to the NPC's line or menu, the files it reads, what the NPC number means and where it recurs, and why the server never needs to know. It assumes the [game logic](../architecture/game-logic.md) and the [network layers](../architecture/network/index.md).

!!! warning "Partial"
    The classes, members, enums and parameter names come from the [ELF](../../reference/glossary.md#elf)'s debug information ([DWARF](../../reference/glossary.md#dwarf)), so they are facts. The NPC and talk units (every class whose unit names `Npc`, `NPC` or `Talk`, the [pawn](../../reference/glossary.md#pawn), room and quest units aside) hold 586 methods with code in 31 classes: 424 have a [*rendered*](../../reference/glossary.md#rendered-body) body (code the reconstruction recovered) and 162 are [*stubs*](../../reference/glossary.md#stub) (a body not recovered). The drivers are stubs: `sNpcManager::move`, `createUnit`, `applyNpcInfo`, `getNpcName` and `isEnableFunction`; `sTalkManager::moveNormalMsg` and `callFSMEventMsg`; `nTalk::getNextState`, `funcId2TalkState` and `talkState2FuncId`; `cpTalk::move`, `finishTalk` and `getSituationTalkIdx`; `cTalkMsgData::setDispGrpNoFromGrpType`. Rendered are `sTalkManager::move` and `setNpcWindowText`, `sNpcManager::createNpcLedgerList`, `getMeetingPlace` and `isHaveFunction`, `cTalkMsgData::isExistGrpType` and `getTalkNpcId`. Where this page tells what a driver does, it cites [IDA](../../reference/glossary.md#ida)'s decompilation of the ELF (corroboration only, never a fact on its own), and says so. The ELF holds the client only: no line of server code is in it.

## At a glance

| | Client side (files and memory) | Server side (packets) |
| --- | --- | --- |
| Who the NPCs are: name, title, sex, job, voice, unit type | the ledger `npc.nll` (`rNpcLedgerList`), its name packages (`mpNpcNameMsg`, `mpNpcClassNameMsg`) | none |
| What an NPC offers: shops, inn, job master, crafts, [clan](../../reference/glossary.md#clan) services | the ledger's institutions (`cItem::mInstitutionList`) and their open conditions | none by NPC; each function's own packets (the shop's, the inn's, ...) |
| Whether a function is open | the open conditions (a quest flag on or off) | the quest flags, the cycle contents' period, the clan's state, sent by other features |
| What an NPC says | the base talk `nNNNN.mss` and `.gmd`, the quest and event conversations | none |
| Which line fits the story so far | the situation control `nNNNN.smc` (`rSituationMsgCtrl`) | the cleared main quests (`sQuestManagerExt::mClearedMainQuestList`, from the quest packets) |
| Where an NPC stands | a quest's [`rQuestList`](../../reference/resource-classes/game-data-other/rQuestList.md) set, a [stage](../../reference/glossary.md#stage)'s layout, an event; `NpcMeetingPlace.nmp` for 13 | which layout flags are on (the quest packets) |
| How an NPC looks and moves | `nNNNN_NN.ned` (`rNpcEditData`), `NPCMotSet.nms`, `npccustom.ncs` | none |

So everything about an NPC is the client's: its identity, its services, its words and when it says them. The server never names an NPC: no packet name in the exported headers contains `NPC` (a case-blind search for `S2C_` or `C2S_` names with `NPC` finds none), and an NPC's number reaches the server only inside other features' requests (a quest's `checkTalkNpc` progress, a shop's purchase).

## The construction

An NPC and its talk are held apart: one set of objects places and moves the NPC, another runs its conversation. The diagram shows both and the files they read. A filled diamond is ownership (an array member or an embedded member), the plain arrow a pointer, the dotted arrow a lookup by number; the members named are DWARF's.

```mermaid
--8<-- "diagrams/feature-npc-classes.mmd"
```

Every fact about an NPC is reached through its number, and the facts are kept in one singleton, **`sNpcManager`** ([`DD_ONLINE/prog/sNpcManager.h`](/recompilation/src/DD_ONLINE/prog/sNpcManager.h)). Its centre is the ledger, the list of every NPC (`mpLedgerList : rNpcLedgerList*`), with the names and titles that go with it (`mpNpcNameMsg`, `mpNpcClassNameMsg : rGUIMessage*`). Around it sit smaller tables, each answering one question about an NPC: its motions (`mpNPCMotionSet`), its custom skills and constant items (`mpNpcCustomSkill`, `mpNpcConstItem`), where it can be met (`mpNpcMeetingPlace`), its job (`mpNpcIsUseJobParamEx`), whether it is left out on the PS3 (`mpNpcIsNoSetPS3`, *[inferred](../../reference/glossary.md#inferred) from the name*), and its motions in the player's room (`mpNPCMotMyRoom`, `mpNPCEmoMyRoom`). The manager also holds the talk of the stray pawns (`mPawnTalkData : cTalkMsgData[9]`). The ledger and the names are loaded together by `createNpcLedgerList`, a rendered body, which reads `RES_ID_NPC_NLL`, `RES_ID_NPC_NAME_GMD` and `RES_ID_NPC_CLASS_NAME_GMD` from the tag `npc_common`. After that, every query takes the NPC number: `getNpcName(u32 NpcId)`, `getNpcVoiceType`, `isHaveFunction(NpcId, FunctionId)`, `getMeetingPlace(NpcId)`.

The ledger is three levels deep, and the levels explain what an NPC can do. **`rNpcLedgerList`** holds one **`cItem`** per NPC: its number, its name and title (`mNpcId`, `mNameId`, `mClassNameId`), and its sex, job, voice and unit type (`mSex`, `mJobId`, `mVoiceType`, `mUnitType`). Each item lists the functions the NPC offers, such as a shop, as **`cInstitution`** records (`mInstitutionId`, the function id, and `mInstitutionParam`). A function may be closed until something happens, and each **`cInstitutionOpenData`** (`mType`, `mFlagNo`) is one condition that opens it.

Placing and moving an NPC is its unit's work, **`uNpc`**, and what it says is the work of the unit's talk component, **`cpTalk`**. Together they hold the NPC's number (`mNpcId : s32`), the function in progress (`mFunction`) and its status, and everything a conversation needs: the message data (`mTalkMsgData : cTalkMsgData`), the situation control that picks a conversation by the quests (`mpSituation : rSituationMsgCtrl*`), the voice (`mpVoice : rSoundStreamRequest*`) and the quest that placed the NPC (`mOwnerUnitQuestId`).

The words themselves are loaded per speaker into a **`cTalkMsgData`**: the message package (`mpMsgData : rGUIMessage*`), the conversation (`mpMsgSetData : rMsgSet*`), the situations (`mpSituation`), and which group and page are on screen (`mDispGrpNo`, `mDispPageNo`). Pawns speak through the same class (`cAIPawnTalkInfo::mTalkMsgData`, [Pawns](pawns.md#the-construction)).

Two resources decide which words those are. A conversation is an **`rMsgSet`**, made of **`cMsgGroup`** records (`mGroupSerial`, `mGroupType`, `mNpcId` and the group's messages). Which group an NPC uses at a given point in the story is the **`rSituationMsgCtrl`**'s choice: each of its **`cSituationData`** records opens a window over one group, from a quest's start or end to another's (`mGroupSerial`, `mStartQuestId`, `mIsStartQuestIdStart`, `mEndQuestId`, `mIsEndQuestIdStart`).

When the player talks, **`sTalkManager`** runs the conversation. It moves through one state at a time (`mpTalkState : cTalkState*`) and keeps whom the player talks to (`mpTalkTarget`, `mTalkType`), the choices on offer (`mSelectData`, `mSelectMember`), the lines waiting to be said (`mTellQueue`) and the quest of the event in progress (`mEventQstNo`). Each **`cTalkState`** is one step of the conversation and names the next (`mNextState : nTalk::TALK_STATE`, `mRno0`, `mRno1`); the ELF's symbols show 42 subclasses, one per state.

## How a talk advances

This section follows a conversation from the player touching an NPC to the NPC's line or menu. In the diagram, boxes are the client's states; the dotted edge is the situation control's choice.

```mermaid
--8<-- "diagrams/feature-npc-talk.mmd"
```

The order of the steps is *inferred* from the states' names and IDA's decompilation of `nTalk::getNextState`, since the drivers are stubs:

1. **Placement.** A quest's `rQuestList` set, a stage's layout or an event places NPC number *n*; `sNpcManager::createUnit` and `applyNpcInfo(NpcId, pNpc, pCtrl)` build its unit from the ledger entry *(inferred from the names and parameters; both are stubs)*. Its archive `npc\n%04d` brings the base talk triple `ui\00_message\npc\base\n%04d` (`.gmd`, `.mss`, `.smc`).
2. **The start.** Touching the NPC starts the talk at `TALK_STATE_START_FLOW`. `getNextState` creates the next state's object: from the start, `GREETING`, `BASE`, `QUEST` (the quest wants this NPC: `checkTalkNpc`), `PAWN`, `PAWN_REVIVE`, `PARTNER_PAWN` or `CLAN_BASE_RELEASE` (IDA's decompilation).
3. **The menu.** `GREETING` offers what the NPC has: its ledger institutions whose open condition holds (`isEnableFunction`: a type-1 condition while the quest flag is on, another type while it is off, and further checks for the cycle contents, the area master, the job master and the clan), its quests (`QUEST_SELECT` → `QUEST`) and its cycle contents (`CYCLE_SELECT` → `CYCLE`).
4. **A function.** A chosen institution's function id becomes a talk state through `nTalk::funcId2TalkState`, a 54-pair table in the ELF ([the function table](../../reference/npcs/numbers.md#the-functions)): function 3 the general shop, 7 the inn, 17 the news paper, 39 the end quests, ... From there the function's own screens and packets take over.
5. **The base talk.** Otherwise the NPC says a line of its base conversation: `cpTalk::getSituationTalkIdx` walks the situation entries and returns the group of the first whose window holds, or −1 (IDA's decompilation): an entry with no start quest is skipped; the start holds once the start quest is cleared (`isClearedMainQuest`), or ordered when `mIsStartQuestIdStart` is set; the window closes once the end quest is cleared, or ordered when `mIsEndQuestIdStart` is set; an end quest of 0 never closes. Without a window, `cTalkMsgData::setDispGrpNoFromGrpType(GrpType, IsChkHistory, IsForceUseGrp)` picks a group of the wanted type at random, skipping those already shown when `IsChkHistory` is set (IDA's decompilation).

## The resources

An NPC's words come from message packages named after its number, and a few tables join the numbers together. The table gives every NPC and dialogue file with its path ([the conversations' 15 patterns and the counts](../../reference/npcs/numbers.md#the-conversations)):

| Class | Files | Path in the archive | Who loads it |
| --- | --- | --- | --- |
| [rNpcLedgerList](../../reference/resource-classes/game-data-other/rNpcLedgerList.md) | 1 | `etc\npc\npc.nll` (`npc\npc_common.arc`) | `sNpcManager::createNpcLedgerList`, `RES_ID_NPC_NLL` |
| [rNpcMeetingPlace](../../reference/resource-classes/game-data-tables/rNpcMeetingPlace.md) | 1 | `etc\npc\NpcMeetingPlace.nmp` (`npc_common`) | `sNpcManager::mpNpcMeetingPlace` |
| [rNPCMotionSet](../../reference/resource-classes/animation-and-motion/rNPCMotionSet.md) | 1 | `etc\npc\NPCMotSet.nms` (`game_common.arc`) | `sNpcManager::mpNPCMotionSet` |
| [rNpcCustomSkill](../../reference/resource-classes/game-data-tables/rNpcCustomSkill.md) | 1 | `obj\npc\npccustom.ncs` (`npc_common`) | `sNpcManager::mpNpcCustomSkill` |
| [rNpcIsUseJobParamEx](../../reference/resource-classes/game-data-tables/rNpcIsUseJobParamEx.md), [rNpcIsNoSetPS3](../../reference/resource-classes/game-data-tables/rNpcIsNoSetPS3.md) | 1 each | `etc\npc\NPCUseJobParam.ujp`, `NPCIsNoSetPS3.nsp` (`npc_common`) | `mpNpcIsUseJobParamEx`, `mpNpcIsNoSetPS3` |
| [rNpcEditData](../../reference/resource-classes/game-data-other/rNpcEditData.md) | 585 entries, 415 paths | `obj\np\np<6>\edit\n<4>_<2>.ned`, in the NPC's archive and the events' | the NPC's look, by number and variant (`obj\np\np400000\edit\n%04d_%02d`, the ELF's format) |
| [rMsgSet](../../reference/resource-classes/gui-and-text/rMsgSet.md) | 2,365 of 4,655 | `ui\00_message\npc\base\n<4>` (553), the quests' (1,375), the stages' and events' examine and event talk (436), the common examine (1) | `cTalkMsgData::mpMsgSetData` |
| [rGUIMessage](../../reference/resource-classes/gui-and-text/rGUIMessage.md) | 553 base packages | `ui\00_message\npc\base\n<4>.gmd`, beside each `.mss` | `cTalkMsgData::mpMsgData` |
| [rSituationMsgCtrl](../../reference/resource-classes/gui-and-text/rSituationMsgCtrl.md) | 577 | `ui\00_message\npc\base\n<4>.smc` (553), the stray and clan pawns' (24) | `cpTalk::mpSituation`, `cTalkMsgData::mpSituation` |

The other 9 of rMsgSet's 15 path patterns (2,290 files) are the pawns' ([Pawns](pawns.md#the-resources)). [`rNpcConstItem`](../../reference/resource-classes/game-data-tables/rNpcConstItem.md) is held by `sNpcManager` too (`mpNpcConstItem`); its file belongs to the items' feature.

**Where rSituationMsgCtrl belongs.** By its name it could be the tutorials'; it belongs here. 553 of its 577 files sit in an NPC's archive beside its base `.mss` and `.gmd`, with the same name `n%04d`; the classes that hold it are the NPC's talk (`cpTalk::mpSituation`, `cTalkMsgData::mpSituation`); its entries name the groups of the same NPC's conversation (3,690 of 3,691 entries); and its windows are main-quest progress, not tutorial steps (all 922 window quest ids are `0000` or `0002` main quests). The tutorial link was the windows' quest ids; the file's owner and reader is the NPC.

**Data classes.** The classes these files hold are under [Game data tables](../../reference/data-classes/game-data-tables/index.md) ([`cNpcCustomSkill`](../../reference/data-classes/game-data-tables/cNpcCustomSkill.md), [`cNpcIsNoSetPS3`](../../reference/data-classes/game-data-tables/cNpcIsNoSetPS3.md), [`cNpcIsUseJobParamEx`](../../reference/data-classes/game-data-tables/cNpcIsUseJobParamEx.md)).

## The NPC number

The NPC number is what ties an NPC's files together, so knowing where it recurs lets a reader gather everything about one NPC. An NPC is one number, `u32` in the ledger (`rNpcLedgerList::cItem::mNpcId`), a conversation group (`cMsgGroup::mNpcId`) and a voice request, `s32` in the talk component. The ledger lists 704 NPCs, numbers 0 to 9012. The number names its files in five formats from the ELF ([NPC numbers](../../reference/npcs/numbers.md)):

| Pattern | Holds | Distinct numbers |
| --- | --- | --- |
| `npc\n%04d` | the NPC's archive | 563 |
| `ui\00_message\npc\base\n%04d` | the base talk triple | 553 |
| `obj\np\np400000\edit\n%04d_%02d` | its looks, by variant | 393 |
| `event\st%04d\ev%03d\fsm\n%04d` | its script in an event | 97 |
| `quest\<8>\npc\n<4>[_st<3>]` | its script in a quest ([rAIFSM](../../reference/resource-classes/ai-and-fsm/rAIFSM.md)) | 48 |
| `%s_n%04d` | a quest's voice for it | 22 |

The number recurs, unformatted, in a quest's placements (an `rQuestList` set's `NpcId`: 137 numbers) and in its conversations (an `rMsgSet` group's `NpcId`: 292), and every one is a ledger number. So a quest names its NPCs by number twice, as a set's `NpcId` and as its FSM's file name, and the NPC's own archive supplies the rest.

The ranges of the number group NPCs by kind *(inferred from the unit types and names, the code's few range tests aside)*: `0000`-`0999` the story's people (Leo 5, Iris 6, Joseph 4), `1000`-`2999` the towns' services, `4000`-`4999` season 2's, `5000`-`5999` conversation speakers, `6000`-`6999` event stand-ins for the player, `7000`-`7999` crafts and the clan's pawns, `8000`-`8099` the stray pawns, `9000`-`9009` the rescue pawns. Two ranges the code itself tests: `isHaveFunction` gives 9000 to 9009 (and 4702) the pawn revive, function 37 (a rendered body), and `getNpcName(7100)` returns the player's partner pawn's name (IDA's decompilation) ([the ranges](../../reference/npcs/numbers.md#the-number-ranges)).

## Types and categories

The enums are DWARF's ([all 6, with their values](../../reference/npcs/enums.md)). `nTalk::TALK_STATE` carries the feature: `NONE` 0, the flow states (`START_FLOW` 1, `GREETING` 2, `BASE` 3, `QUEST_SELECT` 4, `QUEST` 5, `SPECIAL` 6, `CYCLE_SELECT` 7, `CYCLE` 8, `PAWN` 9) and from 10 one state per function (`SHOP_GENERAL` 10, `SHOP_ITEM`, `SHOP_EQUIP`, `SHOP_MATERIAL`, `INN` 14, ..., `CLAN_DUNGEON` 66). `nTalk::cSelectData::SELECT_TYPE` is the kind of choice offered (`QUEST_SELECT`, `QUEST`, `FUNCTION`, `TALK`, `YESNO`, `COMMON`) and `SELECT_ITEM_YESNO` its answer. `uGUIGaugeNpcBase::MODE` is the NPC's gauge (`CHARACTER_LIFE`, `DEFENCE`); the two `ResStatus` enums are file versions.

The ledger's values (unit type, function id, institution open type, voice type) and the conversation's group types have no DWARF enum; their names (`UNIT_TYPE_HUMAN_SP`, `FUNC_ID_NEWS_PAPER`, `INST_TYPE_OPEN`, `MSG_GROUP_TYPE_REV_FINAL`, ...) are [ddon-extractor](../../reference/glossary.md#ddon-extractor)'s, *inferred* for the numbers. The function ids are tied to DWARF's talk states by the ELF's table, which is how the reference names each function by its state.

## Client side and server side

Putting the pieces together, each side decides its own part of an NPC, as far as the evidence reaches:

- **The client decides** who every NPC is, what it offers, where it waits (the meeting places), what it says and which line fits the story: the ledger, the conversations and the situation windows are all files, and the talk's states run on the client.
- **The server decides** none of that directly. No packet the exported headers name is about an NPC, so an NPC has no server-side state of its own. The server reaches an NPC only through what other features send: the quest flags and layout flags (which open a function and place an NPC), the cleared main quests (which move the situation windows), the cycle contents' periods, the clan's state, and the packets of each function once it opens (a shop's goods, an inn's price). *Inferred from the absence:* a server only has to keep those features' state for every NPC to behave as in the client; an NPC number in a request (a quest's talk check) is the client's report, not a server fact.
- **Where the evidence stops:** the exported headers reach 86 of DWARF's 528 [C2S](../../reference/glossary.md#packet-direction) classes, so a C2S request naming an NPC could exist outside them; what `createUnit` and `applyNpcInfo` take from the ledger is in stubs.

## Two NPCs, file by file

Two NPCs make the rest concrete, each through the files its number names.

### Leo, number 5

The ledger: Leo, male, a Fighter (`JobId` 1), `UNIT_TYPE_HUMAN_SP`, voice `VOICE_TYPE_N0005` (11), no institutions. His archive `npc\n0005.arc` holds 26 entries:

| Entry | Class |
| --- | --- |
| `ui\00_message\npc\base\n0005` | rGUIMessage (3,400 bytes), rMsgSet (2,024), rSituationMsgCtrl (404) |
| `obj\np\np400000\edit\n0005_00`, `_01` | rNpcEditData (80 each); `n0005_00.edt` [rCharacterEdit](../../reference/resource-classes/game-data-other/rCharacterEdit.md) |
| `sound\se\hm\np\n0005\vo\hm_vo_n0005` | [rSoundBank](../../reference/resource-classes/sound/rSoundBank.md), [rSoundRequest](../../reference/resource-classes/sound/rSoundRequest.md), and 17 voice waves (attack, damage, breath, magic) |
| `sound\stream\note\jp\n\n0005\n0005` | [rSoundStreamRequest](../../reference/resource-classes/sound/rSoundStreamRequest.md) |

- **His talk:** 28 groups, 17 `REV_FINAL`, 10 `NONE`, 1 `NORMAL`; 28 situation entries, 17 with a window. The windows chain the main story: group 12911 ("覚者ひまなし――いつものことだ", "no rest for the Arisen, as always") holds from clearing main quest 1 to clearing quest 2, the next from 2 to 3, and so on through quest 29; five close when their end quest is only ordered (`mIsEndQuestIdStart`). Between two main quests, `getSituationTalkIdx` gives Leo one line, the story's.
- **Elsewhere:** 48 event scripts (`event\st<4>\ev<3>\fsm\n0005`) and 15 quest scripts (`quest\<8>\npc\n0005[_st<3>]`), 17 looks and 13 stream requests in the events, 8 voiced quest lines (`q<8>_n0005`); main quest 1 places him on stage 101 with `quest\00000001\npc\n0005` ([Quests](quests.md#a-main-quest-00000001-resolutions-and-omens)).

### Seneka, number 1013

The ledger: Seneka, female, a Priest (`JobId` 4), titled "Lestania News", `UNIT_TYPE_NONE`, voice `VOICE_TYPE_N1013`, with two institutions: function 17 (`TALK_STATE_NEWS_PAPER`, "Lestania News", parameter 73, open while quest flag 772 is on) and function 39 (`TALK_STATE_END_QUEST`, "Extreme Missions", parameter 1, open while flag 761 is on). `NpcMeetingPlace.nmp` places her in the White Dragon Temple (stage 200, start position 55).

- **Her archive** `npc\n1013.arc`: 17 entries, the base talk triple (605, 294 and 82 bytes), one look (`n1013_00.ned`), the voice bank with 9 waves and a stream request.
- **Her talk:** 5 groups (3 `NONE`, 1 `NORMAL`, 1 of type 61, which the extractor does not name) and 5 situation entries, none with a window: her lines do not follow the story ("魔物の出現や事件は、この頃増える一方です", "monsters and incidents keep increasing lately").
- **Elsewhere:** 2 event scripts. Talking to her opens `GREETING` with the news paper and the extreme missions once their flags are on; each function then runs on its own packets.

## Sources and method

- The classes, members, enums and parameter names: the exported headers, [`recompilation/src/DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) (`sNpcManager.h`, `rNpcLedgerList.h`, `sTalkManager.h`, `nTalk.h`, `cpTalk.h`, `cTalkMsgData.h`, `rMsgSet.h`, `rSituationMsgCtrl.h`).
- The bodies and their counts: the reconstruction the [Home](../../index.md) page names.
- The files: every file of the [PC client](../../reference/glossary.md#pc-client)'s dump (build 02030004) through ddon-extractor's JSON. The extractor names the ledger's values its own way; this page gives DWARF's names where both exist.
- Corroboration only: IDA's decompilation of the PS4 ELF (`getNextState`, `funcId2TalkState` and its table, `isEnableFunction`, `getSituationTalkIdx`, `setDispGrpNoFromGrpType`, `getNpcName`) and the ELF's strings (the path formats, the resource names).
- The packets: a search of the exported headers for `S2C_` and `C2S_` names with `NPC` (none).
