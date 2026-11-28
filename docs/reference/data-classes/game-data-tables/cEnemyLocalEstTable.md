# `cEnemyLocalEstTable`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEnemyLocalEstTable : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEnemyLocalEst.h` |
| Reached from | [`rEnemyLocalEst`](../../resource-classes/game-data-tables/rEnemyLocalEst.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mIdx` | `u32` |  |  |
| 0xc | `mSetUpOff` | `bool` |  |  |
| 0x10 | `mStatus` | `u32` |  |  |
| 0x14 | `mBitNo` | `u32` |  |  |
| 0x18 | `mCheckBit` | `bool` |  |  |
| 0x19 | `mPlayAlways` | `bool` |  |  |
| 0x1c | `mControlType` | `u32` |  |  |
| 0x20 | `mControlIndex` | `u32` |  |  |
| 0x24 | `mBitContrlCommand` | `u32` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cEnemyLocalEstTable::MyDTI::newInstance` (`rEnemyLocalEst/rEnemyLocalEst.cpp`)
- `cpEnemyLocalEst::checkStatusPartsNo` (`shared/cpEnemyLocalEst.cpp`)
- `cpEnemyLocalEst::setPlay` (`shared/cpEnemyLocalEst.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEnemyLocalEst/rEnemyLocalEst.cpp`)
- `getDataNum` (`rEnemyLocalEst/rEnemyLocalEst.cpp`)
- `load` (`rEnemyLocalEst/rEnemyLocalEst.cpp`)
- `loadCore` (`rEnemyLocalEst/rEnemyLocalEst.cpp`)
- `rEnemyLocalEst::loadData` (`rEnemyLocalEst/rEnemyLocalEst.cpp`)
- `save` (`derived/rEnemyLocalEst.save.cpp`)
- `~rTbl2` (`rEnemyLocalEst/rEnemyLocalEst.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEnemyLocalEst`](../../resource-classes/game-data-tables/rEnemyLocalEst.md)

<!-- data-model:generated end -->
