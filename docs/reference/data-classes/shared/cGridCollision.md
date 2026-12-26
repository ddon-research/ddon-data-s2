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

The reconstruction's own `load` ran over 6,491 files of the resource classes that hold `cGridCollision`; no value of `cGridCollision` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rCollision::bulkAllocateMemoryAll` (`recompilation/src/XFramework/rCollision.cpp`)
- `rCollision::clear` (`recompilation/src/XFramework/rCollision.cpp`)
- `rCollision::loadCore` (`recompilation/src/XFramework/rCollision.cpp`)
- `rCollision::releasePartsBroadPhaseData` (`recompilation/src/XFramework/rCollision.cpp`)
- `rCollisionHeightField::load` (`recompilation/src/XFramework/rCollisionHeightField.cpp`)
- `rZone::bulkMemoryAllocate` (`recompilation/src/XFramework/rZone.cpp`)
- `rZone::cGroupManager::deleteWorkMember` (`recompilation/src/XFramework/rZone.cpp`)
- `rZone::cGroupManager::loadBeforeAllocateAlign16` (`recompilation/src/XFramework/rZone.cpp`)
- `rZone::cMemoryHeader::importMemoryInfo` (`recompilation/src/XFramework/rZone.cpp`)
- `rZone::clear` (`recompilation/src/XFramework/rZone.cpp`)
- `rZone::divideMemory` (`recompilation/src/XFramework/rZone.cpp`)
- `sZone::moveListenerMainForRuntimeAll` (`recompilation/src/XFramework/sZone.cpp`)
- `sZone::moveListenerMainForRuntimeGrid` (`recompilation/src/XFramework/sZone.cpp`)
- `sZone::moveListenerMainForRuntimeGroup` (`recompilation/src/XFramework/sZone.cpp`)

## Related

- Base: `MtObject`
- The resource classes: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md), [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md) and [Weather and time](../../../explanation/features/weather.md).

## Sample

A file of [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/obj/om/om522540/collision/om522540_h00.sbc.json`](/client/02030004-v2/game_common/obj/om/om522540/collision/om522540_h00.sbc.json).
