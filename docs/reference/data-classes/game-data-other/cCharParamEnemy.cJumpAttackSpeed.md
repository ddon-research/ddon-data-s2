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
| 0x8 | `mIsValid` | `bool` |  | The entry is used. *(inferred: the name)* |
| 0xc | `mSpeedZ` | `f32` |  | The forward speed. *(inferred: the name)* |
| 0x10 | `mSpeedY` | `f32` |  | The upward speed. *(inferred: the name)* |
| 0x14 | `mGravity` | `f32` |  | The gravity during the jump. *(inferred: the name)* |

## Values

No `cCharParamEnemy::cJumpAttackSpeed` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cCharParamEnemy::cJumpAttackSpeed::MyDTI::newInstance` (`rCharParamEnemy/cCharParamEnemy.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCharParamEnemy`](../../resource-classes/game-data-other/rCharParamEnemy.md)

<!-- data-model:generated end -->
