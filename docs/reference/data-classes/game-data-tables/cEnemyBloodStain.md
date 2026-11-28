# `cEnemyBloodStain`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEnemyBloodStain : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEnemyBloodStain.h` |
| Reached from | [`rEnemyBloodStain`](../../resource-classes/game-data-tables/rEnemyBloodStain.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mBloodStainType` | `s32` |  |  |
| 0xc | `mHpRateLv1` | `f32` |  |  |
| 0x10 | `mHpRateLv2` | `f32` |  |  |
| 0x14 | `mHpRateLv3` | `f32` |  |  |
| 0x18 | `mRegionNoLv1` | `s32` |  |  |
| 0x1c | `mRegionNoLv2` | `s32` |  |  |
| 0x20 | `mRegionNoLv3` | `s32` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cEnemyBloodStain::MyDTI::newInstance` (`rEnemyBloodStain/rEnemyBloodStain.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEnemyBloodStain/rEnemyBloodStain.cpp`)
- `getDataNum` (`rEnemyBloodStain/rEnemyBloodStain.cpp`)
- `load` (`rEnemyBloodStain/rEnemyBloodStain.cpp`)
- `loadCore` (`rEnemyBloodStain/rEnemyBloodStain.cpp`)
- `rEnemyBloodStain::loadData` (`rEnemyBloodStain/rEnemyBloodStain.cpp`)
- `save` (`derived/rEnemyBloodStain.save.cpp`)
- `~rTbl2` (`rEnemyBloodStain/rEnemyBloodStain.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEnemyBloodStain`](../../resource-classes/game-data-tables/rEnemyBloodStain.md)

<!-- data-model:generated end -->
