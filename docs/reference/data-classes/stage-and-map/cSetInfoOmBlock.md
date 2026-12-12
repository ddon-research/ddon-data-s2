# cSetInfoOmBlock

An object that blocks the way until a [quest](../../glossary.md#quest) releases it. *([inferred](../../glossary.md#inferred): the name and the quest ids it holds)*

## At a glance

| | |
| --- | --- |
| [Base chain](../../glossary.md#base-chain) | `cSetInfoOmBlock : cSetInfoOm : cSetInfoCoord : cSetInfo : MtObject` |
| Size | 120 bytes (0x78), the size its [DTI](../../glossary.md#dti) records |
| Kind id | 22: its index in `nLayout::SetInfoDtiTable`, the `s32` after each record's `mID` |
| Buffer | none: `rLayout::SetInfo::load` creates each one with `newInstance` and keeps it in `mSetInfoSingleNewArray` |
| Records | 8 in 5 of the 13,648 `.lot` files; by file type `_p` (8) |
| Header | [`recompilation/src/DD_ONLINE/prog/cSetInfoOm.h`](/recompilation/src/DD_ONLINE/prog/cSetInfoOm.h) |
| Held by | [rLayout](../../resource-classes/stage-and-map/rLayout.md), each record's `rLayout::SetInfo::mpInfo`; [rQuestList](../../resource-classes/game-data-other/rQuestList.md), `cQuestSet::mpSetInfo` (a `cSetInfo*` of any kind) |

## Fields

Offset, type and size are [DWARF](../../glossary.md#dwarf)'s. *Read* is the field's place among this class's own reads in its `load` and the bytes it takes in the file; *Values* count every record over the 13,648 files.

| Offset | Field | Type | Size | Read | Meaning | Values |
| --- | --- | --- | --- | --- | --- | --- |
| 0x70 | `mQuestID` | `u32` | 4 | 1: u32 |  | 0 to 70022001; 2 values; common: 70022001 ×7, 0 ×1 |

## In the file

A record is `rLayout::SetInfo`'s `s32 mID` and `s32` kind id 22, then its own reads → [cSetInfoOm](cSetInfoOm.md)'s reads → [cSetInfoCoord](cSetInfoCoord.md)'s reads. The record has no length: a reader must know every kind's reads to find the next record.

## Where the code reads it

`cSetInfoOmBlock::applyParam` copies the fields into the object's input, `cOmControl::InputLot`, which the object's components read; `applyInfo` hands them only to a `uOmModel` unit:

- `mQuestID` → `InputLot::mQuestID`

## Related

- Base: [cSetInfoOm](cSetInfoOm.md)
- The resource: [rLayout](../../resource-classes/stage-and-map/rLayout.md), and its [data model](../../resource-classes/stage-and-map/rLayout.md#data-model)
- How a [stage](../../glossary.md#stage) uses it: [Stage layouts](../../../explanation/resources/stage-layouts.md)
- All layout classes: [Layout data classes](layout.md)

## Sample

One [rLayout](../../resource-classes/stage-and-map/rLayout.md) file as a JSON document of the client's text dump, the smallest stage layout file holding a record of this kind (7 records in the client's layout files); each record's `info` names its kind (`OmBlock`): [`client/02030004-v2/stage/st0120/lot/st0120_17m25n/scr/st0120/etc/st0120_17m25n_p22.lot.json`](/client/02030004-v2/stage/st0120/lot/st0120_17m25n/scr/st0120/etc/st0120_17m25n_p22.lot.json).
