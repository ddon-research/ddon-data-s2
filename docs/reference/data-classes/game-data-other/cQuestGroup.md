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
| 0x8 | `mQusetSet` | `MtTypedArray<cQuestSet>` | 32 |  |
| 0x28 | `mComment` | `MtString` | 8 |  |
| 0x30 | `mGroupNo` | `u32` |  |  |
| 0x34 | `mCondition` | `s32` |  |  |
| 0x38 | `mEraseCondition` | `s32` |  |  |

## Where the code reads it

- `cQuestGroup::MyDTI::newInstance` (`rQuestList/rQuestList.cpp`)
- `~MtTypedArray` (`rQuestList/rQuestList.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rQuestList`](../../resource-classes/game-data-other/rQuestList.md)

<!-- data-model:generated end -->
