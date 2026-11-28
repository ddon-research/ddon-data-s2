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
| 0x8 | `mpRoot` | `cDynamicBVHCollision::Node*` |  |  |
| 0x10 | `mUpdateBackNum` | `s32` |  |  |
| 0x14 | `mLeafNum` | `u32` |  |  |
| 0x18 | `mpReservedNodeArray` | `cDynamicBVHCollision::Node*` |  |  |
| 0x20 | `mppReservedNodeNoUseArray` | `cDynamicBVHCollision::Node* *` |  |  |
| 0x28 | `mReservedNodeNoUseNum` | `u32` |  |  |
| 0x2c | `mReservedNodeNoUseMax` | `u32` |  |  |
| 0x30 | `mNoUseNodeArray` | `MtCollisionUtil::MtArrayEx` | 56 |  |
| 0x68 | `mIsEnableSplitAndStock` | `bool` |  |  |

## Enums

### `cDynamicBVHCollision::UPDATE_LEVEL`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `UPDATE_LV0` | 0 |  |
| `UPDATE_LV1` | 1 |  |
| `UPDATE_LV2` | 2 |  |

## Where the code reads it

- `sCollision::cSbcSkinMesh::getDBVTDynamicSbc` (`shared/sCollision.cpp`)

## Related

- Base: [`nCollision::cAllocaterIntermediate`](nCollision.cAllocaterIntermediate.md)
- The resource: [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->
