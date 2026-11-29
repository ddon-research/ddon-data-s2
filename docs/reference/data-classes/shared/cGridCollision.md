# `cGridCollision`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cGridCollision : MtObject` |
| Size | 336 bytes (0x150), a class |
| Header | `recompilation/src/XFramework/cGridCollision.h` |
| Held by | `rCollision::mpGrid`, `rCollision::PartsInfo::pGrid`, `rZone::mpGrid`, `rZone::cGroupManager::mpGrid` |
| Reached from | [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md), [`rZone`](../../resource-classes/stage-and-map/rZone.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mMagic` | `u32` |  |  |
| 0xc | `mVersion` | `u32` |  |  |
| 0x10 | `mFlgOutsideMemoryAllocate` | `bool` |  |  |
| 0x20 | `mBoundingAABB` | `MtAABB` | 32 |  |
| 0x40 | `mGridSize` | `MtVector3` | 16 |  |
| 0x50 | `mGridSizeInv` | `MtVector3` | 16 |  |
| 0x60 | `mOffset` | `MtVector3` | 16 |  |
| 0x70 | `mpGridInfo` | `cGridCollision::cCellRegisterArrayBase*` |  |  |
| 0x78 | `mGridNumX` | `u16` |  |  |
| 0x7a | `mGridNumPadding` | `u16` |  |  |
| 0x7c | `mGridNumZ` | `u16` |  |  |
| 0x80 | `mTraverseRefCount` | `u32[19][2]` |  |  |
| 0x118 | `mTraverseNest` | `u8[19]` |  |  |
| 0x12c | `mTotalRegistNum` | `u32` |  |  |
| 0x130 | `mCellMode` | `u8` |  |  |
| 0x131 | `mFlgStaticMode` | `bool` |  |  |
| 0x138 | `mpStaticGridInfo` | `cGridCollision::StaticGridInfo*` |  |  |
| 0x140 | `mStaticGridRegistParamNum` | `u32` |  |  |
| 0x148 | `mpStaticGridRegistParam` | `void*` |  |  |

## Enums

### `cGridCollision::CELL_MODE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `CELLMODE_U32` | 0 |  |
| `CELLMODE_U16` | 1 |  |
| `CELLMODE_NONE` | 2 |  |

## Values

No `cGridCollision` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rCollision::bulkAllocateMemoryAll` (`shared/rCollision.cpp`)
- `rCollision::clear` (`shared/rCollision.cpp`)
- `rCollision::loadCore` (`shared/rCollision.cpp`)
- `rCollision::releasePartsBroadPhaseData` (`shared/rCollision.cpp`)
- `rZone::bulkMemoryAllocate` (`shared/rZone.cpp`)
- `rZone::cGroupManager::deleteWorkMember` (`shared/rZone.cpp`)
- `rZone::cGroupManager::loadBeforeAllocateAlign16` (`shared/rZone.cpp`)
- `rZone::cMemoryHeader::importMemoryInfo` (`shared/rZone.cpp`)
- `rZone::clear` (`shared/rZone.cpp`)
- `rZone::divideMemory` (`shared/rZone.cpp`)
- `sZone::moveListenerMainForRuntimeGrid` (`shared/sZone.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)
- The resource: [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md) and [Weather and time](../../../explanation/features/weather.md).
