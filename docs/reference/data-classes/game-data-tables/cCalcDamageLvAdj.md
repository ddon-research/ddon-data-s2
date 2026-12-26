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

- `rCalcDamageLvAdj::loadData` (`recompilation/src/DD_ONLINE/prog/rCalcDamage.cpp`)
- `sObjCollision::getLvAdjData` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCalcDamageLvAdj`, which the export leaves out
- `uHuman::calcStaminaDamage` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rCalcDamageLvAdj`](../../resource-classes/game-data-tables/rCalcDamageLvAdj.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).

## Sample

A file of [`rCalcDamageLvAdj`](../../resource-classes/game-data-tables/rCalcDamageLvAdj.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/etc/calcDamageAdjLv.cdl.json`](/client/02030004-v2/game_common/etc/calcDamageAdjLv.cdl.json).
