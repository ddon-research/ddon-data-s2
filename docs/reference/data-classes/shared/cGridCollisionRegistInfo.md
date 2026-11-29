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

The reconstruction's own `load` ran over 6,491 files of the resource classes that hold `cGridCollisionRegistInfo`; no value of `cGridCollisionRegistInfo` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rCollision::bulkAllocateMemoryAll` (`recompilation/src/XFramework/rCollision.cpp`)
- `rCollision::clear` (`recompilation/src/XFramework/rCollision.cpp`)
- `rCollision::loadCore` (`recompilation/src/XFramework/rCollision.cpp`)
- `rCollision::releasePartsBroadPhaseData` (`recompilation/src/XFramework/rCollision.cpp`)
- `rZone::bulkMemoryAllocate` (`recompilation/src/XFramework/rZone.cpp`)
- `rZone::cGroupManager::deleteWorkMember` (`recompilation/src/XFramework/rZone.cpp`)
- `rZone::cGroupManager::loadBeforeAllocateAlign16` (`recompilation/src/XFramework/rZone.cpp`)
- `rZone::clear` (`recompilation/src/XFramework/rZone.cpp`)
- `rZone::divideMemory` (`recompilation/src/XFramework/rZone.cpp`)

## Related

- The resource classes: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md), [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md) and [Weather and time](../../../explanation/features/weather.md).
