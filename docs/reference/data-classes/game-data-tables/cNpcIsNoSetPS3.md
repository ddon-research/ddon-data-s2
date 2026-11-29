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

- `allocData` (`shared/rTbl2.cpp`)
- `cNpcIsNoSetPS3::MyDTI::newInstance` (`rNpcIsNoSetPS3/rNpcIsNoSetPS3.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rNpcIsNoSetPS3/rNpcIsNoSetPS3.cpp`)
- `getDataNum` (`rNpcIsNoSetPS3/rNpcIsNoSetPS3.cpp`)
- `load` (`rNpcIsNoSetPS3/rNpcIsNoSetPS3.cpp`)
- `loadCore` (`rNpcIsNoSetPS3/rNpcIsNoSetPS3.cpp`)
- `rNpcIsNoSetPS3::loadData` (`rNpcIsNoSetPS3/rNpcIsNoSetPS3.cpp`)
- `save` (`derived/rNpcIsNoSetPS3.save.cpp`)
- `~rTbl2` (`rNpcIsNoSetPS3/rNpcIsNoSetPS3.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rNpcIsNoSetPS3`](../../resource-classes/game-data-tables/rNpcIsNoSetPS3.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [NPCs and dialogue](../../../explanation/features/npcs.md).
