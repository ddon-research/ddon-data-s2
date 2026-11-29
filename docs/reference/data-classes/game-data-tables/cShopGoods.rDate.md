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

No `cShopGoods::rDate` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cShopGoods::rDate::MyDTI::newInstance` (`shared/rShopGoods.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rShopGoods`](../../resource-classes/game-data-tables/rShopGoods.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Shops, the bazaar, the gacha and GP](../../../explanation/features/shops.md).
