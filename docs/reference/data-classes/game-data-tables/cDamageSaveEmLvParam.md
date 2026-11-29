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
| 0x8 | `mKeyLv` | `u32` |  | The enemy level from which the row applies: `sObjCollision::getDamageSaveEmLvParam(lv)` returns the first row whose `mKeyLv` ≤ lv; 61. |
| 0xc | `mSaveParamA` | `f32` |  | The first term of the damage reduction high-level enemies get ([combat](../../../explanation/features/combat.md#how-a-hit-resolves): `damageEmLvAdj`); 210 *(inferred: the formula is in `calcFinalAttack`, not read here)*. |
| 0x10 | `mSaveParamB` | `f32` |  | The second term; 3. |
| 0x14 | `mSaveParamC` | `f32` |  | The third term; 30. |

## Enums

### `cDamageSaveEmLvParam::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 2 | The file version: `load` fails unless the `u32` at offset 0 equals it (`getDataVersion()`, [rTbl2](../../formats/rtbl2.md)). |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cDamageSaveEmLvParam` records: 1 record in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mKeyLv` | 0x8 | 1 | 1 | `61` | `61` | `61` (1) |
| `mSaveParamA` | 0xc | 1 | 1 | `210` | `210` | `210` (1) |
| `mSaveParamB` | 0x10 | 1 | 1 | `3` | `3` | `3` (1) |
| `mSaveParamC` | 0x14 | 1 | 1 | `30` | `30` | `30` (1) |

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
