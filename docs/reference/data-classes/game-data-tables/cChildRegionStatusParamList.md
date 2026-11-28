# `cChildRegionStatusParamList`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cChildRegionStatusParamList : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rRegionStatusParam.h` |
| Reached from | [`rChildRegionStatusParamList`](../../resource-classes/game-data-tables/rChildRegionStatusParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStatusNo` | `u32` |  |  |
| 0xc | `mStatusType` | `u32` |  |  |
| 0x10 | `mStatusPrio` | `s32` |  |  |
| 0x18 | `mpChildRegion` | `rChildRegionStatusParam*` |  |  |

## Where the code reads it

- `allocData` (`shared/rRegionStatusParam.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cChildRegionStatusParamList::MyDTI::newInstance` (`shared/rRegionStatusParam.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rRegionStatusParam.cpp`)
- `getDataNum` (`shared/rRegionStatusParam.cpp`)
- `load` (`shared/rRegionStatusParam.cpp`)
- `loadCore` (`shared/rRegionStatusParam.cpp`)
- `rChildRegionStatusParamList::loadData` (`shared/rRegionStatusParam.cpp`)
- `table_rChildRegionStatusParamList` (`derived/rChildRegionStatusParamList.save.cpp`)
- `~rTbl2` (`shared/rRegionStatusParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rChildRegionStatusParamList`](../../resource-classes/game-data-tables/rChildRegionStatusParamList.md)

<!-- data-model:generated end -->
