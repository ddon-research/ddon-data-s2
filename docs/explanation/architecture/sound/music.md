# Music

How the client decides which music plays: the stage's own music by day and by night, the battle music that takes over when enemies engage and the boss music for the strongest of them, the music of quests, scripted scenes and events, and the music of places such as a bar. All of it is one game system, `sSoundManager`, which plays streams through the sound system ([Playback](playback.md#streams)). It belongs to the [Sound](index.md) section.

!!! warning "Partial"
    The states, ranks and members are [DWARF](../../../reference/glossary.md#dwarf)'s. `sSoundManager::move_222`, `getStgState`, `getStageBgmReqNo`, `startQuestReq`, `resumeStg` and the other `start…` and `resume…` functions have [rendered bodies](../../../reference/glossary.md#rendered-body); the battle's judgement, `getEmState` and `updateBtl`, is a [stub](../../../reference/glossary.md#stub), read here in IDA's decompilation (corroboration only).

## Layers of music

The manager keeps five layers, each a state machine with a switch saying whether it is active: the stage (`mIsStage_222`, `STG_STATE_…`), the battle (`mIsBtl_222`, `BTL_STATE_…`), a scripted sequence (`mIsFsm_222`, `FSM_STATE_…`), a quest (`mIsQuest_222`, `QST_STATE_…`) and an event (`mIsEvent_222`, `EVT_STATE_…`). Each layer keeps its current state and the three before it (`mStgState[4]`, `mEmState[4]` and their kin), shifted down when the state changes, so the music can react to a change and to where it came from.

Every frame `move_222` (a rendered body) asks for the battle state, then steps each active layer in a fixed order: battle (`updateBtl`), stage (`updateStg`), scripted sequence (`updateFsm`), quest (`updateQuest`), and records the event layer's state. The diagram shows which layer silences which when it starts: an arrow points from the layer that starts to the music it stops or pauses.

```mermaid
--8<-- "diagrams/architecture-music-layers.mmd"
```

When a quest's music starts (`startQuestReq`, a rendered body), it fades the stage's music out over 2,000 ms and releases it, and stops the battle's. An event says when it starts whether the stage's and the battle's music go on under it (`startEventReq(on_stg, on_btl)`); the dashed arrows are that choice. That a battle pauses the stage's music and keeps its place is *[inferred](../../../reference/glossary.md#inferred)* from the members that keep it (`mBtlStgPausePos`, `mprStgPause`) and from `resumeStg`.

## The stage's music

Outside battle the stage's state is chosen by priority (`getStgState`, a rendered body): the battle when one is on; an event; a bar, whose music plays from the bar's position (`startBarReq`); the cycle content's music when the stage is a cycle stage, the player is inside its zone and the content is running; a base (`startBaseReq`); a jukebox, whose music the player picks by number (`startJukeBox`) and which can be changing; an NPC who plays music (`mpMusicNpc`); and otherwise the normal music.

The normal music comes from the area's sound file, [rSoundAreaInfo](../../../reference/resource-classes/sound/rSoundAreaInfo.md) (`getStageBgmReqNo`, a rendered body). If the area is marked for ambience-dependent music, the weather's phase chooses: the night number when the phase is not day, the day number otherwise ([Weather and time](../../features/weather.md)); else the area's one number. When the quests have changed the island's music (`sQuestManagerExt::isChangeBgmIsland`), the area's second set of numbers is used in the same way, so a story event can change a land's music for good.

## The battle's music

Battle music follows the enemies around the player, and the strongest of them chooses it. In IDA's decompilation of `getEmState`, the manager looks at every enemy unit and keeps those that are alive and within 3,000 units of the player (the squared distance against 9,000,000); most animals are left out, though certain enemy groups and ids are kept. For each it records a rank (`EM_RANK`): ordinary enemies (*zako*, "small fry"), stronger ordinary enemies, the [Infected](../../../reference/glossary.md#erosion), and the bosses of several kinds, two kinds of rare enemy (`RARE`, `SQRARE`), with the dead and the fled at the bottom. For a boss it looks up the enemy's music by its enemy id in the boss music table ([rSoundBossBgm](../../../reference/resource-classes/sound/rSoundBossBgm.md), the one `.sbb` file, 172 entries, created from the archive `sound_game_common` as `RES_ID_BOSS_BGM_SBB`); for ordinary enemies the area's battle music (`mBtlBgmNo`) plays, with the area's outro (`mBtlBgmOutroNo`) after it.

The entries are then sorted by rank, a dead enemy counting as rank 1 and a fleeing one as rank 2 (`cEmSetState::sort`), and the first sets the music. The state that comes out is one of `EM_STATE`: in battle, won (every enemy dead), escaped, or changed (the leading enemy's music changed, as when a boss joins a fight with ordinary enemies). The battle layer turns it into its own states (`BTL_STATE`: in battle, won, escaped, lost, the target won or escaped, a next target, revived, ended), with timers that hold a win or an escape for a while before the music answers (`mBattleWinTimer`, `mBattleEscapeTimer`, `mBattleWinJudgeTime`, `mBattleEscapeJudgeTime`), so a fight that pauses for a moment does not stop its music. A won battle plays its victory piece (`mBtlWinReqNo`). The kinds of battle music are `BTL_BGM`: ordinary, the stage's, the stronger ordinary, a boss from the table, an original boss, a common boss, the two rare kinds, an augment's music (`getAbilityBgmReqNo`, *inferred: the game calls abilities augments*), and the Infected's.

## Pause and resume

When the battle or a quest takes over, the stage's music is not restarted afterwards but resumed. The manager keeps the stage's stream, its number and its play position (`mprStgPause`, `mStgReqNoPause`, `mStgPausePos`); `resumeStg` (a rendered body) fades the same stream back in over 2,000 ms and, if a position was kept, moves it there (`sSoundExt::setPlayPos`). If the music changed meanwhile, the kept one is released and the new one starts. The battle, the quest and the cycle content keep their own paused streams the same way (`resumeBtl`, `resumeCycle`, `mprQuestPause`).

## Files the music reads

| File | What the music takes from it |
| --- | --- |
| [rSoundAreaInfo](../../../reference/resource-classes/sound/rSoundAreaInfo.md) (`.sar`) | per area: the music by day and night and its second set, the battle music and its outro, the cycle content's music |
| [rSoundBossBgm](../../../reference/resource-classes/sound/rSoundBossBgm.md) (`.sbb`) | per boss enemy id: its battle music |
| [rSoundStreamRequest](../../../reference/resource-classes/sound/rSoundStreamRequest.md) (`.stqr`) | the streams themselves: the battle, system and lobby sets (`mprBattle`, `mprSystem`, `mprLobby`, and a second system and lobby set, `mpr20System`, `mpr20Lobby`), and the stage's, quest's and event's own |

## What is still unknown

- Why the second system and lobby sets (`mpr20System`, `mpr20Lobby`) were made: a later version's music is likely *(inferred from the names)*. What they do is now read (IDA, PS4, `sSoundManager::initStage`, `updateStgBGMTemp`): they are the sound archive's `20bgm_system.stqr` and `20bgm_lobby.stqr` ([20bgm_lobby.stqr.json](/client/02030004-v2/sound/sound_common/sound/stream/bgm/bgm_lobby/20bgm_lobby.stqr.json)), and when an area's sound settings name the first system or lobby set as its music, the game plays the second one in its place. In the PC client's files the second lobby set plays 15 requests where the first plays 13, and the second system set plays the same four streams under other request numbers and volumes.

The win and escape judgements are now read (IDA, PS4, `sSoundManager::updateBtlState`): the battle music answers a win after 15 frames of the timer and an escape after 90, the values folded into the code. The scripted-sequence layer (`FSM_STATE`) serves the state-machine scripts: their play and stop music orders (`cFSMOrder::stateUpdatePlayBGM`, `stateUpdateStopBGM`, and the same for the camera events, `cFSMCamEv`) start and end it (`sSoundManager::startFsmReq`, `endFsmReq`). In the PC client's files, 185 state-machine scripts (`.fsm`) carry a music request (`cFSMOrderParamBGMRequest`), 178 of them in events and 7 in stages, for example [st0940ev005.fsm.json](/client/02030004-v2/event/st0940/st0940ev005/event/st0940/ev005/fsm/st0940ev005.fsm.json).
