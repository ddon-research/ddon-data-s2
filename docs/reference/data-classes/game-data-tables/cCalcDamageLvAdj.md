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
| 0x8 | `mLvDiff` | `s16` |  | The level difference (attacker minus defender) up to which the row applies; the six rows are -999, -20, -6, 6, 20, 999 *(inferred: the name and `sObjCollision::getLvAdjData(attacker, defender)`'s local `s32 diff`)*. |
| 0xc | `mLvAdj` | `f32[6]` |  | The multipliers at that difference, one per `nObjCollision::LV_ADJ_TYPE`: damage, shrink, blow, ocd, down, stamina damage (`LV_ADJ_NUM` = 6). |

## Enums

### `cCalcDamageLvAdj::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 17 | The file version: `load` fails unless the `u32` at offset 0 equals it (`getDataVersion()`, [rTbl2](../../formats/rtbl2.md)). |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cCalcDamageLvAdj` records: 6 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mLvDiff` | 0x8 | 6 | 6 | `-999` | `999` | `-20` (1), `-6` (1), `-999` (1) |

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

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).
