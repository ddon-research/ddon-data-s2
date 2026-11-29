# `nCollision::ScrMaterialInfo`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nCollision::ScrMaterialInfo` |
| Size | 32 bytes (0x20), a struct |
| Header | `recompilation/src/XFramework/nCollision.h` |
| Reached from | [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `attribute` | `u32` |  | The material's attribute word *(inferred: the name)*. |
| 0x4 | `attr` | `u32[4]` |  | Four more attribute words *(inferred: the name)*. |
| 0x14 | `pading` | `u32[3]` |  | Padding to 32 bytes. |

## Values

No `nCollision::ScrMaterialInfo` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cpScrCollision::callbackAdjustPosition` (`shared/cpScrCollision.cpp`)
- `rCollisionHeightField::getGridMaterial` (`shared/rCollisionHeightField.cpp`)

## Related

- The resource: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)

<!-- data-model:generated end -->
