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

The reconstruction's own `load` ran over 479 files of the resource classes that hold `cQuestGroup`; no value of `cQuestGroup` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cQuestUnitManager::init` (`recompilation/src/DD_ONLINE/prog/cQuestUnitManager.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rQuestList`](../../resource-classes/game-data-other/rQuestList.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md).

## Sample

A file of [`rQuestList`](../../resource-classes/game-data-other/rQuestList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/quest/q00000001/quest/00000001/q00000001_st0101.qst.json`](/client/02030004-v2/quest/q00000001/quest/00000001/q00000001_st0101.qst.json).
