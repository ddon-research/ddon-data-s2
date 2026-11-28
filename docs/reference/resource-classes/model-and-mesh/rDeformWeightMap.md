---
status: reconstructed
---

# rDeformWeightMap

The soft-body simulation of a model's cloth or hair: wind, collision and gravity settings, then per level of detail the particle count and the vertex, joint, weight and normal data, which the load uploads as GPU textures *(inferred from the members it reads, such as `mGrassWind`, `mGravity`, `mpLOD` and the `mpTex*` textures)*.

## At a glance

| | |
| --- | --- |
| Extension | `.dwm` |
| Version | `DATA_VERSION` 53 (`u32` at 0x4, after the magic 0x4D5744, `DWM\0`; the load keeps the low byte) |
| DTI id | `0x69a5c538` |
| Base chain | `rDeformWeightMap : cResource : MtObject` |
| Category | [Model and mesh](index.md) |
| Header | `recompilation/src/XFramework/rDeformWeightMap.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 759 loose files; 759 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 759 of 759 files |
| Save | 759 of 759 round-trip through its own save |
| Status | whole |

## Inner workings

`rDeformWeightMap::load` (0x11c5a30, an approximate body that the harness verifies) reads through an `MtDataReader`:

1. `u32` magic and `u32` version into `mHeader`.
2. The settings, each a `u32` or `f32`: the wind flags and scales, the collision switches and filters (`mNCollision`, `mScrCollision`, `mSbcType`, `mColliderType` and more), `mVtxColSize`, `mResetRestart`, `mSimCulling`, `mAlpha`, `mMaxIterate`, `mGravity` (three floats), `mWeightOffset`, `mAvoidZFight`, the world coefficients, `mBaseJointNo`, `mWindGroupMask`, `mSoundThreashold`, `mLocalOnly`.
3. `mNumLOD` (at least one level is read), then per level: `mNumParticles`, `mVtxTexH`, `mWindBarycentricIdx`, and blocks of `mVtxTexH` rows that the load copies into the level's textures (`transferCpu2Gpu`).

`rDeformWeightMap::save` (0x11c4f50, approximate, harness-verified) writes the same back.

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
