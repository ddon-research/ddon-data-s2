---
status: reconstructed
---

# rMaterial

The material list of a model: per material its render states, shading flags (fog, tangent, half Lambert, alpha test, draw pass, deferred lighting), blend factor and animations, and the textures it uses, each named by path and DTI or computed as a lookup table. It is the `.mrl` beside each [rModel](../model-and-mesh/rModel.md).

## At a glance

| | |
| --- | --- |
| Extension | `.mrl` |
| Version | `DATA_VERSION` 34, 0x22 (`u32` at 0x4, after the magic 0x4C524D, `MRL\0`) |
| [DTI](../../glossary.md#dti) id | `0x2749c8a8` |
| [Base chain](../../glossary.md#base-chain) | `rMaterial : cResource : MtObject` |
| Category | [Texture and material](index.md) |
| Header | [`recompilation/src/XFramework/rMaterial.h`](/recompilation/src/XFramework/rMaterial.h) |

## Status

!!! note "Harness"
    On the [harness](../../glossary.md#harness) the host's `loadEnd` finds no render state or material class, so the loaded materials are placeholders.

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit material records, `pc32`) |
| Files | 14,122 loose files; 14,122 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 14,122 of 14,122 files, after translation |
| Save | derived 14,122 of 14,122 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rMaterial::load` (0x11d39b0, a [recorded body](../../glossary.md#recorded-body)) reads the whole file into one buffer, `mpHeader`:

1. The `HEADER`: `magic`, `version` (34), `material_num`, `texture_num`, `shader_version` (which must equal `sShader2`'s), and the offsets of the texture and material tables, which the load turns into pointers.
2. Per `TEXTURE_INFO`: when its `dti` is not zero, the texture is created at once by that DTI and the 64-character `rpath` (`sResource::create`) into `ptex`; otherwise the entry is a lookup table: the same 64 bytes at 0x18 are a union that holds the table's `lutinfo` (`LUT_INFO`: type, format, size, range, Hermite curve) in place of a path, and `createLUT` computes a 512-entry lookup table from it into a new `nDraw::Texture` (`plut`). In a texture entry, the bytes of `rpath` after the path's terminating zero are the authoring tool's fill (0xcd in most files), not zeros; a byte-for-byte round trip keeps them.
3. An array of `material_num` `nDraw::Material` pointers.

`rMaterial::loadEnd` builds each material from its `MATERIAL_INFO` (`dti`, `name`, the blend, depth-stencil and rasterizer states, the bit fields, `blend_factor`, the states and the animation list) and the shader's default states. The game cannot write these files; the derived save is written by hand.

## Algorithms

| Algorithm | Kind | Where |
| --- | --- | --- |
| The `.mrl` material list: magic `MRL\0`, version 0x22, then material records naming texture paths with a DTI per path | [MT](../../glossary.md#mt)'s own | `rMaterial::load` (`rMaterial.cpp:145`) |

## Data model

The materials of a model: a table of textures, each loaded by its path or computed as a lookup table from a curve, and a table of materials, each a shader with its states and settings and the textures it samples. A model finds its materials here by name ([Models, materials and textures](../../../explanation/resources/models-and-materials.md)).

<!-- data-model:generated begin -->
The classes `rMaterial` holds its data in: 5 types with 50 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rMaterial.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rMaterial::LUT_INFO` | A lookup texture computed at load from a Hermite curve, for a texture entry without a DTI. *(read: `createLUT`)* |  | 10 |
| `rMaterial::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rMaterial`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpHeader` | `rMaterial::HEADER*` |  | The whole file as one block. *(read: `load`)* |
| 0x78 | `mpMaterials` | `nDraw::Material* *` |  | The materials, `material_num`, built by `loadEnd`. *(read: `load`, `loadEnd`)* |

### Nested types

#### `rMaterial::HEADER`

A struct of 40 bytes (0x28); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `magic` | `u32` |  | The magic. *(read: `load`)* |
| 0x4 | `version` | `u32` |  | 34. *(read: `load`)* |
| 0x8 | `material_num` | `u32` |  | The number of materials. *(read: `load`)* |
| 0xc | `texture_num` | `u32` |  | The number of texture entries. *(read: `load`)* |
| 0x10 | `shader_version` | `u32` |  | Must equal `sShader2`'s version. *(read: `load`)* |
| 0x14 | `padding1` | `u32` |  | Unused. |
| 0x18 | `textures` | `rMaterial::TEXTURE_INFO*` |  | The texture table, stored as an offset. *(read: `load`)* |
| 0x20 | `materials` | `rMaterial::MATERIAL_INFO*` |  | The material table, stored as an offset. *(read: `load`)* |

#### `rMaterial::LUT_INFO`

A struct of 64 bytes (0x40); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `type` | `u32` |  | The kind of curve. *(inferred: the name)* |
| 0x4 | `format` | `u32` |  | The texture format of the table. *(inferred: the name)* |
| 0x8 | `width` | `u32` |  | The table's width. *(inferred: the name)* |
| 0xc | `height` | `u32` |  | Its height. *(inferred: the name)* |
| 0x10 | `min_value` | `f32` |  | The curve's lowest value. *(inferred: the name)* |
| 0x14 | `max_value` | `f32` |  | Its highest value. *(inferred: the name)* |
| 0x18 | `param1` | `f32` |  | A first curve parameter. *(inferred: the name)* |
| 0x1c | `param2` | `f32` |  | A second curve parameter. *(inferred: the name)* |
| 0x20 | `hermite_x` | `u16[8]` |  | Eight x control points of the Hermite curve. *(read: `createLUT`)* |
| 0x30 | `hermite_y` | `u16[8]` |  | Eight y control points. *(read: `createLUT`)* |

#### `rMaterial::MATERIAL_INFO`

A struct of 72 bytes (0x48); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `dti` | `u32` |  | The material's class (the shader material), by DTI id. *(read: `loadEnd`)* |
| 0x4 | `padding` | `u32` |  | Unused. |
| 0x8 | `name` | `u32` |  | The hash of the material's name, which `rModel::initMaterial` matches. *(inferred: a `u32` named `name`)* |
| 0xc | `state_bufsize` | `u32` |  | The bytes of the state block. *(inferred: the name)* |
| 0x10 | `bsstate` | `SO_HANDLE` |  | The blend state. *(read: `loadEnd`)* |
| 0x14 | `dsstate` | `SO_HANDLE` |  | The depth-stencil state. *(read: `loadEnd`)* |
| 0x18 | `rsstate` | `SO_HANDLE` |  | The rasterizer state. *(read: `loadEnd`)* |
| 0x1c, bit 0 | `state_num` | `u32 : 12` | 12 bits | The number of shader states. *(inferred: the name)* |
| 0x1c, bit 12 | `reserved1` | `u32 : 1` | 1 bits | Unused. |
| 0x1c, bit 13 | `id` | `u32 : 16` | 16 bits | The material's id. *(inferred: the name)* |
| 0x1c, bit 29 | `fog` | `u32 : 1` | 1 bits | Fog is on. *(inferred: the name)* |
| 0x1c, bit 30 | `tangent` | `u32 : 1` | 1 bits | The material uses tangents. *(inferred: the name)* |
| 0x1c, bit 31 | `half_lambert` | `u32 : 1` | 1 bits | Half-Lambert lighting. *(inferred: the name)* |
| 0x20, bit 0 | `stencil_ref` | `u32 : 8` | 8 bits | The stencil reference value. *(inferred: the name)* |
| 0x20, bit 8 | `alphatest_ref` | `u32 : 8` | 8 bits | The alpha-test reference value. *(inferred: the name)* |
| 0x20, bit 16 | `polygon_offset` | `u32 : 4` | 4 bits | A polygon depth offset. *(inferred: the name)* |
| 0x20, bit 20 | `alphatest` | `u32 : 1` | 1 bits | Alpha test is on. *(inferred: the name)* |
| 0x20, bit 21 | `alphatest_func` | `u32 : 3` | 3 bits | The alpha-test comparison. *(inferred: the name)* |
| 0x20, bit 24 | `draw_pass` | `u32 : 5` | 5 bits | The draw pass. *(inferred: the name)* |
| 0x20, bit 29 | `layer_id` | `u32 : 2` | 2 bits | The draw layer. *(inferred: the name)* |
| 0x20, bit 31 | `deferred_lighting` | `u32 : 1` | 1 bits | Lit in the deferred pass. *(inferred: the name)* |
| 0x24 | `blend_factor` | `MtFloat4` | 16 | The blend factor. *(read: `loadEnd`)* |
| 0x34 | `animation_bufsize` | `u32` |  | The bytes of the animation list. *(inferred: the name)* |
| 0x38 | `states` | `nDraw::Material::STATE*` |  | The shader states, made a pointer by the load. *(read: `loadEnd`)* |
| 0x40 | `animation_list` | `nDraw::Animation::ANIMATION_LIST*` |  | The material's animations (UV scroll and the like). *(inferred: the name)* |

#### `rMaterial::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rMaterial::TEXTURE_INFO`

A struct of 88 bytes (0x58); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `dti` | `u32` |  | The texture's class, by DTI id; 0 for a lookup table. *(read: `load`)* |
| 0x4 | `padding` | `u32` |  | Unused. |
| 0x8 | `ptex` | `rTexture*` |  | The texture, created by `dti` and `rpath`. *(read: `load`)* |
| 0x10 | `plut` | `nDraw::Texture*` |  | The lookup texture `createLUT` computed. *(read: `load`)* |
| 0x18 | `(anonymous)` | `rMaterial::TEXTURE_INFO::anonymous_type` |  | An unnamed member of the entry. *(inferred: the name)* |
| 0x18 | `rpath` | `MT_CHAR[64]` |  | The texture's path, 64 characters, passed to `sResource::create`. *(read: `load`)* |
| 0x18 | `lutinfo` | `rMaterial::LUT_INFO` | 64 | The lookup table's curve. *(read: `load`)* |

### Other resources it names

- [`rTexture`](rTexture.md)

### Readers

- `cpOmHeal::move` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- `rModel::getMaterialResource` (`recompilation/src/XFramework/rModel.cpp`)
- `rModel::initMaterial` (`recompilation/src/XFramework/rModel.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rMaterial`, which the export leaves out
- `uBaseModel::resetMaterial` (`recompilation/src/XFramework/uBaseModel.cpp`)
- `uBaseModel::setMaterialData` (`recompilation/src/XFramework/uBaseModel.cpp`)
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 14,122 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-material.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rTexture](rTexture.md) | member `TEXTURE_INFO::ptex` @0x8, created in `load`; 170 paths and 170 DTI ids in 24 of 24 sampled files; 94,931 on the harness |
| loads | [rRenderTargetTexture](rRenderTargetTexture.md) | 2 paths and 2 DTI ids in 2 of 24 files; 2,449 on the harness |
| loaded by | [rModel](../model-and-mesh/rModel.md) | member `rModel::mpMaterial` @0x260, created in `rModel::initMaterial` |
| named by | [rWeatherParamInfoTbl](../stage-and-map/rWeatherParamInfoTbl.md) | 72 paths in 24 of 24 files |
| named by | [rEffectList](../effect/rEffectList.md), [rEffect2D](../effect/rEffect2D.md), [rScheduler](../event-and-camera/rScheduler.md) | 52, 22 and 32 paths |
| held by | [rArchive](../archive-and-container/rArchive.md) | almost every archive, beside the models |

## Layout differences

The PC material records hold 4-byte offsets where the PS4 ones hold pointers (`textures`, `materials`, `states`, `animation_list`, `ptex`, `plut`). The host widens them before the PS4 load reads them. The PC file's material and state classes are Direct3D's ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

The records that hold these slots differ in size between the two layouts; the PS4 sizes are [DWARF](../../glossary.md#dwarf)'s:

| Record | PC | PS4 |
| --- | --- | --- |
| `HEADER` | 28 bytes (0x1c) | 40 bytes (0x28) |
| `TEXTURE_INFO` | 76 bytes (0x4c) | 88 bytes (0x58) |
| `MATERIAL_INFO` | 60 bytes (0x3c) | 72 bytes (0x48) |
| `STATE` | 12 bytes (0xc) | 24 bytes (0x18) |

The PS4 layout also has a padding word the PC one lacks: `HEADER`'s `padding1` at 0x14, and `padding` at 0x4 in `MATERIAL_INFO` and `TEXTURE_INFO`.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/effect/mod/cm/m_cm01_00/m_cm01_00_00.mrl` | 928 | `EM/EM010100/effect/mod/cm/m_cm01_00` |
| `nativePC/rom/om/om507590/obj/om/om507590/model/om507590.mrl` | 1,024 | `om/om507590/obj/om/om507590/model` |
| `MyRoom.arc:obj\om\om602013\model\om602013` | 760 packed, 1,648 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/effect/mod/cm/m_cm01_00/m_cm01_00_00.mrl.json`](/client/02030004-v2/EM/EM010100/effect/mod/cm/m_cm01_00/m_cm01_00_00.mrl.json).
