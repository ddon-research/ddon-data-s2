---
status: reconstructed
---

# rMyRoomActParam

What the NPCs ([pawns](../../glossary.md#pawn)) do in the player's room: each record is one action at a position and angle, with a waypoint, an NPC motion, a start index, up to five room objects it needs, a message, a condition, a linked action and level, an equipment change, and three flags (griffin, no avoiding, alone) *([inferred](../../glossary.md#inferred) from the member and file names, `MyRoom/etc/npc/myRoomAct.mra`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.mra` |
| Version | `u32` at 0x0 = 14 (`getDataVersion()`, `cMyRoomActParam::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x3fbb86cc` |
| [Base chain](../../glossary.md#base-chain) | `rMyRoomActParam : rTbl2<cMyRoomActParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rMyRoomActParam.h`](/recompilation/src/DD_ONLINE/prog/rMyRoomActParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole; every load method proven |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cMyRoomActParam>::load` (0x1a9d730), the default `loadCore` (0x1a9d840), then `rMyRoomActParam::loadData` (0x6a7f60) per record, 55 bytes on disk (the one file: 20 records, 1,108 bytes). The four `mNeedOM2` to `mNeedOM5` come straight after `mNeedOM`, ahead of the member order:

| Order | Field | Type | Offset in `cMyRoomActParam` |
| --- | --- | --- | --- |
| 1 | `mPos.x`, `.y`, `.z` | `f32` x 3 | 0x10 (`MtVector3`) |
| 2 | `mAngleY` | `f32` | 0x20 |
| 3 | `mWaypoint`, `mNpcMotNo`, `mStartIdx` | `u16` x 3 | 0x24, 0x26, 0x28 |
| 4 | `mNeedOM` | `u32` | 0x2c |
| 5 | `mNeedOM2` to `mNeedOM5` | `u32` x 4 | 0x40 to 0x4c |
| 6 | `mMessage` | `s16` | 0x30 |
| 7 | `mCondition` | `u16` | 0x32 |
| 8 | `mLinkActNo` | `s16` | 0x34 |
| 9 | `mLinkActLv` | `u16` | 0x36 |
| 10 | `mChangeEquip` | `s16` | 0x38 |
| 11 | `mIsGriffin` | `bool`, one byte | 0x3a |
| 12 | `mIsNotAvoid`, `mIsSingle` | `bool`, from `readU8() != 0` | 0x3b, 0x3c |

All but the last two go through `nDDOIO::readData`. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/MyRoom/etc/npc/myRoomAct.mra` (1,108 bytes): 20 records of `cMyRoomActParam` (80 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mPos` † | {X: 1612.82, Y: -71.2054, Z: -1067.05} | {X: 1208.81, Y: -71.2054, Z: -619.87} | {X: 961.484, Y: -71.2054, Z: -446.921} | {X: 411.92, Y: -29.89, Z: -36.0035} | {X: 388.014, Y: -29.89, Z: -249.393} |
| `mAngleY` | 180 | -64.427505 | 103.56658 | 180 | 0 |
| `mWaypoint` | 10 | 9 | 8 | 5 | 0 |
| `mNpcMotNo` | 13 | 2 | 2 | 2 | 2 |
| `mStartIdx` | 1 | 1 | 1 | 1 | 1 |
| `mNeedOM` | 0 | 0 | 0 | 0 | 0 |
| `mMessage` | -1 | -1 | -1 | -1 | -1 |
| `mCondition` | 0 | 0 | 0 | 0 | 0 |

The first 8 of 18 members. † [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 340 values compared.

## Data model

What the pawns do in the player's room: 20 [`cMyRoomActParam`](../../data-classes/game-data-tables/cMyRoomActParam.md) actions, each at a position and facing, with a waypoint, a motion, the room objects it needs (ids of the furniture objects), a message and a linked action. See [My room data](../../../explanation/resources/my-room-data.md).

<!-- data-model:generated begin -->
The classes `rMyRoomActParam` holds its data in: 2 types with 18 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rMyRoomActParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cMyRoomActParam`](../../data-classes/game-data-tables/cMyRoomActParam.md) | The 20 actions of the room's NPCs. | `MtObject` | 18 |
| `rMyRoomActParam::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rMyRoomActParam`

No data members.

### Nested types

#### `rMyRoomActParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cMyRoomActParam` | 18 | 80 | [`cMyRoomActParam`](../../data-classes/game-data-tables/cMyRoomActParam.md) |

### Readers

- `cpPartnerPawn::checkActionCancel` (`recompilation/src/DD_ONLINE/prog/cpPartnerPawn.cpp`)
- `cpPartnerPawn::checkMotionCancel` (`recompilation/src/DD_ONLINE/prog/cpPartnerPawn.cpp`)
- `cpPartnerPawn::checkReactionStayAway` (`recompilation/src/DD_ONLINE/prog/cpPartnerPawn.cpp`)
- `cpPartnerPawn::getPlLinkActNo` (`recompilation/src/DD_ONLINE/prog/cpPartnerPawn.cpp`)
- `cpPartnerPawn::moveInit` (`recompilation/src/DD_ONLINE/prog/cpPartnerPawn.cpp`)
- `cpPartnerPawn::selectAction` (`recompilation/src/DD_ONLINE/prog/cpPartnerPawn.cpp`)
- `cpPartnerPawn::selectActionSub` (`recompilation/src/DD_ONLINE/prog/cpPartnerPawn.cpp`)
- `rTbl2<cMyRoomActParam>::allocData` (`recompilation/src/DD_ONLINE/prog/rMyRoomActParam.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rMyRoomActParam`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 20 records of `cMyRoomActParam` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 340 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 20 | 20 | 20 | 20 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/MyRoom/etc/npc/*.mra` | 1 | 20 |

#### Field values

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

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/MyRoom/etc/npc/myRoomAct.mra`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an [ARCC](../../glossary.md#arcc) table |

The room's furniture tables, by folder only: [rFurnitureData](rFurnitureData.md), [rFurnitureLayout](rFurnitureLayout.md).

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/MyRoom/etc/npc/myRoomAct.mra` | 1,108 | `MyRoom/etc/npc` |
| `MyRoom.arc:etc\npc\myRoomAct` | 472 packed, 1,108 unpacked | `.` |

**See also:** how the game uses this class in [My Room](../../../explanation/features/my-room.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/MyRoom/etc/npc/myRoomAct.mra.json`](/client/02030004-v2/MyRoom/etc/npc/myRoomAct.mra.json).
