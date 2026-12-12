# `cCalcDamageAtdmAdj`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCalcDamageAtdmAdj : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCalcDamage.h` |
| Reached from | [`rCalcDamageAtdmAdj`](../../resource-classes/game-data-tables/rCalcDamageAtdmAdj.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mAtdmRate` | `f32` |  | The key: the attack-to-defence balance, -200 to 200 in steps of 1 (401 rows per file) *(inferred: "atdm" = attack/defence, from the names)*. |
| 0xc | `mDamageAdj` | `f32` |  | The damage multiplier at that balance, 0.16 at -200 to 6.19 at 200 *(the curve: the file's values)*. The `Em` file holds the curve for enemies *(inferred from the file name)*. |

## Enums

### `cCalcDamageAtdmAdj::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 | The file version: `load` fails unless the `u32` at offset 0 equals it (`getDataVersion()`, [rTbl2](../../formats/rtbl2.md)). |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cCalcDamageAtdmAdj` records: 802 records in 2 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mAtdmRate` | 0x8 | 802 | 401 | `-200` | `200` | `-1` (2), `-10` (2), `-100` (2) |
| `mDamageAdj` | 0xc | 802 | 401 | `0.161506` | `6.191736` | `0.161506` (2), `0.162985` (2), `0.164477` (2) |

## Where the code reads it

- `rCalcDamageAtdmAdj::loadData` (`recompilation/src/DD_ONLINE/prog/rCalcDamage.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCalcDamageAtdmAdj`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rCalcDamageAtdmAdj`](../../resource-classes/game-data-tables/rCalcDamageAtdmAdj.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).

## Sample

A file of [`rCalcDamageAtdmAdj`](../../resource-classes/game-data-tables/rCalcDamageAtdmAdj.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/etc/calcDamageAdjAtDm.cda.json`](/client/02030004-v2/game_common/etc/calcDamageAdjAtDm.cda.json).
