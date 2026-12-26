# `cNpcIsUseJobParamEx`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cNpcIsUseJobParamEx : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rNpcIsUseJobParamEx.h` |
| Reached from | [`rNpcIsUseJobParamEx`](../../resource-classes/game-data-tables/rNpcIsUseJobParamEx.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStageNo` | `u16` |  | The stage (500 Hidell Catacombs, 508 Shrine of Resentment, ...): 44 dungeons. *(names: the stage list)* |
| 0xa | `mGroupNo` | `u16` |  | The set group: 1 in 40 of 44. *(inferred: the field name)* |
| 0xc | `mUnitNo` | `u8` |  | The unit in the group. *(inferred: the field name)* |
| 0x10 | `mQuestId` | `u32` |  | The quest (60200100: "Skill Augmentation: Fighter Trial 1", and the other trials). *(names: the quest list through ddon-extractor)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cNpcIsUseJobParamEx` records: 44 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mStageNo` | 0x8 | 44 | 44 | `121` | `872` | `121` (1), `123` (1), `401` (1) |
| `mGroupNo` | 0xa | 44 | 3 | `1` | `4` | `1` (40), `3` (3), `4` (1) |
| `mUnitNo` | 0xc | 44 | 2 | `0` | `1` | `1` (40), `0` (4) |
| `mQuestId` | 0x10 | 44 | 44 | `60200100` | `60217003` | `60200100` (1), `60200101` (1), `60200102` (1) |

## Where the code reads it

- `rNpcIsUseJobParamEx::loadData` (`recompilation/src/DD_ONLINE/prog/rNpcIsUseJobParamEx.cpp`)
- `sNpcManager::isNpcUseJobParamEx` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rNpcIsUseJobParamEx`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rNpcIsUseJobParamEx`](../../resource-classes/game-data-tables/rNpcIsUseJobParamEx.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [NPCs and dialogue](../../../explanation/features/npcs.md).

## Sample

A file of [`rNpcIsUseJobParamEx`](../../resource-classes/game-data-tables/rNpcIsUseJobParamEx.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/npc/npc_common/etc/npc/NPCUseJobParam.ujp.json`](/client/02030004-v2/npc/npc_common/etc/npc/NPCUseJobParam.ujp.json).
