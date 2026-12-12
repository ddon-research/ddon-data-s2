# cSetInfoOmText

A message point: the text it shows. *([inferred](../../glossary.md#inferred): the field names; [ddon-extractor](../../glossary.md#ddon-extractor)'s [season](../../glossary.md#season) 2 classes name its main unit 522570 `OM_ID_CMN_MSG_POINT`)*

## At a glance

| | |
| --- | --- |
| [Base chain](../../glossary.md#base-chain) | `cSetInfoOmText : cSetInfoOm : cSetInfoCoord : cSetInfo : MtObject` |
| Size | 128 bytes (0x80), the size its [DTI](../../glossary.md#dti) records |
| Kind id | 14: its index in `nLayout::SetInfoDtiTable`, the `s32` after each record's `mID` |
| Buffer | slot 18 of `rLayout::SET_INFO_ALLOC`: `rLayout::load` allocates `mSetInfoNeedNums[18]` of them in one buffer |
| Records | 133 in 89 of the 13,648 `.lot` files; by file type `_p` (133) |
| Header | [`recompilation/src/DD_ONLINE/prog/cSetInfoOm.h`](/recompilation/src/DD_ONLINE/prog/cSetInfoOm.h) |
| Held by | [rLayout](../../resource-classes/stage-and-map/rLayout.md), each record's `rLayout::SetInfo::mpInfo`; [rQuestList](../../resource-classes/game-data-other/rQuestList.md), `cQuestSet::mpSetInfo` (a `cSetInfo*` of any kind) |

## Fields

Offset, type and size are [DWARF](../../glossary.md#dwarf)'s. *Read* is the field's place among this class's own reads in its `load` and the bytes it takes in the file; *Values* count every record over the 13,648 files.

| Offset | Field | Type | Size | Read | Meaning | Values |
| --- | --- | --- | --- | --- | --- | --- |
| 0x70 | `mTextNo` | `u32` | 4 | 1: u32 |  | 0 to 100099; 129 values; common: 109 ×4, 0 ×2, 545 ×1, 556 ×1 |
| 0x74 | `mTextQuestNo` | `u32` | 4 | 2: u32 |  | 0 to 691; 3 values; common: 0 ×131, 691 ×1, 690 ×1 |
| 0x78 | `mTextType` | `u32` | 4 | 3: u32 |  | always 1 |

## In the file

A record is `rLayout::SetInfo`'s `s32 mID` and `s32` kind id 14, then its own reads → [cSetInfoOm](cSetInfoOm.md)'s reads → [cSetInfoCoord](cSetInfoCoord.md)'s reads. The record has no length: a reader must know every kind's reads to find the next record.

## Where the code reads it

`cSetInfoOmText::applyParam` copies the fields into the object's input, `cOmControl::InputLot`, which the object's components read; `applyInfo` hands them only to a `uOmModel` unit:

- `mTextNo` → `InputLot::mTextNo`
- `mTextQuestNo` → `InputLot::mTextQuestNo`
- `mTextType` → `InputLot::mTextType`

## Related

- Base: [cSetInfoOm](cSetInfoOm.md)
- The resource: [rLayout](../../resource-classes/stage-and-map/rLayout.md), and its [data model](../../resource-classes/stage-and-map/rLayout.md#data-model)
- How a [stage](../../glossary.md#stage) uses it: [Stage layouts](../../../explanation/resources/stage-layouts.md)
- All layout classes: [Layout data classes](layout.md)

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md).

## Sample

One [rLayout](../../resource-classes/stage-and-map/rLayout.md) file as a JSON document of the client's text dump, the smallest stage layout file holding a record of this kind (133 records in the client's layout files); each record's `info` names its kind (`OmText`): [`client/02030004-v2/stage/st0527/lot/st0527_00m00n/scr/st0527/etc/st0527_00m00n_p30.lot.json`](/client/02030004-v2/stage/st0527/lot/st0527_00m00n/scr/st0527/etc/st0527_00m00n_p30.lot.json).
