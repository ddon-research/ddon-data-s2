# `cQuestGroup`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cQuestGroup : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rQuestList.h` |
| Held by | `cQuestStage::mQuestGrp` |
| Reached from | [`rQuestList`](../../resource-classes/game-data-other/rQuestList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mQusetSet` | `MtTypedArray<cQuestSet>` | 32 | The units the group places. |
| 0x28 | `mComment` | `MtString` | 8 | A designer's comment (empty in the sample). |
| 0x30 | `mGroupNo` | `u32` |  | The group's number, from 1. |
| 0x34 | `mCondition` | `s32` |  | The condition (a quest flag number, 284) that shows the group. *(inferred: the name and the value)* |
| 0x38 | `mEraseCondition` | `s32` |  | The condition that removes it. *(inferred: the name)* |

## Values

No `cQuestGroup` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cQuestGroup::MyDTI::newInstance` (`rQuestList/rQuestList.cpp`)
- `~MtTypedArray` (`rQuestList/rQuestList.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rQuestList`](../../resource-classes/game-data-other/rQuestList.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md).
