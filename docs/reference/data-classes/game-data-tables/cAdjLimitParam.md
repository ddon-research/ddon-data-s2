# `cAdjLimitParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAdjLimitParam : MtObject` |
| Size | 816 bytes (0x330), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCalcDamage.h` |
| Reached from | [`rAdjLimitParam`](../../resource-classes/game-data-tables/rAdjLimitParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mGuardAtkAdjMax` | `f32[5]` |  |  |
| 0x1c | `mGuardAtkAdjMin` | `f32[5]` |  |  |
| 0x30 | `mGuardDefAdjMax` | `f32[5]` |  |  |
| 0x44 | `mGuardDefAdjMin` | `f32[5]` |  |  |
| 0x58 | `mStaminaDamageAdjMax` | `f32[5]` |  |  |
| 0x6c | `mStaminaDamageAdjMin` | `f32[5]` |  |  |
| 0x80 | `mHpDamageAtkAdjMax` | `f32[7]` |  |  |
| 0x9c | `mHpDamageAtkAdjMin` | `f32[7]` |  |  |
| 0xb8 | `mHpDamageDefAdjMax` | `f32[7]` |  |  |
| 0xd4 | `mHpDamageDefAdjMin` | `f32[7]` |  |  |
| 0xf0 | `mShrinkAtkAdjMax` | `f32[5]` |  |  |
| 0x104 | `mShrinkAtkAdjMin` | `f32[5]` |  |  |
| 0x118 | `mShrinkDefAdjMax` | `f32[5]` |  |  |
| 0x12c | `mShrinkDefAdjMin` | `f32[5]` |  |  |
| 0x140 | `mBlowAtkAdjMax` | `f32[5]` |  |  |
| 0x154 | `mBlowAtkAdjMin` | `f32[5]` |  |  |
| 0x168 | `mBlowDefAdjMax` | `f32[5]` |  |  |
| 0x17c | `mBlowDefAdjMin` | `f32[5]` |  |  |
| 0x190 | `mShakeAtkAdjMax` | `f32[5]` |  |  |
| 0x1a4 | `mShakeAtkAdjMin` | `f32[5]` |  |  |
| 0x1b8 | `mShakeDefAdjMax` | `f32[5]` |  |  |
| 0x1cc | `mShakeDefAdjMin` | `f32[5]` |  |  |
| 0x1e0 | `mDownAtkAdjMax` | `f32[5]` |  |  |
| 0x1f4 | `mDownAtkAdjMin` | `f32[5]` |  |  |
| 0x208 | `mDownDefAdjMax` | `f32[5]` |  |  |
| 0x21c | `mDownDefAdjMin` | `f32[5]` |  |  |
| 0x230 | `mOcdAtkAdjMax` | `f32[5]` |  |  |
| 0x244 | `mOcdAtkAdjMin` | `f32[5]` |  |  |
| 0x258 | `mOcdDefAdjMax` | `f32[5]` |  |  |
| 0x26c | `mOcdDefAdjMin` | `f32[5]` |  |  |
| 0x280 | `mHpHealAtkAdjMax` | `f32[5]` |  |  |
| 0x294 | `mHpHealAtkAdjMin` | `f32[5]` |  |  |
| 0x2a8 | `mHpHealDefAdjMax` | `f32[5]` |  |  |
| 0x2bc | `mHpHealDefAdjMin` | `f32[5]` |  |  |
| 0x2d0 | `mStaminaHealAtkAdjMax` | `f32[5]` |  |  |
| 0x2e4 | `mStaminaHealAtkAdjMin` | `f32[5]` |  |  |
| 0x2f8 | `mStaminaHealDefAdjMax` | `f32[5]` |  |  |
| 0x30c | `mStaminaHealDefAdjMin` | `f32[5]` |  |  |
| 0x320 | `mHolyAbsorpMax` | `u16` |  |  |
| 0x322 | `mHolyAbsorpMin` | `u16` |  |  |
| 0x324 | `mDamageMax` | `f32` |  |  |
| 0x328 | `mDamageMin` | `f32` |  |  |

## Enums

### `cAdjLimitParam::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 5 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cAdjLimitParam::MyDTI::newInstance` (`shared/rCalcDamage.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rCalcDamage.cpp`)
- `getDataNum` (`shared/rCalcDamage.cpp`)
- `load` (`shared/rCalcDamage.cpp`)
- `loadCore` (`shared/rCalcDamage.cpp`)
- `rAdjLimitParam::loadData` (`shared/rCalcDamage.cpp`)
- `save` (`derived/rAdjLimitParam.save.cpp`)
- `~rTbl2` (`shared/rCalcDamage.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rAdjLimitParam`](../../resource-classes/game-data-tables/rAdjLimitParam.md)

<!-- data-model:generated end -->
