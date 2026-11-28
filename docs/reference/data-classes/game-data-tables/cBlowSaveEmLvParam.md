# `cBlowSaveEmLvParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cBlowSaveEmLvParam : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCalcDamage.h` |
| Reached from | [`rBlowSaveEmLvParam`](../../resource-classes/game-data-tables/rBlowSaveEmLvParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mKeyLv` | `u32` |  |  |
| 0xc | `mSaveRate` | `f32` |  |  |

## Enums

### `cBlowSaveEmLvParam::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 2 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cBlowSaveEmLvParam::MyDTI::newInstance` (`shared/rCalcDamage.cpp`)
- `cBlowShrinkDmInfo::calcSaveShrinkBlowAttack` (`shared/cBlowShrinkDmInfo.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rCalcDamage.cpp`)
- `getDataNum` (`shared/rCalcDamage.cpp`)
- `load` (`shared/rCalcDamage.cpp`)
- `loadCore` (`shared/rCalcDamage.cpp`)
- `rBlowSaveEmLvParam::loadData` (`shared/rCalcDamage.cpp`)
- `sObjCollision::getBlowSaveEmLvParam` (`shared/sObjCollision.cpp`)
- `save` (`derived/rBlowSaveEmLvParam.save.cpp`)
- `~rTbl2` (`shared/rCalcDamage.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rBlowSaveEmLvParam`](../../resource-classes/game-data-tables/rBlowSaveEmLvParam.md)

<!-- data-model:generated end -->
