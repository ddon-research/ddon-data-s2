# `cEventParam::cOmList`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEventParam::cOmList : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEventParam.h` |
| Held by | `cEventParam::mOmList` |
| Reached from | [`rEventParam`](../../resource-classes/event-and-camera/rEventParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mOmId` | `u32` |  |  |
| 0xc | `mCtrlType` | `u16` |  |  |
| 0xe | `mLotType` | `u16` |  |  |
| 0x10 | `mGroupNo` | `s16` |  |  |
| 0x12 | `mSetId` | `s16` |  |  |

## Where the code reads it

- `cEventParam::cOmList::MyDTI::newInstance` (`shared/rEventParam.cpp`)
- `rEventParam::loadData` (`shared/rEventParam.cpp`)
- `sOmManager::startCutscene` (`shared/sOmManager.cpp`)
- `save` (`derived/rEventParam.save.cpp`)
- `~MtTypedArray` (`shared/rEventParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEventParam`](../../resource-classes/event-and-camera/rEventParam.md)

<!-- data-model:generated end -->
