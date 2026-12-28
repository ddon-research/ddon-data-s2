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
| [Base chain](../../glossary.md#base-chain) | `rDeformWeightMap : cResource : MtObject` |
| Category | [Model and mesh](index.md) |
| Header | [`recompilation/src/XFramework/rDeformWeightMap.h`](/recompilation/src/XFramework/rDeformWeightMap.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 759 loose files; 759 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 759 of 759 files |
| Save | own 759 of 759 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rDeformWeightMap::load` (0x11c5a30, an [approximate body](../../glossary.md#approximate-body) that the [harness](../../glossary.md#harness) verifies) reads through an `MtDataReader`:

1. `u32` magic and `u32` version into `mHeader`.
2. The settings, each a `u32` or `f32`: the wind flags and scales, the collision switches and filters (`mNCollision`, `mScrCollision`, `mSbcType`, `mColliderType` and more), `mVtxColSize`, `mResetRestart`, `mSimCulling`, `mAlpha`, `mMaxIterate`, `mGravity` (three floats), `mWeightOffset`, `mAvoidZFight`, the world coefficients, `mBaseJointNo`, `mWindGroupMask`, `mSoundThreashold`, `mLocalOnly`.
3. `mNumLOD` (at least one level is read), then per level: `mNumParticles`, `mVtxTexH`, `mWindBarycentricIdx`, and blocks of `mVtxTexH` rows that the load copies into the level's textures (`transferCpu2Gpu`).

`rDeformWeightMap::save` (0x11c4f50, approximate, [harness-verified](../../glossary.md#harness-verified)) writes the same back.

## Data model

The soft-body (cloth and hair) simulation of a model: its wind, collision and solver settings, and per level of detail the particles and the textures the vertices are simulated in on the GPU. The load is the evidence for the layout; what each setting does rests on its name.

<!-- data-model:generated begin -->
The classes `rDeformWeightMap` holds its data in: 3 types with 16 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rDeformWeightMap.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rDeformWeightMap::LOD` | One level of detail of the soft-body simulation: its particles and the textures its vertices are simulated in. |  | 14 |
| `rDeformWeightMap::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rDeformWeightMap`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpLOD` | `rDeformWeightMap::LOD*` |  | The levels, `mNumLOD`. *(read: `load`)* |
| 0x78 | `mpQuadVB` | `nDraw::VertexBuffer*` |  | A quad vertex buffer for the GPU passes. *(inferred: the name)* |
| 0x80 | `mNumLOD` | `u32` |  | The number of levels; the load reads at least one. *(read: `load`)* |
| 0x88 | `mpVertexBase` | `u32*` |  | The vertex bases of the primitives. *(inferred: the name)* |
| 0x90 | `mVertexBaseNum` | `u32` |  | Their count. *(inferred: the name)* |
| 0x94 | `mSoftBodyVBstride` | `u32` |  | The stride of the soft-body vertex buffer. *(inferred: the name)* |
| 0x98 | `mpIsSimPerPrim` | `s32*` |  | Per primitive, whether it is simulated. *(inferred: the name)* |
| 0xa0 | `mpReductionVertexBase` | `u32*` |  | The vertex bases of the reduced mesh. *(inferred: the name)* |
| 0xa8 | `mPrimNum` | `u32` |  | The number of primitives. *(inferred: the name)* |
| 0xac | `mHeader` | `rDeformWeightMap::HEADER` | 8 | The magic and version. *(read: `load`)* |
| 0xb4 | `mGrassWind` | `bool` |  | Grass-style wind. *(inferred: the name)* |
| 0xb5 | `mDetailedWind` | `bool` |  | Detailed wind. *(inferred: the name)* |
| 0xb6 | `mPseudoWind` | `bool` |  | A cheaper pseudo wind. *(inferred: the name)* |
| 0xb8 | `mWindScalePoint` | `f32` |  | The scale of point winds. *(inferred: the name)* |
| 0xbc | `mWindScaleDirection` | `f32` |  | The scale of directional winds. *(inferred: the name)* |
| 0xc0 | `mNCollision` | `bool` |  | Collision with normals. *(inferred: the name)* |
| 0xc4 | `mNCGlobalWeight` | `f32` |  | The weight of that collision. *(inferred: the name)* |
| 0xc8 | `mImageSpaceCollision` | `bool` |  | Collision in image space. *(inferred: the name)* |
| 0xc9 | `mApproxScrCollision` | `bool` |  | Approximate collision with the scenery. *(inferred: the name)* |
| 0xca | `mScrCollision` | `bool` |  | Collision with the scenery. *(inferred: the name)* |
| 0xcc | `mSbcType` | `u32` |  | The kind of soft-body collision. *(inferred: the name)* |
| 0xd0 | `mSbcFilter` | `u32` |  | Its filter. *(inferred: the name)* |
| 0xd4 | `mColliderCollision` | `bool` |  | Collision with colliders. *(inferred: the name)* |
| 0xd8 | `mColliderType` | `u32` |  | The collider kind. *(inferred: the name)* |
| 0xdc | `mColliderFilter` | `u32` |  | The collider filter. *(inferred: the name)* |
| 0xe0 | `mVtxColSize` | `f32` |  | The vertex collision size. *(inferred: the name)* |
| 0xe4 | `mAvoidZFight` | `f32` |  | An offset that avoids z-fighting. *(inferred: the name)* |
| 0xe8 | `mResetRestart` | `bool` |  | Reset on restart. *(inferred: the name)* |
| 0xe9 | `mSimCulling` | `bool` |  | The simulation stops when culled. *(inferred: the name)* |
| 0xec | `mAlpha` | `f32` |  | The simulation's damping (alpha). *(inferred: the name)* |
| 0xf0 | `mMaxIterate` | `u32` |  | The solver's iterations. *(inferred: the name)* |
| 0x100 | `mGravity` | `MtVector3` | 16 | The gravity vector. *(read: `load`, three floats)* |
| 0x110 | `mWeightOffset` | `f32` |  | An offset of the weights. *(inferred: the name)* |
| 0x114 | `mWorldCoeffTrans` | `f32` |  | How much the world's translation moves the cloth. *(inferred: the name)* |
| 0x118 | `mWorldCoeffRot` | `f32` |  | How much the world's rotation moves it. *(inferred: the name)* |
| 0x11c | `mBaseJointNo` | `s32` |  | The joint the simulation is relative to. *(inferred: the name)* |
| 0x120 | `mWindGroupMask` | `u32` |  | The wind groups that act on it. *(inferred: the name)* |
| 0x124 | `mSoundThreashold` | `f32` |  | The movement above which it plays a sound. *(inferred: the name)* |
| 0x128 | `mLocalOnly` | `bool` |  | Simulated in local space only. *(inferred: the name)* |

### Nested types

#### `rDeformWeightMap::HEADER`

A struct of 8 bytes (0x8); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `magic` | `u32` |  | The magic. *(read: `load`)* |
| 0x4 | `version` | `u8` |  | The version. *(read: `load`)* |

#### `rDeformWeightMap::LOD`

A struct of 160 bytes (0xa0); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mNumParticles` | `u32` |  | The level's simulated particles. *(read: `load`)* |
| 0x4 | `mVtxTexH` | `u32` |  | The rows of its vertex textures. *(read: `load`)* |
| 0x8 | `mWindBarycentricIdx` | `u32` |  | The index of its wind barycentric data. *(read: `load`)* |
| 0x10 | `mpTexInit` | `nDraw::Texture*` |  | The initial positions texture. *(inferred: the name)* |
| 0x18 | `mpTexBatchVtx` | `nDraw::Texture* [8]` |  | Eight textures of the batched vertices. *(inferred: the name)* |
| 0x58 | `mpTexFixPrimVtx` | `nDraw::Texture*` |  | The fixed primitives' vertices. *(inferred: the name)* |
| 0x60 | `mpTexFixJoint` | `nDraw::Texture*` |  | The joints that fix vertices. *(inferred: the name)* |
| 0x68 | `mpTexFixWeight` | `nDraw::Texture*` |  | The weights that fix vertices. *(inferred: the name)* |
| 0x70 | `mpTexFixNormal` | `nDraw::Texture*` |  | The fixed normals. *(inferred: the name)* |
| 0x78 | `mpTexWindNormal` | `nDraw::Texture*` |  | The wind normals. *(inferred: the name)* |
| 0x80 | `mpTexPseudoWind` | `nDraw::Texture*` |  | The pseudo-wind data. *(inferred: the name)* |
| 0x88 | `mpSoftBodyVB` | `nDraw::VertexBuffer*` |  | The soft-body vertex buffer. *(inferred: the name)* |
| 0x90 | `mVbByteIdx` | `u32*` |  | The byte index of each vertex in the buffer. *(inferred: the name)* |
| 0x98 | `mVbPrimIdx` | `u32*` |  | The primitive of each vertex. *(inferred: the name)* |

#### `rDeformWeightMap::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `cBakeModelEx::setCustomSimSoftBody` (`recompilation/src/DD_ONLINE/prog/cBakeModel.cpp`)
- `cpCharacterEdit::setupBeard` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::setupHair` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpSoftBody::getSoftBodyResource` (`recompilation/src/DD_ONLINE/prog/cpSoftBody.cpp`)
- `cpSoftBody::setSoftBody` (`recompilation/src/DD_ONLINE/prog/cpSoftBody.cpp`)
- `cpSoftBody::setSoftBodyResource` (`recompilation/src/DD_ONLINE/prog/cpSoftBody.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rWeaponResTable`, which the export leaves out
- `uArmor::createArmorModel` (`recompilation/src/DD_ONLINE/prog/uArmor.cpp`)
- `uArmor::createArmorModelHumanEnemy` (`recompilation/src/DD_ONLINE/prog/uArmor.cpp`)
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uSimSoftBody::setDeformWeightMap` (`recompilation/src/XFramework/uSimSoftBody.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 759 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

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

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM015600/obj/em/em015600/model/em015600.dwm.json`](/client/02030004-v2/EM/EM015600/obj/em/em015600/model/em015600.dwm.json).
