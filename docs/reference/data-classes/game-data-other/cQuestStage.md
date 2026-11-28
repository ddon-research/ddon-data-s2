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

## Where the code reads it

- `cQuestStage::MyDTI::newInstance` (`rQuestList/rQuestList.cpp`)
- `~MtTypedArray` (`rQuestList/rQuestList.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rQuestList`](../../resource-classes/game-data-other/rQuestList.md)

<!-- data-model:generated end -->
