# cSetInfoOmBadStatus

An area that inflicts a bad status: a cylinder (radius, height) at an offset from the object. *([inferred](../../glossary.md#inferred): the field names and values)*

## At a glance

| | |
| --- | --- |
| [Base chain](../../glossary.md#base-chain) | `cSetInfoOmBadStatus : cSetInfoOm : cSetInfoCoord : cSetInfo : MtObject` |
| Size | 160 bytes (0xa0), the size its [DTI](../../glossary.md#dti) records |
| Kind id | 21: its index in `nLayout::SetInfoDtiTable`, the `s32` after each record's `mID` |
| Buffer | none: `rLayout::SetInfo::load` creates each one with `newInstance` and keeps it in `mSetInfoSingleNewArray` (`SET_INFO_ALLOC_OM_BADSTATUS` exists, but `load` sizes and fills slots 0 to 20 only, and every file holds 0 there) |
| Records | 84 in 30 of the 13,648 `.lot` files; by file type `_p` (84) |
| Header | [`recompilation/src/DD_ONLINE/prog/cSetInfoOm.h`](/recompilation/src/DD_ONLINE/prog/cSetInfoOm.h) |
| Held by | [rLayout](../../resource-classes/stage-and-map/rLayout.md), each record's `rLayout::SetInfo::mpInfo`; [rQuestList](../../resource-classes/game-data-other/rQuestList.md), `cQuestSet::mpSetInfo` (a `cSetInfo*` of any kind) |

## Fields

Offset, type and size are [DWARF](../../glossary.md#dwarf)'s. *Read* is the field's place among this class's own reads in its `load` and the bytes it takes in the file; *Values* count every record over the 13,648 files.

| Offset | Field | Type | Size | Read | Meaning | Values |
| --- | --- | --- | --- | --- | --- | --- |
| 0x70 | `mBadRadius` | `f32` | 4 | 1: f32 |  | 10 to 100; 6 values; common: 25 ×59, 100 ×17, 30 ×3, 15 ×2 |
| 0x74 | `mBadHeight` | `f32` | 4 | 2: f32 |  | -1500 to 1500; 4 values; common: 1500 ×72, 10 ×8, -1500 ×3, 30 ×1 |
| 0x80 | `mBadPos` | `MtVector3` | 16 | 3: 3 × f32 |  | 6 values; common: (0, -1000, 0) ×55, (0, -500, 0) ×17, (0, 0, 0) ×5, (0, -300, 0) ×3 |
| 0x90 | `mBreakHitNum` | `u32` | 4 | 4: u32 |  | 2 to 25; 7 values; common: 10 ×77, 20 ×2, 5 ×1, 2 ×1 |

## In the file

A record is `rLayout::SetInfo`'s `s32 mID` and `s32` kind id 21, then its own reads → [cSetInfoOm](cSetInfoOm.md)'s reads → [cSetInfoCoord](cSetInfoCoord.md)'s reads. The record has no length: a reader must know every kind's reads to find the next record.

## Where the code reads it

`cSetInfoOmBadStatus::applyParam` copies the fields into the object's input, `cOmControl::InputLot`, which the object's components read; `applyInfo` hands them only to a `uOmModel` unit:

- `mBadRadius` → `InputLot::mBadRadius`
- `mBadHeight` → `InputLot::mBadHeight`
- `mBadPos` → `InputLot::mBadPos`
- `mBreakHitNum` → `InputLot::mBreakHitNum`

## Related

- Base: [cSetInfoOm](cSetInfoOm.md)
- The resource: [rLayout](../../resource-classes/stage-and-map/rLayout.md), and its [data model](../../resource-classes/stage-and-map/rLayout.md#data-model)
- How a [stage](../../glossary.md#stage) uses it: [Stage layouts](../../../explanation/resources/stage-layouts.md)
- All layout classes: [Layout data classes](layout.md)

## Sample

One [rLayout](../../resource-classes/stage-and-map/rLayout.md) file as a JSON document of the client's text dump, the smallest stage layout file holding a record of this kind (81 records in the client's layout files); each record's `info` names its kind (`OmBadStatus`): [`client/02030004-v2/stage/st0800/lot/st0800_04m00n/scr/st0800/etc/st0800_04m00n_p208.lot.json`](/client/02030004-v2/stage/st0800/lot/st0800_04m00n/scr/st0800/etc/st0800_04m00n_p208.lot.json).
