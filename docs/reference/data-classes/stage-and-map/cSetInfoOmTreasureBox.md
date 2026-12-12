# cSetInfoOmTreasureBox

A treasure chest: a gathering point with the chest's gathering types (old, tree, iron, silver, gold chests and keyed ones). *([inferred](../../glossary.md#inferred): the base class and [ddon-extractor](../../glossary.md#ddon-extractor)'s [season](../../glossary.md#season) 2 classes names of the `mGatheringType` values)*

## At a glance

| | |
| --- | --- |
| [Base chain](../../glossary.md#base-chain) | `cSetInfoOmTreasureBox : cSetInfoOmGather : cSetInfoOm : cSetInfoCoord : cSetInfo : MtObject` |
| Size | 128 bytes (0x80), the size its [DTI](../../glossary.md#dti) records |
| Kind id | 7: its index in `nLayout::SetInfoDtiTable`, the `s32` after each record's `mID` |
| Buffer | slot 11 of `rLayout::SET_INFO_ALLOC`: `rLayout::load` allocates `mSetInfoNeedNums[11]` of them in one buffer |
| Records | 1,257 in 756 of the 13,648 `.lot` files; by file type `_p` (1,257) |
| Header | [`recompilation/src/DD_ONLINE/prog/cSetInfoOm.h`](/recompilation/src/DD_ONLINE/prog/cSetInfoOm.h) |
| Held by | [rLayout](../../resource-classes/stage-and-map/rLayout.md), each record's `rLayout::SetInfo::mpInfo`; [rQuestList](../../resource-classes/game-data-other/rQuestList.md), `cQuestSet::mpSetInfo` (a `cSetInfo*` of any kind) |

## In the file

A record is `rLayout::SetInfo`'s `s32 mID` and `s32` kind id 7, then [cSetInfoOmGather](cSetInfoOmGather.md)'s reads → [cSetInfoOm](cSetInfoOm.md)'s reads → [cSetInfoCoord](cSetInfoCoord.md)'s reads. The record has no length: a reader must know every kind's reads to find the next record.

`cSetInfoOmTreasureBox::load` reads the same three fields as `cSetInfoOmGather::load`, into its base's members.

## Where the code reads it

`cSetInfoOmTreasureBox::applyParam` copies the fields into the object's input, `cOmControl::InputLot`, which the object's components read; `applyInfo` hands them only to a `uOmModel` unit:

- `mGatheringType` → `InputLot::mGatheringType`
- `mIsGatherEnemy` → `InputLot::mIsGatherEnemy`

## Related

- Base: [cSetInfoOmGather](cSetInfoOmGather.md)
- The resource: [rLayout](../../resource-classes/stage-and-map/rLayout.md), and its [data model](../../resource-classes/stage-and-map/rLayout.md#data-model)
- How a [stage](../../glossary.md#stage) uses it: [Stage layouts](../../../explanation/resources/stage-layouts.md)
- All layout classes: [Layout data classes](layout.md)

## Sample

One [rLayout](../../resource-classes/stage-and-map/rLayout.md) file as a JSON document of the client's text dump, the smallest stage layout file holding a record of this kind (1,253 records in the client's layout files); each record's `info` names its kind (`OmTreasureBox`): [`client/02030004-v2/stage/st0812/lot/st0812_00m00n/scr/st0812/etc/st0812_00m00n_p205.lot.json`](/client/02030004-v2/stage/st0812/lot/st0812_00m00n/scr/st0812/etc/st0812_00m00n_p205.lot.json).
