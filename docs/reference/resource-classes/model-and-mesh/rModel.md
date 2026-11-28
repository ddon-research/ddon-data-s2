---
status: reconstructed
---

# rModel

A 3D model: joints with their local and inverse matrices, parts, primitives, boundaries, material names, and vertex and index buffers. Its materials come from a separate [rMaterial](../texture-and-material/rMaterial.md) file of the same path. With 14,048 files it is the most common class of the client.

## At a glance

| | |
| --- | --- |
| Extension | `.mod` |
| Version | `DATA_VERSION` 210, 0xd2 (`u16` at 0x4, after the magic 0x444f4d, `MOD\0`) |
| [DTI](../../glossary.md#dti) id | `0x58a15856` |
| Base chain | `rModel : cResource : MtObject` |
| Category | [Model and mesh](index.md) |
| Header | `recompilation/src/XFramework/rModel.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit model offsets, `pc32`) |
| Files | 14,048 loose files; 14,048 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 14,048 of 14,048 files, after translation |
| Save | 14,048 of 14,048 round-trip through a derived save |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rModel::load` (0x11d7a80, a [recorded body](../../glossary.md#body)) sizes its reader from `sResource::getRModelDataReaderBufferSizeByte` and reads:

1. The `MODEL_HDR` in one block: magic, version, the joint, primitive, material, polygon, vertex, index and parts counts, the vertex buffer size, the bounding sphere and box, the model info, and the offsets of the sections.
2. A `u32` boundary count. One allocation then holds the two matrix arrays (`mLmat`, `mImat`), `mBoundaryInfo`, `mPartsInfo`, `mPrimitiveInfo`, `mJointInfo` and `mMaterialName`.
3. The bounding box sets the quantization scale and offset of the vertex positions.
4. When there are joints: a skip to the joint section, then `mJointInfo`, `mLmat`, `mImat` and `mJointTable`; then the parts, primitives, material names and the vertex and index buffers.

`rModel::loadEnd` calls `initMaterial` (0x11d8470), which creates the [rMaterial](../texture-and-material/rMaterial.md) of the same path. A `PRIMITIVE_INFO` packs its draw mode, vertex count, parts, material and LOD numbers, flags, stride and topology into bit fields, with the vertex and index offsets beside them. `rModel::save` (0x11d8590) returns false without writing, so the census round-trips the files through a derived save.

## Algorithms

| Algorithm | Kind | Where |
| --- | --- | --- |
| The `.mod` layout: magic `MOD\0`, version 0xd2, then joints, primitives, vertex and index buffers | MT's own | `rModel::load` |

## Data model

<!-- data-model:generated begin -->
The classes `rModel` holds its data in, from the DWARF layout records: 8 types with 53 fields, 1 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rModel.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rModel::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rModel`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mJointInfo` | `rModel::JOINT_INFO*` |  |  |
| 0x78 | `mJointNum` | `u32` |  |  |
| 0x80 | `mLmat` | `MtMatrix*` |  |  |
| 0x88 | `mImat` | `MtMatrix*` |  |  |
| 0x90 | `mPrimitiveInfo` | `rModel::PRIMITIVE_INFO*` |  |  |
| 0x98 | `mPrimitiveNum` | `u32` |  |  |
| 0xa0 | `mBoundaryInfo` | `rModel::BOUNDARY_INFO*` |  |  |
| 0xa8 | `mEnvelopeNum` | `u32` |  |  |
| 0xac | `mMaterialNum` | `u32` |  |  |
| 0xb0 | `mPolygonNum` | `u32` |  |  |
| 0xb4 | `mVertexNum` | `u32` |  |  |
| 0xb8 | `mIndexNum` | `u32` |  |  |
| 0xbc | `mPartsNum` | `u32` |  |  |
| 0xc0 | `mPartsInfo` | `rModel::PARTS_INFO*` |  |  |
| 0xc8 | `mVertexBufsize` | `u32` |  |  |
| 0xd0 | `mpIndexBuffer` | `nDraw::IndexBuffer*` |  |  |
| 0xd8 | `mpVertexBuffer` | `nDraw::VertexBuffer*` |  |  |
| 0xe0 | `mQuantPosScale` | `f32` |  |  |
| 0xf0 | `mBoundingSphere` | `MtSphere` | 16 |  |
| 0x100 | `mBoundingBox` | `MtAABB` | 32 |  |
| 0x120 | `mModelInfo` | `rModel::MODEL_INFO` | 16 |  |
| 0x130 | `mpMaterialsStack` | `nDraw::Material* [4]` |  |  |
| 0x150 | `mQuantPosOffset` | `MtVector3` | 16 |  |
| 0x160 | `mJointTable` | `u8[256]` |  |  |
| 0x260 | `mpMaterial` | `rMaterial*` |  |  |
| 0x268 | `mpMaterials` | `nDraw::Material* *` |  |  |
| 0x270 | `mMaterialName` | `rModel::MATERIAL_NAME*` |  |  |
| 0x278 | `mRCNInfo` | `rModel::RECALCNORMAL_INFO` | 40 |  |

### Nested types

#### `rModel::BOUNDARY_INFO`

A struct of 144 bytes (0x90); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `joint` | `u32` |  |  |
| 0x4 | `reserved` | `u32[3]` |  |  |
| 0x10 | `sphere` | `MtSphere` | 16 |  |
| 0x20 | `aabb` | `MtAABB` | 32 |  |
| 0x40 | `obb` | `MtOBB` | 80 |  |

#### `rModel::JOINT_INFO`

A struct of 24 bytes (0x18); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `no` | `u32` |  |  |
| 0x0 | `parent` | `u32` |  |  |
| 0x0 | `symmetry` | `u32` |  |  |
| 0x0 | `reserved` | `u32` |  |  |
| 0x4 | `radius` | `f32` |  |  |
| 0x8 | `length` | `f32` |  |  |
| 0xc | `offset` | `MtFloat3` | 12 |  |

#### `rModel::MATERIAL_NAME`

A struct of 128 bytes (0x80); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `name` | `MT_CHAR[128]` |  |  |

#### `rModel::MODEL_INFO`

A struct of 16 bytes (0x10); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `middist` | `s32` |  |  |
| 0x4 | `lowdist` | `s32` |  |  |
| 0x8 | `light_group` | `u32` |  |  |
| 0xc | `memory` | `u16` |  |  |
| 0xe | `reserved` | `u16` |  |  |

#### `rModel::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rModel::PARTS_INFO`

A struct of 32 bytes (0x20); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `no` | `u32` |  |  |
| 0x4 | `reserved` | `u32[3]` |  |  |
| 0x10 | `boundary` | `MtSphere` | 16 |  |

#### `rModel::PRIMITIVE_INFO`

A struct of 56 bytes (0x38); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `draw_mode` | `u32` |  |  |
| 0x0 | `vertex_num` | `u32` |  |  |
| 0x4 | `parts_no` | `u32` |  |  |
| 0x4 | `material_no` | `u32` |  |  |
| 0x4 | `lod` | `u32` |  |  |
| 0x8 | `disp` | `u32` |  |  |
| 0x8 | `shape` | `u32` |  |  |
| 0x8 | `sort` | `u32` |  |  |
| 0x8 | `weight_num` | `u32` |  |  |
| 0x8 | `alphapri` | `u32` |  |  |
| 0x8 | `vertex_stride` | `u32` |  |  |
| 0x8 | `topology` | `u32` |  |  |
| 0x8 | `binormal_flip` | `u32` |  |  |
| 0x8 | `bridge` | `u32` |  |  |
| 0xc | `vertex_ofs` | `u32` |  |  |
| 0x10 | `vertex_base` | `u32` |  |  |
| 0x14 | `inputlayout` | `SO_HANDLE` |  |  |
| 0x18 | `index_ofs` | `u32` |  |  |
| 0x1c | `index_num` | `u32` |  |  |
| 0x20 | `index_base` | `u32` |  |  |
| 0x24 | `envelope` | `u32` |  |  |
| 0x24 | `boundary_num` | `u32` |  |  |
| 0x24 | `connect_id` | `u32` |  |  |
| 0x28 | `min_index` | `u32` |  |  |
| 0x28 | `max_index` | `u32` |  |  |
| 0x30 | `boundary` | `rModel::BOUNDARY_INFO*` |  |  |

#### `rModel::RECALCNORMAL_INFO`

A struct of 40 bytes (0x28); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `width` | `u16` |  |  |
| 0x2 | `height` | `u16` |  |  |
| 0x8 | `map_vertex_base` | `u32*` |  |  |
| 0x10 | `triangle_num` | `u32` |  |  |
| 0x18 | `triangle` | `nDraw::VertexBuffer*` |  |  |
| 0x20 | `vertex_to_index` | `nDraw::VertexBuffer*` |  |  |

### Enums

#### `rModel::PRIMITIVE_INFO::LOD`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `LOD_HIGH` | 1 |  |
| `LOD_MID` | 2 |  |
| `LOD_LOW` | 4 |  |

### Other resources it names

- [`rMaterial`](../texture-and-material/rMaterial.md)

### Readers

- `cBakeModel::buildJointIndexTable` (`shared/cBakeModel.cpp`)
- `cBakeModel::drawIndexedPolymorphic` (`shared/cBakeModel.cpp`)
- `cBakeModel::setModel` (`shared/cBakeModel.cpp`)
- `cBakeModel::setTransparencySortPolymorphic` (`shared/cBakeModel.cpp`)
- `cBakeModelEx::drawIndexedPolymorphic` (`shared/cBakeModel.cpp`)
- `cBakeModelEx::setTransparencySortPolymorphic` (`shared/cBakeModel.cpp`)
- `cDDMaterialCtrl::cShaderData::isSetCommonState` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataAnimation::getEndValueFloat` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataAnimation::getEndValueInt` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataAnimation::getEndValueVector` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataAnimation::setCommonState` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataAnimationToDefault::getEndValueFloat` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataAnimationToDefault::getEndValueInt` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataAnimationToDefault::getEndValueVector` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataBloodStain::isSetCommonState` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataBloodStain::setCommonState` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataConstantMaterialColor::isSetCommonState` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataDamage::isSetCommonState` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataDamage::setCommonCB` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataDamage::setCommonState` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataDead::setCommonState` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataEmissionEye::isSetCommonState` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataEmissionEye::setCommonState` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataFire::setCommonState` (`shared/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataFireDamage::isSetCommonState` (`shared/cDDMaterialCtrl.cpp`)
- and 79 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

rModel has 12 resource neighbours, too many for one diagram; the category graph on [About how the resources connect](../../../explanation/resources/connectedness.md) shows the links between [the categories](../index.md#the-categories) instead.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rMaterial](../texture-and-material/rMaterial.md) | member `rModel::mpMaterial` @0x260, created in `rModel::initMaterial` (`shared/rModel.cpp:634`) |
| loaded by | [rEffectList](../effect/rEffectList.md) | member `rEffectList::ResourceInfo::mpModel` @0x28, created in `createParticleResources`; 52 paths in 12 of 24 sampled files |
| loaded by | [rEffect2D](../effect/rEffect2D.md) | created in `rEffect2D::ResourceInfo::checkCreate`; 22 paths in 11 of 24 files |
| loaded by | [rWeatherStageInfo](../stage-and-map/rWeatherStageInfo.md) | member `rWeatherStageInfo::mpStarModel` @0x88 |
| named by | [rWeatherParamInfoTbl](../stage-and-map/rWeatherParamInfoTbl.md) | 72 paths in 24 of 24 files |
| named by | [rScheduler](../event-and-camera/rScheduler.md) | 32 paths and 9 DTI ids in 7 of 24 files |
| named by | [rOmParam](../game-data-tables/rOmParam.md), [rWeaponResTable](../game-data-tables/rWeaponResTable.md), [rCharacterEditModelPalette](../game-data-tables/rCharacterEditModelPalette.md) | 934, 606 and 268 DTI ids |
| named by | [rShlParamList](../game-data-other/rShlParamList.md) | 9 paths in 1 of 24 files |
| held by | [rArchive](../archive-and-container/rArchive.md) | almost every archive: `Human.arc`, `MyRoom.arc`, the `EM`, `SHL`, `om` and `stage` archives |

## Layout differences

The section offsets of the PC files are 4 bytes wide, the PS4 layout's 8. The host widens them with `pc32` before the PS4 load reads them ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/effect/mod/cm/m_cm01_00/m_cm01_00_00.mod` | 2,940 | `EM/EM010100/effect/mod/cm/m_cm01_00` |
| `nativePC/rom/SHL/SHL_job10_GR10/effect/mod/cm/m_cm01_02/m_cm01_02_02.mod` | 297,352 | `SHL/SHL_job10_GR10/effect/mod/cm/m_cm01_02` |
| `MyRoom.arc:obj\om\om602013\model\om602013` | 3,024 packed, 8,036 unpacked | `nativePC/rom` |
