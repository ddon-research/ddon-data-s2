# `cQuestHistoryData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cQuestHistoryData : cUIResource : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rQuestHistoryData.h` |
| Reached from | [`rQuestHistoryData`](../../resource-classes/gui-and-text/rQuestHistoryData.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mQuestId` | `u32` |  |  |
| 0xc | `mImageId` | `u16` |  |  |
| 0xe | `mSortId` | `u16` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cQuestHistoryData::MyDTI::newInstance` (`rQuestHistoryData/rQuestHistoryData.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rQuestHistoryData/rQuestHistoryData.cpp`)
- `getDataNum` (`rQuestHistoryData/rQuestHistoryData.cpp`)
- `load` (`rQuestHistoryData/rQuestHistoryData.cpp`)
- `loadCore` (`rQuestHistoryData/rQuestHistoryData.cpp`)
- `rQuestHistoryData::loadData` (`rQuestHistoryData/rQuestHistoryData.cpp`)
- `save` (`derived/rQuestHistoryData.save.cpp`)
- `~rTbl2` (`rQuestHistoryData/rQuestHistoryData.cpp`)

## Related

- Base: [`cUIResource`](../shared/cUIResource.md)
- The resource: [`rQuestHistoryData`](../../resource-classes/gui-and-text/rQuestHistoryData.md)

<!-- data-model:generated end -->
