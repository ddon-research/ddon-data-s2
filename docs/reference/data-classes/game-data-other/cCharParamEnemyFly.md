# `cCharParamEnemyFly`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCharParamEnemyFly : cCharParamEnemy : cCharParam : MtObject` |
| Size | 520 bytes (0x208), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cCharParamEnemyFly.h` |
| Reached from | [`rCharParamEnemy`](../../resource-classes/game-data-other/rCharParamEnemy.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x1e0 | `mHoverSpeed` | `f32` |  |  |
| 0x1e4 | `mHoverAltitude` | `f32[4]` |  |  |
| 0x1f4 | `mHoverLevelMax` | `s32` |  |  |
| 0x1f8 | `mFlySpeed` | `f32` |  |  |
| 0x1fc | `mFlyAltitude` | `f32` |  |  |
| 0x200 | `mHoverLevelRange` | `s32` |  |  |

## Where the code reads it

- `cCharParamEnemyFly::MyDTI::newInstance` (`rCharParamEnemy/cCharParamEnemyFly.cpp`)
- `rCharParamEnemy::load` (`rCharParamEnemy/rCharParamEnemy.cpp`)
- `rCharParamEnemy::save` (`rCharParamEnemy/rCharParamEnemy.cpp`)

## Related

- Base: [`cCharParamEnemy`](cCharParamEnemy.md)
- The resource: [`rCharParamEnemy`](../../resource-classes/game-data-other/rCharParamEnemy.md)

<!-- data-model:generated end -->
