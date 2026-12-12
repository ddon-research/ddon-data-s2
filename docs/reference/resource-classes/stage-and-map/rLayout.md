---
status: reconstructed
---

# rLayout

What a [stage](../../glossary.md#stage) places, and where: enemies, NPCs, general points and 18 kinds of objects (doors, levers, ladders, treasure boxes, warps and more), one set-info record each. A stage has many layout files, split by part and time of day *([inferred](../../glossary.md#inferred) from the file names, such as `st0123_16m19n_p13`, and from `filePath2LayoutID` and `filePath2SplitID`)*. The largest class on disk after [rTexture](../texture-and-material/rTexture.md): 13,648 files.

## At a glance

| | |
| --- | --- |
| Extension | `.lot` |
| Version | 0x75, 117 (`u32` at 0x4, after the magic `lot\0`) |
| [DTI](../../glossary.md#dti) id | `0x15302ef4` |
| [Base chain](../../glossary.md#base-chain) | `rLayout : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rLayout.h`](/recompilation/src/DD_ONLINE/prog/rLayout.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 13,648 loose files; 13,648 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 13,648 of 13,648 files |
| Save | derived 13,648 of 13,648; the class has no save of its own |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rLayout::load` (0x693e60, a [harness-verified body](../../glossary.md#harness-verified)) reads through an `MtDataReader`:

1. `u32` magic, 0x746f6c (`lot\0`).
2. `u32` version, 0x75.
3. `mSetInfoNeedNums`: 22 counts, one per `rLayout::SET_INFO_ALLOC` slot (`cSetInfoEnemy`, `cSetInfoNpc`, `cSetInfoGeneralPoint`, `cSetInfoOm` and 18 of its kinds, from `cSetInfoOmBoard` to `cSetInfoOmBadStatus`). The load sizes one buffer from the first 21 and builds those objects in it; the other kinds, `cSetInfoOmBadStatus` included, are created one by one.
4. A `u32` count, then that many `SetInfo` records, each by `SetInfo::load` ([vtable slot](../../glossary.md#vtable-slot) 6, the entry, counted from 0, of the class's virtual function table that a call through a base-class pointer reaches): an `s32` `mID`, an `s32` kind id that `nLayout::getSetInfoDtiFromTable` turns into the kind's DTI, then the kind's own fields into the next free object of that kind.
5. From the file's path, `filePath2LayoutID` and `filePath2SplitID` set the layout and split ids, and `mIndex` maps each record's `mID` to its position.

The game cannot write these files: `rLayout` inherits `cResource::save`, which returns false.

## Sample values

`nativePC/rom/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00m00n_s04.lot` (600 bytes): 5 records in the extractor's `Array` list. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `Id` | `Info` | `Type` | `TypeName` |
| --- | --- | --- | --- |
| 0 | {AreaMasterNo: 0, AreaReleaseNo: 0, AreaReleaseOFF: false, AreaReleaseON: false, …} | 0 | "SetInfoOm" |
| 1 | {AreaMasterNo: 0, AreaReleaseNo: 0, AreaReleaseOFF: false, AreaReleaseON: false, …} | 0 | "SetInfoOm" |
| 2 | {AreaMasterNo: 0, AreaReleaseNo: 0, AreaReleaseOFF: false, AreaReleaseON: false, …} | 0 | "SetInfoOm" |
| 3 | {AreaMasterNo: 0, AreaReleaseNo: 0, AreaReleaseOFF: false, AreaReleaseON: false, …} | 0 | "SetInfoOm" |
| 4 | {AreaMasterNo: 0, AreaReleaseNo: 0, AreaReleaseOFF: false, AreaReleaseON: false, …} | 0 | "SetInfoOm" |

## Data model

An `rLayout` is a list of `rLayout::SetInfo` records, and each record points at one set-info: a `cSetInfo` object of one of 27 kinds that says what to place in the stage and where. The kinds and their fields have a page each under [Layout data classes](../../data-classes/stage-and-map/layout.md); [Stage layouts](../../../explanation/resources/stage-layouts.md) explains how a stage uses them.

```mermaid
--8<-- "diagrams/classes-layout-data.mmd"
```

Green: game classes (`DD_ONLINE` headers); blue: the [MT](../../glossary.md#mt) framework. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value or owns (`mpArray`, `mLinkParam`, `mFsmResource`); the plain arrow is the pointer `mpInfo`. The box of 16 more kinds stands for the `cSetInfoOm` kinds the diagram leaves out, each listed below.

### The kinds of data

Counted over the 13,648 `.lot` files of the [PC client](../../glossary.md#pc-client), build 02030004, decoded the way `rLayout::load` reads them (every file to its last byte): 94,161 records, 0 to 128 per file. A file holds one family only, and the family is the file name's type key: `_e` files hold only enemies, `_n` only NPCs, `_t` only general points, `_s` (scenery) plain objects and ladders, `_p` (plan) every other object kind.

| Kind | Places | Records | Files | File types |
| --- | --- | --- | --- | --- |
| [cSetInfoOm](../../data-classes/stage-and-map/cSetInfoOm.md) | An object model (`om`) placed in the world: scenery, gathering points, doors, warps and the other interactable objects. | 64,058 | 5,994 | `_p`, `_s` |
| [cSetInfoEnemy](../../data-classes/stage-and-map/cSetInfoEnemy.md) | An enemy spawn point. *(inferred)* | 14,442 | 2,259 | `_e` |
| [cSetInfoGeneralPoint](../../data-classes/stage-and-map/cSetInfoGeneralPoint.md) | A point with a radius and a group number. *(inferred)* | 8,565 | 2,576 | `_t` |
| [cSetInfoOmGather](../../data-classes/stage-and-map/cSetInfoOmGather.md) | A gathering point: the item list it draws from and the kind of point. *(inferred)* | 1,745 | 981 | `_p` |
| [cSetInfoNpc](../../data-classes/stage-and-map/cSetInfoNpc.md) | A non-player character: its NPC id, the FSM script it runs, its clothes, default motion and talk flags. *(inferred)* | 1,494 | 378 | `_n` |
| [cSetInfoOmWarp](../../data-classes/stage-and-map/cSetInfoOmWarp.md) | A warp point with up to three destinations. *(inferred)* | 1,281 | 569 | `_p`, `_s` |
| [cSetInfoOmTreasureBox](../../data-classes/stage-and-map/cSetInfoOmTreasureBox.md) | A treasure chest, a kind of gathering point. *(inferred)* | 1,257 | 756 | `_p` |
| [cSetInfoOmDoor](../../data-classes/stage-and-map/cSetInfoOmDoor.md) | A door, optionally tied to a [quest](../../glossary.md#quest) and a text. *(inferred)* | 391 | 166 | `_p` |
| [cSetInfoOmCtrl](../../data-classes/stage-and-map/cSetInfoOmCtrl.md) | A controller linking up to four other units. *(inferred)* | 317 | 190 | `_p` |
| [cSetInfoOmText](../../data-classes/stage-and-map/cSetInfoOmText.md) | A message point. *(inferred)* | 133 | 89 | `_p` |
| [cSetInfoOmBadStatus](../../data-classes/stage-and-map/cSetInfoOmBadStatus.md) | An area that inflicts a bad status. *(inferred)* | 84 | 30 | `_p` |
| [cSetInfoOmLadder](../../data-classes/stage-and-map/cSetInfoOmLadder.md) | A ladder with its height. *(inferred)* | 82 | 60 | `_s` |
| [cSetInfoOmOneWay](../../data-classes/stage-and-map/cSetInfoOmOneWay.md) | A one-way passage with up to four warp positions. *(inferred)* | 60 | 19 | `_p` |
| [cSetInfoOmFall](../../data-classes/stage-and-map/cSetInfoOmFall.md) | A place to fall or drop from. *(inferred)* | 44 | 18 | `_p` |
| [cSetInfoOmNav](../../data-classes/stage-and-map/cSetInfoOmNav.md) | An object that changes the navigation mesh inside a box. *(inferred)* | 34 | 11 | `_p` |
| [cSetInfoOmLever](../../data-classes/stage-and-map/cSetInfoOmLever.md) | A lever. *(inferred)* | 33 | 22 | `_p` |
| [cSetInfoOmElfSW](../../data-classes/stage-and-map/cSetInfoOmElfSW.md) | A switch that needs 1 to 4 players. *(inferred)* | 32 | 20 | `_p` |
| [cSetInfoOmBoard](../../data-classes/stage-and-map/cSetInfoOmBoard.md) | A quest board. *(inferred)* | 31 | 26 | `_p` |
| [cSetInfoOmEx](../../data-classes/stage-and-map/cSetInfoOmEx.md) | An object tied to one quest. *(inferred)* | 26 | 15 | `_p` |
| [cSetInfoOmBreakTarget](../../data-classes/stage-and-map/cSetInfoOmBreakTarget.md) | An object that breaks after 50 hits. *(inferred)* | 14 | 14 | `_p` |
| [cSetInfoOmOldDoor](../../data-classes/stage-and-map/cSetInfoOmOldDoor.md) | An older door kind with three linked units. *(inferred)* | 9 | 6 | `_p` |
| [cSetInfoOmBlock](../../data-classes/stage-and-map/cSetInfoOmBlock.md) | An object that blocks the way until a quest releases it. *(inferred)* | 8 | 5 | `_p` |
| [cSetInfoOmBowlOfLife](../../data-classes/stage-and-map/cSetInfoOmBowlOfLife.md) | A bowl of life. *(inferred)* | 7 | 7 | `_p` |
| [cSetInfoOmHeal](../../data-classes/stage-and-map/cSetInfoOmHeal.md) | A healing object. *(inferred)* | 7 | 7 | `_p` |
| [cSetInfoOmWall](../../data-classes/stage-and-map/cSetInfoOmWall.md) | A wall that cuts the navigation mesh. *(inferred)* | 7 | 4 | `_p` |
| [cSetInfoOmHakuryuu](../../data-classes/stage-and-map/cSetInfoOmHakuryuu.md) | A Hakuryuu stone. *(inferred)* | 0 | 0 | none |
| [cSetInfoOmRange](../../data-classes/stage-and-map/cSetInfoOmRange.md) | A range trigger. *(inferred)* | 0 | 0 | none |

Two facts the counts show about the format. `mSetInfoNeedNums` equals the records of each kind in 13,618 files; the other 30 hold `cSetInfoOmBadStatus` records with 0 in its slot, because `load` sizes and fills slots 0 to 20 only and creates the other kinds one by one. And the record has no length or offset: a reader must know every kind's reads to reach the next record.

### What a file name says

`filePath2LayoutID` and `filePath2SplitID` read numbers from the file's title after fixed keys, each the first match in the title (`gLot::getS32_Key`). For `st0123_16m19n_p13`:

| Part | Key | Member | Value |
| --- | --- | --- | --- |
| `st0123` | `st` | `mLayoutID.mArea` (10 bits) | 123, the stage number; `pd` files have no `st` and get -1 |
| `_16` | `_` | `mSplitID.mSplitZ` | 16 |
| `m19` | `m` | `mSplitID.mSplitX` | 19 |
| `n` | none | none | not read by the code |
| `_p13` | the first of `_s`, `_p`, `_e`, `_n`, `_t` found | `mLotType` and `mLayoutID.mGroup` | `TYPE_PLAN`, group 13 |

So a stage is cut into a grid of splits, and each split has its layout groups, one file per group and type *(inferred: the members' names)*. Over all files: 3,701 `_s` (`TYPE_SCR`), 4,734 `_p` (`TYPE_PLAN`), 2,259 `_e` (`TYPE_ENEMY`), 378 `_n` (`TYPE_NPC`) and 2,576 `_t` (`TYPE_TARGET`); 13,074 files in 289 `st` stages and 574 in 10 `pd` stages.

### A sample file, decoded whole

`stage/st0960/lot/st0960_00m00n/scr/st0960/etc/st0960_00m00n_p59.lot`, 529 bytes: stage 960, split (0, 0), plan group 59. Three records: a warp, a door tied to quest 50205001, and a plain object beside them.

| Offset | Bytes | What | Value |
| --- | --- | --- | --- |
| 0x0 | 4 | magic | 0x746f6c (`lot\0`) |
| 0x4 | 4 | version | 0x75 |
| 0x8 | 88 | `mSetInfoNeedNums[22]` | [3] cSetInfoOm = 1, [7] cSetInfoOmDoor = 1, [20] cSetInfoOmWarp = 1; the rest 0 |
| 0x60 | 4 | record count | 3 |
| 0x64 | 192 | record `mID` 0, kind 6: [cSetInfoOmWarp](../../data-classes/stage-and-map/cSetInfoOmWarp.md) | `mStageNo`, `mStartPosNo`, `mQuestNo`, `mFlagNo` and `mSpotId` each a count of 3 and three zeros; `mEnableSyncLight` true, `mEnableZone` true, `mBreakKind` 3, `mName` `om511180`, `mUnitID` 511180, `mPosition` (-2756.22, -2347.18, -119458), `mAngle` (0, 2.54283, 0), `mScale` (1, 1, 1), `mAreaHitNo` -1; every other field 0 or false |
| 0x124 | 137 | record `mID` 1, kind 17: [cSetInfoOmDoor](../../data-classes/stage-and-map/cSetInfoOmDoor.md) | `mPRTScale` 1, `mQuestID` 50205001, `mQuestFlag` 2631 (twice: the door's read and the base's), `mEnableZone` true, `mBreakKind` 3, `mName` `om522781`, `mUnitID` 522781, `mPosition` (3142.08, -2344.12, -123280), `mAngle` (0.090662, -0.88028, 0), `mScale` (1, 1, 1), `mAreaHitNo` -1; every other field 0 or false |
| 0x1ad | 100 | record `mID` 2, kind 0: [cSetInfoOm](../../data-classes/stage-and-map/cSetInfoOm.md) | `mEnableZone` true, `mBreakKind` 3, `mName` `om522780`, `mUnitID` 522780, `mPosition` (4074.12, -1284.81, -119504), `mAngle` (0, 2.36624, 0), `mScale` (1, 1, 1), `mAreaHitNo` -1; every other field 0 or false |

The statistics and this decoded file come from a decoder of the `.lot` format written from the classes' DWARF layouts and run over the client's `.lot` files.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| names | [rAIFSM](../ai-and-fsm/rAIFSM.md) | member `cSetInfoOmLever::mFSMCamEv`, a `cResPath<rAIFSM>` |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `stage/*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00m00n_s04.lot` | 600 | `stage/pd000/pd000_00/scr/pd/pd000/etc` |
| `nativePC/rom/stage/st0123/lot/st0123_16m19n/scr/st0123/etc/st0123_16m19n_p13.lot` | 700 | `stage/st0123/lot/st0123_16m19n/scr/st0123/etc` |
| `stage/pd000/pd000_00.arc:scr\pd\pd000\etc\pd000_00m00n_s04` | 160 packed, 600 unpacked | `nativePC/rom/stage/pd000` |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md) and [Enemies and spawning](../../../explanation/features/enemies.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00m00n_s04.lot.json`](/client/02030004-v2/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00m00n_s04.lot.json).
