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
| 0x8 | `mStatusNo` | `u32` |  | The region set's number in the list, 1 to 6 *(inferred from the name)*. |
| 0xc | `mStatusType` | `u32` |  | When the set applies, `nRegionStatus::REGION_C_STATUS_TYPE`: 2 script (711 of 760), 3 normal, 4 rage, 5 shaken, 6 chance-down, 7 and 8 the enemy's own *(the enum: name and range)*. |
| 0x10 | `mStatusPrio` | `s32` |  | The set's priority; 0 in every record, so the enum's per-type defaults (`REGION_C_STATUS_PRIO`) apply *(inferred)*. |
| 0x18 | `mpChildRegion` | `rChildRegionStatusParam*` |  | The region set itself, a loaded [rChildRegionStatusParam](../../resource-classes/game-data-tables/rChildRegionStatusParam.md). |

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
