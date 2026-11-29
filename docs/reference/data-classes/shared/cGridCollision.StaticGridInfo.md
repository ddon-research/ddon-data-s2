# `cGridCollision::StaticGridInfo`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cGridCollision::StaticGridInfo` |
| Size | 8 bytes (0x8), a struct |
| Header | `recompilation/src/XFramework/cGridCollision.h` |
| Held by | `cGridCollision::mpStaticGridInfo` |
| Reached from | [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md), [`rZone`](../../resource-classes/stage-and-map/rZone.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mLeafNum` | `u16` |  |  |
| 0x4 | `mLeafStart` | `u32` |  |  |

## Values

No `cGridCollision::StaticGridInfo` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGridCollision::getGridStaticInfoLeafIndex` (`shared/cGridCollision.cpp`)

## Related

- The resource: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)
- The resource: [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->
