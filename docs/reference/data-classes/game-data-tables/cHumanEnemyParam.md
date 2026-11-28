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
| 0x70 | `mMaxHp` | `u32` |  | The human enemy's maximum HP at this level: 162 to 65000. *(inferred: the field name)* |
| 0x74 | `mGuardDef` | `u32` |  | The defence while guarding: 5000 in 736 of 924 records. *(inferred: the field name)* |
| 0x78 | `mWepAtk` | `u32` |  | The weapon's physical attack added to the job stats: 23 to 3360. *(inferred: the field name)* |
| 0x7c | `mWepMAtk` | `u32` |  | The weapon's magic attack: 0 to 3319. *(inferred: the field name)* |
| 0x80 | `mGuardCounterCnt` | `u32` |  | How many guarded hits before a counter: 3 in 803 of 924. *(inferred: the field name)* |
| 0x84 | `mReturnTerritoryContTime` | `f32` |  | How long the enemy may stay out of its territory before it returns: 5400 in every record, 90 seconds if frames. *(inferred: the field name)* |
| 0x88 | `mBeardownEffective` | `u8` |  | Whether a bear-down (pinning) attack works on it; 0 in every record. *(inferred: the field name)* |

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
