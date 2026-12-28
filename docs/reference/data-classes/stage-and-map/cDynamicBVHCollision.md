# `cDynamicBVHCollision`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDynamicBVHCollision : nCollision::cAllocaterIntermediate : MtObject` |
| Size | 112 bytes (0x70), a class |
| Header | `recompilation/src/XFramework/cDynamicBVHCollision.h` |
| Held by | `cZoneLayout::cDynamicBVHMaster::mDynamicBVH` |
| Reached from | [`rZone`](../../resource-classes/stage-and-map/rZone.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpRoot` | `cDynamicBVHCollision::Node*` |  | The tree's root. |
| 0x10 | `mUpdateBackNum` | `s32` |  | How far up an update walks *(inferred: the name)*. |
| 0x14 | `mLeafNum` | `u32` |  | How many leaves. |
| 0x18 | `mpReservedNodeArray` | `cDynamicBVHCollision::Node*` |  | Nodes allocated ahead. |
| 0x20 | `mppReservedNodeNoUseArray` | `cDynamicBVHCollision::Node* *` |  | The reserved nodes not in use. |
| 0x28 | `mReservedNodeNoUseNum` | `u32` |  | How many are free. |
| 0x2c | `mReservedNodeNoUseMax` | `u32` |  | How many there are. |
| 0x30 | `mNoUseNodeArray` | `MtCollisionUtil::MtArrayEx` | 56 | Freed nodes for reuse. |
| 0x68 | `mIsEnableSplitAndStock` | `bool` |  | Split and keep nodes ahead *(inferred: the name)*. |

## Enums

### `cDynamicBVHCollision::UPDATE_LEVEL`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `UPDATE_LV0` | 0 | Update level 0, the cheapest *(inferred: the name)*. |
| `UPDATE_LV1` | 1 | Update level 1. |
| `UPDATE_LV2` | 2 | Update level 2. |

## Values

The reconstruction's own `load` ran over 3,141 files of the resource classes that hold `cDynamicBVHCollision`; no value of `cDynamicBVHCollision` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `sCollision::cSbcArrayBP::moveSbcGroupDBVT` (`recompilation/src/XFramework/sCollisionSbc.cpp`)
- `sCollision::cSbcArrayBP::registDBVTSbc` (`recompilation/src/XFramework/sCollisionSbc.cpp`)
- `sCollision::cSbcArrayBP::runReserveInfoRCollisionMatrix` (`recompilation/src/XFramework/sCollisionSbc.cpp`)
- `sCollision::cSbcArrayBP::runReserveInfoRCollisionMatrixAll` (`recompilation/src/XFramework/sCollisionSbc.cpp`)
- `sCollision::cSbcArrayBP::runReserveInfoRCollisionMatrixIdentityAll` (`recompilation/src/XFramework/sCollisionSbc.cpp`)
- `sCollision::cSbcArrayBP::unregistDBVTSbc` (`recompilation/src/XFramework/sCollisionSbc.cpp`)
- `sCollision::cSbcSkinMesh::getDBVTDynamicSbc` (`recompilation/src/XFramework/sCollisionDynamicSbc.cpp`)
- `sCollision::isEnableMoveScr` (`recompilation/src/XFramework/sCollisionFuncScrCollisionCommon.cpp`)
- `sCollision::isRegistMoveSCR` (`recompilation/src/XFramework/sCollisionFuncScrCollisionCommon.cpp`)
- `sScene::detachNode` (`recompilation/src/XFramework/sScene.cpp`)
- `sZone::moveListenerMainForRuntimeAll` (`recompilation/src/XFramework/sZone.cpp`)
- `sZone::moveListenerMainForRuntimeGroup` (`recompilation/src/XFramework/sZone.cpp`)

## Related

- Base: [`nCollision::cAllocaterIntermediate`](nCollision.cAllocaterIntermediate.md)
- The resource class: [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->

## Sample

A file of [`rZone`](../../resource-classes/stage-and-map/rZone.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/om/om502530/obj/om/om502530/etc/tri_om502530.zon.json`](/client/02030004-v2/om/om502530/obj/om/om502530/etc/tri_om502530.zon.json).
