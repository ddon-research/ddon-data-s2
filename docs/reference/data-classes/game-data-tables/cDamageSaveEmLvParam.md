# `cDamageSaveEmLvParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDamageSaveEmLvParam : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCalcDamage.h` |
| Reached from | [`rDamageSaveEmLvParam`](../../resource-classes/game-data-tables/rDamageSaveEmLvParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mKeyLv` | `u32` |  |  |
| 0xc | `mSaveParamA` | `f32` |  |  |
| 0x10 | `mSaveParamB` | `f32` |  |  |
| 0x14 | `mSaveParamC` | `f32` |  |  |

## Enums

### `cDamageSaveEmLvParam::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 2 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cDamageSaveEmLvParam::MyDTI::newInstance` (`shared/rCalcDamage.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rCalcDamage.cpp`)
- `getDataNum` (`shared/rCalcDamage.cpp`)
- `load` (`shared/rCalcDamage.cpp`)
- `loadCore` (`shared/rCalcDamage.cpp`)
- `rDamageSaveEmLvParam::loadData` (`shared/rCalcDamage.cpp`)
- `sObjCollision::getDamageSaveEmLvParam` (`shared/sObjCollision.cpp`)
- `save` (`derived/rDamageSaveEmLvParam.save.cpp`)
- `~rTbl2` (`shared/rCalcDamage.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rDamageSaveEmLvParam`](../../resource-classes/game-data-tables/rDamageSaveEmLvParam.md)

<!-- data-model:generated end -->
