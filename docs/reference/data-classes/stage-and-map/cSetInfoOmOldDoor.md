# cSetInfoOmOldDoor

An older door kind that names up to three linked units by kind, group and id. *([inferred](../../glossary.md#inferred): the field names)*

## At a glance

| | |
| --- | --- |
| [Base chain](../../glossary.md#base-chain) | `cSetInfoOmOldDoor : cSetInfoOm : cSetInfoCoord : cSetInfo : MtObject` |
| Size | 136 bytes (0x88), the size its [DTI](../../glossary.md#dti) records |
| Kind id | 24: its index in `nLayout::SetInfoDtiTable`, the `s32` after each record's `mID` |
| Buffer | none: `rLayout::SetInfo::load` creates each one with `newInstance` and keeps it in `mSetInfoSingleNewArray` |
| Records | 9 in 6 of the 13,648 `.lot` files; by file type `_p` (9) |
| Header | [`recompilation/src/DD_ONLINE/prog/cSetInfoOm.h`](/recompilation/src/DD_ONLINE/prog/cSetInfoOm.h) |
| Held by | [rLayout](../../resource-classes/stage-and-map/rLayout.md), each record's `rLayout::SetInfo::mpInfo`; [rQuestList](../../resource-classes/game-data-other/rQuestList.md), `cQuestSet::mpSetInfo` (a `cSetInfo*` of any kind) |

## Fields

Offset, type and size are [DWARF](../../glossary.md#dwarf)'s. *Read* is the field's place among this class's own reads in its `load` and the bytes it takes in the file; *Values* count every record over the 13,648 files.

| Offset | Field | Type | Size | Read | Meaning | Values |
| --- | --- | --- | --- | --- | --- | --- |
| 0x6e | `mIsQuest` | `bool` | 1 | 1: byte, 0 or 1 |  | true in 0 of 9 |
| 0x70 | `mQuestId` | `u32` | 4 | 2: u32 |  | always 0 |
| 0x74 | `mKind` | `u16[3]` | 6 | 3, 6, 9: u16 each |  | first element: always 3 |
| 0x7a | `mGroup` | `u16[3]` | 6 | 4, 7, 10: u16 each |  | first element: always 24 |
| 0x80 | `mID` | `u16[3]` | 6 | 5, 8, 11: u16 each |  | first element: 0 to 2; 3 values; common: 0 ×6, 2 ×2, 1 ×1 |

## In the file

A record is `rLayout::SetInfo`'s `s32 mID` and `s32` kind id 24, then its own reads → [cSetInfoOm](cSetInfoOm.md)'s reads → [cSetInfoCoord](cSetInfoCoord.md)'s reads. The record has no length: a reader must know every kind's reads to find the next record.

`cSetInfoOmOldDoor::load` reads the three arrays in rounds, one element of each per round: `mKind[0]`, `mGroup[0]`, `mID[0]`, then element 1 of each, then element 2, so the file interleaves them.

## Related

- Base: [cSetInfoOm](cSetInfoOm.md)
- The resource: [rLayout](../../resource-classes/stage-and-map/rLayout.md), and its [data model](../../resource-classes/stage-and-map/rLayout.md#data-model)
- How a [stage](../../glossary.md#stage) uses it: [Stage layouts](../../../explanation/resources/stage-layouts.md)
- All layout classes: [Layout data classes](layout.md)

## Sample

One [rLayout](../../resource-classes/stage-and-map/rLayout.md) file as a JSON document of the client's text dump, the smallest stage layout file holding a record of this kind (9 records in the client's layout files); each record's `info` names its kind (`OmOldDoor`): [`client/02030004-v2/stage/st0866/lot/st0866_00m00n/scr/st0866/etc/st0866_00m00n_p23.lot.json`](/client/02030004-v2/stage/st0866/lot/st0866_00m00n/scr/st0866/etc/st0866_00m00n_p23.lot.json).
