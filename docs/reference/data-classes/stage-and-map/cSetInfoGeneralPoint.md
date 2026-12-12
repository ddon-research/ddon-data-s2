# cSetInfoGeneralPoint

A point with a radius and a group number. Every one of the 8,565 records names `cGeneralPointLifeArea`, so in this build they are the life areas of the groups: where a group's members stay. *([inferred](../../glossary.md#inferred): the class name `cGeneralPointLifeArea` and the shared group numbers)*

## At a glance

| | |
| --- | --- |
| [Base chain](../../glossary.md#base-chain) | `cSetInfoGeneralPoint : cSetInfoCoord : cSetInfo : MtObject` |
| Size | 80 bytes (0x50), the size its [DTI](../../glossary.md#dti) records |
| Kind id | 3: its index in `nLayout::SetInfoDtiTable`, the `s32` after each record's `mID` |
| Buffer | slot 2 of `rLayout::SET_INFO_ALLOC`: `rLayout::load` allocates `mSetInfoNeedNums[2]` of them in one buffer |
| Records | 8,565 in 2,576 of the 13,648 `.lot` files; by file type `_t` (8,565) |
| Header | [`recompilation/src/DD_ONLINE/prog/cSetInfoGeneralPoint.h`](/recompilation/src/DD_ONLINE/prog/cSetInfoGeneralPoint.h) |
| Held by | [rLayout](../../resource-classes/stage-and-map/rLayout.md), each record's `rLayout::SetInfo::mpInfo`; [rQuestList](../../resource-classes/game-data-other/rQuestList.md), `cQuestSet::mpSetInfo` (a `cSetInfo*` of any kind) |

## Fields

Offset, type and size are [DWARF](../../glossary.md#dwarf)'s. *Read* is the field's place among this class's own reads in its `load` and the bytes it takes in the file; *Values* count every record over the 13,648 files.

| Offset | Field | Type | Size | Read | Meaning | Values |
| --- | --- | --- | --- | --- | --- | --- |
| 0x44 | `mRadius` | `f32` | 4 | 1: f32 | The area's radius; 200 in 70% of the records, 50 to 800 in all. *(inferred: the field name and the values)* | 50 to 800; 12 values; common: 200 ×6,019, 100 ×997, 150 ×765, 300 ×451 |
| 0x48 | `mObjectID` | `s32` | 4 | 2: s32 | An object id; 0 in every record. *(inferred: the values)* | always 0 |
| 0x4c | `mGroup` | `s32` | 4 | 3: s32 | The group the point serves; the same range of numbers as the enemies' `mGroup` in the [stage](../../glossary.md#stage). *(inferred: the field name and the values)* | -1 to 512; 480 values; common: 1 ×893, 2 ×611, 3 ×540, 5 ×464 |

## In the file

A record is `rLayout::SetInfo`'s `s32 mID` and `s32` kind id 3, then [cSetInfoCoord](cSetInfoCoord.md)'s reads → its own reads. The record has no length: a reader must know every kind's reads to find the next record.

## Related

- Base: [cSetInfoCoord](cSetInfoCoord.md)
- The resource: [rLayout](../../resource-classes/stage-and-map/rLayout.md), and its [data model](../../resource-classes/stage-and-map/rLayout.md#data-model)
- How a stage uses it: [Stage layouts](../../../explanation/resources/stage-layouts.md)
- All layout classes: [Layout data classes](layout.md)

## Sample

One [rLayout](../../resource-classes/stage-and-map/rLayout.md) file as a JSON document of the client's text dump, the smallest stage layout file holding a record of this kind (8,513 records in the client's layout files); each record's `info` names its kind (`GeneralPoint`): [`client/02030004-v2/stage/st0100/lot/st0100_50m30n/scr/st0100/etc/st0100_50m30n_t192.lot.json`](/client/02030004-v2/stage/st0100/lot/st0100_50m30n/scr/st0100/etc/st0100_50m30n_t192.lot.json).
