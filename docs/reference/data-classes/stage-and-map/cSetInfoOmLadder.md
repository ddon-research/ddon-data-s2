# cSetInfoOmLadder

A ladder with its height. *([inferred](../../glossary.md#inferred): the field names)*

## At a glance

| | |
| --- | --- |
| [Base chain](../../glossary.md#base-chain) | `cSetInfoOmLadder : cSetInfoOm : cSetInfoCoord : cSetInfo : MtObject` |
| Size | 120 bytes (0x78), the size its [DTI](../../glossary.md#dti) records |
| Kind id | 5: its index in `nLayout::SetInfoDtiTable`, the `s32` after each record's `mID` |
| Buffer | slot 14 of `rLayout::SET_INFO_ALLOC`: `rLayout::load` allocates `mSetInfoNeedNums[14]` of them in one buffer |
| Records | 82 in 60 of the 13,648 `.lot` files; by file type `_s` (82) |
| Header | [`recompilation/src/DD_ONLINE/prog/cSetInfoOm.h`](/recompilation/src/DD_ONLINE/prog/cSetInfoOm.h) |
| Held by | [rLayout](../../resource-classes/stage-and-map/rLayout.md), each record's `rLayout::SetInfo::mpInfo`; [rQuestList](../../resource-classes/game-data-other/rQuestList.md), `cQuestSet::mpSetInfo` (a `cSetInfo*` of any kind) |

## Fields

Offset, type and size are [DWARF](../../glossary.md#dwarf)'s. *Read* is the field's place among this class's own reads in its `load` and the bytes it takes in the file; *Values* count every record over the 13,648 files.

| Offset | Field | Type | Size | Read | Meaning | Values |
| --- | --- | --- | --- | --- | --- | --- |
| 0x70 | `mHeight` | `u32` | 4 | 1: u32 |  | 5 to 23; 14 values; common: 10 ×24, 15 ×22, 5 ×7, 9 ×7 |

## In the file

A record is `rLayout::SetInfo`'s `s32 mID` and `s32` kind id 5, then its own reads → [cSetInfoOm](cSetInfoOm.md)'s reads → [cSetInfoCoord](cSetInfoCoord.md)'s reads. The record has no length: a reader must know every kind's reads to find the next record.

## Where the code reads it

`cSetInfoOmLadder::applyParam` copies the fields into the object's input, `cOmControl::InputLot`, which the object's components read; `applyInfo` hands them only to a `uOmModel` unit:

- `mHeight` → `InputLot::mHeight`

## Related

- Base: [cSetInfoOm](cSetInfoOm.md)
- The resource: [rLayout](../../resource-classes/stage-and-map/rLayout.md), and its [data model](../../resource-classes/stage-and-map/rLayout.md#data-model)
- How a [stage](../../glossary.md#stage) uses it: [Stage layouts](../../../explanation/resources/stage-layouts.md)
- All layout classes: [Layout data classes](layout.md)

## Sample

One [rLayout](../../resource-classes/stage-and-map/rLayout.md) file as a JSON document of the client's text dump, the smallest stage layout file holding a record of this kind (68 records in the client's layout files); each record's `info` names its kind (`OmLadder`): [`client/02030004-v2/stage/pd003/pd003_ver2_21/scr/pd/pd003/etc/pd003_21m00n_s05.lot.json`](/client/02030004-v2/stage/pd003/pd003_ver2_21/scr/pd/pd003/etc/pd003_21m00n_s05.lot.json).
