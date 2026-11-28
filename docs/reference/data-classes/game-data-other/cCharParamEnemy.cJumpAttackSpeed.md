# `cCharParamEnemy::cJumpAttackSpeed`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCharParamEnemy::cJumpAttackSpeed : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cCharParamEnemy.h` |
| Held by | `cCharParamEnemy::mJumpAttackSpeed` |
| Reached from | [`rCharParamEnemy`](../../resource-classes/game-data-other/rCharParamEnemy.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mIsValid` | `bool` |  |  |
| 0xc | `mSpeedZ` | `f32` |  |  |
| 0x10 | `mSpeedY` | `f32` |  |  |
| 0x14 | `mGravity` | `f32` |  |  |

## Where the code reads it

- `cCharParamEnemy::cJumpAttackSpeed::MyDTI::newInstance` (`rCharParamEnemy/cCharParamEnemy.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCharParamEnemy`](../../resource-classes/game-data-other/rCharParamEnemy.md)

<!-- data-model:generated end -->
