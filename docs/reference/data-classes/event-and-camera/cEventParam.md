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
| 0x8 | `mType` | `u16` |  |  |
| 0xa | `mStage` | `u16` |  |  |
| 0xc | `mEvNo` | `u16` |  |  |
| 0xe | `mFlag` | `u16` |  |  |
| 0x10 | `mFname` | `MtString` | 8 |  |
| 0x18 | `mQuestId` | `u32` |  |  |
| 0x1c | `mLightCtrl` | `u32` |  |  |
| 0x20 | `mStartFadeType` | `u8` |  |  |
| 0x21 | `mEndFadeType` | `u8` |  |  |
| 0x22 | `mSubMixerBefore` | `s16` |  |  |
| 0x24 | `mSubMixerAfter` | `s16` |  |  |
| 0x28 | `mOmList` | `MtTypedArray<cEventParam::cOmList>` | 32 |  |
| 0x48 | `mOmAQCScale` | `f32` |  |  |
| 0x4c | `mVersion` | `u32` |  |  |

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
