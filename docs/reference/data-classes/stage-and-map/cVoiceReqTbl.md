# `cVoiceReqTbl`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cVoiceReqTbl : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cTalkMsgData.h` |
| Held by | `cTalkMsgData::mVoiceReqData` |
| Reached from | [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpRequest` | `rSoundStreamRequest*` |  |  |
| 0x10 | `mNpcId` | `u32` |  |  |

## Values

The reconstruction's own `load` ran over 46 files of the resource classes that hold `cVoiceReqTbl`; no value of `cVoiceReqTbl` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cTalkMsgData::setVoiceReqTblCore` (`recompilation/src/DD_ONLINE/prog/cTalkMsgData.cpp`)
- `cTalkMsgData::setVoiceReqTblFromQuest` (`recompilation/src/DD_ONLINE/prog/cTalkMsgData.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md)

<!-- data-model:generated end -->
