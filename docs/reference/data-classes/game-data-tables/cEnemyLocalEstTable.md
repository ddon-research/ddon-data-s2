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

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cEnemyLocalEstTable` records: 1,349 records in 223 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mIdx` | 0x8 | 1,349 | 40 | `1` | `40` | `1` (524), `2` (229), `3` (153) |
| `mSetUpOff` | 0xc | 1,349 | 2 |  |  | `false` (767), `true` (582) |
| `mStatus` | 0x10 | 1,349 | 5 | `1` | `10` | `8` (582), `6` (547), `9` (209) |
| `mBitNo` | 0x14 | 1,349 | 22 | `0` | `102` | `0` (235), `1` (210), `2` (209) |
| `mCheckBit` | 0x18 | 1,349 | 2 |  |  | `true` (934), `false` (415) |
| `mPlayAlways` | 0x19 | 1,349 | 2 |  |  | `true` (752), `false` (597) |
| `mControlType` | 0x1c | 1,349 | 6 | `1` | `23` | `4` (533), `2` (504), `3` (249) |
| `mControlIndex` | 0x20 | 1,349 | 36 | `0` | `35` | `1` (358), `2` (270), `3` (253) |
| `mBitContrlCommand` | 0x24 | 1,349 | 4 | `0` | `4` | `4` (1,241), `0` (95), `2` (11) |

## Where the code reads it

- `cpEnemyLocalEst::checkStatusPartsNo` (`recompilation/src/DD_ONLINE/prog/cpEnemyLocalEst.cpp`)
- `cpEnemyLocalEst::setPlay` (`recompilation/src/DD_ONLINE/prog/cpEnemyLocalEst.cpp`)
- `rEnemyLocalEst::loadData` (`recompilation/src/DD_ONLINE/prog/rEnemyLocalEst.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEnemyLocalEst`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rEnemyLocalEst`](../../resource-classes/game-data-tables/rEnemyLocalEst.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEnemyLocalEst`](../../resource-classes/game-data-tables/rEnemyLocalEst.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.ele.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.ele.json).
