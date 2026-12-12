# cSetInfoOmLever

A lever, with the camera event it may play. *([inferred](../../glossary.md#inferred): the field names)*

## At a glance

| | |
| --- | --- |
| [Base chain](../../glossary.md#base-chain) | `cSetInfoOmLever : cSetInfoOm : cSetInfoCoord : cSetInfo : MtObject` |
| Size | 128 bytes (0x80), the size its [DTI](../../glossary.md#dti) records |
| Kind id | 12: its index in `nLayout::SetInfoDtiTable`, the `s32` after each record's `mID` |
| Buffer | slot 15 of `rLayout::SET_INFO_ALLOC`: `rLayout::load` allocates `mSetInfoNeedNums[15]` of them in one buffer |
| Records | 33 in 22 of the 13,648 `.lot` files; by file type `_p` (33) |
| Header | [`recompilation/src/DD_ONLINE/prog/cSetInfoOm.h`](/recompilation/src/DD_ONLINE/prog/cSetInfoOm.h) |
| Held by | [rLayout](../../resource-classes/stage-and-map/rLayout.md), each record's `rLayout::SetInfo::mpInfo`; [rQuestList](../../resource-classes/game-data-other/rQuestList.md), `cQuestSet::mpSetInfo` (a `cSetInfo*` of any kind) |

## Fields

Offset, type and size are [DWARF](../../glossary.md#dwarf)'s. *Read* is the field's place among this class's own reads in its `load` and the bytes it takes in the file; *Values* count every record over the 13,648 files.

| Offset | Field | Type | Size | Read | Meaning | Values |
| --- | --- | --- | --- | --- | --- | --- |
| 0x6e | `mbReqLever` | `bool` | 1 | 1: byte, 0 or 1 |  | true in 0 of 33 |
| 0x70 | `mCamEvNo` | `s32` | 4 | 2: s32 |  | -1 to 91; 3 values; common: -1 ×28, 91 ×3, 90 ×2 |
| 0x78 | `mFSMCamEv` | `cResPath<rAIFSM>` | 8 | 3: u64 | A camera FSM, as a `cResPath<rAIFSM>` id (a `u64` in the file); 0 in every record. | always 0 |

## In the file

A record is `rLayout::SetInfo`'s `s32 mID` and `s32` kind id 12, then its own reads → [cSetInfoOm](cSetInfoOm.md)'s reads → [cSetInfoCoord](cSetInfoCoord.md)'s reads. The record has no length: a reader must know every kind's reads to find the next record.

## Where the code reads it

`cSetInfoOmLever::applyParam` copies the fields into the object's input, `cOmControl::InputLot`, which the object's components read; `applyInfo` hands them only to a `uOmModel` unit:

- `mbReqLever` → `InputLot::mbReqLever`
- `mCamEvNo` → `InputLot::mLeverCamEvNo`

## Related

- Base: [cSetInfoOm](cSetInfoOm.md)
- The resource: [rLayout](../../resource-classes/stage-and-map/rLayout.md), and its [data model](../../resource-classes/stage-and-map/rLayout.md#data-model)
- How a [stage](../../glossary.md#stage) uses it: [Stage layouts](../../../explanation/resources/stage-layouts.md)
- All layout classes: [Layout data classes](layout.md)

## Sample

One [rLayout](../../resource-classes/stage-and-map/rLayout.md) file as a JSON document of the client's text dump, the smallest stage layout file holding a record of this kind (33 records in the client's layout files); each record's `info` names its kind (`OmLever`): [`client/02030004-v2/stage/st0870/lot/st0870_06m00n/scr/st0870/etc/st0870_06m00n_p24.lot.json`](/client/02030004-v2/stage/st0870/lot/st0870_06m00n/scr/st0870/etc/st0870_06m00n_p24.lot.json).
