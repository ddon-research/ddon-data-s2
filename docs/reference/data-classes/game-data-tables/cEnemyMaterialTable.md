# `cEnemyMaterialTable`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEnemyMaterialTable : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEnemyMaterialTable.h` |
| Reached from | [`rEnemyMaterialTable`](../../resource-classes/game-data-tables/rEnemyMaterialTable.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mIdx` | `u32` |  | The entry's number, 1 to 5 *(inferred from the name)*. |
| 0xc | `mMaterialType` | `u32` |  | The material change's kind, 1 to 3; it may follow `cDDMaterialCtrl::CONTROL_TYPE` (1 burn, 2 freeze) *(inferred: the names)*. |
| 0x10 | `mMaterialNo` | `s32` |  | The material to change, 1 to 5 *(inferred from the name)*. |
| 0x14 | `mMaterialWeakPointNo` | `u32` |  | The weak point the change marks; 0 for none *(inferred from the name)*. |
| 0x18 | `mMaterialAnimationType` | `u32` |  | The material animation, 0 to 10 *(inferred from the name)*. |
| 0x1c | `mDieIsNoCall` | `bool` |  | The change is not made once the enemy is dead *(inferred from the name)*. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cEnemyMaterialTable` records: 608 records in 201 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mIdx` | 0x8 | 608 | 5 | `1` | `5` | `1` (213), `2` (195), `3` (194) |
| `mMaterialType` | 0xc | 608 | 3 | `1` | `3` | `1` (591), `3` (13), `2` (4) |
| `mMaterialNo` | 0x10 | 608 | 5 | `1` | `5` | `1` (201), `2` (201), `3` (200) |
| `mMaterialWeakPointNo` | 0x14 | 608 | 3 | `0` | `2` | `0` (604), `1` (2), `2` (2) |
| `mMaterialAnimationType` | 0x18 | 608 | 5 | `0` | `10` | `0` (595), `8` (4), `9` (4) |
| `mDieIsNoCall` | 0x1c | 608 | 2 |  |  | `false` (606), `true` (2) |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cEnemyMaterialTable::MyDTI::newInstance` (`rEnemyMaterialTable/rEnemyMaterialTable.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEnemyMaterialTable/rEnemyMaterialTable.cpp`)
- `getDataNum` (`rEnemyMaterialTable/rEnemyMaterialTable.cpp`)
- `load` (`rEnemyMaterialTable/rEnemyMaterialTable.cpp`)
- `loadCore` (`rEnemyMaterialTable/rEnemyMaterialTable.cpp`)
- `rEnemyMaterialTable::loadData` (`rEnemyMaterialTable/rEnemyMaterialTable.cpp`)
- `save` (`derived/rEnemyMaterialTable.save.cpp`)
- `~rTbl2` (`rEnemyMaterialTable/rEnemyMaterialTable.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEnemyMaterialTable`](../../resource-classes/game-data-tables/rEnemyMaterialTable.md)

<!-- data-model:generated end -->
