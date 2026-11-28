# `cGatheringItem`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cGatheringItem : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rGatheringItem.h` |
| Reached from | [`rGatheringItem`](../../resource-classes/game-data-tables/rGatheringItem.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mItemNo` | `u32` |  |  |
| 0xc | `mType` | `u32` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cGatheringItem::MyDTI::newInstance` (`rGatheringItem/rGatheringItem.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rGatheringItem/rGatheringItem.cpp`)
- `getDataNum` (`rGatheringItem/rGatheringItem.cpp`)
- `load` (`rGatheringItem/rGatheringItem.cpp`)
- `loadCore` (`rGatheringItem/rGatheringItem.cpp`)
- `rGatheringItem::loadData` (`rGatheringItem/rGatheringItem.cpp`)
- `sOmManager::getGatheringItem` (`shared/sOmManager.cpp`)
- `save` (`derived/rGatheringItem.save.cpp`)
- `~rTbl2` (`rGatheringItem/rGatheringItem.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rGatheringItem`](../../resource-classes/game-data-tables/rGatheringItem.md)

<!-- data-model:generated end -->
