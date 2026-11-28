# My Room

My Room is the player's own room, which they furnish and share with their partner pawn. The client knows every piece of furniture and where it may stand; the server keeps which pieces the player owns and where they put them. This page explains the stage unit that holds the room, how a furniture layout is chosen and saved, what the player and the pawn wear in the room and the bath, the files the room reads, and which side decides what. It assumes the [game logic](../architecture/game-logic.md).

!!! warning "Partial"
    The classes, members, enums and parameter names come from the ELF's debug information (DWARF), so they are facts. The room's units (`sMyRoom`, `uStageMyRoom`, `cFurniture`, `cFurnitureMenuFlow`, `nFurnitureMenuFlow`, `uGUIMyRoom` and the room's tables) hold 317 methods with code: 236 have a *rendered* body (code the reconstruction recovered) and 81 are *stubs* (a body not recovered) ([glossary](../../reference/glossary.md)). The drivers `uStageMyRoom::move` and `moveMain`, `cFurniture::move`, `setFurnitureLayout`, `changeFurniture` and `sendFurniture` are stubs; where this page tells what they do, it cites IDA's decompilation of the ELF (corroboration only), and says so.

## At a glance

| | Client side (files) | Server side (packets) |
| --- | --- | --- |
| Where each piece of furniture stands | `MyRoom/scr/st0211/etc/st0211.fnd` (rFurnitureData), 114 places | |
| The furniture groups, layouts and items | `furniture_group.fng` (9), `furniture_layout.fnl` (35), `furniture_item.fni` (90) | |
| Which furniture a character owns and has set | | `S2C_FURNITURE_LIST_GET_RES` (`m_FurnitureList`, `m_MyRoomOption`) |
| Saving a layout | | `cNetGameServer::setFurnitureLayout`, answered by `S2C_FURNITURE_LAYOUT_RES` |
| The room's music | | `m_MyRoomOption` (`m_BgmAcquirementNoList`, `m_unBgmAcquirementNo`), `S2C_MY_ROOM_BGM_UPDATE_RES` |
| Opening the room | | a quest's `resultReleaseMyRoom` asks `reqMyRoomRelease`; `S2C_MY_ROOM_RELEASE_RES` |
| Room, bath and sleep wear | `MyRoom/etc/npc/roomwear.rwr` (rRoomWearParam), 14 entries | |
| The partner pawn's actions and motions | `myRoomAct.mra`, `NPCMotMyRoom.nmm`, `NPCEmoMyRoom.nem` | the partner pawn's data |

So the client holds the room's whole catalogue and the places; the server holds what the character owns, which layout it chose, and the music.

## The construction

The room is a stage with a unit of its own, which holds the furniture and its places. The diagram shows the objects involved.

```mermaid
--8<-- "diagrams/feature-my-room-furniture.mmd"
```

- **`uStageMyRoom : cUnit`** (`DD_ONLINE/prog/uStageMyRoom.h`), the room. Two states: `R0_MOVE_INIT`, `MAIN`, `EXIT`, and inside them `R1_MOVE_INIT`, `GET_LIST`, `GET_REWARD`, `GET_HISTORY`, `GET_HISTORY2`, `WAIT`, `MAIN`, `WATCH`, `GET_AVAILABLE_LIST`, `GET_RELEASE_LIST`, `EXIT` (an unnamed enum: the lists it asks the server for on entry, *inferred from the names*). It holds the partner pawn (`mPartnerPawnId`, `mPartnerPawnSlot`, `mPawnEva`, `mIsPawnInParty`; its NPC id `NPCID_PARTNER` 7100), the pawn's state (`mIsRewardEditOK`, `mIsLikabilityMax`, `mIsAlreadyPass`, `mIsLayoutFurniture`, `mIsCraftFurniture`), the equipment it shows (`mItemParam[2][7]`, `mItemParamHead[2]`), the four tables and two name packages (`mpFurnitureData`, `mpFurnitureGroup`, `mpFurnitureLayout`, `mpFurnitureItem`, `mpFurnitureGroupName`, `mpFurnitureLayoutName`), the furniture (`mpFurniture : cFurniture*`) and its menu (`mFurnitureMenuFlow`), the music (`mBgmAcquirementNoList`, `mPlayBgmAcquirementNo`) and the animals in the garden (`mpAnimalData : rAnimalData*`, `mAnimalList`, `mPatternId`, from `mAnimalPatternTbl[6]`: `PATTERN_FOREST`, `COW`, `PIG`, `RABIT`, `GRIFFIN`, `NONE`).
- **`uStageMyRoom::initFurniture`** loads the tables (a rendered body proven equivalent to the ELF's code): the places `scr\st%04d\etc\st%04d` for the current stage, `param\furniture_group`, `param\furniture_layout`, `param\furniture_item`, and the names `ui\00_message\common\furniture_group_name` and `furniture_layout_name`, then makes a `cFurniture`.
- **`cFurniture : MtObject`**, the furniture set: `mRno` (`R0_INIT`, `SETUP`, `MAIN`, `LAYOUT`), `mResult` (`RESULT_NONE`, `LIST_GET`, `LIST_OK`, `LIST_NG`, `LAYOUT`, `LAYOUT_OK`, `LAYOUT_NG`), the tables, and two lists of `Info` (`mInfoMaster`, the layout the server holds, and `mInfoDisp`, the one shown), each `Info` an item (`mItemId`), its layout (`mLayoutId`), whether it is set (`mOnOff`), its object (`mOmId`, `mpOmCtrl : cOmControl*`) and its place (`mPos`, `mAngle`).
- **The tables** (`rFurnitureItem.h`): **`cFurnitureGroup`** (`mID`, `mCameraNo`, `mGmdIdx`, `mSortNo`), a corner of the room with its camera; **`cFurnitureLayout`** (`mID`, `mGroupId`, `mIsRemovable`, `mSortNo`, `mGmdIdx`), a slot in a corner; **`cFurnitureItem`** (`mItemId`, `mLayoutId`, `mOmId`), an item that fills a slot with an object; and **`cFurnitureData`** (`mOmId`, `mPos`, `mAngle`) where each object stands.
- **`cFurnitureMenuFlow`**, the menu: `STATE_ID` (`MYROOM_LOAD`, `MYROOM_INPUT`, `MYROOM_POPUP_LOAD`, `_INPUT`, `_CANCEL`, `_DECIDE`, `_WAIT`), the group list (`nFurnitureMenuFlow::cFurnitureGroupListItems`), the layout list with its items (`cFurnitureListItems`, each `FurnitureParam`: `mName`, `mItemId`, `mSortNo`, `mLayoutId`, `mIsSet`), the camera of the group shown (`mCameraNo`) and the pawn's name, job and levels for the panel.
- **`sMyRoom : cSystem`**, the wear: `mprRoomWear : rRoomWearParam*` (loaded from the archive `MyRoom` as `RES_ID_ROOMWEAR`, a rendered body), the player's (`mPlayerRoomWear`, `mReqPlayerRoomWear`) and the pawn's (`mPawnWear`, `mPawnWearType`, `mPawnRoomWear`, `mPawnSleepWear`, `mPawnBathWear`), with `WEAR_NOTHING` -1, `WEAR_BATH` 0, `WEAR_SLEEP` 1 and `CAMERA_ROOM_WEAR` 128.

## How a layout is chosen and saved

This section follows the furniture from the server's list on entry, through the player's choice in the menu, to the layout saved back on the server.

1. **The list.** On entry the server sends the character's furniture: `S2C_FURNITURE_LIST_GET_RES`, a `CDataFurnitureLayout` per piece (`m_unItemID`, `m_unOmID`, `m_ucLayoutID`) and the room option (`m_MyRoomOption`: the music owned and playing). `cFurniture::setFurnitureLayout(list)` makes the `Info` lists (a stub; the order is *inferred from the names and the result enum*).
2. **The room.** Each set item's object (`mOmId`) stands where `st0211.fnd` places that object; `Info::createUnit` creates it.
3. **The menu.** `bootFurnitureMenu` opens `cFurnitureMenuFlow`: a group, then a layout slot, then one of the items owned for it; `changeFurniture(item_id, onoff)` changes `mInfoDisp`.
4. **Saving.** `cFurniture::sendFurniture` acts in `R0_MAIN` once the two lists are as long: it collects each item whose `mOnOff` differs between the shown and the held list, as a `CDataFurnitureLayoutData` (the item id, and its layout id when set, else 0), keeps one per layout slot, and sends them through `cNetGameServer::setFurnitureLayout`; on success `mResult` becomes `RESULT_LAYOUT` and the state `R0_LAYOUT` (IDA's decompilation; DWARF's local `vec : FurnitureLayoutDataVec`). `S2C_FURNITURE_LAYOUT_RES` answers with `m_nResult`.

## The resources

| Class | Files | Path | Who loads it |
| --- | --- | --- | --- |
| [rFurnitureData](../../reference/resource-classes/game-data-tables/rFurnitureData.md) | 1 | `MyRoom/scr/st0211/etc/st0211.fnd` | `initFurniture` (`scr\st%04d\etc\st%04d`) |
| [rFurnitureGroup](../../reference/resource-classes/game-data-tables/rFurnitureGroup.md) | 1 | `MyRoom/param/furniture_group.fng` | `initFurniture` |
| [rFurnitureLayout](../../reference/resource-classes/game-data-tables/rFurnitureLayout.md) | 1 | `MyRoom/param/furniture_layout.fnl` | `initFurniture` |
| [rFurnitureItem](../../reference/resource-classes/game-data-tables/rFurnitureItem.md) | 1 | `MyRoom/param/furniture_item.fni` | `initFurniture` |
| [rRoomWearParam](../../reference/resource-classes/game-data-tables/rRoomWearParam.md) | 1 | `MyRoom/etc/npc/roomwear.rwr` | `sMyRoom::setRoomWearResource` (`RES_ID_ROOMWEAR`) |
| [rMyRoomActParam](../../reference/resource-classes/game-data-tables/rMyRoomActParam.md) | 1 | `MyRoom/etc/npc/myRoomAct.mra` | the partner pawn's actions *(inferred from the members)* |
| [rNPCMotMyRoom](../../reference/resource-classes/animation-and-motion/rNPCMotMyRoom.md), [rNPCEmoMyRoom](../../reference/resource-classes/animation-and-motion/rNPCEmoMyRoom.md) | 1 each | `MyRoom/etc/npc/NPCMotMyRoom.nmm`, `NPCEmoMyRoom.nem` | `sNpcManager::setNPCMotMyRoomRes`, `setNPCEmoMyRoomRes` (the ELF's symbols) |
| [rAnimalData](../../reference/resource-classes/game-data-tables/rAnimalData.md) | | the garden's animals | `uStageMyRoom::mpAnimalData` |

## Naming and the tables joined

The room's tables are small and join each other by id, so one piece of furniture can be followed from its item to its object and its place. The room is stage 211: `initFurniture` names the places file after the current stage, and the one file is `st0211.fnd`. The tables join by id ([every count](../../reference/my-room/files.md)):

| Group (`mID`) | Name *(the extractor's)* | Camera | Layout slots | Items |
| --- | --- | --- | --- | --- |
| 1 | Study | 120 | 6 | 15 |
| 2 | Kitchen | 121 | 8 | 12 |
| 3 | Bed | 122 | 4 | 18 |
| 4 | Table | 123 | 6 | 14 |
| 7 | Bath | 124 | 1 | 4 |
| 8 | Interior Decoration | 125 | 2 | 8 |
| 9 | Furniture | 126 | 1 | 4 |
| 10 | Loungewear | 128 | 4 | 12 |
| 11 | Garden Furniture | 127 | 3 | 3 |

Each group's camera is its own (120 to 128). 26 of the 35 slots are removable (`mIsRemovable`); 34 slots have items, 16 of them one item and two of them eight. The 90 items are item ids 11760 to 17105 with 79 objects; the 12 loungewear items (slots 29 to 32) name object 999999, no object: they are clothes, worn through the wear table, not placed *(inferred from the shared id and the names)*. Of the 114 places in `st0211.fnd` (objects 502930 to 525120), 78 hold an item's object, and 78 of the 79 item objects have a place (, reading the file through its DWARF layout: the extractor's JSON reads each record one `u32` early, as [its class page](../../reference/resource-classes/game-data-tables/rFurnitureData.md) shows).

## Types and categories

The enums are DWARF's ([all of them](../../reference/my-room/enums.md)): `cFurniture`'s `RESULT_*` and `R0_*`, `cFurnitureMenuFlow::STATE_ID`, `uStageMyRoom`'s `PATTERN_*` and `R0_`/`R1_MOVE_*`, `sMyRoom`'s `WEAR_*`, and **`cRoomWearParam`'s type** (`TYPE_PL_ROOM` 0, `TYPE_PAWN_ROOM` 1, `TYPE_PAWN_BATH` 2, `TYPE_PAWN_SLEEP` 3). The wear table has 14 entries: 3 for the player's room wear, 3 for the pawn's, 4 bath and 4 sleep; 12 name an item, and each gives the equipment per slot and sex (`mAH_M` to `mAC_W`: head, body, arms, legs and so on for male and female *(inferred from the members' names)*).

## Client side and server side

Putting the pieces together, each side decides its own part of the room, as far as the evidence reaches.

- **The client decides** what furniture exists, which slot an item fills, where each object stands, what the cameras show, what the pawn wears in the room, the bath and bed, and how it moves.
- **The server decides** what the character owns and has set (the furniture list), whether a layout is accepted (`S2C_FURNITURE_LAYOUT_RES`), the music, and whether the room is open: a quest result `resultReleaseMyRoom` asks the server (`reqMyRoomRelease`, a rendered body), and the check `checkIsReleaseMyRoom` reads `sQuestManagerExt::isEnableMyRoom` (a rendered body). The furniture rewards of achievements come with `S2C_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_RES`. The ELF holds no server code.
- **Where the evidence stops:** `setFurnitureLayout` and `changeFurniture` are stubs, so how the held list becomes the shown one is read from the names; the request packet's name is not in the exported headers (the C2S side has 86 of DWARF's 528 classes there).

## Two pieces, file by file

Two pieces make the rest concrete: a desk, which is an object with a place, and a set of sleepwear, which is no object at all.

### The Arisen's Desk

Item 11760 "Arisen's Desk" (`furniture_item.fni`): layout slot 1, object 502930. Slot 1 (`furniture_layout.fnl`) is "Table Type" in group 1, not removable, sort 21. Group 1 (`furniture_group.fng`) is "Study", camera 120, sort 10. Object 502930 is the first place of `st0211.fnd`, at (1597.36, -71.32, -1137.86), angle (0, 0, 0). The other item for the slot is 16174 (object 503113): choosing it sends item 16174 with layout 1, and item 11760 with layout 0.

### The servant's sleepwear

Items 16131 to 16133, "Servant's Sleepwear (Type 1)" to "(Type 3)": slot 32, object 999999, in group 10 "Loungewear". The wear table's `TYPE_PAWN_SLEEP` entries name the equipment the pawn wears to bed; `sMyRoom::mPawnSleepWear` holds the one chosen.

## Sources and method

- The classes, members, enums and parameter names: the exported headers (`uStageMyRoom.h`, `sMyRoom.h`, `cFurniture.h`, `cFurnitureMenuFlow.h`, `nFurnitureMenuFlow.h`, `rFurnitureData.h`, `rFurnitureItem.h`, `rRoomWearParam.h`, `rMyRoomActParam.h`, `Protocol/PacketData/Item.h`, `Character.h`, `Protocol/UserSession/S2C.h`).
- The bodies and their counts: the reconstruction the [Home](../../index.md) page names.
- The files: the raw tree `nativePC/rom/MyRoom/` (`st0211.fnd` decoded by its DWARF layout) and ddon-extractor's JSON for the other tables. Item and group names are the extractor's.
- Corroboration only: IDA's decompilation of `cFurniture::sendFurniture` and its caller `cFurnitureMenuFlow::move`.
