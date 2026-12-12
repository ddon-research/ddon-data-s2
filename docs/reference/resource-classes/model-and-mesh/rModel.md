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
| [Base chain](../../glossary.md#base-chain) | `rModel : cResource : MtObject` |
| Category | [Model and mesh](index.md) |
| Header | [`recompilation/src/XFramework/rModel.h`](/recompilation/src/XFramework/rModel.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit model offsets, `pc32`) |
| Files | 14,048 loose files; 14,048 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 14,048 of 14,048 files, after translation |
| Save | derived 14,048 of 14,048 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rModel::load` (0x11d7a80, a [recorded body](../../glossary.md#recorded-body)) sizes its reader from `sResource::getRModelDataReaderBufferSizeByte` and reads:

1. The `MODEL_HDR` in one block: magic, version, the joint, primitive, material, polygon, vertex, index and parts counts, the vertex buffer size, the bounding sphere and box, the model info, and the offsets of the sections.
2. A `u32` boundary count. One allocation then holds the two matrix arrays (`mLmat`, `mImat`), `mBoundaryInfo`, `mPartsInfo`, `mPrimitiveInfo`, `mJointInfo` and `mMaterialName`.
3. The bounding box sets the quantization scale and offset of the vertex positions.
4. When there are joints: a skip to the joint section, then `mJointInfo`, `mLmat`, `mImat` and `mJointTable`; then the parts, primitives, material names and the vertex and index buffers.

`rModel::loadEnd` calls `initMaterial` (0x11d8470), which creates the [rMaterial](../texture-and-material/rMaterial.md) of the same path. A `PRIMITIVE_INFO` packs its draw mode, vertex count, parts, material and LOD numbers, flags, stride and topology into bit fields, with the vertex and index offsets beside them. `rModel::save` (0x11d8590) returns false without writing, so the [census](../../glossary.md#census) round-trips the files through a derived save.

### The file's header

`load` reads the header in one block and keeps its counts and section offsets. Offsets, types and sizes are [DWARF](../../glossary.md#dwarf)'s, the PS4 layout; *PC offset* is where the PC file holds the field, whose section offsets are 4 bytes wide ([Layout differences](#layout-differences)).

#### `rModel::MODEL_HDR`

A struct of 160 bytes (0xa0); no base. The PC header is 128 bytes (0x80).

| Offset | PC offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- | --- |
| 0x0 | 0x0 | `magic` | `u32` |  | 0x444f4d, `MOD\0`; the load checks it. |
| 0x4 | 0x4 | `version` | `u16` |  | 0xd2; the load checks it. |
| 0x6 | 0x6 | `jnt_num` | `u16` |  | The number of joints. |
| 0x8 | 0x8 | `primitive_num` | `u16` |  | The number of primitives. |
| 0xa | 0xa | `material_num` | `u16` |  | The number of material names. |
| 0xc | 0xc | `vertex_num` | `u32` |  | The number of vertices. |
| 0x10 | 0x10 | `index_num` | `u32` |  | The number of indices. |
| 0x14 | 0x14 | `polygon_num` | `u32` |  | The number of polygons. |
| 0x18 | 0x18 | `vertexbuf_size` | `u32` |  | The vertex buffer's size in bytes. |
| 0x1c | 0x1c | `texture_num` | `u32` |  | The number of textures. |
| 0x20 | 0x20 | `parts_num` | `u32` |  | The number of parts. |
| 0x24 | none | `padding1` | `u32` |  | Padding before the 8-byte offsets; the PC header has none. |
| 0x28 | 0x24 | `joint_info` | `size_t` | 8 | The joint section's offset in the file. |
| 0x30 | 0x28 | `parts_info` | `size_t` | 8 | The parts section's offset. |
| 0x38 | 0x2c | `material_info` | `size_t` | 8 | The material names' offset. |
| 0x40 | 0x30 | `primitive_info` | `size_t` | 8 | The primitives' offset. |
| 0x48 | 0x34 | `vertex_data` | `size_t` | 8 | The vertex buffer's offset. |
| 0x50 | 0x38 | `index_data` | `size_t` | 8 | The index buffer's offset. |
| 0x58 | 0x3c | `rcn_data` | `size_t` | 8 | The recalculated-normal data's offset. *(inferred: the name)* |
| 0x60 | 0x40 | `bounding_sphere` | `MtSphere` | 16 | The model's bounding sphere. |
| 0x70 | 0x50 | `bounding_box` | `MtAABB` | 32 | The model's bounding box, which sets the vertex positions' quantization scale and offset. |
| 0x90 | 0x70 | `modelinfo` | `rModel::MODEL_INFO` | 16 | The model info. |

## Algorithms

| Algorithm | Kind | Where |
| --- | --- | --- |
| The `.mod` layout: magic `MOD\0`, version 0xd2, then joints, primitives, vertex and index buffers | [MT](../../glossary.md#mt)'s own | `rModel::load` |

## Data model

A model: the skeleton (joints with their matrices), the mesh as primitives, each a draw call with its part, material and level of detail, the bounding volumes, and the vertex and index buffers. Two numbers tie it to the rest. A primitive's `parts_no` puts it in a part, the group that equipment shows or hides ([Equipment parts](../../../explanation/resources/equipment-parts.md)); its `material_no` picks one of the material names, which `initMaterial` finds in the [rMaterial](../texture-and-material/rMaterial.md) of the same path. [Models, materials and textures](../../../explanation/resources/models-and-materials.md) follows the chain.

<!-- data-model:generated begin -->
The classes `rModel` holds its data in: 8 types with 53 fields; of the types, its own code names 1 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rModel.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rModel::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rModel`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mJointInfo` | `rModel::JOINT_INFO*` |  | The skeleton's joints, `mJointNum` records. *(read: `load`)* |
| 0x78 | `mJointNum` | `u32` |  | The number of joints; 0 for a model without a skeleton. *(read: `load`)* |
| 0x80 | `mLmat` | `MtMatrix*` |  | Each joint's local matrix, its rest pose relative to its parent. *(read: `load`; inferred: the name)* |
| 0x88 | `mImat` | `MtMatrix*` |  | Each joint's inverse bind matrix. *(read: `load`; inferred: the name)* |
| 0x90 | `mPrimitiveInfo` | `rModel::PRIMITIVE_INFO*` |  | The draw calls of the mesh, `mPrimitiveNum` records. *(read: `load`)* |
| 0x98 | `mPrimitiveNum` | `u32` |  | The number of primitives. *(read: `load`)* |
| 0xa0 | `mBoundaryInfo` | `rModel::BOUNDARY_INFO*` |  | The bounding volumes of the joints, `mEnvelopeNum` records. *(read: `load`)* |
| 0xa8 | `mEnvelopeNum` | `u32` |  | The number of boundaries, the `u32` after the header. *(read: `load`)* |
| 0xac | `mMaterialNum` | `u32` |  | The number of materials the primitives name. *(read: `load`)* |
| 0xb0 | `mPolygonNum` | `u32` |  | The number of polygons. *(read: `load`)* |
| 0xb4 | `mVertexNum` | `u32` |  | The number of vertices. *(read: `load`)* |
| 0xb8 | `mIndexNum` | `u32` |  | The number of indices. *(read: `load`)* |
| 0xbc | `mPartsNum` | `u32` |  | The number of parts (the display groups `uModel::mPartsDisp` switches). *(read: `load`)* |
| 0xc0 | `mPartsInfo` | `rModel::PARTS_INFO*` |  | The parts, each with its bounding sphere. *(read: `load`)* |
| 0xc8 | `mVertexBufsize` | `u32` |  | The bytes of the vertex buffer. *(read: `load`)* |
| 0xd0 | `mpIndexBuffer` | `nDraw::IndexBuffer*` |  | The index buffer on the GPU. *(read: `load`)* |
| 0xd8 | `mpVertexBuffer` | `nDraw::VertexBuffer*` |  | The vertex buffer on the GPU. *(read: `load`)* |
| 0xe0 | `mQuantPosScale` | `f32` |  | The scale of the quantized vertex positions, set from the bounding box. *(read: `load`)* |
| 0xf0 | `mBoundingSphere` | `MtSphere` | 16 | The model's bounding sphere. *(read: `load`)* |
| 0x100 | `mBoundingBox` | `MtAABB` | 32 | The model's bounding box; positions are quantized within it. *(read: `load`)* |
| 0x120 | `mModelInfo` | `rModel::MODEL_INFO` | 16 | The level-of-detail distances, light group and memory class. *(read: `load`)* |
| 0x130 | `mpMaterialsStack` | `nDraw::Material* [4]` |  | Up to four material sets pushed over the model's own. *(inferred: the name)* |
| 0x150 | `mQuantPosOffset` | `MtVector3` | 16 | The offset of the quantized positions, the box's minimum. *(read: `load`)* |
| 0x160 | `mJointTable` | `u8[256]` |  | The joint number → joint index table (256 entries). *(read: `load`)* |
| 0x260 | `mpMaterial` | `rMaterial*` |  | The [rMaterial](../texture-and-material/rMaterial.md) of the same path, created by `initMaterial`. *(read: `loadEnd`)* |
| 0x268 | `mpMaterials` | `nDraw::Material* *` |  | The material of each material number. *(read: `initMaterial`)* |
| 0x270 | `mMaterialName` | `rModel::MATERIAL_NAME*` |  | The names of the materials, 128 characters each; `initMaterial` matches them in the `.mrl`. *(read: `load`)* |
| 0x278 | `mRCNInfo` | `rModel::RECALCNORMAL_INFO` | 40 | The data for recalculating normals of a deforming mesh. *(inferred: the name)* |

### Nested types

#### `rModel::BOUNDARY_INFO`

A struct of 144 bytes (0x90); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `joint` | `u32` |  | The joint the boundary follows. *(inferred: the name)* |
| 0x4 | `reserved` | `u32[3]` |  | Unused. |
| 0x10 | `sphere` | `MtSphere` | 16 | The bounding sphere. *(inferred: the name)* |
| 0x20 | `aabb` | `MtAABB` | 32 | The axis-aligned bounding box. *(inferred: the name)* |
| 0x40 | `obb` | `MtOBB` | 80 | The oriented bounding box. *(inferred: the name)* |

#### `rModel::JOINT_INFO`

A struct of 24 bytes (0x18); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0, bit 0 | `no` | `u32 : 8` | 8 bits | The joint's number (the key of `mJointTable`). *(inferred: the name)* |
| 0x0, bit 8 | `parent` | `u32 : 8` | 8 bits | The parent joint's index, 255 for the root. *(inferred: the name)* |
| 0x0, bit 16 | `symmetry` | `u32 : 8` | 8 bits | The mirrored joint (left and right). *(inferred: the name)* |
| 0x0, bit 24 | `reserved` | `u32 : 8` | 8 bits | Unused. |
| 0x4 | `radius` | `f32` |  | The joint's radius. *(inferred: the name)* |
| 0x8 | `length` | `f32` |  | The bone's length. *(inferred: the name)* |
| 0xc | `offset` | `MtFloat3` | 12 | The joint's offset from its parent. *(inferred: the name)* |

#### `rModel::MATERIAL_NAME`

A struct of 128 bytes (0x80); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `name` | `MT_CHAR[128]` |  | The material's name in the `.mrl`. *(read: `initMaterial`)* |

#### `rModel::MODEL_INFO`

A struct of 16 bytes (0x10); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `middist` | `s32` |  | The distance where the middle level of detail starts. *(inferred: the name)* |
| 0x4 | `lowdist` | `s32` |  | The distance where the low level of detail starts. *(inferred: the name)* |
| 0x8 | `light_group` | `u32` |  | The light group that lights the model. *(inferred: the name)* |
| 0xc | `memory` | `u16` |  | The memory class. *(inferred: the name)* |
| 0xe | `reserved` | `u16` |  | Unused. |

#### `rModel::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rModel::PARTS_INFO`

A struct of 32 bytes (0x20); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `no` | `u32` |  | The part's number, the bit in `uModel::mPartsDisp` that shows or hides it (`rPlPartsInfo` and `rEquipPartsInfo` list these numbers). *(inferred: the names and `rPlPartsInfo::setParts`)* |
| 0x4 | `reserved` | `u32[3]` |  | Unused. |
| 0x10 | `boundary` | `MtSphere` | 16 | The part's bounding sphere. *(inferred: the name)* |

#### `rModel::PRIMITIVE_INFO`

A struct of 56 bytes (0x38); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0, bit 0 | `draw_mode` | `u32 : 16` | 16 bits | The draw mode bits. *(inferred: the name)* |
| 0x0, bit 16 | `vertex_num` | `u32 : 16` | 16 bits | The primitive's vertex count. *(inferred: the name)* |
| 0x4, bit 0 | `parts_no` | `u32 : 12` | 12 bits | The part the primitive belongs to (its display group). *(inferred: the name)* |
| 0x4, bit 12 | `material_no` | `u32 : 12` | 12 bits | The material it draws with, an index into `mMaterialName`. *(inferred: the name)* |
| 0x4, bit 24 | `lod` | `u32 : 8` | 8 bits | The levels of detail it is drawn at. *(inferred: the name)* |
| 0x8, bit 0 | `disp` | `u32 : 1` | 1 bits | Shown by default. *(inferred: the name)* |
| 0x8, bit 1 | `shape` | `u32 : 1` | 1 bits | A shape flag. *(inferred: the name)* |
| 0x8, bit 2 | `sort` | `u32 : 1` | 1 bits | The draw sort order. *(inferred: the name)* |
| 0x8, bit 3 | `weight_num` | `u32 : 5` | 5 bits | The joints that weight each vertex. *(inferred: the name)* |
| 0x8, bit 8 | `alphapri` | `u32 : 8` | 8 bits | The alpha draw priority. *(inferred: the name)* |
| 0x8, bit 16 | `vertex_stride` | `u32 : 8` | 8 bits | The bytes of one vertex. *(inferred: the name)* |
| 0x8, bit 24 | `topology` | `u32 : 6` | 6 bits | The primitive topology (list or strip). *(inferred: the name)* |
| 0x8, bit 30 | `binormal_flip` | `u32 : 1` | 1 bits | The binormal is flipped. *(inferred: the name)* |
| 0x8, bit 31 | `bridge` | `u32 : 1` | 1 bits | A bridge flag. *(inferred: the name)* |
| 0xc | `vertex_ofs` | `u32` |  | The first vertex in the buffer. *(inferred: the name)* |
| 0x10 | `vertex_base` | `u32` |  | The base added to indices. *(inferred: the name)* |
| 0x14 | `inputlayout` | `SO_HANDLE` |  | The input layout of the vertex format. *(inferred: the name)* |
| 0x18 | `index_ofs` | `u32` |  | The first index in the buffer. *(inferred: the name)* |
| 0x1c | `index_num` | `u32` |  | The index count. *(inferred: the name)* |
| 0x20 | `index_base` | `u32` |  | The base of the indices. *(inferred: the name)* |
| 0x24, bit 0 | `envelope` | `u32 : 8` | 8 bits | The first boundary it uses. *(inferred: the name)* |
| 0x24, bit 8 | `boundary_num` | `u32 : 8` | 8 bits | The number of boundaries. *(inferred: the name)* |
| 0x24, bit 16 | `connect_id` | `u32 : 16` | 16 bits | A connection id between primitives. *(inferred: the name)* |
| 0x28, bit 0 | `min_index` | `u32 : 16` | 16 bits | The lowest index used. *(inferred: the name)* |
| 0x28, bit 16 | `max_index` | `u32 : 16` | 16 bits | The highest index used. *(inferred: the name)* |
| 0x30 | `boundary` | `rModel::BOUNDARY_INFO*` |  | Its boundaries, made a pointer by the load. *(inferred: the name)* |

#### `rModel::RECALCNORMAL_INFO`

A struct of 40 bytes (0x28); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `width` | `u16` |  | The width of the normal map. *(inferred: the name)* |
| 0x2 | `height` | `u16` |  | Its height. *(inferred: the name)* |
| 0x8 | `map_vertex_base` | `u32*` |  | The vertex bases of the map. *(inferred: the name)* |
| 0x10 | `triangle_num` | `u32` |  | The triangles to recalculate. *(inferred: the name)* |
| 0x18 | `triangle` | `nDraw::VertexBuffer*` |  | The triangle buffer. *(inferred: the name)* |
| 0x20 | `vertex_to_index` | `nDraw::VertexBuffer*` |  | The vertex-to-index buffer. *(inferred: the name)* |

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

- `cBakeModel::buildJointIndexTable` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cBakeModel::drawIndexedPolymorphic` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cBakeModel::setModel` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cBakeModel::setTransparencySortPolymorphic` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cBakeModelEx::drawIndexedPolymorphic` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cBakeModelEx::setTransparencySortPolymorphic` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cDDMaterialCtrl::cShaderData::isSetCommonState` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataAnimation::getEndValueFloat` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataAnimation::getEndValueInt` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataAnimation::getEndValueVector` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataAnimation::setCommonState` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataAnimationToDefault::getEndValueFloat` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataAnimationToDefault::getEndValueInt` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataAnimationToDefault::getEndValueVector` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataBloodStain::isSetCommonState` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataBloodStain::setCommonState` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataConstantMaterialColor::isSetCommonState` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataDamage::isSetCommonState` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataDamage::setCommonCB` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataDamage::setCommonState` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataDead::setCommonState` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataEmissionEye::isSetCommonState` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataEmissionEye::setCommonState` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataFire::setCommonState` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- `cDDMaterialCtrl::cShaderDataFireDamage::isSetCommonState` (`recompilation/src/DD_ONLINE/prog/cDDMaterialCtrl.cpp`)
- and 79 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 14,048 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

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

The records that hold these slots differ in size between the two layouts; the PS4 sizes are [DWARF](../../glossary.md#dwarf)'s:

| Record | PC | PS4 |
| --- | --- | --- |
| `MODEL_HDR` | 128 bytes (0x80) | 160 bytes (0xa0) |
| `PRIMITIVE_INFO` | 48 bytes (0x30) | 56 bytes (0x38) |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/effect/mod/cm/m_cm01_00/m_cm01_00_00.mod` | 2,940 | `EM/EM010100/effect/mod/cm/m_cm01_00` |
| `nativePC/rom/SHL/SHL_job10_GR10/effect/mod/cm/m_cm01_02/m_cm01_02_02.mod` | 297,352 | `SHL/SHL_job10_GR10/effect/mod/cm/m_cm01_02` |
| `MyRoom.arc:obj\om\om602013\model\om602013` | 3,024 packed, 8,036 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [Character creation](../../../explanation/features/character-creation.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/effect/mod/cm/m_cm01_00/m_cm01_00_00.mod.json`](/client/02030004-v2/EM/EM010100/effect/mod/cm/m_cm01_00/m_cm01_00_00.mod.json).
