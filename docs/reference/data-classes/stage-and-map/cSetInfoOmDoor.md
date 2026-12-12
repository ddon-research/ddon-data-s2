# cSetInfoOmDoor

A door, optionally tied to a [quest](../../glossary.md#quest) and to a text it shows. *([inferred](../../glossary.md#inferred): the field names)*

## At a glance

| | |
| --- | --- |
| [Base chain](../../glossary.md#base-chain) | `cSetInfoOmDoor : cSetInfoOm : cSetInfoCoord : cSetInfo : MtObject` |
| Size | 160 bytes (0xa0), the size its [DTI](../../glossary.md#dti) records |
| Kind id | 17: its index in `nLayout::SetInfoDtiTable`, the `s32` after each record's `mID` |
| Buffer | slot 7 of `rLayout::SET_INFO_ALLOC`: `rLayout::load` allocates `mSetInfoNeedNums[7]` of them in one buffer |
| Records | 391 in 166 of the 13,648 `.lot` files; by file type `_p` (391) |
| Header | [`recompilation/src/DD_ONLINE/prog/cSetInfoOm.h`](/recompilation/src/DD_ONLINE/prog/cSetInfoOm.h) |
| Held by | [rLayout](../../resource-classes/stage-and-map/rLayout.md), each record's `rLayout::SetInfo::mpInfo`; [rQuestList](../../resource-classes/game-data-other/rQuestList.md), `cQuestSet::mpSetInfo` (a `cSetInfo*` of any kind) |

## Fields

Offset, type and size are [DWARF](../../glossary.md#dwarf)'s. *Read* is the field's place among this class's own reads in its `load` and the bytes it takes in the file; *Values* count every record over the 13,648 files.

| Offset | Field | Type | Size | Read | Meaning | Values |
| --- | --- | --- | --- | --- | --- | --- |
| 0x6e | `mbPRT` | `bool` | 1 | 1: byte, 0 or 1 |  | true in 0 of 391 |
| 0x70 | `mPRTPos` | `MtVector3` | 16 | 2: 3 × f32 |  | 3 values; common: (0, 0, 0) ×389, (0, 0, -479.403) ×1, (-1392.69, -4413.99, 5951.26) ×1 |
| 0x80 | `mPRTScale` | `f32` | 4 | 3: f32 |  | always 1 |
| 0x84 | `mTextType` | `u32` | 4 | 4: u32 |  | 0 to 1; 2 values; common: 0 ×383, 1 ×8 |
| 0x88 | `mTextQuestNo` | `u32` | 4 | 5: u32 |  | 0 to 800; 3 values; common: 0 ×388, 138 ×2, 800 ×1 |
| 0x8c | `mTextNo` | `u32` | 4 | 6: u32 |  | 0 to 352; 9 values; common: 0 ×381, 138 ×3, 348 ×1, 341 ×1 |
| 0x90 | `mQuestID` | `u32` | 4 | 7: u32 |  | 0 to 70021001; 6 values; common: 0 ×334, 50205003 ×18, 50205001 ×17, 50205000 ×16 |

The door's 8th read is a second `u32` into `cSetInfoOm::mQuestFlag` (offset 0x68): The door's `load` reads a quest flag into `cSetInfoOm::mQuestFlag` before the base reads its own copy into the same member, so the second read is the one kept. In all 391 records the two copies are equal; values: 0 to 2695; 56 values; common: 0 ×334, 2684 ×3, 1489 ×1, 2549 ×1.

## In the file

A record is `rLayout::SetInfo`'s `s32 mID` and `s32` kind id 17, then its own reads → [cSetInfoOm](cSetInfoOm.md)'s reads → [cSetInfoCoord](cSetInfoCoord.md)'s reads. The record has no length: a reader must know every kind's reads to find the next record.

## Where the code reads it

`cSetInfoOmDoor::applyParam` copies the fields into the object's input, `cOmControl::InputLot`, which the object's components read; `applyInfo` hands them only to a `uOmModel` unit:

- `mbPRT` → `InputLot::mbPRT`
- `mPRTPos` → `InputLot::mPRTPos`
- `mPRTScale` → `InputLot::mPRTScale`
- `mTextType` → `InputLot::mTextType`
- `mTextQuestNo` → `InputLot::mTextQuestNo`
- `mTextNo` → `InputLot::mTextNo`
- `mQuestID` → `InputLot::mQuestID`
- `mQuestFlag` → `InputLot::mQuestFlag`

## Related

- Base: [cSetInfoOm](cSetInfoOm.md)
- The resource: [rLayout](../../resource-classes/stage-and-map/rLayout.md), and its [data model](../../resource-classes/stage-and-map/rLayout.md#data-model)
- How a [stage](../../glossary.md#stage) uses it: [Stage layouts](../../../explanation/resources/stage-layouts.md)
- All layout classes: [Layout data classes](layout.md)

## Sample

One [rLayout](../../resource-classes/stage-and-map/rLayout.md) file as a JSON document of the client's text dump, the smallest stage layout file holding a record of this kind (391 records in the client's layout files); each record's `info` names its kind (`OmDoor`): [`client/02030004-v2/stage/st0884/lot/st0884_00m00n/scr/st0884/etc/st0884_00m00n_p23.lot.json`](/client/02030004-v2/stage/st0884/lot/st0884_00m00n/scr/st0884/etc/st0884_00m00n_p23.lot.json).
