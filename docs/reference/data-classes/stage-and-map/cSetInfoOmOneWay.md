# cSetInfoOmOneWay

A one-way passage: up to four positions to warp to, and the [quest](../../glossary.md#quest) of its `cSetInfoOmEx` base. *([inferred](../../glossary.md#inferred): the field names)*

## At a glance

| | |
| --- | --- |
| [Base chain](../../glossary.md#base-chain) | `cSetInfoOmOneWay : cSetInfoOmEx : cSetInfoOm : cSetInfoCoord : cSetInfo : MtObject` |
| Size | 192 bytes (0xc0), the size its [DTI](../../glossary.md#dti) records |
| Kind id | 25: its index in `nLayout::SetInfoDtiTable`, the `s32` after each record's `mID` |
| Buffer | none: `rLayout::SetInfo::load` creates each one with `newInstance` and keeps it in `mSetInfoSingleNewArray` |
| Records | 60 in 19 of the 13,648 `.lot` files; by file type `_p` (60) |
| Header | [`recompilation/src/DD_ONLINE/prog/cSetInfoOm.h`](/recompilation/src/DD_ONLINE/prog/cSetInfoOm.h) |
| Held by | [rLayout](../../resource-classes/stage-and-map/rLayout.md), each record's `rLayout::SetInfo::mpInfo`; [rQuestList](../../resource-classes/game-data-other/rQuestList.md), `cQuestSet::mpSetInfo` (a `cSetInfo*` of any kind) |

## Fields

Offset, type and size are [DWARF](../../glossary.md#dwarf)'s. *Read* is the field's place among this class's own reads in its `load` and the bytes it takes in the file; *Values* count every record over the 13,648 files.

| Offset | Field | Type | Size | Read | Meaning | Values |
| --- | --- | --- | --- | --- | --- | --- |
| 0x80 | `mWarpPos` | `MtVector3[4]` | 64 | 1 to 4: 3 × f32 each | Up to four positions to warp to. *(inferred: the field name)* | first element: 33 values; common: (14.287, 4801.2, -41055.3) ×4, (-15.117, 7800, -49234.8) ×4, (-3500, 11330, -66846.8) ×3, (-5678.32, 11357.1, -65043.3) ×3 |

## In the file

A record is `rLayout::SetInfo`'s `s32 mID` and `s32` kind id 25, then its own reads → [cSetInfoOm](cSetInfoOm.md)'s reads → [cSetInfoCoord](cSetInfoCoord.md)'s reads. The record has no length: a reader must know every kind's reads to find the next record.

`cSetInfoOmOneWay::load` reads its base `cSetInfoOmEx`'s `mQuestID` itself as its 5th read (`u32`), after the warp positions, and then calls `cSetInfoOm::load`, skipping `cSetInfoOmEx::load`.

## Where the code reads it

`cSetInfoOmOneWay::applyParam` copies the fields into the object's input, `cOmControl::InputLot`, which the object's components read; `applyInfo` hands them only to a `uOmModel` unit:

- `mQuestID` → `InputLot::mQuestID`
- `mWarpPos` → `InputLot::mWarpPos`

## Related

- Base: [cSetInfoOmEx](cSetInfoOmEx.md)
- The resource: [rLayout](../../resource-classes/stage-and-map/rLayout.md), and its [data model](../../resource-classes/stage-and-map/rLayout.md#data-model)
- How a [stage](../../glossary.md#stage) uses it: [Stage layouts](../../../explanation/resources/stage-layouts.md)
- All layout classes: [Layout data classes](layout.md)

## Sample

One [rLayout](../../resource-classes/stage-and-map/rLayout.md) file as a JSON document of the client's text dump, the smallest stage layout file holding a record of this kind (60 records in the client's layout files); each record's `info` names its kind (`OmOneWay`): [`client/02030004-v2/stage/st0887/lot/st0887_00m00n/scr/st0887/etc/st0887_00m00n_p33.lot.json`](/client/02030004-v2/stage/st0887/lot/st0887_00m00n/scr/st0887/etc/st0887_00m00n_p33.lot.json).
