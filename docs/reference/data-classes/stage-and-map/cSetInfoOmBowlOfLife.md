# cSetInfoOmBowlOfLife

A bowl of life, an object the party fills or waits at. *([inferred](../../glossary.md#inferred): the field names)*

## At a glance

| | |
| --- | --- |
| [Base chain](../../glossary.md#base-chain) | `cSetInfoOmBowlOfLife : cSetInfoOm : cSetInfoCoord : cSetInfo : MtObject` |
| Size | 128 bytes (0x80), the size its [DTI](../../glossary.md#dti) records |
| Kind id | 18: its index in `nLayout::SetInfoDtiTable`, the `s32` after each record's `mID` |
| Buffer | slot 5 of `rLayout::SET_INFO_ALLOC`: `rLayout::load` allocates `mSetInfoNeedNums[5]` of them in one buffer |
| Records | 7 in 7 of the 13,648 `.lot` files; by file type `_p` (7) |
| Header | [`recompilation/src/DD_ONLINE/prog/cSetInfoOm.h`](/recompilation/src/DD_ONLINE/prog/cSetInfoOm.h) |
| Held by | [rLayout](../../resource-classes/stage-and-map/rLayout.md), each record's `rLayout::SetInfo::mpInfo`; [rQuestList](../../resource-classes/game-data-other/rQuestList.md), `cQuestSet::mpSetInfo` (a `cSetInfo*` of any kind) |

## Fields

Offset, type and size are [DWARF](../../glossary.md#dwarf)'s. *Read* is the field's place among this class's own reads in its `load` and the bytes it takes in the file; *Values* count every record over the 13,648 files.

| Offset | Field | Type | Size | Read | Meaning | Values |
| --- | --- | --- | --- | --- | --- | --- |
| 0x6e | `mbWaitBowlOfLife` | `bool` | 1 | 1: byte, 0 or 1 |  | true in 6 of 7 |
| 0x6f | `mbFullBowlOfLife` | `bool` | 1 | 2: byte, 0 or 1 |  | true in 1 of 7 |
| 0x70 | `mbSetEM` | `bool` | 1 | 3: byte, 0 or 1 |  | true in 0 of 7 |
| 0x71 | `mbInvisible` | `bool` | 1 | 4: byte, 0 or 1 |  | true in 0 of 7 |
| 0x72 | `mIsQuest` | `bool` | 1 | 5: byte, 0 or 1 |  | true in 0 of 7 |
| 0x74 | `mQuestId` | `u32` | 4 | 6: u32 |  | always 0 |
| 0x78 | `mKind` | `u16` | 2 | 7: u16 |  | always 0 |
| 0x7a | `mGroup` | `u16` | 2 | 8: u16 |  | always 0 |
| 0x7c | `mID` | `u16` | 2 | 9: u16 |  | always 0 |

## In the file

A record is `rLayout::SetInfo`'s `s32 mID` and `s32` kind id 18, then its own reads → [cSetInfoOm](cSetInfoOm.md)'s reads → [cSetInfoCoord](cSetInfoCoord.md)'s reads. The record has no length: a reader must know every kind's reads to find the next record.

## Related

- Base: [cSetInfoOm](cSetInfoOm.md)
- The resource: [rLayout](../../resource-classes/stage-and-map/rLayout.md), and its [data model](../../resource-classes/stage-and-map/rLayout.md#data-model)
- How a [stage](../../glossary.md#stage) uses it: [Stage layouts](../../../explanation/resources/stage-layouts.md)
- All layout classes: [Layout data classes](layout.md)

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

## Sample

One [rLayout](../../resource-classes/stage-and-map/rLayout.md) file as a JSON document of the client's text dump, the smallest stage layout file holding a record of this kind (7 records in the client's layout files); each record's `info` names its kind (`OmBowlOfLife`): [`client/02030004-v2/stage/st0571/lot/st0571_03m00n/scr/st0571/etc/st0571_03m00n_p212.lot.json`](/client/02030004-v2/stage/st0571/lot/st0571_03m00n/scr/st0571/etc/st0571_03m00n_p212.lot.json).
