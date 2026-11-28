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
| 0x10 | `mPos` | `MtVector3` | 16 | Where the action takes place in the room. *(inferred: the field name)* |
| 0x20 | `mAngleY` | `f32` |  | The facing, in degrees (90, 180, -90). *(inferred: the field name and values)* |
| 0x24 | `mWaypoint` | `u16` |  | The waypoint the NPC walks to. *(inferred: the field name)* |
| 0x26 | `mNpcMotNo` | `u16` |  | The NPC motion played. *(inferred: the field name)* |
| 0x28 | `mStartIdx` | `u16` |  | 0 or 1. *(inferred: the field name; what it starts is not traced)* |
| 0x2c | `mNeedOM` | `u32` |  | The room object the action needs (502935 to 502942), each one an object a [`cFurnitureItem`](cFurnitureItem.md) places; 0 none. *(inferred: the field name; the ids checked against the furniture items)* |
| 0x30 | `mMessage` | `s16` |  | A message shown; -1 none, 61 in two. *(inferred: the field name)* |
| 0x32 | `mCondition` | `u16` |  | 0 or 1. *(inferred: the field name)* |
| 0x34 | `mLinkActNo` | `s16` |  | The action that follows; -1 none. *(inferred: the field name)* |
| 0x36 | `mLinkActLv` | `u16` |  | The level of the link, 1 to 4. *(inferred: the field name)* |
| 0x38 | `mChangeEquip` | `s16` |  | An equipment change; -1 none. *(inferred: the field name)* |
| 0x3a | `mIsGriffin` | `bool` |  | Whether the action uses the griffin: true in one. *(inferred: the field name)* |
| 0x3b | `mIsNotAvoid` | `bool` |  | Whether the NPC does not step aside: true in two. *(inferred: the field name)* |
| 0x3c | `mIsSingle` | `bool` |  | Whether the action is for one NPC alone: true in six. *(inferred: the field name)* |
| 0x40 | `mNeedOM2` | `u32` |  | A second object needed (503100 in one). *(inferred: the field name)* |
| 0x44 | `mNeedOM3` | `u32` |  | A third object needed. *(inferred: the field name)* |
| 0x48 | `mNeedOM4` | `u32` |  | A fourth object needed. *(inferred: the field name)* |
| 0x4c | `mNeedOM5` | `u32` |  | A fifth object needed; 0 in every record. *(inferred: the field name)* |

## Enums

### `cMyRoomActParam::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 14 | The format version the load expects; the file carries it first. *(the enumerator; the r* page's At a glance)* |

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
