# `cEmBaseInfoSv`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEmBaseInfoSv : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEmBaseInfoSv.h` |
| Reached from | [`rEmBaseInfoSv`](../../resource-classes/game-data-tables/rEmBaseInfoSv.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mEnemyID` | `u32` |  |  |
| 0xc | `mEmCategory` | `u32` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cEmBaseInfoSv::MyDTI::newInstance` (`rEmBaseInfoSv/rEmBaseInfoSv.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEmBaseInfoSv/rEmBaseInfoSv.cpp`)
- `getDataNum` (`rEmBaseInfoSv/rEmBaseInfoSv.cpp`)
- `load` (`rEmBaseInfoSv/rEmBaseInfoSv.cpp`)
- `loadCore` (`rEmBaseInfoSv/rEmBaseInfoSv.cpp`)
- `rEmBaseInfoSv::loadData` (`rEmBaseInfoSv/rEmBaseInfoSv.cpp`)
- `save` (`derived/rEmBaseInfoSv.save.cpp`)
- `~rTbl2` (`rEmBaseInfoSv/rEmBaseInfoSv.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEmBaseInfoSv`](../../resource-classes/game-data-tables/rEmBaseInfoSv.md)

<!-- data-model:generated end -->
