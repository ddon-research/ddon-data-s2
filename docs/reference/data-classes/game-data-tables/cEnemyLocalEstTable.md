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
| 0x8 | `mIdx` | `u32` |  | The entry's number; 1 to 40 *(inferred from the name)*. |
| 0xc | `mSetUpOff` | `bool` |  | The entry is skipped when the enemy is set up: `cpEnemyLocalEst::checkStatusPartsNo` tests it only on set-up. |
| 0x10 | `mStatus` | `u32` |  | When the entry plays; `checkStatusPartsNo` handles status 10 (the parts check). 1 to 10 *(the others: inferred)*. |
| 0x14 | `mBitNo` | `u32` |  | The parts bit to test: `checkStatusPartsNo` reads bit `mBitNo` of the model's `mPartsDisp`. |
| 0x18 | `mCheckBit` | `bool` |  | Whether the parts bit is tested; with it set, the entry plays when the bit is set (`checkStatusPartsNo`). |
| 0x19 | `mPlayAlways` | `bool` |  | The effect keeps playing *(inferred from the name)*. |
| 0x1c | `mControlType` | `u32` |  | What the entry controls, 1 to 23 *(inferred from the name)*. |
| 0x20 | `mControlIndex` | `u32` |  | The index of the controlled item, 0 to 35 *(inferred from the name)*. |
| 0x24 | `mBitContrlCommand` | `u32` |  | How a bit is changed, `cEnemyStatusChange::BIT_COMMAND_TYPE` (0 set, 1 or, 2 cut, 3 and, 4 not); 4 in 1,241 of 1,349 *(inferred: the same member name)*. |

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
