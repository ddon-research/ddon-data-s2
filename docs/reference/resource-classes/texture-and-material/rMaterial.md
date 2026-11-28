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
| DTI id | `0x2749c8a8` |
| Base chain | `rMaterial : cResource : MtObject` |
| Category | [Texture and material](index.md) |
| Header | `recompilation/src/XFramework/rMaterial.h` |

## Status

!!! note "Harness"
    On the harness the host's `loadEnd` finds no render state or material class, so the loaded materials are placeholders.

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit material records, `pc32`) |
| Files | 14,122 loose files; 14,122 archive entries |
| Load and save code | load: out of line; save: absent |
| Load | 14,122 of 14,122 files, after translation |
| Save | 14,122 of 14,122 round-trip through a derived save |
| Status | whole |

## Inner workings

`rMaterial::load` (0x11d39b0, a recorded body) reads the whole file into one buffer, `mpHeader`:

1. The `HEADER`: `magic`, `version` (34), `material_num`, `texture_num`, `shader_version` (which must equal `sShader2`'s), and the offsets of the texture and material tables, which the load turns into pointers.
2. Per `TEXTURE_INFO`: when its `dti` is not zero, the texture is created at once by that DTI and the 64-character `rpath` (`sResource::create`) into `ptex`; otherwise `createLUT` computes a 512-entry lookup table from its `LUT_INFO` (type, format, size, range, Hermite curve) into a new `nDraw::Texture`.
3. An array of `material_num` `nDraw::Material` pointers.

`rMaterial::loadEnd` builds each material from its `MATERIAL_INFO` (`dti`, `name`, the blend, depth-stencil and rasterizer states, the bit fields, `blend_factor`, the states and the animation list) and the shader's default states. The game cannot write these files; the derived save is written by hand.

## Algorithms

| Algorithm | Kind | Where |
| --- | --- | --- |
| The `.mrl` material list: magic `MRL\0`, version 0x22, then material records naming texture paths with a DTI per path | MT's own | `rMaterial::load` (`rMaterial.cpp:145`) |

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

The PC material records hold 4-byte offsets where the PS4 ones hold pointers (`textures`, `materials`, `states`, `animation_list`, `ptex`, `plut`). The host widens them with `pc32` (`material.rs`) before the PS4 load reads them. The PC file's material and state classes are Direct3D's ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/effect/mod/cm/m_cm01_00/m_cm01_00_00.mrl` | 928 | `EM/EM010100/effect/mod/cm/m_cm01_00` |
| `nativePC/rom/om/om507590/obj/om/om507590/model/om507590.mrl` | 1,024 | `om/om507590/obj/om/om507590/model` |
| `MyRoom.arc:obj\om\om602013\model\om602013` | 760 packed, 1,648 unpacked | `nativePC/rom` |
