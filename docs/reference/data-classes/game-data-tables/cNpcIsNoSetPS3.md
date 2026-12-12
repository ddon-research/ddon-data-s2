# `cNpcIsNoSetPS3`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cNpcIsNoSetPS3 : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rNpcIsNoSetPS3.h` |
| Reached from | [`rNpcIsNoSetPS3`](../../resource-classes/game-data-tables/rNpcIsNoSetPS3.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStageNo` | `u16` |  | The stage: 120, Farana Plains, in all four records. *(names: the stage list)* |
| 0xa | `mGroupNo` | `u16` |  | The set group in that stage's layout: 5. *(inferred: the field name)* |
| 0xc | `mUnitNo` | `u8` |  | The unit (the NPC's place in the group): 7, 8, 11 and 13. *(inferred: the field name)* |
| 0x10 | `mQuestId` | `u32` |  | The quest the placement belongs to; 0 none. *(inferred: the field name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cNpcIsNoSetPS3` records: 4 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mStageNo` | 0x8 | 4 | 1 | `120` | `120` | `120` (4) |
| `mGroupNo` | 0xa | 4 | 1 | `5` | `5` | `5` (4) |
| `mUnitNo` | 0xc | 4 | 4 | `7` | `13` | `11` (1), `13` (1), `7` (1) |
| `mQuestId` | 0x10 | 4 | 1 | `0` | `0` | `0` (4) |

## Where the code reads it

- `rNpcIsNoSetPS3::loadData` (`recompilation/src/DD_ONLINE/prog/rNpcIsNoSetPS3.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rNpcIsNoSetPS3`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rNpcIsNoSetPS3`](../../resource-classes/game-data-tables/rNpcIsNoSetPS3.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [NPCs and dialogue](../../../explanation/features/npcs.md).

## Sample

A file of [`rNpcIsNoSetPS3`](../../resource-classes/game-data-tables/rNpcIsNoSetPS3.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/npc/npc_common/etc/npc/NPCIsNoSetPS3.nsp.json`](/client/02030004-v2/npc/npc_common/etc/npc/NPCIsNoSetPS3.nsp.json).
