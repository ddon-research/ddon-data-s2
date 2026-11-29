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
| 0x1e0 | `mHoverSpeed` | `f32` |  | The hover speed. *(inferred: the name)* |
| 0x1e4 | `mHoverAltitude` | `f32[4]` |  | The altitudes of four hover levels. *(inferred: the name)* |
| 0x1f4 | `mHoverLevelMax` | `s32` |  | The highest hover level. *(inferred: the name)* |
| 0x1f8 | `mFlySpeed` | `f32` |  | The flight speed. *(inferred: the name)* |
| 0x1fc | `mFlyAltitude` | `f32` |  | The flight altitude. *(inferred: the name)* |
| 0x200 | `mHoverLevelRange` | `s32` |  | The range of hover levels. *(inferred: the name)* |

## Values

No `cCharParamEnemyFly` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cCharParamEnemyFly::MyDTI::newInstance` (`rCharParamEnemy/cCharParamEnemyFly.cpp`)
- `rCharParamEnemy::load` (`rCharParamEnemy/rCharParamEnemy.cpp`)
- `rCharParamEnemy::save` (`rCharParamEnemy/rCharParamEnemy.cpp`)

## Related

- Base: [`cCharParamEnemy`](cCharParamEnemy.md)
- The resource: [`rCharParamEnemy`](../../resource-classes/game-data-other/rCharParamEnemy.md)

<!-- data-model:generated end -->
