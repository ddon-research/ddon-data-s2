# cSetInfoOmRange

A range trigger: a radius and the group it acts on. No file of build 02030004 holds one. *([inferred](../../glossary.md#inferred): the field names)*

## At a glance

| | |
| --- | --- |
| [Base chain](../../glossary.md#base-chain) | `cSetInfoOmRange : cSetInfoOm : cSetInfoCoord : cSetInfo : MtObject` |
| Size | 128 bytes (0x80), the size its [DTI](../../glossary.md#dti) records |
| Kind id | 13: its index in `nLayout::SetInfoDtiTable`, the `s32` after each record's `mID` |
| Buffer | slot 17 of `rLayout::SET_INFO_ALLOC`: `rLayout::load` allocates `mSetInfoNeedNums[17]` of them in one buffer |
| Records | 0 in 0 of the 13,648 `.lot` files |
| Header | [`recompilation/src/DD_ONLINE/prog/cSetInfoOm.h`](/recompilation/src/DD_ONLINE/prog/cSetInfoOm.h) |
| Held by | [rLayout](../../resource-classes/stage-and-map/rLayout.md), each record's `rLayout::SetInfo::mpInfo`; [rQuestList](../../resource-classes/game-data-other/rQuestList.md), `cQuestSet::mpSetInfo` (a `cSetInfo*` of any kind) |

## Fields

Offset, type and size are [DWARF](../../glossary.md#dwarf)'s. *Read* is the field's place among this class's own reads in its `load` and the bytes it takes in the file; *Values* count every record over the 13,648 files.

| Offset | Field | Type | Size | Read | Meaning | Values |
| --- | --- | --- | --- | --- | --- | --- |
| 0x70 | `mRange` | `f32` | 4 | 1: f32 |  |  |
| 0x74 | `mGrp` | `u32` | 4 | 2: u32 |  |  |
| 0x78 | `mIsAll` | `bool` | 1 | 3: byte, 0 or 1 |  |  |
| 0x79 | `mIsOneTime` | `bool` | 1 | 4: byte, 0 or 1 |  |  |

## In the file

A record is `rLayout::SetInfo`'s `s32 mID` and `s32` kind id 13, then its own reads → [cSetInfoOm](cSetInfoOm.md)'s reads → [cSetInfoCoord](cSetInfoCoord.md)'s reads. The record has no length: a reader must know every kind's reads to find the next record.

The export's `cSetInfoOmRange::load` is a [stub](../../glossary.md#stub); the order above is the one `cSetInfoOmRange::save` writes.

## Where the code reads it

`cSetInfoOmRange::applyParam` copies the fields into the object's input, `cOmControl::InputLot`, which the object's components read; `applyInfo` hands them only to a `uOmModel` unit:

- `mRange` → `InputLot::mRange`
- `mGrp` → `InputLot::mGrp`
- `mIsAll` → `InputLot::mIsAll`
- `mIsOneTime` → `InputLot::mIsOneTime`

## Related

- Base: [cSetInfoOm](cSetInfoOm.md)
- The resource: [rLayout](../../resource-classes/stage-and-map/rLayout.md), and its [data model](../../resource-classes/stage-and-map/rLayout.md#data-model)
- How a [stage](../../glossary.md#stage) uses it: [Stage layouts](../../../explanation/resources/stage-layouts.md)
- All layout classes: [Layout data classes](layout.md)

## Sample

No sample: no stage layout file of the PC client places a record of this kind, so its text dump has none.
