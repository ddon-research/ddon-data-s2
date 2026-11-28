# `AreaHitShape::NativeAllocInfo`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `AreaHitShape::NativeAllocInfo` |
| Size | 96 bytes (0x60), a struct |
| Header | `recompilation/src/DD_ONLINE/prog/cAreaHit.h` |
| Held by | `nLayoutGroupParam::NativeAllocInfo::ShapeAllocInfo` |
| Reached from | [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `pShapeBoxArray` | `nZone::ShapeInfoArea*` |  |  |
| 0x8 | `ShapeBoxUseNum` | `u32` |  |  |
| 0xc | `ShapeBoxMaxNum` | `u32` |  |  |
| 0x10 | `pShapeSphereArray` | `nZone::ShapeInfoSphere*` |  |  |
| 0x18 | `ShapeSphereUseNum` | `u32` |  |  |
| 0x1c | `ShapeSphereMaxNum` | `u32` |  |  |
| 0x20 | `pShapeCylinderArray` | `nZone::ShapeInfoCylinder*` |  |  |
| 0x28 | `ShapeCylinderUseNum` | `u32` |  |  |
| 0x2c | `ShapeCylinderMaxNum` | `u32` |  |  |
| 0x30 | `pShapeConeArray` | `nZone::ShapeInfoCone*` |  |  |
| 0x38 | `ShapeConeUseNum` | `u32` |  |  |
| 0x3c | `ShapeConeMaxNum` | `u32` |  |  |
| 0x40 | `pShapeAABBArray` | `nZone::ShapeInfoAABB*` |  |  |
| 0x48 | `ShapeAABBUseNum` | `u32` |  |  |
| 0x4c | `ShapeAABBMaxNum` | `u32` |  |  |
| 0x50 | `pShapeOBBArray` | `nZone::ShapeInfoOBB*` |  |  |
| 0x58 | `ShapeOBBUseNum` | `u32` |  |  |
| 0x5c | `ShapeOBBMaxNum` | `u32` |  |  |

## Where the code reads it

- `AreaHitShape::load` (`shared/cAreaHit.cpp`)

## Related

- The resource: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->
