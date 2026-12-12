# `cShopGoods::rDate`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cShopGoods::rDate : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rShopGoods.h` |
| Held by | `cShopGoods::mEndDate`, `cShopGoods::mRealDate`, `cShopGoods::mStartDate` |
| Reached from | [`rShopGoods`](../../resource-classes/game-data-tables/rShopGoods.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mYear` | `u16` |  | The year. *(the field name)* |
| 0xa | `mMonth` | `u8` |  | The month, 1 to 12; 0 unset. *(the field name; values)* |
| 0xb | `mDay` | `u8` |  | The day of the month; 0 unset. *(the field name; values)* |

## Values

The reconstruction's own `load` ran over 7 files of the resource classes that hold `cShopGoods::rDate`; no value of `cShopGoods::rDate` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- Base: `MtObject`
- The resource class: [`rShopGoods`](../../resource-classes/game-data-tables/rShopGoods.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Shops, the bazaar, the gacha and GP](../../../explanation/features/shops.md).

## Sample

A file of [`rShopGoods`](../../resource-classes/game-data-tables/rShopGoods.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/sg300000/etc/goods_general.spg_tbl.json`](/client/02030004-v2/sg300000/etc/goods_general.spg_tbl.json).
