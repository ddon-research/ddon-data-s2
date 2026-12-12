# cSetInfoOmWarp

A warp point: up to three destinations, each a [stage](../../glossary.md#stage), a start position, a [quest](../../glossary.md#quest), a flag and a spot. *([inferred](../../glossary.md#inferred): the field names and values)*

## At a glance

| | |
| --- | --- |
| [Base chain](../../glossary.md#base-chain) | `cSetInfoOmWarp : cSetInfoOm : cSetInfoCoord : cSetInfo : MtObject` |
| Size | 184 bytes (0xb8), the size its [DTI](../../glossary.md#dti) records |
| Kind id | 6: its index in `nLayout::SetInfoDtiTable`, the `s32` after each record's `mID` |
| Buffer | slot 20 of `rLayout::SET_INFO_ALLOC`: `rLayout::load` allocates `mSetInfoNeedNums[20]` of them in one buffer |
| Records | 1,281 in 569 of the 13,648 `.lot` files; by file type `_p` (1,277), `_s` (4) |
| Header | [`recompilation/src/DD_ONLINE/prog/cSetInfoOm.h`](/recompilation/src/DD_ONLINE/prog/cSetInfoOm.h) |
| Held by | [rLayout](../../resource-classes/stage-and-map/rLayout.md), each record's `rLayout::SetInfo::mpInfo`; [rQuestList](../../resource-classes/game-data-other/rQuestList.md), `cQuestSet::mpSetInfo` (a `cSetInfo*` of any kind) |

## Fields

Offset, type and size are [DWARF](../../glossary.md#dwarf)'s. *Read* is the field's place among this class's own reads in its `load` and the bytes it takes in the file; *Values* count every record over the 13,648 files.

| Offset | Field | Type | Size | Read | Meaning | Values |
| --- | --- | --- | --- | --- | --- | --- |
| 0x70 | `mStageNo` | `u32[3]` | 12 | 1: u32 count, then that many u32 | The destination stages; 100 (`st0100`) is the most common first one. *(inferred: the field name and the values)* | 267 values; common: (100, 0, 0) ×244, (0, 0, 0) ×128, (886, 0, 0) ×33, (433, 0, 0) ×31 |
| 0x7c | `mStartPosNo` | `u32[3]` | 12 | 2: u32 count, then that many u32 | The start position in each destination. *(inferred: the field name)* | 129 values; common: (0, 0, 0) ×568, (1, 0, 0) ×115, (2, 0, 0) ×76, (4, 0, 0) ×62 |
| 0x88 | `mQuestNo` | `u32[3]` | 12 | 3: u32 count, then that many u32 | The quest each destination needs. *(inferred: the field name)* | 9 values; common: (0, 0, 0) ×1,269, (50204000, 0, 0) ×4, (70020001, 0, 0) ×2, (70023001, 0, 0) ×1 |
| 0x94 | `mFlagNo` | `u32[3]` | 12 | 4: u32 count, then that many u32 | The quest flag each destination needs; `applyParam` copies it as `mQuestFlagNo`. *(inferred: the field name)* | 9 values; common: (0, 0, 0) ×1,269, (2587, 0, 0) ×4, (1490, 0, 0) ×2, (1621, 0, 0) ×1 |
| 0xa0 | `mSpotId` | `u32[3]` | 12 | 5: u32 count, then that many u32 | The spot id of each destination. *(inferred: the field name)* | 159 values; common: (0, 0, 0) ×862, (524, 0, 0) ×78, (462, 0, 0) ×13, (463, 0, 0) ×12 |
| 0xac | `mTextType` | `u32` | 4 | 6: u32 | The kind of text it shows. *(inferred: the field name)* | 0 to 1; 2 values; common: 0 ×1,270, 1 ×11 |
| 0xb0 | `mTextQuestNo` | `u32` | 4 | 7: u32 | The quest of that text. *(inferred: the field name)* | always 0 |
| 0xb4 | `mTextNo` | `u32` | 4 | 8: u32 | The text's number. *(inferred: the field name)* | 0 to 716; 18 values; common: 0 ×1,226, 138 ×12, 79 ×11, 684 ×5 |

## In the file

A record is `rLayout::SetInfo`'s `s32 mID` and `s32` kind id 6, then its own reads → [cSetInfoOm](cSetInfoOm.md)'s reads → [cSetInfoCoord](cSetInfoCoord.md)'s reads. The record has no length: a reader must know every kind's reads to find the next record.

## Where the code reads it

`cSetInfoOmWarp::applyParam` copies the fields into the object's input, `cOmControl::InputLot`, which the object's components read; `applyInfo` hands them only to a `uOmModel` unit:

- `mStageNo` → `InputLot::mStageNo`
- `mStartPosNo` → `InputLot::mStartPosNo`
- `mQuestNo` → `InputLot::mQuestNo`
- `mFlagNo` → `InputLot::mQuestFlagNo`
- `mSpotId` → `InputLot::mSpotId`
- `mTextType` → `InputLot::mTextType`
- `mTextQuestNo` → `InputLot::mTextQuestNo`
- `mTextNo` → `InputLot::mTextNo`

## Related

- Base: [cSetInfoOm](cSetInfoOm.md)
- The resource: [rLayout](../../resource-classes/stage-and-map/rLayout.md), and its [data model](../../resource-classes/stage-and-map/rLayout.md#data-model)
- How a stage uses it: [Stage layouts](../../../explanation/resources/stage-layouts.md)
- All layout classes: [Layout data classes](layout.md)

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

## Sample

One [rLayout](../../resource-classes/stage-and-map/rLayout.md) file as a JSON document of the client's text dump, the smallest stage layout file holding a record of this kind (1,191 records in the client's layout files); each record's `info` names its kind (`OmWarp`): [`client/02030004-v2/stage/st0422/lot/st0422_00m00n/scr/st0422/etc/st0422_00m00n_p200.lot.json`](/client/02030004-v2/stage/st0422/lot/st0422_00m00n/scr/st0422/etc/st0422_00m00n_p200.lot.json).
