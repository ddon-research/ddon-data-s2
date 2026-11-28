# `cDmJobAdjParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDmJobAdjParam : MtObject` |
| Size | 72 bytes (0x48), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCalcDamage.h` |
| Reached from | [`rDmJobAdjParam`](../../resource-classes/game-data-tables/rDmJobAdjParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mJobType` | `u32` |  |  |
| 0xc | `mActionRateAdj` | `f32` |  |  |
| 0x10 | `mDamageAdj` | `f32` |  |  |
| 0x14 | `mStaminaDamageAdj` | `f32` |  |  |
| 0x18 | `mEnchantDamageAdj` | `f32` |  |  |
| 0x1c | `mAbilityBlowAdj` | `f32` |  |  |
| 0x20 | `mHumanEmOcdAdj` | `f32` |  |  |
| 0x24 | `mTiredDamageAdj` | `f32` |  |  |
| 0x28 | `mChanceDamageAdj` | `f32` |  |  |
| 0x2c | `mAtDmRateMaxPhys` | `f32` |  |  |
| 0x30 | `mAtDmRateMaxMagic` | `f32` |  |  |
| 0x34 | `mHealBaseMagicAdjAdd` | `f32` |  |  |
| 0x38 | `mHealBaseMagicAdjMulti` | `f32` |  |  |
| 0x3c | `mHealWepMagicAdjAdd` | `f32` |  |  |
| 0x40 | `mHealWepMagicAdjMulti` | `f32` |  |  |
| 0x44 | `mShrinkBlowSaveAdj` | `f32` |  |  |

## Enums

### `cDmJobAdjParam::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 9 |  |

## Where the code reads it

- `allocData` (`shared/rCalcDamage.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cBlowShrinkDmInfo::calcSaveShrinkBlowAttack` (`shared/cBlowShrinkDmInfo.cpp`)
- `cDmJobAdjParam::MyDTI::newInstance` (`shared/rCalcDamage.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rCalcDamage.cpp`)
- `getDataNum` (`shared/rCalcDamage.cpp`)
- `load` (`shared/rCalcDamage.cpp`)
- `loadCore` (`shared/rCalcDamage.cpp`)
- `rDmJobAdjParam::loadData` (`shared/rCalcDamage.cpp`)
- `sObjCollision::getDmJobAdjParam` (`shared/sObjCollision.cpp`)
- `save` (`derived/rDmJobAdjParam.save.cpp`)
- `~rTbl2` (`shared/rCalcDamage.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rDmJobAdjParam`](../../resource-classes/game-data-tables/rDmJobAdjParam.md)

<!-- data-model:generated end -->
