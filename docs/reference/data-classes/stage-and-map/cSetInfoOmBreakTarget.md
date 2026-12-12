# cSetInfoOmBreakTarget

An object that breaks after a number of hits (`mBreakHitNum`, 50 in every record). *([inferred](../../glossary.md#inferred): the field names and values)*

## At a glance

| | |
| --- | --- |
| [Base chain](../../glossary.md#base-chain) | `cSetInfoOmBreakTarget : cSetInfoOm : cSetInfoCoord : cSetInfo : MtObject` |
| Size | 120 bytes (0x78), the size its [DTI](../../glossary.md#dti) records |
| Kind id | 26: its index in `nLayout::SetInfoDtiTable`, the `s32` after each record's `mID` |
| Buffer | none: `rLayout::SetInfo::load` creates each one with `newInstance` and keeps it in `mSetInfoSingleNewArray` |
| Records | 14 in 14 of the 13,648 `.lot` files; by file type `_p` (14) |
| Header | [`recompilation/src/DD_ONLINE/prog/cSetInfoOm.h`](/recompilation/src/DD_ONLINE/prog/cSetInfoOm.h) |
| Held by | [rLayout](../../resource-classes/stage-and-map/rLayout.md), each record's `rLayout::SetInfo::mpInfo`; [rQuestList](../../resource-classes/game-data-other/rQuestList.md), `cQuestSet::mpSetInfo` (a `cSetInfo*` of any kind) |

## Fields

Offset, type and size are [DWARF](../../glossary.md#dwarf)'s. *Read* is the field's place among this class's own reads in its `load` and the bytes it takes in the file; *Values* count every record over the 13,648 files.

| Offset | Field | Type | Size | Read | Meaning | Values |
| --- | --- | --- | --- | --- | --- | --- |
| 0x70 | `mBreakHitNum` | `u32` | 4 | 1: u32 |  | always 50 |

## In the file

A record is `rLayout::SetInfo`'s `s32 mID` and `s32` kind id 26, then its own reads → [cSetInfoOm](cSetInfoOm.md)'s reads → [cSetInfoCoord](cSetInfoCoord.md)'s reads. The record has no length: a reader must know every kind's reads to find the next record.

## Where the code reads it

`cSetInfoOmBreakTarget::applyParam` copies the fields into the object's input, `cOmControl::InputLot`, which the object's components read; `applyInfo` hands them only to a `uOmModel` unit:

- `mBreakHitNum` → `InputLot::mBreakHitNum`

## Related

- Base: [cSetInfoOm](cSetInfoOm.md)
- The resource: [rLayout](../../resource-classes/stage-and-map/rLayout.md), and its [data model](../../resource-classes/stage-and-map/rLayout.md#data-model)
- How a [stage](../../glossary.md#stage) uses it: [Stage layouts](../../../explanation/resources/stage-layouts.md)
- All layout classes: [Layout data classes](layout.md)

## Sample

One [rLayout](../../resource-classes/stage-and-map/rLayout.md) file as a JSON document of the client's text dump, the smallest stage layout file holding a record of this kind (14 records in the client's layout files); each record's `info` names its kind (`OmBreakTarget`): [`client/02030004-v2/stage/st0885/lot/st0885_01m00n/scr/st0885/etc/st0885_01m00n_p200.lot.json`](/client/02030004-v2/stage/st0885/lot/st0885_01m00n/scr/st0885/etc/st0885_01m00n_p200.lot.json).
