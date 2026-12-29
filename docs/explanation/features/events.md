# Events, cutscenes and the scenario

The story of Dragon's Dogma Online is told in events: cutscenes, movies and scripted scenes with NPCs, usually started by a [quest](../../reference/glossary.md#quest). Beside them, each [stage](../../reference/glossary.md#stage) has trigger areas that open doors and start scripts when a player walks in. The client plays both from its own files. This page explains the classes that hold an event while it plays and a stage's trigger areas, how an event is requested and played, the files they read, how an event is named, and which side decides what. It assumes the [game logic](../architecture/game-logic.md) and [Quests](quests.md).

!!! warning "Partial"
    Most functions of this part of the client have a [rendered body](../../reference/glossary.md#rendered-body), C++ that the reconstruction recovered, in [`recompilation/src/`](/recompilation/src/). [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives the state of each by its name and address. Without a body ([stubs](../../reference/glossary.md#stub)): `cScenario::move` and `cEndContentsManager::moveEndContentsDemo`.

    The names of classes, members, enums and parameters are facts: they come from the [ELF](../../reference/glossary.md#elf)'s debug information ([DWARF](../../reference/glossary.md#dwarf)). A statement that cites [IDA](../../reference/glossary.md#ida)'s decompilation or is marked *[inferred](../../reference/glossary.md#inferred)* was not compared with the bodies; where the two differ, a body whose state is `proven` is right.

## At a glance

| | Client side (files) | Server side ([packets](../../reference/glossary.md#packet)) |
| --- | --- | --- |
| Which events exist, their type, stage and files | `event_list.evp` (rEventParam), 235 entries | |
| What an event plays: timeline, camera, NPC scripts, voice, words | the event's archive `event/st<4>/st<4>ev<3>.arc` | |
| When an event plays | the quest's result command `resultEventExec`, an NPC's FSM order, the stage's own start | the quest's process states carry the command ([Quests](quests.md#how-a-quest-advances)) |
| Playing together in a party | | the ready and finish bits, through the game server's sync notices (`sNetworkExt::setNotifySync`) |
| Doors and trigger areas of a stage | `scr\st<4>\etc\st<4>_door.sce`, `_fsm.sce` (rScenario) | |
| The prologue's fixed character | `game_common/param/prologue_status.phs` (rPrologueHmStatus) | |

So events are the client's: the list, the files and the playing are all in the dump and the ELF. The server decides *when*, by the quest commands it sends; and in a party the members wait for each other through the server.

## The construction

An event and a stage's trigger areas are held by separate objects, though both are started by what the player does. The diagram shows both. A filled diamond is ownership, the plain arrow a pointer, the empty triangle inheritance; the members named are DWARF's.

```mermaid
--8<-- "diagrams/feature-events-classes.mmd"
```

**Events.** One singleton plays every event, **`sEventManager : cSystem`** ([`DD_ONLINE/prog/sEventManager.h`](/recompilation/src/DD_ONLINE/prog/sEventManager.h)). It is a state machine: its state is `mRno0`, one byte of `mRno`, and its steps are the values of an unnamed enum, each with its own `move_r0_*` function. Read in order, the steps tell an event's life: `R0_IDLE` 0, `R0_INIT` 1, `R0_SYNC` 2, `R0_PLAY` 3, `R0_CANCEL` 4, `R0_FINAL` 5, then the script events' `R0_INIT_FSM` 6 and `R0_PLAY_FSM` 7, and `R0_JUMP` 8 and `R0_WAIT_JUMP_STAGE` 9 *(the jump to another stage: [inferred](../../reference/glossary.md#inferred) from the names)*.

The manager's members follow from what an event needs. It holds the list of every event (`mprEventParam : rEventParam*`), the event playing (`mEventNo`, `mpParam : cEventParam*`) and the one requested next (`mReqEventNo`, `mReqEventParam : nStage::stEventParam`, `mReserveEventParam`). An event is played by timelines, so it keeps three schedulers: the main one (`mpScheduler`), the light's (`mpSchdlLight`) and the FSM event's (`mpSchdlFSM`), with three sub-schedulers. A movie has its own members (`mpuMovie`, `mMovieTime`, `mMovieSyncTimer`). An event in a party is the party's, and the manager keeps the party's bits for it (`mReadyBit`, `mCancelBit`, `mFinishBit`, `mIsSendBit`). The rest is the event's cast and scenery: the effects and objects it names (`mEvtEPV[32]`, `mEvtEPVOM[16]`), the characters (`mCastTbl[16]`, `mpContext[8]`, `mFsmNpcList`), and the skip button (`mpGUIEventSkip : uGUIEventSkip*`).

The list is **`rEventParam : rTbl2<cEventParam>`**, and each **`cEventParam`** is one event. Its kind is `mType : EVENT_TYPE`: a cut-in (`TYPE_CUTIN` 0), a movie (`TYPE_MOVIE` 1) or an FSM event (`TYPE_FSM` 2). Its name is its stage and number (`mStage`, `mEvNo`), and the path of its scheduler is `mFname`. Beyond that it says how the event fits into the game around it: its flags (`mFlag : EVENT_FLAG` bits), its quest (`mQuestId`), how it treats the light (`mLightCtrl : LIGHT_CTRL_TYPE`), how it fades in and out (`mStartFadeType`, `mEndFadeType`), the sound mixer before and after (`mSubMixerBefore`, `mSubMixerAfter`), and the stage objects it hides or updates (`mOmList : cOmList[]`, each with `mOmId`, `mCtrlType : OM_CTRL_TYPE`, `mGroupNo`, `mSetId`), with `mOmAQCScale`. `sEventManager::loadCmnResource` loads the list once, as `event\event_list`, together with the event vibrations `RES_ID_EVENT_VIB` from `game_common`; its body is rendered and proven equivalent to the ELF's code.

**The event id is the entry's index** in that list. `getEventID(stage, no)` walks the list and returns the index of the entry whose `mStage` and `mEvNo` match, or -1; `getEventStage(eventID, stage&, no&)` and `getEventParam(event_id)` go the other way. All three are rendered bodies.

The timeline itself is played by **`uScheduler`**, which runs an [rScheduler](../../reference/resource-classes/event-and-camera/rScheduler.md). Its `loadResource` loads the event's `mFname` as the main timeline and, for every type but the movie, a light scheduler as well (below). Not every scheduler is an event's: the stages' own belong to the world ([Weather and time](weather.md)), and the 538 under `event/` are the events'.

**Trigger areas.** A door or a script on a stage starts from a trigger area, and those areas are **`sScenario : cSystem`**'s. It sorts them into nine lists, one per priority (`mArray[9]`, one per `SCENARIO_PRIO_ENUM`, from `SCENARIO_PRIO_00_MAX` 0 to `SCENARIO_PRIO_08_MIN` 8, with `SCENARIO_PRIO_NUM` 9), and keeps one access list per kind of task (`mAccessList[4] : SCE_AH_LIST*`, one per `SCENARIO_TASK_ENUM`: `SCE` 0, `DOOR` 1, `FSM` 2, `CUSTOM` 3), each with the file it came from (`mFileName`).

Each area is a **`cScenario : MtObject`**. Its parameters say what kind of task it is and when it fires (`mpParam : cScenarioParam*`: `mTaskType`, `mBootType`, `mCheckType`, `mPriority`, `mStatus`, `mDetectAttr`), and its shape is `mpArea : cAreaHit*`. What it does is three actions, an initial, a main and an end one (`mpActionInit`, `mpActionMain` returning `SCENARIO_ACTION_RETURN`, `mpActionEnd`), given an argument by kind (`mpArg : cScenarioArg*`). A door's argument is `cScenarioArg_AreaJump`, the stage and position it leads to (`mStageNo`, `mPosNo`); a script's is `cScenarioArg_BootFSM` (`mFSMList`, `mTouchType`).

The areas come from files: an [rScenario](../../reference/resource-classes/event-and-camera/rScenario.md) (`.sce`) holds `cScenarioData` records (`mpParam`, `mpShape : AreaHitShape*`, `mpArg`, `mIndex`), and `sScenario::addData` copies each into a `cScenario`.

## How an event plays

This section follows an event from the quest command that asks for it to the end of the cutscene. In the diagram, boxes are the client's states; the data boxes the files.

```mermaid
--8<-- "diagrams/feature-events-play.mmd"
```

1. **A request.** Eight callers ask `sEventManager::requestEvent(stageNo, evNo, startStage, startPosNo)` (IDA's cross references): the quest result `cQuestTask::cQuestProcess::resultEventExec(stageNo, eventNo, jumpStageNo, jumpStartPosNo)`, three FSM orders (`cFSMOrder::stateCallFsmEv`, `stateCallSchdlEv`, `stateUpdateCallSchdlEv`), the cycle contents' and end contents' demos (`cCycleQuestManagerBase::routineDemo`, `cEndContentsManager::moveEndContentsDemo`), `aStage::move_init` and `reserveEventExec`. `resultEventExec` asks only when the event is a movie or the player stands on its stage, and then marks the quest task as playing an event (`cQuestTask::setPlaysEvent(true)`); `resultEventExecCont` also sets `mIsContinuation` (IDA's decompilation).
2. **The entry.** `requestEvent` finds the entry by stage and number, as `getEventID` does, and fills `mReqEventParam`: the id, the type, the start stage and position, the fades. While a stage jump is pending (`aStage::isRequestJump`) it reserves the event for after the jump (`reserveEvent`). A movie goes to `R0_JUMP` unless the player is on stage 150; another type goes to `aStage::requestEventPlay` and interrupts any conversation (`sTalkManager::forceInterrupt`) (IDA's decompilation).
3. **The start.** `reqPlay(no)` sets the step from the type: a movie to `R0_INIT` at any time, a cut-in to `R0_INIT` and an FSM event to `R0_INIT_FSM` only from `R0_IDLE` (a rendered body).
4. **The files.** `loadResource` loads the scheduler `mFname` and, unless the event is a movie, `mFname` + `_light%d`: light 1 for the hours 4 to 6 (and off a stage, or with `FLAG_LIGHT1`), 2 for 7 to 16, 3 for 17 to 19, 4 for the night, from `sWeatherManager::getWeatherTimeHour` (IDA's decompilation; DWARF's locals: `filepath[1024]`, `light_no`, `mode`, `pScheduler`, `hour`). 121 event schedulers are such light files. An FSM event loads through `loadResourceFSM` (locals `filepath`, `pStqr : rSoundStreamRequest*`, two `pScheduler`s), and the ELF formats its paths: `event\st%04d\ev%03d\sdl\st%04dev%03d_day`, `_night`, `_fsm%02d`, and the NPCs' scripts `event\st%04d\ev%03d\fsm\n%04d`.
5. **The party waits.** `setSyncReadyEvent` sends the member's ready bit (`sNetworkExt::setNotifySync(mReadyBit, getSelfMemberIndex())`) and sets `mIsSendBit` unless the event has `FLAG_NO_PARTY` (a rendered body); `isSyncEventAll(SYNC_FLAG_READY)` waits for every member (`SYNC_FLAG_READY`, `CANCEL`, `FINISH`). The step that waits is `move_r0_sync`. It first waits until the movie, if there is one, and all the models are ready; a movie that stays empty for 3 seconds ends the event. It then waits up to 15 seconds for the event's sound stream and sends the ready bit. When every member's bit is set, it fades in and starts the scheduler.
6. **Playing and its end.** The event plays in `R0_PLAY` or `R0_PLAY_FSM`; `uGUIEventSkip` offers the skip (`SKIP_MODE`: `EVENT_SKIP_MODE`, `GENERAL_SKIP_MODE`), and `checkCancelButton` raises the cancel bit. `R0_FINAL` sends the finish bit (`setSyncFinishEvent`, inlined in `move_r0_final`). The quest's check `checkEventEnd(stageNo, eventNo)` waits for it (its locals `isPrologue`, `isPlayEnd`). `move_r0_play` ends at the event's last frame or with its movie and fades out; a skip goes through `R0_CANCEL`, which fades out and pauses the schedulers. Both lead to `R0_FINAL`, which ends the event's units and goes back to `R0_IDLE`.

## The resources

Each event has an archive of its own, and the trigger areas sit in the stage's files. The table gives every class an event or a trigger area reads ([all paths, with their counts](../../reference/events/files.md)):

| Class | Files | Path | Who loads it |
| --- | --- | --- | --- |
| [rEventParam](../../reference/resource-classes/event-and-camera/rEventParam.md) | 1 | `base/event/event_list.evp` | `sEventManager::loadCmnResource` (`event\event_list`) |
| [rScheduler](../../reference/resource-classes/event-and-camera/rScheduler.md) | 538 under `event/` of 2,476 | `event\st<4>\ev<3>\st<4>ev<3>.sdl` (49), `_light<1>.sdl` (121), `sdl\st<4>ev<3>_day.sdl`, `_night.sdl` (184 each) | `loadResource`, `loadResourceFSM` |
| [rScenario](../../reference/resource-classes/event-and-camera/rScenario.md) | 232 | `stage/st<4>/st<4>[_<2>]/scr/st<4>/etc/st<4>_door[_<2>].sce` (115), `_fsm[_<2>].sce` (117) | `aStage::loadScenarioResource(stgNo, load_flag)`: bit 1 the door file, bit 2 the FSM file |
| [rCameraList](../../reference/resource-classes/event-and-camera/rCameraList.md) | 37 | `event\st<4>\ev<3>\list\camera\camera.lcm`, one per event that has one | the event's cameras *(inferred from the path, not checked against its reader)* |
| [rPrologueHmStatus](../../reference/resource-classes/game-data-tables/rPrologueHmStatus.md) | 1 | `game_common/param/prologue_status.phs` | the prologue (4 entries: job, level, attack and defence, four custom and three normal skills) |
| [rAIFSM](../../reference/resource-classes/ai-and-fsm/rAIFSM.md), [rGUIMessage](../../reference/resource-classes/gui-and-text/rGUIMessage.md), [rMsgSet](../../reference/resource-classes/gui-and-text/rMsgSet.md), [rSoundStreamRequest](../../reference/resource-classes/sound/rSoundStreamRequest.md) | in the archives | `event\st<4>\ev<3>\fsm\n<4>.fsm`, `ui\00_message\event\st<4>\ev<3>.gmd`, `.mss`, `sound\stream\ev\...` | the FSM event's NPCs, its words, its voice |

What an archive holds depends on the type, over the 234 listed events that have one: the 35 cut-ins hold the scene itself (3,655 textures, 769 materials, 767 models, 386 motion lists, 315 face presets, 121 edit files: the cast built for the scene); the 12 movies a full-screen texture (`movie\fullscreen.rtex`), their streams and words; the 188 FSM events 1,506 NPC scripts (`.fsm`), 368 schedulers and their words.

**Data classes.** The classes these files hold are under [AI and FSM](../../reference/data-classes/ai-and-fsm/index.md) ([`cAIFSMNode`](../../reference/data-classes/ai-and-fsm/cAIFSMNode.md), [`cAIFSMNodeProcess`](../../reference/data-classes/ai-and-fsm/cAIFSMNodeProcess.md), [`cAIFSMCluster`](../../reference/data-classes/ai-and-fsm/cAIFSMCluster.md)), [Event and camera](../../reference/data-classes/event-and-camera/index.md) ([`cEventParam`](../../reference/data-classes/event-and-camera/cEventParam.md), [`nMotion::CURVE_PARAM`](../../reference/data-classes/event-and-camera/nMotion.CURVE_PARAM.md), [`cEventParam::cOmList`](../../reference/data-classes/event-and-camera/cEventParam.cOmList.md)) and [Shared](../../reference/data-classes/shared/index.md) ([`nMotion::MOTION_PARAM`](../../reference/data-classes/shared/nMotion.MOTION_PARAM.md), [`cAIObject`](../../reference/data-classes/shared/cAIObject.md)), with classes in 1 more category.

## Naming

An event's files are found from two numbers, which is why a quest can name an event with a stage and an event number alone. An event is named by its stage and its number: `st<4>ev<3>`, the archive `event/st<4>/st<4>ev<3>.arc`, from the entry's `mStage` and `mEvNo`; the ELF's formats are `%s\st%04d\ev%03d\st%04d_ev%03d` and the paths above.

| Name | What | Count |
| --- | --- | --- |
| `event\st<4>\ev<3>\st<4>ev<3>` | the scheduler `mFname` of a cut-in or a movie | 47 entries |
| `event\st<4>\ev<3>\fsm\st<4>ev<3>` | the `mFname` of an FSM event | 188 entries |
| `event/st<4>/st<4>ev<3>.arc` | an event's archive | 239 archives; 234 of the 235 entries have one (`st0100ev155` has none), and 5 archives have no entry (`st0200ev109`, `st0201ev109`, `st0570ev000`, `st0570ev005`, `st0920ev000`) |
| `scr\st<4>\etc\st<4>_door`, `_fsm` | a stage's trigger areas, `_<2>` for a stage variant | 232 files |

The entries cover 62 stages; stage 201 has 48, stage 100 25. The commonest numbers are 0 (55 entries), 5 (43), 10 (22) and 15 (16): numbers mostly step by 5 *(a measured pattern, not a rule the client applies)*.

## Types and categories

The enums are DWARF's ([all of them, with their values and the code that names each](../../reference/events/enums.md)):

- **`cEventParam::EVENT_TYPE`**: `TYPE_CUTIN` 35 entries, `TYPE_MOVIE` 12, `TYPE_FSM` 188. A cut-in is a scheduled scene with its own cast, a movie a stream on a full-screen texture, an FSM event NPCs under scripts on the live stage *(inferred from the archives' contents above)*.
- **`EVENT_FLAG`** bits: `FLAG_LIGHT1` (7 entries; light 1 whatever the hour), `FLAG_DUMMY` (1), `FLAG_NO_FSM_SDL` (none), `FLAG_NO_PARTY` (44; no ready bit for the party), `FLAG_CHG_SUB_MIXER` (38), `FLAG_ON_STG_BGM` (none), `FLAG_ON_BTL_BGM` (1).
- **`LIGHT_CTRL_TYPE`**: `NONE` 217, `ALL` 13, `ONLY_NIGHT` 5. **`OM_CTRL_TYPE`** for the stage objects an event names: 12 events name 32 objects, 27 `OM_CTRL_NO_DISP` and 5 `OM_CTRL_UPDATE`.
- **The scenario** (in `cScenario.h`): `SCENARIO_TASK_ENUM` (door files: 131 `DOOR` entries; FSM files: 302 `FSM` entries and 3 without parameters), `SCENARIO_BOOT_ENUM` (`NO_AREA`, `LATER`, `DURING`, `ONCE`, `TRIGGER`, `BTN`, `BTN_ONCE`; doors are 130 `TRIGGER` and 1 `BTN_ONCE`, scripts 280 `ONCE`, 21 `TRIGGER`, 3 `NO_AREA`, 1 `DURING`), `SCENARIO_PRIO_ENUM` and `SCENARIO_ACTION_RETURN` (`CONTINUE`, `SLEEP`, `FINISH`). The extractor also prints a check type (`SCENARIO_CHECK_OR`) and a status (`SCENARIO_STATUS_NONE`) whose enums are not in the exported headers.
- **`sEventManager::SYNC_FLAG`**: `READY`, `CANCEL`, `FINISH`, the three bit sets the party exchanges.

No entry names a quest: `mQuestId` is 0 in all 235. An event belongs to a quest only through the commands that play it.

## Client side and server side

Putting the pieces together, each side decides its own part of an event, as far as the evidence reaches.

- **The client decides** which event a number is, what it plays and for how long, its lighting by the hour, which stage objects it hides, and which doors and trigger areas a stage has.
- **The server decides** when a quest plays an event (the `resultEventExec` commands in the process states it sends; [Quests](quests.md)), and relays the party's sync: the ready, cancel and finish bits go through `sNetworkExt::setNotifySync` and `clrNotifySync` on the game server connection *(the packet that carries them is not named in the bodies read; inferred from the calls)*. The ELF holds no server code.
- **Packets with an event's name** are not this feature's: `S2C_EVENT_CODE_INPUT_RES` (`m_wstrName`) answers a code entered in a menu, and `S2C_EVENT_ACHIEVEMENT_*` are achievements.
- **Where the evidence stops:** `updateCasting` lists the cast from the party: the player, then the other players, then the pawns, eight at most, without those whose place a model of the event already takes. This page does not cover how each is then dressed and placed.

## Three examples, file by file

Three examples make the rest concrete: an event scripted with NPCs, a movie and one of a stage's doors, each through its files.

### An FSM event: st0100ev010

Entry: `mStage` 100 ([Lestania](../../reference/glossary.md#lestania)), `mEvNo` 10, `TYPE_FSM`, `mFname` `event\st0100\ev010\fsm\st0100ev010`, no flag, no light control. Its archive `event/st0100/st0100ev010.arc` holds:

| Entry | Class |
| --- | --- |
| `event\st0100\ev010\fsm\st0100ev010` | [rAIFSM](../../reference/resource-classes/ai-and-fsm/rAIFSM.md), the event's own script, and `st0100ev010.cpl` |
| `event\st0100\ev010\fsm\n0008`, `n0501`, `n0503`, `n0505`, `n0529`, `n0532`, `n6100` to `n6103` | rAIFSM, one per NPC, `fsm\n%04d` |
| `event\st0100\ev010\sdl\st0100ev010_day`, `_night` | [rScheduler](../../reference/resource-classes/event-and-camera/rScheduler.md), chosen by the hour |
| `sound\se\ev\st0100ev010\ev_st0100ev010` | the sound bank and request (`.sbkr`, `.srqr`) |
| `ui\00_message\event\st0100\ev010` | [rGUIMessage](../../reference/resource-classes/gui-and-text/rGUIMessage.md) and [rMsgSet](../../reference/resource-classes/gui-and-text/rMsgSet.md): the words |

So the event is ten NPCs under scripts, on the stage as it stands, with a day and a night timeline.

### A movie: st0101ev000

Entry: `mStage` 101, `mEvNo` 0, `TYPE_MOVIE`, `mFname` `event\st0101\ev000\st0101ev000`. The ELF names this event and `st0101ev070`, `st0101ev071` by literal path. Its archive holds the scheduler `event\st0101\ev000\st0101ev000.sdl`, a vibration list `event\event.vib`, the full-screen texture `movie\fullscreen.rtex`, three streams (`sound\stream\ev\bgm\st0101\st0101_ev000_bgm`, the voice `..._dia`, the effects) and the words `ui\00_message\event\st0101\ev000`. No light scheduler is loaded for it (`loadResource` skips type 1).

### A door: st0122_door_82

`stage/st0122/st0122_82/scr/st0122/etc/st0122_door_82.sce`, a variant (`_82`) of stage 122: one entry, `SCENARIO_TASK_DOOR`, `SCENARIO_BOOT_TRIGGER`, a convex zone named `平原へ` ("to the plains"), and the argument `cScenarioArg_AreaJump` with `mStageNo` 120 (Farana Plains) and `mPosNo` 6. Walking into it jumps to the plains' start position 6 *(inferred from the argument's class and members)*.

## Sources and method

- The classes, members, enums and parameter names: the exported headers [`recompilation/src/DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) (`sEventManager.h`, `rEventParam.h`, `sScenario.h`, `cScenario.h`, `cScenarioElement.h`, `rScenario.h`, `uGUIEventSkip.h`, `rPrologueHmStatus.h`, `cQuestTask.h`) and [`XFramework/rScheduler.h`](/recompilation/src/XFramework/rScheduler.h), `rCameraList.h`.
- The bodies and their counts: the reconstruction the [Home](../../index.md) page names.
- The files: every file under the raw tree `nativePC/rom/` (counts by path) and [ddon-extractor](../../reference/glossary.md#ddon-extractor)'s JSON (`event_list.evp`, every `.sce`).
- Corroboration only: IDA's decompilation of the PS4 ELF (`loadResource`, `requestEvent`, `resultEventExec`, `aStage::loadScenarioResource`, the callers of `requestEvent`) and the ELF's strings (the path formats).
