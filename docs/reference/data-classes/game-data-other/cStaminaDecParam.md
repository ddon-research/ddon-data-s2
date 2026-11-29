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

No `cStaminaDecParam` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cStaminaDecList::importBinary` (`shared/rStaminaDecTbl.cpp`)
- `cStaminaDecParam::MyDTI::newInstance` (`shared/rStaminaDecTbl.cpp`)
- `~MtTypedArray` (`shared/rStaminaDecTbl.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rStaminaDecTbl`](../../resource-classes/game-data-other/rStaminaDecTbl.md)

<!-- data-model:generated end -->
