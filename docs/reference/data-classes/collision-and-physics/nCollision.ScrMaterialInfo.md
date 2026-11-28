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
| 0x0 | `attribute` | `u32` |  |  |
| 0x4 | `attr` | `u32[4]` |  |  |
| 0x14 | `pading` | `u32[3]` |  |  |

## Where the code reads it

- `cpScrCollision::callbackAdjustPosition` (`shared/cpScrCollision.cpp`)
- `rCollisionHeightField::getGridMaterial` (`shared/rCollisionHeightField.cpp`)

## Related

- The resource: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)

<!-- data-model:generated end -->
