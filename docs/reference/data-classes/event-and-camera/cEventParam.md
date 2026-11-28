# `cEventParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEventParam : MtObject` |
| Size | 80 bytes (0x50), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEventParam.h` |
| Reached from | [`rEventParam`](../../resource-classes/event-and-camera/rEventParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mType` | `u16` |  | The event's kind, a `cEventParam::EVENT_TYPE`: `TYPE_CUTIN` 0 (35 events), `TYPE_MOVIE` 1 (12) or `TYPE_FSM` 2, a scripted event (188); `sEventManager::reqPlay` starts each kind in its own step. |
| 0xa | `mStage` | `u16` |  | The stage the event belongs to, a stage number of the stage list: 62 stages, such as 201 (the Audience Chamber, 48 events), 100 (Lestania, 25) and 120 (Farana Plains, 11). With `mEvNo` it names the event, and `getEventID` finds it by the two. |
| 0xc | `mEvNo` | `u16` |  | The event's number in its stage, 0 to 300, mostly steps of 5. |
| 0xe | `mFlag` | `u16` |  | The event's `cEventParam::EVENT_FLAG` bits: `FLAG_NO_PARTY` (8) on 44 events, which then skip the party's ready wait; `FLAG_CHG_SUB_MIXER` (16) on 38, which switch the sound sub-mixer; `FLAG_LIGHT1` (1) on 7, which load the first light file; `FLAG_DUMMY` and `FLAG_ON_BTL_BGM` on one each; 155 events have none. |
| 0x10 | `mFname` | `MtString` | 8 | The path of the event's main scheduler ([rScheduler](../../resource-classes/event-and-camera/rScheduler.md)), such as `event\st0100\ev010\fsm\st0100ev010`; `uScheduler::loadResource` loads it and its light files. |
| 0x18 | `mQuestId` | `u32` |  | The quest the event belongs to; 0 in every event of the file. |
| 0x1c | `mLightCtrl` | `u32` |  | How the event controls the stage's lights, a `cEventParam::LIGHT_CTRL_TYPE`: none (217 events), all (13) or only at night (5); `aStage::stopMoveUnitLight` reads it. |
| 0x20 | `mStartFadeType` | `u8` |  | The kind of fade-in as the event starts: `sEventManager::move_r0_sync` passes it to `sGame::fadeIn` (IDA's decompilation). 1 on 2 events, 0 on the others. |
| 0x21 | `mEndFadeType` | `u8` |  | The kind of fade-out as the event ends or is cancelled: `move_r0_play` and `move_r0_cancel` pass it to `sGame::fadeOut` (IDA's decompilation). 1 on 3 events, 0 on the others. |
| 0x22 | `mSubMixerBefore` | `s16` |  | The sound sub-mixer to switch to while the event plays, or -1: 81 on 36 events, 85 on 1. *(inferred: the name, read with `FLAG_CHG_SUB_MIXER`)* |
| 0x24 | `mSubMixerAfter` | `s16` |  | The sub-mixer to switch to after the event, or -1: 82 on 36 events, 86 on 1. *(inferred: the name)* |
| 0x28 | `mOmList` | `MtTypedArray<cEventParam::cOmList>` | 32 | The stage objects the event controls, `cEventParam::cOmList` entries; `sOmManager::startCutscene` walks them. |
| 0x48 | `mOmAQCScale` | `f32` |  | A scale for the objects' level of detail during the event, 0.1 to 1; 1 on 166 events. *(inferred: the name)* |
| 0x4c | `mVersion` | `u32` |  | A version word, not read from the file; 0 in every record. |

## Enums

### `cEventParam::EVENT_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `FLAG_NONE` | 0 |  |
| `FLAG_LIGHT1` | 1 |  |
| `FLAG_DUMMY` | 2 |  |
| `FLAG_NO_FSM_SDL` | 4 |  |
| `FLAG_NO_PARTY` | 8 |  |
| `FLAG_CHG_SUB_MIXER` | 16 |  |
| `FLAG_ON_STG_BGM` | 32 |  |
| `FLAG_ON_BTL_BGM` | 64 |  |

### `cEventParam::EVENT_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TYPE_CUTIN` | 0 |  |
| `TYPE_MOVIE` | 1 |  |
| `TYPE_FSM` | 2 |  |

### `cEventParam::LIGHT_CTRL_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `LIGHT_CTRL_NONE` | 0 |  |
| `LIGHT_CTRL_ALL` | 1 |  |
| `LIGHT_CTRL_NO_NIGHT` | 2 |  |
| `LIGHT_CTRL_ONLY_NIGHT` | 3 |  |

### `cEventParam::OM_CTRL_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `OM_CTRL_NORMAL` | 0 |  |
| `OM_CTRL_NO_DISP` | 1 |  |
| `OM_CTRL_NO_SET` | 2 |  |
| `OM_CTRL_UPDATE` | 3 |  |
| `OM_CTRL_ARC_LOAD` | 4 |  |

## Where the code reads it

- `aStage::stopMoveUnitLight` (`shared/aStage.cpp`)
- `allocData` (`shared/rEventParam.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cEventParam::MyDTI::newInstance` (`shared/rEventParam.cpp`)
- `cQuestTask::cQuestProcess::resultEventExec` (`shared/cQuestTask.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rEventParam.cpp`)
- `getDataNum` (`shared/rEventParam.cpp`)
- `load` (`shared/rEventParam.cpp`)
- `loadCore` (`shared/rEventParam.cpp`)
- `rEventParam::load` (`shared/rEventParam.cpp`)
- `rEventParam::loadData` (`shared/rEventParam.cpp`)
- `sEventManager::getEventID` (`shared/sEventManager.cpp`)
- `sEventManager::getEventParam` (`shared/sEventManager.cpp`)
- `sEventManager::getEventStage` (`shared/sEventManager.cpp`)
- `sEventManager::reqPlay` (`shared/sEventManager.cpp`)
- `save` (`derived/rEventParam.save.cpp`)
- `~rTbl2` (`shared/rEventParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEventParam`](../../resource-classes/event-and-camera/rEventParam.md)

<!-- data-model:generated end -->
