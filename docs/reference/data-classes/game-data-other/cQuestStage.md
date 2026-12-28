# `cQuestStage`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cQuestStage : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rQuestList.h` |
| Held by | `rQuestList::mQuestStage` |
| Reached from | [`rQuestList`](../../resource-classes/game-data-other/rQuestList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStageNo` | `s32` |  | The stage, by number (101 in `q00000001_st0101.qst`, the file name's `st0101`). |
| 0x10 | `mQuestGrp` | `MtTypedArray<cQuestGroup>` | 32 | The quest's groups in that stage. |

## Values

The reconstruction's own `load` ran over 479 files of the resource classes that hold `cQuestStage`; no value of `cQuestStage` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cQuestUnitManager::init` (`recompilation/src/DD_ONLINE/prog/cQuestUnitManager.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rQuestList`](../../resource-classes/game-data-other/rQuestList.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md).

## Sample

A file of [`rQuestList`](../../resource-classes/game-data-other/rQuestList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/quest/q00000001/quest/00000001/q00000001_st0101.qst.json`](/client/02030004-v2/quest/q00000001/quest/00000001/q00000001_st0101.qst.json).
