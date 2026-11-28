# `cPlayerExpTable`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cPlayerExpTable : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rPlayerExpTable.h` |
| Reached from | [`rPlayerExpTable`](../../resource-classes/game-data-tables/rPlayerExpTable.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mNeedExp` | `u32` |  | The total experience needed for the level: 0, 300, 800, 1600, rising over 80 levels. *(values)* |
| 0xc | `mGainJobPoint` | `u32` |  | The job points gained at the level: 10000 or 20000 at the top levels. *(inferred: the field name)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cContextPlayerInfo::getNeedExp` (`shared/cContextPlayerInfo.cpp`)
- `cPlayerExpTable::MyDTI::newInstance` (`rPlayerExpTable/rPlayerExpTable.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rPlayerExpTable/rPlayerExpTable.cpp`)
- `getDataNum` (`rPlayerExpTable/rPlayerExpTable.cpp`)
- `load` (`rPlayerExpTable/rPlayerExpTable.cpp`)
- `loadCore` (`rPlayerExpTable/rPlayerExpTable.cpp`)
- `rPlayerExpTable::loadData` (`rPlayerExpTable/rPlayerExpTable.cpp`)
- `sGame::getPlayerExpTable` (`shared/sGame.cpp`)
- `save` (`derived/rPlayerExpTable.save.cpp`)
- `~rTbl2` (`rPlayerExpTable/rPlayerExpTable.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rPlayerExpTable`](../../resource-classes/game-data-tables/rPlayerExpTable.md)

<!-- data-model:generated end -->
