# cSetInfoOmGather

A gathering point: the item list it draws from and the kind of point (grass, ore, tree and so on). *([inferred](../../glossary.md#inferred): the field names; [ddon-extractor](../../glossary.md#ddon-extractor)'s [season](../../glossary.md#season) 2 classes name the `mGatheringType` values)*

## At a glance

| | |
| --- | --- |
| [Base chain](../../glossary.md#base-chain) | `cSetInfoOmGather : cSetInfoOm : cSetInfoCoord : cSetInfo : MtObject` |
| Size | 128 bytes (0x80), the size its [DTI](../../glossary.md#dti) records |
| Kind id | 4: its index in `nLayout::SetInfoDtiTable`, the `s32` after each record's `mID` |
| Buffer | slot 10 of `rLayout::SET_INFO_ALLOC`: `rLayout::load` allocates `mSetInfoNeedNums[10]` of them in one buffer |
| Records | 1,745 in 981 of the 13,648 `.lot` files; by file type `_p` (1,745) |
| Header | [`recompilation/src/DD_ONLINE/prog/cSetInfoOm.h`](/recompilation/src/DD_ONLINE/prog/cSetInfoOm.h) |
| Held by | [rLayout](../../resource-classes/stage-and-map/rLayout.md), each record's `rLayout::SetInfo::mpInfo`; [rQuestList](../../resource-classes/game-data-other/rQuestList.md), `cQuestSet::mpSetInfo` (a `cSetInfo*` of any kind) |

## Fields

Offset, type and size are [DWARF](../../glossary.md#dwarf)'s. *Read* is the field's place among this class's own reads in its `load` and the bytes it takes in the file; *Values* count every record over the 13,648 files.

| Offset | Field | Type | Size | Read | Meaning | Values |
| --- | --- | --- | --- | --- | --- | --- |
| 0x70 | `mItemListID` | `u32` | 4 | 1: u32 | The gathering item list it draws from, 3 to 1482. *(inferred: the field name)* | 3 to 1482; 489 values; common: 1295 ×43, 1432 ×30, 1434 ×30, 1437 ×30 |
| 0x74 | `mGatheringType` | `u32` | 4 | 2: u32 | The kind of point: 19 grass, 8 crystal, 20 flower, 21 mushroom, 27 water, 1 tree are the most common. *(inferred: ddon-extractor's `SetInfoOmGatherType`)* | 0 to 36; 23 values; common: 19 ×233, 8 ×169, 20 ×138, 21 ×129 |
| 0x78 | `mIsGatherEnemy` | `bool` | 1 | 3: byte, 0 or 1 | Whether an enemy guards it; false in every plain gathering point. *(inferred: the field name)* | true in 0 of 1,745 |
| 0x7a | `mEnemyGroupNo` | `s16` | 2 | not read | Not in the file: `load` does not read it. |  |

## In the file

A record is `rLayout::SetInfo`'s `s32 mID` and `s32` kind id 4, then its own reads → [cSetInfoOm](cSetInfoOm.md)'s reads → [cSetInfoCoord](cSetInfoCoord.md)'s reads. The record has no length: a reader must know every kind's reads to find the next record.

## Where the code reads it

`cSetInfoOmGather::applyParam` copies the fields into the object's input, `cOmControl::InputLot`, which the object's components read; `applyInfo` hands them only to a `uOmModel` unit:

- `mGatheringType` → `InputLot::mGatheringType`
- `mIsGatherEnemy` → `InputLot::mIsGatherEnemy`

## Related

- Base: [cSetInfoOm](cSetInfoOm.md)
- Derived: [cSetInfoOmTreasureBox](cSetInfoOmTreasureBox.md)
- The resource: [rLayout](../../resource-classes/stage-and-map/rLayout.md), and its [data model](../../resource-classes/stage-and-map/rLayout.md#data-model)
- How a [stage](../../glossary.md#stage) uses it: [Stage layouts](../../../explanation/resources/stage-layouts.md)
- All layout classes: [Layout data classes](layout.md)

## Sample

One [rLayout](../../resource-classes/stage-and-map/rLayout.md) file as a JSON document of the client's text dump, the smallest stage layout file holding a record of this kind (1,744 records in the client's layout files); each record's `info` names its kind (`OmGather`): [`client/02030004-v2/stage/st0100/lot/st0100_50m30n/scr/st0100/etc/st0100_50m30n_p259.lot.json`](/client/02030004-v2/stage/st0100/lot/st0100_50m30n/scr/st0100/etc/st0100_50m30n_p259.lot.json).
