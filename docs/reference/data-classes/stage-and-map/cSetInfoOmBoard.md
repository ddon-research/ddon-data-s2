# cSetInfoOmBoard

A [quest](../../glossary.md#quest) board: `om522140` in 28 of its 31 records. *([inferred](../../glossary.md#inferred): the unit names; [ddon-extractor](../../glossary.md#ddon-extractor)'s [season](../../glossary.md#season) 2 classes name 522140 `OM_ID_QUEST_BOARD`)*

## At a glance

| | |
| --- | --- |
| [Base chain](../../glossary.md#base-chain) | `cSetInfoOmBoard : cSetInfoOm : cSetInfoCoord : cSetInfo : MtObject` |
| Size | 120 bytes (0x78), the size its [DTI](../../glossary.md#dti) records |
| Kind id | 8: its index in `nLayout::SetInfoDtiTable`, the `s32` after each record's `mID` |
| Buffer | slot 4 of `rLayout::SET_INFO_ALLOC`: `rLayout::load` allocates `mSetInfoNeedNums[4]` of them in one buffer |
| Records | 31 in 26 of the 13,648 `.lot` files; by file type `_p` (31) |
| Header | [`recompilation/src/DD_ONLINE/prog/cSetInfoOm.h`](/recompilation/src/DD_ONLINE/prog/cSetInfoOm.h) |
| Held by | [rLayout](../../resource-classes/stage-and-map/rLayout.md), each record's `rLayout::SetInfo::mpInfo`; [rQuestList](../../resource-classes/game-data-other/rQuestList.md), `cQuestSet::mpSetInfo` (a `cSetInfo*` of any kind) |

## Fields

Offset, type and size are [DWARF](../../glossary.md#dwarf)'s. *Read* is the field's place among this class's own reads in its `load` and the bytes it takes in the file; *Values* count every record over the 13,648 files.

| Offset | Field | Type | Size | Read | Meaning | Values |
| --- | --- | --- | --- | --- | --- | --- |
| 0x70 | `mBoardID` | `u32` | 4 | 1: u32 |  | 0 to 25; 26 values; common: 1 ×4, 24 ×2, 0 ×2, 25 ×1 |

## In the file

A record is `rLayout::SetInfo`'s `s32 mID` and `s32` kind id 8, then its own reads → [cSetInfoOm](cSetInfoOm.md)'s reads → [cSetInfoCoord](cSetInfoCoord.md)'s reads. The record has no length: a reader must know every kind's reads to find the next record.

## Where the code reads it

`cSetInfoOmBoard::applyParam` copies the fields into the object's input, `cOmControl::InputLot`, which the object's components read; `applyInfo` hands them only to a `uOmModel` unit:

- `mBoardID` → `InputLot::mBoardID`

## Related

- Base: [cSetInfoOm](cSetInfoOm.md)
- The resource: [rLayout](../../resource-classes/stage-and-map/rLayout.md), and its [data model](../../resource-classes/stage-and-map/rLayout.md#data-model)
- How a [stage](../../glossary.md#stage) uses it: [Stage layouts](../../../explanation/resources/stage-layouts.md)
- All layout classes: [Layout data classes](layout.md)

## Sample

One [rLayout](../../resource-classes/stage-and-map/rLayout.md) file as a JSON document of the client's text dump, the smallest stage layout file holding a record of this kind (31 records in the client's layout files); each record's `info` names its kind (`OmBoard`): [`client/02030004-v2/stage/st0801/lot/st0801_02m00n/scr/st0801/etc/st0801_02m00n_p202.lot.json`](/client/02030004-v2/stage/st0801/lot/st0801_02m00n/scr/st0801/etc/st0801_02m00n_p202.lot.json).
