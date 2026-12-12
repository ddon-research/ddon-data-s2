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
| 0x0 | `pShapeBoxArray` | `nZone::ShapeInfoArea*` |  | Not in the file: the part of `rLayoutGroupParamList`'s one buffer that holds the `ShapeInfoArea` (box) shapes, sized from the file's `NeedAllocCountInfo`. |
| 0x8 | `ShapeBoxUseNum` | `u32` |  | How many of those `AreaHitShape::load` has taken so far. |
| 0xc | `ShapeBoxMaxNum` | `u32` |  | How many there are: the file's `ShapeInfoAreaTotalNum`. |
| 0x10 | `pShapeSphereArray` | `nZone::ShapeInfoSphere*` |  | The buffer part for the sphere shapes. |
| 0x18 | `ShapeSphereUseNum` | `u32` |  | Sphere shapes taken so far. |
| 0x1c | `ShapeSphereMaxNum` | `u32` |  | Sphere shapes in the buffer: the file's `ShapeInfoSphereTotalNum`. |
| 0x20 | `pShapeCylinderArray` | `nZone::ShapeInfoCylinder*` |  | The buffer part for the cylinder shapes. |
| 0x28 | `ShapeCylinderUseNum` | `u32` |  | Cylinder shapes taken so far. |
| 0x2c | `ShapeCylinderMaxNum` | `u32` |  | Cylinder shapes in the buffer: the file's `ShapeInfoCylinderTotalNum`. |
| 0x30 | `pShapeConeArray` | `nZone::ShapeInfoCone*` |  | The buffer part for the cone shapes. |
| 0x38 | `ShapeConeUseNum` | `u32` |  | Cone shapes taken so far. |
| 0x3c | `ShapeConeMaxNum` | `u32` |  | Cone shapes in the buffer: the file's `ShapeInfoConeTotalNum`. |
| 0x40 | `pShapeAABBArray` | `nZone::ShapeInfoAABB*` |  | The buffer part for the axis-aligned box shapes. |
| 0x48 | `ShapeAABBUseNum` | `u32` |  | AABB shapes taken so far. |
| 0x4c | `ShapeAABBMaxNum` | `u32` |  | AABB shapes in the buffer: the file's `ShapeInfoAABBTotalNum`. |
| 0x50 | `pShapeOBBArray` | `nZone::ShapeInfoOBB*` |  | The buffer part for the oriented box shapes. |
| 0x58 | `ShapeOBBUseNum` | `u32` |  | OBB shapes taken so far. |
| 0x5c | `ShapeOBBMaxNum` | `u32` |  | OBB shapes in the buffer: the file's `ShapeInfoOBBTotalNum`. |

## Values

The reconstruction's own `load` ran over 2,054 files of the resource classes that hold `AreaHitShape::NativeAllocInfo`; no value of `AreaHitShape::NativeAllocInfo` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `AreaHitShape::load` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)

## Related

- The resource class: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl.json`](/client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl.json).
