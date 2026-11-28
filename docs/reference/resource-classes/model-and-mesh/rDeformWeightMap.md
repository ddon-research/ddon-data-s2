---
status: reconstructed
---

# rDeformWeightMap

The soft-body simulation of a model's cloth or hair: wind, collision and gravity settings, then per level of detail the particle count and the vertex, joint, weight and normal data, which the load uploads as GPU textures *([inferred](../../glossary.md#inferred) from the members it reads, such as `mGrassWind`, `mGravity`, `mpLOD` and the `mpTex*` textures)*.

## At a glance

| | |
| --- | --- |
| Extension | `.dwm` |
| Version | `DATA_VERSION` 53 (`u32` at 0x4, after the magic 0x4D5744, `DWM\0`; the load keeps the low byte) |
| [DTI](../../glossary.md#dti) id | `0x69a5c538` |
| Base chain | `rDeformWeightMap : cResource : MtObject` |
| Category | [Model and mesh](index.md) |
| Header | `recompilation/src/XFramework/rDeformWeightMap.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 759 loose files; 759 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 759 of 759 files |
| Save | 759 of 759 round-trip through its own save |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rDeformWeightMap::load` (0x11c5a30, an [approximate body](../../glossary.md#body) that the harness verifies) reads through an `MtDataReader`:

1. `u32` magic and `u32` version into `mHeader`.
2. The settings, each a `u32` or `f32`: the wind flags and scales, the collision switches and filters (`mNCollision`, `mScrCollision`, `mSbcType`, `mColliderType` and more), `mVtxColSize`, `mResetRestart`, `mSimCulling`, `mAlpha`, `mMaxIterate`, `mGravity` (three floats), `mWeightOffset`, `mAvoidZFight`, the world coefficients, `mBaseJointNo`, `mWindGroupMask`, `mSoundThreashold`, `mLocalOnly`.
3. `mNumLOD` (at least one level is read), then per level: `mNumParticles`, `mVtxTexH`, `mWindBarycentricIdx`, and blocks of `mVtxTexH` rows that the load copies into the level's textures (`transferCpu2Gpu`).

`rDeformWeightMap::save` (0x11c4f50, approximate, harness-verified) writes the same back.

## Data model

<!-- data-model:generated begin -->
The classes `rDeformWeightMap` holds its data in, from the DWARF layout records: 3 types with 16 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rDeformWeightMap.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rDeformWeightMap::LOD` |  |  | 14 |
| `rDeformWeightMap::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rDeformWeightMap`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpLOD` | `rDeformWeightMap::LOD*` |  |  |
| 0x78 | `mpQuadVB` | `nDraw::VertexBuffer*` |  |  |
| 0x80 | `mNumLOD` | `u32` |  |  |
| 0x88 | `mpVertexBase` | `u32*` |  |  |
| 0x90 | `mVertexBaseNum` | `u32` |  |  |
| 0x94 | `mSoftBodyVBstride` | `u32` |  |  |
| 0x98 | `mpIsSimPerPrim` | `s32*` |  |  |
| 0xa0 | `mpReductionVertexBase` | `u32*` |  |  |
| 0xa8 | `mPrimNum` | `u32` |  |  |
| 0xac | `mHeader` | `rDeformWeightMap::HEADER` | 8 |  |
| 0xb4 | `mGrassWind` | `bool` |  |  |
| 0xb5 | `mDetailedWind` | `bool` |  |  |
| 0xb6 | `mPseudoWind` | `bool` |  |  |
| 0xb8 | `mWindScalePoint` | `f32` |  |  |
| 0xbc | `mWindScaleDirection` | `f32` |  |  |
| 0xc0 | `mNCollision` | `bool` |  |  |
| 0xc4 | `mNCGlobalWeight` | `f32` |  |  |
| 0xc8 | `mImageSpaceCollision` | `bool` |  |  |
| 0xc9 | `mApproxScrCollision` | `bool` |  |  |
| 0xca | `mScrCollision` | `bool` |  |  |
| 0xcc | `mSbcType` | `u32` |  |  |
| 0xd0 | `mSbcFilter` | `u32` |  |  |
| 0xd4 | `mColliderCollision` | `bool` |  |  |
| 0xd8 | `mColliderType` | `u32` |  |  |
| 0xdc | `mColliderFilter` | `u32` |  |  |
| 0xe0 | `mVtxColSize` | `f32` |  |  |
| 0xe4 | `mAvoidZFight` | `f32` |  |  |
| 0xe8 | `mResetRestart` | `bool` |  |  |
| 0xe9 | `mSimCulling` | `bool` |  |  |
| 0xec | `mAlpha` | `f32` |  |  |
| 0xf0 | `mMaxIterate` | `u32` |  |  |
| 0x100 | `mGravity` | `MtVector3` | 16 |  |
| 0x110 | `mWeightOffset` | `f32` |  |  |
| 0x114 | `mWorldCoeffTrans` | `f32` |  |  |
| 0x118 | `mWorldCoeffRot` | `f32` |  |  |
| 0x11c | `mBaseJointNo` | `s32` |  |  |
| 0x120 | `mWindGroupMask` | `u32` |  |  |
| 0x124 | `mSoundThreashold` | `f32` |  |  |
| 0x128 | `mLocalOnly` | `bool` |  |  |

### Nested types

#### `rDeformWeightMap::HEADER`

A struct of 8 bytes (0x8); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `magic` | `u32` |  |  |
| 0x4 | `version` | `u8` |  |  |

#### `rDeformWeightMap::LOD`

A struct of 160 bytes (0xa0); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mNumParticles` | `u32` |  |  |
| 0x4 | `mVtxTexH` | `u32` |  |  |
| 0x8 | `mWindBarycentricIdx` | `u32` |  |  |
| 0x10 | `mpTexInit` | `nDraw::Texture*` |  |  |
| 0x18 | `mpTexBatchVtx` | `nDraw::Texture* [8]` |  |  |
| 0x58 | `mpTexFixPrimVtx` | `nDraw::Texture*` |  |  |
| 0x60 | `mpTexFixJoint` | `nDraw::Texture*` |  |  |
| 0x68 | `mpTexFixWeight` | `nDraw::Texture*` |  |  |
| 0x70 | `mpTexFixNormal` | `nDraw::Texture*` |  |  |
| 0x78 | `mpTexWindNormal` | `nDraw::Texture*` |  |  |
| 0x80 | `mpTexPseudoWind` | `nDraw::Texture*` |  |  |
| 0x88 | `mpSoftBodyVB` | `nDraw::VertexBuffer*` |  |  |
| 0x90 | `mVbByteIdx` | `u32*` |  |  |
| 0x98 | `mVbPrimIdx` | `u32*` |  |  |

#### `rDeformWeightMap::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `cpSoftBody::getSoftBodyResource` (`shared/cpSoftBody.cpp`)
- `cpSoftBody::setSoftBody` (`shared/cpSoftBody.cpp`)
- `cpSoftBody::setSoftBodyResource` (`shared/cpSoftBody.cpp`)
- `save` (`derived/rWeaponResTable.save.cpp`)
- `uArmor::createArmorModel` (`shared/uArmor.cpp`)
- `uSimSoftBody::setDeformWeightMap` (`shared/uSimSoftBody.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rWeaponResTable](../game-data-tables/rWeaponResTable.md) | 74 DTI ids in 2 of 2 files |
| named by | [rOmParam](../game-data-tables/rOmParam.md) | 40 DTI ids in 2 of 2 files |
| held by | [rArchive](../archive-and-container/rArchive.md) | `character_edit.arc`, `character_edit_facial.arc`, the `EM`, `armor` and `event` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM015600/obj/em/em015600/model/em015600.dwm` | 126,072 | `EM/EM015600/obj/em/em015600/model` |
| `nativePC/rom/armor/np410000/obj/np/np410000/model/np410000.dwm` | 104,216 | `armor/np410000/obj/np/np410000/model` |
| `character_edit.arc:obj\hr\hr100031\model\hr100031` | 17,600 packed, 86,276 unpacked | `nativePC/rom` |
