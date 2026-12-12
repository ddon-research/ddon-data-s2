# cSetInfoNpc

A non-player character standing in the world: its NPC id, the FSM script it runs, its clothes, default motion and talk flags. *([inferred](../../glossary.md#inferred): the field names; the FSM path from `cSetInfoNpc::save`, which writes `mFsmResource`'s name in the string's place)*

## At a glance

| | |
| --- | --- |
| [Base chain](../../glossary.md#base-chain) | `cSetInfoNpc : cSetInfoCharacter : cSetInfoCoord : cSetInfo : MtObject` |
| Size | 120 bytes (0x78), the size its [DTI](../../glossary.md#dti) records |
| Kind id | 2: its index in `nLayout::SetInfoDtiTable`, the `s32` after each record's `mID` |
| Buffer | slot 1 of `rLayout::SET_INFO_ALLOC`: `rLayout::load` allocates `mSetInfoNeedNums[1]` of them in one buffer |
| Records | 1,494 in 378 of the 13,648 `.lot` files; by file type `_n` (1,494) |
| Header | [`recompilation/src/DD_ONLINE/prog/cSetInfoNpc.h`](/recompilation/src/DD_ONLINE/prog/cSetInfoNpc.h) |
| Held by | [rLayout](../../resource-classes/stage-and-map/rLayout.md), each record's `rLayout::SetInfo::mpInfo`; [rQuestList](../../resource-classes/game-data-other/rQuestList.md), `cQuestSet::mpSetInfo` (a `cSetInfo*` of any kind) |

## Fields

Offset, type and size are [DWARF](../../glossary.md#dwarf)'s. *Read* is the field's place among this class's own reads in its `load` and the bytes it takes in the file; *Values* count every record over the 13,648 files.

| Offset | Field | Type | Size | Read | Meaning | Values |
| --- | --- | --- | --- | --- | --- | --- |
| 0x44 | `mNpcId` | `s32` | 4 | 1: s32 | The NPC's id, 2 to 9010; 6000 to 6003 are the most common. *(inferred: the field name)* | 2 to 9010; 445 values; common: 6000 ×169, 6001 ×77, 6002 ×76, 6003 ×75 |
| 0x48 | `mFilePath` | `MtString` | 8 | 2: string to a zero byte | The path of the NPC's FSM script, such as `event\st0100\ev040\fsm\n0015`; empty in 428 records. `cSetInfoNpc::save` writes `mFsmResource`'s name in its place. | 1,051 values; common: empty ×428, `event\st0100\ev040\fsm\n0015` ×2, `event\st0100\ev045\fsm\n0505` ×2, `event\st0100\ev045\fsm\n0504` ×2 |
| 0x50 | `mFsmResource` | `cFSMRelate` | 24 | not read | *Not in the file:* the FSM the NPC runs (`cFSMRelate`); the load reads its name into `mFilePath`, and the save writes `mFsmResource`'s name. |  |
| 0x68 | `mIsCommunicate` | `bool` | 1 | 3: byte, 0 or 1 | Whether the player can talk to the NPC; true in 14 records. *(inferred: the field name)* | true in 14 of 1,494 |
| 0x69 | `mClothType` | `u8` | 1 | 4: u8 | The clothes variant; 0 in 98%. *(inferred: the field name)* | 0 to 255; 6 values; common: 0 ×1,465, 1 ×15, 100 ×11, 3 ×1 |
| 0x6a | `mDefNPCMotCategory` | `s8` | 1 | 5: s8 | The default motion's category; -1 for none. *(inferred: the field name)* | -1 to 5; 7 values; common: 0 ×1,050, 1 ×290, 5 ×57, -1 ×34 |
| 0x6b | `mDefNPCMotNo` | `s8` | 1 | 6: s8 | The default motion's number in its category; -1 for none. *(inferred: the field name)* | -1 to 123; 92 values; common: -1 ×1,084, 121 ×20, 87 ×19, 123 ×18 |
| 0x6c | `mLantern` | `u8` | 1 | 9: u8 | Whether the NPC carries a lantern; 1 in 12 records. *(inferred: the field name)* | 0 to 1; 2 values; common: 0 ×1,482, 1 ×12 |
| 0x6e | `mThinkIndex` | `u16` | 2 | 7: u16 | The NPC's AI think table index; 0 in 99%. *(inferred: the field name)* | 0 to 800; 8 values; common: 0 ×1,480, 103 ×4, 600 ×3, 101 ×3 |
| 0x70 | `mJobLv` | `u16` | 2 | 8: u16 | A job level for NPCs that show one; 0 in 99%. *(inferred: the field name)* | 0 to 75; 13 values; common: 0 ×1,480, 70 ×2, 75 ×2, 30 ×1 |
| 0x72 | `mDisableScrAdj` | `bool` | 1 | 10: byte, 0 or 1 | Turns off the adjustment to the scenery. *(inferred: the field name)* | true in 25 of 1,494 |
| 0x73 | `mDisableLedgerFinger` | `bool` | 1 | 11: byte, 0 or 1 | Turns off the ledge finger IK; false in every record. *(inferred: the field name)* | true in 0 of 1,494 |
| 0x74 | `mIsForceListTalk` | `bool` | 1 | 12: byte, 0 or 1 | Forces the list form of talk; false in every record. *(inferred: the field name)* | true in 0 of 1,494 |
| 0x75 | `mIsAttand` | `bool` | 1 | 13: byte, 0 or 1 | Marks an attendant NPC. *(inferred: the field name)* | true in 15 of 1,494 |
| 0x76 | `mDisableTouchAction` | `bool` | 1 | 14: byte, 0 or 1 | Turns off the touch reaction. *(inferred: the field name)* | true in 15 of 1,494 |
| 0x77 | `mDispElseQuestTalk` | `bool` | 1 | 15: byte, 0 or 1 | Shows the talk of other [quests](../../glossary.md#quest); true in 99.5%. *(inferred: the field name)* | true in 1,487 of 1,494 |

## In the file

A record is `rLayout::SetInfo`'s `s32 mID` and `s32` kind id 2, then its own reads → [cSetInfoCoord](cSetInfoCoord.md)'s reads. The record has no length: a reader must know every kind's reads to find the next record.

## Related

- Base: [cSetInfoCharacter](cSetInfoCharacter.md)
- The resource: [rLayout](../../resource-classes/stage-and-map/rLayout.md), and its [data model](../../resource-classes/stage-and-map/rLayout.md#data-model)
- How a [stage](../../glossary.md#stage) uses it: [Stage layouts](../../../explanation/resources/stage-layouts.md)
- All layout classes: [Layout data classes](layout.md)

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

## Sample

One [rLayout](../../resource-classes/stage-and-map/rLayout.md) file as a JSON document of the client's text dump, the smallest stage layout file holding a record of this kind (1,492 records in the client's layout files); each record's `info` names its kind (`Npc`): [`client/02030004-v2/stage/st0100/lot/st0100_50m30n/scr/st0100/etc/st0100_50m30n_n107.lot.json`](/client/02030004-v2/stage/st0100/lot/st0100_50m30n/scr/st0100/etc/st0100_50m30n_n107.lot.json).
