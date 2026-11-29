# `cGridCollisionRegistInfo`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cGridCollisionRegistInfo` |
| Size | 192 bytes (0xc0), a class |
| Header | `recompilation/src/XFramework/cGridCollision.h` |
| Held by | `rCollision::mpGridRegistInfo`, `rCollision::PartsInfo::pGridRegistInfo`, `rZone::mpGridRegisterInfo`, `rZone::cGroupManager::mpGridRegisterInfo` |
| Reached from | [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md), [`rZone`](../../resource-classes/stage-and-map/rZone.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mRegistAABBMinPos` | `MtFloat3` | 12 |  |
| 0xc | `mRegistParam` | `u32` |  |  |
| 0x10 | `mRegistAABBMaxPos` | `MtFloat3` | 12 |  |
| 0x1c | `mTraverseRefCount` | `u32[19][2]` |  |  |

## Values

No `cGridCollisionRegistInfo` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rCollision::bulkAllocateMemoryAll` (`shared/rCollision.cpp`)
- `rCollision::clear` (`shared/rCollision.cpp`)
- `rCollision::loadCore` (`shared/rCollision.cpp`)
- `rCollision::releasePartsBroadPhaseData` (`shared/rCollision.cpp`)
- `rZone::bulkMemoryAllocate` (`shared/rZone.cpp`)
- `rZone::cGroupManager::deleteWorkMember` (`shared/rZone.cpp`)
- `rZone::cGroupManager::loadBeforeAllocateAlign16` (`shared/rZone.cpp`)
- `rZone::clear` (`shared/rZone.cpp`)
- `rZone::divideMemory` (`shared/rZone.cpp`)

## Related

- The resource: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)
- The resource: [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md) and [Weather and time](../../../explanation/features/weather.md).
