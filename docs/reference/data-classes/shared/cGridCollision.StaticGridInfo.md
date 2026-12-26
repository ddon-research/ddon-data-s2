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

The reconstruction's own `load` ran over 6,491 files of the resource classes that hold `cGridCollision::StaticGridInfo`; no value of `cGridCollision::StaticGridInfo` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGridCollision::getGridStaticInfoLeafIndex` (`recompilation/src/XFramework/cGridCollision.cpp`)
- `rCollisionHeightField::getGridInCellGroupIndex` (`recompilation/src/XFramework/rCollisionHeightField.cpp`)

## Related

- The resource classes: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md), [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->

## Sample

A file of [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/obj/om/om522540/collision/om522540_h00.sbc.json`](/client/02030004-v2/game_common/obj/om/om522540/collision/om522540_h00.sbc.json).
