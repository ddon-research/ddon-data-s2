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

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cEnemyLocalEstTable` records: 1349 records in 223 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mIdx` | 0x8 | 1349 | 40 | `1` | `40` | `1` (524), `2` (229), `3` (153) |
| `mSetUpOff` | 0xc | 1349 | 2 |  |  | `false` (767), `true` (582) |
| `mStatus` | 0x10 | 1349 | 5 | `1` | `10` | `8` (582), `6` (547), `9` (209) |
| `mBitNo` | 0x14 | 1349 | 22 | `0` | `102` | `0` (235), `1` (210), `2` (209) |
| `mCheckBit` | 0x18 | 1349 | 2 |  |  | `true` (934), `false` (415) |
| `mPlayAlways` | 0x19 | 1349 | 2 |  |  | `true` (752), `false` (597) |
| `mControlType` | 0x1c | 1349 | 6 | `1` | `23` | `4` (533), `2` (504), `3` (249) |
| `mControlIndex` | 0x20 | 1349 | 36 | `0` | `35` | `1` (358), `2` (270), `3` (253) |
| `mBitContrlCommand` | 0x24 | 1349 | 4 | `0` | `4` | `4` (1241), `0` (95), `2` (11) |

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
