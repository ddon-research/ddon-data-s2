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
| 0x10 | `mPos` | `MtVector3` | 16 | Where in the room the partner pawn performs the action (`cpPartnerPawn::selectActionSub`). |
| 0x20 | `mAngleY` | `f32` |  | The direction it faces, in degrees (90, 180, -90). |
| 0x24 | `mWaypoint` | `u16` |  | The waypoint it goes to (`cpPartnerPawn::selectActionSub`). |
| 0x26 | `mNpcMotNo` | `u16` |  | The NPC motion it plays (`cpPartnerPawn::selectActionSub`). |
| 0x28 | `mStartIdx` | `u16` |  | 0 or 1. *(inferred: the field name; what it starts is not traced)* |
| 0x2c | `mNeedOM` | `u32` |  | The room object the action needs (502935 to 502942), each one an object a [`cFurnitureItem`](cFurnitureItem.md) places; 0 none. *(inferred: the field name; the ids checked against the furniture items)* |
| 0x30 | `mMessage` | `s16` |  | A message shown; -1 none, 61 in two. *(inferred: the field name)* |
| 0x32 | `mCondition` | `u16` |  | 0 or 1. *(inferred: the field name)* |
| 0x34 | `mLinkActNo` | `s16` |  | The action the partner pawn chooses when the player stands within 150 units of this action's place; -1 none (`cpPartnerPawn::getPlLinkActNo`). |
| 0x36 | `mLinkActLv` | `u16` |  | The value of `sReward::getTalkReleaseLv` from which `mLinkActNo` applies, 1 to 4. |
| 0x38 | `mChangeEquip` | `s16` |  | An equipment change the action begins with; -1 none. Two actions with a change never follow each other by chance (`cpPartnerPawn::selectActionSub`). |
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

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cMyRoomActParam` records: 20 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mAngleY` | 0x20 | 20 | 14 | `-141.81682` | `180` | `90` (3), `-90` (2), `0` (2) |
| `mWaypoint` | 0x24 | 20 | 13 | `0` | `20` | `0` (5), `10` (2), `11` (2) |
| `mNpcMotNo` | 0x26 | 20 | 12 | `2` | `20` | `2` (4), `16` (3), `20` (3) |
| `mStartIdx` | 0x28 | 20 | 2 | `0` | `1` | `0` (12), `1` (8) |
| `mNeedOM` | 0x2c | 20 | 6 | `0` | `502942` | `0` (12), `502938` (3), `502939` (2) |
| `mMessage` | 0x30 | 20 | 2 | `-1` | `61` | `-1` (18), `61` (2) |
| `mCondition` | 0x32 | 20 | 2 | `0` | `1` | `0` (17), `1` (3) |
| `mLinkActNo` | 0x34 | 20 | 7 | `-1` | `18` | `-1` (14), `1` (1), `14` (1) |
| `mLinkActLv` | 0x36 | 20 | 4 | `1` | `4` | `1` (14), `2` (4), `3` (1) |
| `mChangeEquip` | 0x38 | 20 | 3 | `-1` | `1` | `-1` (17), `1` (2), `0` (1) |
| `mIsGriffin` | 0x3a | 20 | 2 |  |  | `false` (19), `true` (1) |
| `mIsNotAvoid` | 0x3b | 20 | 2 |  |  | `false` (18), `true` (2) |
| `mIsSingle` | 0x3c | 20 | 2 |  |  | `false` (14), `true` (6) |
| `mNeedOM2` | 0x40 | 20 | 2 | `0` | `503100` | `0` (19), `503100` (1) |
| `mNeedOM3` | 0x44 | 20 | 2 | `0` | `503101` | `0` (19), `503101` (1) |
| `mNeedOM4` | 0x48 | 20 | 2 | `0` | `503102` | `0` (19), `503102` (1) |
| `mNeedOM5` | 0x4c | 20 | 1 | `0` | `0` | `0` (20) |

## Where the code reads it

- `cpPartnerPawn::checkActionCancel` (`recompilation/src/DD_ONLINE/prog/cpPartnerPawn.cpp`)
- `cpPartnerPawn::checkMotionCancel` (`recompilation/src/DD_ONLINE/prog/cpPartnerPawn.cpp`)
- `cpPartnerPawn::checkReactionStayAway` (`recompilation/src/DD_ONLINE/prog/cpPartnerPawn.cpp`)
- `cpPartnerPawn::getPlLinkActNo` (`recompilation/src/DD_ONLINE/prog/cpPartnerPawn.cpp`)
- `cpPartnerPawn::selectAction` (`recompilation/src/DD_ONLINE/prog/cpPartnerPawn.cpp`)
- `cpPartnerPawn::selectActionSub` (`recompilation/src/DD_ONLINE/prog/cpPartnerPawn.cpp`)
- `rMyRoomActParam::loadData` (`recompilation/src/DD_ONLINE/prog/rMyRoomActParam.cpp`)
- `rTbl2<cMyRoomActParam>::allocData` (`recompilation/src/DD_ONLINE/prog/rMyRoomActParam.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rMyRoomActParam`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rMyRoomActParam`](../../resource-classes/game-data-tables/rMyRoomActParam.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [My Room](../../../explanation/features/my-room.md).

## Sample

A file of [`rMyRoomActParam`](../../resource-classes/game-data-tables/rMyRoomActParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/MyRoom/etc/npc/myRoomAct.mra.json`](/client/02030004-v2/MyRoom/etc/npc/myRoomAct.mra.json).
