# `cStaminaDecParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cStaminaDecParam : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rStaminaDecTbl.h` |
| Held by | `cStaminaDecList::mStaminaDecList` |
| Reached from | [`rStaminaDecTbl`](../../resource-classes/game-data-other/rStaminaDecTbl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStamina` | `f32` |  | The stamina value. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 11 files of the resource classes that hold `cStaminaDecParam`; no value of `cStaminaDecParam` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cStaminaCtrl::stProcParam::convertFromSequence` (`recompilation/src/DD_ONLINE/prog/cStaminaCtrl.cpp`)
- `cStaminaDecList::importBinary` (`recompilation/src/DD_ONLINE/prog/rStaminaDecTbl.cpp`)
- `uHuman::callbackWinTarget` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHuman::requestStaminaUpdate` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rStaminaDecTbl`](../../resource-classes/game-data-other/rStaminaDecTbl.md)

<!-- data-model:generated end -->

## Sample

A file of [`rStaminaDecTbl`](../../resource-classes/game-data-other/rStaminaDecTbl.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/Human/obj/pl/pl000000/param/stamina/common.sdt.json`](/client/02030004-v2/Human/obj/pl/pl000000/param/stamina/common.sdt.json).
