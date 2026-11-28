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
| DTI id | `0x58a15856` |
| Base chain | `rModel : cResource : MtObject` |
| Category | [Model and mesh](index.md) |
| Header | `recompilation/src/XFramework/rModel.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit model offsets, `pc32`) |
| Files | 14,048 loose files; 14,048 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 14,048 of 14,048 files, after translation |
| Save | 14,048 of 14,048 round-trip through a derived save |
| Status | whole |

## Inner workings

`rModel::load` (0x11d7a80, a recorded body) sizes its reader from `sResource::getRModelDataReaderBufferSizeByte` and reads:

1. The `MODEL_HDR` in one block: magic, version, the joint, primitive, material, polygon, vertex, index and parts counts, the vertex buffer size, the bounding sphere and box, the model info, and the offsets of the sections.
2. A `u32` boundary count. One allocation then holds the two matrix arrays (`mLmat`, `mImat`), `mBoundaryInfo`, `mPartsInfo`, `mPrimitiveInfo`, `mJointInfo` and `mMaterialName`.
3. The bounding box sets the quantization scale and offset of the vertex positions.
4. When there are joints: a skip to the joint section, then `mJointInfo`, `mLmat`, `mImat` and `mJointTable`; then the parts, primitives, material names and the vertex and index buffers.

`rModel::loadEnd` calls `initMaterial` (0x11d8470), which creates the [rMaterial](../texture-and-material/rMaterial.md) of the same path. A `PRIMITIVE_INFO` packs its draw mode, vertex count, parts, material and LOD numbers, flags, stride and topology into bit fields, with the vertex and index offsets beside them. `rModel::save` (0x11d8590) returns false without writing, so the census round-trips the files through a derived save.

## Algorithms

| Algorithm | Kind | Where |
| --- | --- | --- |
| The `.mod` layout: magic `MOD\0`, version 0xd2, then joints, primitives, vertex and index buffers | MT's own | `rModel::load` |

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
