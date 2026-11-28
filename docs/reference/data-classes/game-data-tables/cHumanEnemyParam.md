# `cHumanEnemyParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cHumanEnemyParam : nJobParam::cJobInfo : MtObject` |
| Size | 144 bytes (0x90), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rHumanEnemyParam.h` |
| Reached from | [`rHumanEnemyParam`](../../resource-classes/game-data-tables/rHumanEnemyParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mMaxHp` | `u32` |  |  |
| 0x74 | `mGuardDef` | `u32` |  |  |
| 0x78 | `mWepAtk` | `u32` |  |  |
| 0x7c | `mWepMAtk` | `u32` |  |  |
| 0x80 | `mGuardCounterCnt` | `u32` |  |  |
| 0x84 | `mReturnTerritoryContTime` | `f32` |  |  |
| 0x88 | `mBeardownEffective` | `u8` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cHumanEnemyParam::MyDTI::newInstance` (`rHumanEnemyParam/rHumanEnemyParam.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rHumanEnemyParam/rHumanEnemyParam.cpp`)
- `getDataNum` (`rHumanEnemyParam/rHumanEnemyParam.cpp`)
- `load` (`rHumanEnemyParam/rHumanEnemyParam.cpp`)
- `loadCore` (`rHumanEnemyParam/rHumanEnemyParam.cpp`)
- `rHumanEnemyParam::loadData` (`rHumanEnemyParam/rHumanEnemyParam.cpp`)
- `save` (`derived/rHumanEnemyParam.save.cpp`)
- `~rTbl2` (`rHumanEnemyParam/rHumanEnemyParam.cpp`)

## Related

- Base: [`nJobParam::cJobInfo`](nJobParam.cJobInfo.md)
- The resource: [`rHumanEnemyParam`](../../resource-classes/game-data-tables/rHumanEnemyParam.md)

<!-- data-model:generated end -->
