# cSetInfoEnemy

An enemy spawn point. The record says where and in which group, not which enemy: 14,439 of the 14,442 records name the same unit, `em010100`. *([inferred](../../glossary.md#inferred): the names over all files; the enemy each group spawns is decided elsewhere)*

## At a glance

| | |
| --- | --- |
| [Base chain](../../glossary.md#base-chain) | `cSetInfoEnemy : cSetInfoCharacter : cSetInfoCoord : cSetInfo : MtObject` |
| Size | 88 bytes (0x58), the size its [DTI](../../glossary.md#dti) records |
| Kind id | 1: its index in `nLayout::SetInfoDtiTable`, the `s32` after each record's `mID` |
| Buffer | slot 0 of `rLayout::SET_INFO_ALLOC`: `rLayout::load` allocates `mSetInfoNeedNums[0]` of them in one buffer |
| Records | 14,442 in 2,259 of the 13,648 `.lot` files; by file type `_e` (14,442) |
| Header | [`recompilation/src/DD_ONLINE/prog/cSetInfoEnemy.h`](/recompilation/src/DD_ONLINE/prog/cSetInfoEnemy.h) |
| Held by | [rLayout](../../resource-classes/stage-and-map/rLayout.md), each record's `rLayout::SetInfo::mpInfo`; [rQuestList](../../resource-classes/game-data-other/rQuestList.md), `cQuestSet::mpSetInfo` (a `cSetInfo*` of any kind) |

## Fields

Offset, type and size are [DWARF](../../glossary.md#dwarf)'s. *Read* is the field's place among this class's own reads in its `load` and the bytes it takes in the file; *Values* count every record over the 13,648 files.

| Offset | Field | Type | Size | Read | Meaning | Values |
| --- | --- | --- | --- | --- | --- | --- |
| 0x44 | `mPresetKind` | `s32` | 4 | 2: s32 | A preset that selects the enemy's set-up; 200 to 202 and 1 to 3 are the common values. *(inferred: the field name)* | 0 to 255; 99 values; common: 1 ×3,291, 2 ×2,188, 201 ×1,232, 202 ×1,193 |
| 0x48 | `mGroup` | `s32` | 4 | 1: s32 | The enemy group the spawn point belongs to, -1 for none. The game reads it first; [ddon-extractor](../../glossary.md#ddon-extractor) names this first field `PresetKind` and the second `Group`, the other way round. *(inferred: the field name; the order is `cSetInfoEnemy::load` and `save`)* | -1 to 511; 472 values; common: -1 ×1,393, 1 ×1,248, 3 ×992, 2 ×970 |
| 0x4c | `mEmReactNo` | `u32` | 4 | 3: u32 | A reaction number; 2 in 99.4% of the records. *(inferred: the field name and the values)* | 1 to 4294967295; 8 values; common: 2 ×14,354, 1 ×69, 4294967295 ×6, 3 ×5 |
| 0x50 | `mSubGroupNo` | `s32` | 4 | 4: s32 | A sub-group inside the group, -1 for none (98.6%). *(inferred: the field name and the values)* | -1 to 18; 9 values; common: -1 ×14,238, 1 ×125, 6 ×20, 12 ×17 |
| 0x54 | `mReturnPoint2nd` | `bool` | 1 | 5: byte, 0 or 1 | Whether the enemy uses a second return point; true in 210 records. *(inferred: the field name)* | true in 210 of 14,442 |

## In the file

A record is `rLayout::SetInfo`'s `s32 mID` and `s32` kind id 1, then its own reads → [cSetInfoCoord](cSetInfoCoord.md)'s reads. The record has no length: a reader must know every kind's reads to find the next record.

## Related

- Base: [cSetInfoCharacter](cSetInfoCharacter.md)
- The resource: [rLayout](../../resource-classes/stage-and-map/rLayout.md), and its [data model](../../resource-classes/stage-and-map/rLayout.md#data-model)
- How a [stage](../../glossary.md#stage) uses it: [Stage layouts](../../../explanation/resources/stage-layouts.md)
- All layout classes: [Layout data classes](layout.md)

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

## Sample

One [rLayout](../../resource-classes/stage-and-map/rLayout.md) file as a JSON document of the client's text dump, the smallest stage layout file holding a record of this kind (14,390 records in the client's layout files); each record's `info` names its kind (`Enemy`): [`client/02030004-v2/stage/st0807/lot/st0807_09m00n/scr/st0807/etc/st0807_09m00n_e08.lot.json`](/client/02030004-v2/stage/st0807/lot/st0807_09m00n/scr/st0807/etc/st0807_09m00n_e08.lot.json).
