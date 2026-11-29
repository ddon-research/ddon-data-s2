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
| 0x8 | `mKeyLv` | `u32` |  | The enemy level from which the row applies: `sObjCollision::getBlowSaveEmLvParam(lv)` returns the first row whose `mKeyLv` ≤ lv; 61 in the one row. |
| 0xc | `mSaveRate` | `f32` |  | The knock-back resistance an enemy gains per level above `mKeyLv`: `calcSaveShrinkBlowAttack` returns job adjustment × `BLOW_SAVE_BASE_ADJ` × `mSaveRate` × (level − `mKeyLv` + 1), for enemies only; 1 in the one row. |

## Enums

### `cBlowSaveEmLvParam::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 2 | The file version: `load` fails unless the `u32` at offset 0 equals it (`getDataVersion()`, [rTbl2](../../formats/rtbl2.md)). |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cBlowSaveEmLvParam` records: 1 record in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mKeyLv` | 0x8 | 1 | 1 | `61` | `61` | `61` (1) |
| `mSaveRate` | 0xc | 1 | 1 | `1` | `1` | `1` (1) |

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
