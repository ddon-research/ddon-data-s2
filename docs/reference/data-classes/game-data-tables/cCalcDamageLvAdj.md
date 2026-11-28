# `cCalcDamageLvAdj`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCalcDamageLvAdj : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCalcDamage.h` |
| Reached from | [`rCalcDamageLvAdj`](../../resource-classes/game-data-tables/rCalcDamageLvAdj.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mLvDiff` | `s16` |  |  |
| 0xc | `mLvAdj` | `f32[6]` |  |  |

## Enums

### `cCalcDamageLvAdj::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 17 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cCalcDamageLvAdj::MyDTI::newInstance` (`shared/rCalcDamage.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rCalcDamage.cpp`)
- `getDataNum` (`shared/rCalcDamage.cpp`)
- `load` (`shared/rCalcDamage.cpp`)
- `loadCore` (`shared/rCalcDamage.cpp`)
- `rCalcDamageLvAdj::loadData` (`shared/rCalcDamage.cpp`)
- `sObjCollision::getLvAdjData` (`shared/sObjCollision.cpp`)
- `save` (`derived/rCalcDamageLvAdj.save.cpp`)
- `~rTbl2` (`shared/rCalcDamage.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCalcDamageLvAdj`](../../resource-classes/game-data-tables/rCalcDamageLvAdj.md)

<!-- data-model:generated end -->
