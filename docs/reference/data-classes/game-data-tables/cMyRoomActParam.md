# `cMyRoomActParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cMyRoomActParam : MtObject` |
| Size | 80 bytes (0x50), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rMyRoomActParam.h` |
| Reached from | [`rMyRoomActParam`](../../resource-classes/game-data-tables/rMyRoomActParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mPos` | `MtVector3` | 16 |  |
| 0x20 | `mAngleY` | `f32` |  |  |
| 0x24 | `mWaypoint` | `u16` |  |  |
| 0x26 | `mNpcMotNo` | `u16` |  |  |
| 0x28 | `mStartIdx` | `u16` |  |  |
| 0x2c | `mNeedOM` | `u32` |  |  |
| 0x30 | `mMessage` | `s16` |  |  |
| 0x32 | `mCondition` | `u16` |  |  |
| 0x34 | `mLinkActNo` | `s16` |  |  |
| 0x36 | `mLinkActLv` | `u16` |  |  |
| 0x38 | `mChangeEquip` | `s16` |  |  |
| 0x3a | `mIsGriffin` | `bool` |  |  |
| 0x3b | `mIsNotAvoid` | `bool` |  |  |
| 0x3c | `mIsSingle` | `bool` |  |  |
| 0x40 | `mNeedOM2` | `u32` |  |  |
| 0x44 | `mNeedOM3` | `u32` |  |  |
| 0x48 | `mNeedOM4` | `u32` |  |  |
| 0x4c | `mNeedOM5` | `u32` |  |  |

## Enums

### `cMyRoomActParam::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 14 |  |

## Where the code reads it

- `allocData` (`rMyRoomActParam/rMyRoomActParam.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cMyRoomActParam::MyDTI::newInstance` (`rMyRoomActParam/rMyRoomActParam.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rMyRoomActParam/rMyRoomActParam.cpp`)
- `getDataNum` (`rMyRoomActParam/rMyRoomActParam.cpp`)
- `load` (`rMyRoomActParam/rMyRoomActParam.cpp`)
- `loadCore` (`rMyRoomActParam/rMyRoomActParam.cpp`)
- `rMyRoomActParam::loadData` (`rMyRoomActParam/rMyRoomActParam.cpp`)
- `save` (`derived/rMyRoomActParam.save.cpp`)
- `~rTbl2` (`rMyRoomActParam/rMyRoomActParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rMyRoomActParam`](../../resource-classes/game-data-tables/rMyRoomActParam.md)

<!-- data-model:generated end -->
