# cSetInfoOm

An object model (`om`) placed in the world: scenery, gathering points, doors, warps and the other interactable objects. Plain `cSetInfoOm` records are the most common kind (64,058); the 23 derived kinds add the fields their object needs, read before these.

## At a glance

| | |
| --- | --- |
| [Base chain](../../glossary.md#base-chain) | `cSetInfoOm : cSetInfoCoord : cSetInfo : MtObject` |
| Size | 112 bytes (0x70), the size its [DTI](../../glossary.md#dti) records |
| Kind id | 0: its index in `nLayout::SetInfoDtiTable`, the `s32` after each record's `mID` |
| Buffer | slot 3 of `rLayout::SET_INFO_ALLOC`: `rLayout::load` allocates `mSetInfoNeedNums[3]` of them in one buffer |
| Records | 64,058 in 5,994 of the 13,648 `.lot` files; by file type `_p` (13,171), `_s` (50,887) |
| Header | [`recompilation/src/DD_ONLINE/prog/cSetInfoOm.h`](/recompilation/src/DD_ONLINE/prog/cSetInfoOm.h) |
| Held by | [rLayout](../../resource-classes/stage-and-map/rLayout.md), each record's `rLayout::SetInfo::mpInfo`; [rQuestList](../../resource-classes/game-data-other/rQuestList.md), `cQuestSet::mpSetInfo` (a `cSetInfo*` of any kind) |

## Fields

Offset, type and size are [DWARF](../../glossary.md#dwarf)'s. *Read* is the field's place among this class's own reads in its `load` and the bytes it takes in the file; *Values* count every record over the 13,648 files.

| Offset | Field | Type | Size | Read | Meaning | Values |
| --- | --- | --- | --- | --- | --- | --- |
| 0x44 | `mDisableEffect` | `bool` | 1 | 1: byte, 0 or 1 | Turns off the object's effect; true in 1,253 records. *([inferred](../../glossary.md#inferred): the field name)* | true in 1,253 of 64,058 |
| 0x45 | `mDisableOnlyEffect` | `bool` | 1 | 2: byte, 0 or 1 | Turns off the effect alone. *(inferred: the field name)* | true in 39 of 64,058 |
| 0x46 | `mOpenFlag` | `bool` | 1 | 3: byte, 0 or 1 | Starts the object open. *(inferred: the field name)* | true in 68 of 64,058 |
| 0x47 | `mEnableSyncLight` | `bool` | 1 | 4: byte, 0 or 1 | Syncs the object's light; true in 948 records. *(inferred: the field name)* | true in 948 of 64,058 |
| 0x48 | `mEnableZone` | `bool` | 1 | 5: byte, 0 or 1 | Puts the object in its zone; true in 99%. *(inferred: the field name)* | true in 63,414 of 64,058 |
| 0x4c | `mInitMtnNo` | `u32` | 4 | 6: u32 | The motion it starts in; 0 or 1. *(inferred: the field name)* | 0 to 1; 2 values; common: 0 ×64,027, 1 ×31 |
| 0x50 | `mAreaMasterNo` | `u32` | 4 | 7: u32 | An [area master](../../glossary.md#area-master)'s number. `applyParam` copies it into `cOmControl::InputLot`, and `cpOmComponent` asks `sQuestManagerExt::isAreaRelease` with it when it is not 0. | 0 to 1158058272; 23 values; common: 0 ×64,027, 505 ×3, 921 ×3, 950 ×3 |
| 0x54 | `mAreaReleaseNo` | `u16` | 2 | 8: u16 | An area release number. *(inferred: the field name)* | 0 to 4095; 8 values; common: 0 ×63,983, 715 ×45, 703 ×11, 711 ×7 |
| 0x56 | `mAreaReleaseON` | `bool` | 1 | 9: byte, 0 or 1 | Shown when the area is released. *(inferred: the field name)* | true in 61 of 64,058 |
| 0x57 | `mAreaReleaseOFF` | `bool` | 1 | 10: byte, 0 or 1 | Hidden when the area is released. *(inferred: the field name)* | true in 15 of 64,058 |
| 0x58 | `mWarpPointId` | `u32` | 4 | 11: u32 | A warp point id; 0 in 99.9%. *(inferred: the field name)* | 0 to 3315487902; 63 values; common: 0 ×63,966, 1 ×11, 22 ×3, 2 ×2 |
| 0x5c | `mKeyNo` | `u32` | 4 | 12: u32 | The key item it needs; 0 in 99.9%, 9429 and 9066 the others. *(inferred: the field name)* | 0 to 9429; 4 values; common: 0 ×64,018, 9429 ×26, 9066 ×13, 1044 ×1 |
| 0x60 | `mIsBreakLink` | `bool` | 1 | 13: byte, 0 or 1 | Links the object to a breakable group. *(inferred: the field name)* | true in 287 of 64,058 |
| 0x61 | `mIsBreakQuest` | `bool` | 1 | 14: byte, 0 or 1 | Ties breaking to a [quest](../../glossary.md#quest); false in every record. *(inferred: the field name)* | true in 0 of 64,058 |
| 0x62 | `mBreakKind` | `u16` | 2 | 15: u16 | A unit kind; 3, `nLayout::U_OM`, in every record. *(inferred: the values against `nLayout::U_KIND`)* | always 3 |
| 0x64 | `mBreakGroup` | `u16` | 2 | 16: u16 | With `mBreakKind` and `mBreakID`, the unit that breaks it. *(inferred: the field name)* | 0 to 255; 24 values; common: 0 ×63,801, 10 ×90, 11 ×34, 12 ×28 |
| 0x66 | `mBreakID` | `u16` | 2 | 17: u16 | See `mBreakGroup`. *(inferred: the field name)* | 0 to 57; 32 values; common: 0 ×63,803, 2 ×29, 1 ×24, 11 ×17 |
| 0x68 | `mQuestFlag` | `u32` | 4 | 18: u32 | A quest flag; 0 in all but 2 records of plain `cSetInfoOm`. *(inferred: the field name)* | 0 to 2714; 3 values; common: 0 ×64,056, 2713 ×1, 2714 ×1 |
| 0x6c | `mIsNoSbc` | `bool` | 1 | 19: byte, 0 or 1 | Leaves the object without collision. *(inferred: the field name)* | true in 190 of 64,058 |
| 0x6d | `mIsMyQuest` | `bool` | 1 | 20: byte, 0 or 1 | Shows it only for the player's own quest; false in every record. *(inferred: the field name)* | true in 0 of 64,058 |

The *Values* column above counts plain `cSetInfoOm` records. By kind, for the four kinds with the most records:

| Field | [cSetInfoOm](cSetInfoOm.md) (64,058) | [cSetInfoOmGather](cSetInfoOmGather.md) (1,745) | [cSetInfoOmWarp](cSetInfoOmWarp.md) (1,281) | [cSetInfoOmTreasureBox](cSetInfoOmTreasureBox.md) (1,257) |
| --- | --- | --- | --- | --- |
| `mDisableEffect` | true in 1,253 of 64,058 | true in 0 of 1,745 | true in 10 of 1,281 | true in 1 of 1,257 |
| `mDisableOnlyEffect` | true in 39 of 64,058 | true in 0 of 1,745 | true in 0 of 1,281 | true in 0 of 1,257 |
| `mOpenFlag` | true in 68 of 64,058 | true in 0 of 1,745 | true in 0 of 1,281 | true in 0 of 1,257 |
| `mEnableSyncLight` | true in 948 of 64,058 | true in 0 of 1,745 | true in 341 of 1,281 | true in 0 of 1,257 |
| `mEnableZone` | true in 63,414 of 64,058 | true in 1,745 of 1,745 | true in 1,223 of 1,281 | true in 1,257 of 1,257 |
| `mInitMtnNo` | 0 to 1; 2 values; common: 0 ×64,027, 1 ×31 | always 0 | always 0 | always 0 |
| `mAreaMasterNo` | 0 to 1158058272; 23 values; common: 0 ×64,027, 505 ×3, 921 ×3, 950 ×3 | always 0 | 0 to 959; 70 values; common: 0 ×1,206, 546 ×2, 497 ×2, 499 ×2 | always 0 |
| `mAreaReleaseNo` | 0 to 4095; 8 values; common: 0 ×63,983, 715 ×45, 703 ×11, 711 ×7 | always 0 | 0 to 912; 2 values; common: 0 ×1,279, 912 ×2 | always 0 |
| `mAreaReleaseON` | true in 61 of 64,058 | true in 0 of 1,745 | true in 1 of 1,281 | true in 0 of 1,257 |
| `mAreaReleaseOFF` | true in 15 of 64,058 | true in 0 of 1,745 | true in 1 of 1,281 | true in 0 of 1,257 |
| `mWarpPointId` | 0 to 3315487902; 63 values; common: 0 ×63,966, 1 ×11, 22 ×3, 2 ×2 | always 0 | always 0 | always 0 |
| `mKeyNo` | 0 to 9429; 4 values; common: 0 ×64,018, 9429 ×26, 9066 ×13, 1044 ×1 | always 0 | 0 to 14444; 9 values; common: 0 ×1,213, 1044 ×40, 14192 ×8, 14189 ×6 | 0 to 9429; 2 values; common: 0 ×1,251, 9429 ×6 |
| `mIsBreakLink` | true in 287 of 64,058 | true in 0 of 1,745 | true in 0 of 1,281 | true in 0 of 1,257 |
| `mIsBreakQuest` | true in 0 of 64,058 | true in 0 of 1,745 | true in 0 of 1,281 | true in 0 of 1,257 |
| `mBreakKind` | always 3 | always 3 | 3 to 4; 2 values; common: 3 ×1,280, 4 ×1 | always 3 |
| `mBreakGroup` | 0 to 255; 24 values; common: 0 ×63,801, 10 ×90, 11 ×34, 12 ×28 | always 0 | always 0 | always 0 |
| `mBreakID` | 0 to 57; 32 values; common: 0 ×63,803, 2 ×29, 1 ×24, 11 ×17 | always 0 | always 0 | always 0 |
| `mQuestFlag` | 0 to 2714; 3 values; common: 0 ×64,056, 2713 ×1, 2714 ×1 | always 0 | 0 to 2564; 13 values; common: 0 ×1,265, 1545 ×2, 1489 ×2, 2400 ×2 | always 0 |
| `mIsNoSbc` | true in 190 of 64,058 | true in 0 of 1,745 | true in 4 of 1,281 | true in 0 of 1,257 |
| `mIsMyQuest` | true in 0 of 64,058 | true in 0 of 1,745 | true in 6 of 1,281 | true in 0 of 1,257 |

## In the file

A record is `rLayout::SetInfo`'s `s32 mID` and `s32` kind id 0, then its own reads → [cSetInfoCoord](cSetInfoCoord.md)'s reads. The record has no length: a reader must know every kind's reads to find the next record.

## Related

- Base: [cSetInfoCoord](cSetInfoCoord.md)
- Derived: [cSetInfoOmBadStatus](cSetInfoOmBadStatus.md), [cSetInfoOmBlock](cSetInfoOmBlock.md), [cSetInfoOmBoard](cSetInfoOmBoard.md), [cSetInfoOmBowlOfLife](cSetInfoOmBowlOfLife.md), [cSetInfoOmBreakTarget](cSetInfoOmBreakTarget.md), [cSetInfoOmCtrl](cSetInfoOmCtrl.md), [cSetInfoOmDoor](cSetInfoOmDoor.md), [cSetInfoOmElfSW](cSetInfoOmElfSW.md), [cSetInfoOmEx](cSetInfoOmEx.md), [cSetInfoOmFall](cSetInfoOmFall.md), [cSetInfoOmGather](cSetInfoOmGather.md), [cSetInfoOmHakuryuu](cSetInfoOmHakuryuu.md), [cSetInfoOmHeal](cSetInfoOmHeal.md), [cSetInfoOmLadder](cSetInfoOmLadder.md), [cSetInfoOmLever](cSetInfoOmLever.md), [cSetInfoOmNav](cSetInfoOmNav.md), [cSetInfoOmOldDoor](cSetInfoOmOldDoor.md), [cSetInfoOmRange](cSetInfoOmRange.md), [cSetInfoOmText](cSetInfoOmText.md), [cSetInfoOmWall](cSetInfoOmWall.md), [cSetInfoOmWarp](cSetInfoOmWarp.md)
- The resource: [rLayout](../../resource-classes/stage-and-map/rLayout.md), and its [data model](../../resource-classes/stage-and-map/rLayout.md#data-model)
- How a [stage](../../glossary.md#stage) uses it: [Stage layouts](../../../explanation/resources/stage-layouts.md)
- All layout classes: [Layout data classes](layout.md)

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md) and [Enemies and spawning](../../../explanation/features/enemies.md).

## Sample

One [rLayout](../../resource-classes/stage-and-map/rLayout.md) file as a JSON document of the client's text dump, the smallest stage layout file holding a record of this kind (59,264 records in the client's layout files); each record's `info` names its kind (`Om`): [`client/02030004-v2/stage/st0435/lot/st0435_00m00n/scr/st0435/etc/st0435_00m00n_p01.lot.json`](/client/02030004-v2/stage/st0435/lot/st0435_00m00n/scr/st0435/etc/st0435_00m00n_p01.lot.json).
