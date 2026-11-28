---
status: partial
---

# rShlParamList

The parameters of shells (projectiles and attack bodies) for one enemy or job: groups of shell parameters, each with a name, effect, sound and collision paths and a version, plus the list's common effect and sound paths *(inferred from the members and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.shl` |
| Version | XFS 15, minor version 31 (`DATA_VERSION = 31`); `u16` at 0x6 is 31 in 64 of 64 sampled files |
| DTI id | `0x325aaca5` |
| Base chain | `rShlParamList : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rShlParamList.h` |

## Status

!!! warning "Partial"
    325 of 329 files load and round-trip. The other four name an XFS class (`0x604354b7`) that the ELF does not have, and the game refuses them.

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 329 loose; 329 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 325 of 329 |
| Save | own 323 of 329; derived 325 of 329 |
| Status | partial: 325 of 329 files |

## Inner workings

`rShlParamList::load` (0x6e57b0) is an [XFS](../../formats/xfs.md) object load, `deserializeBinary(in, DATA_VERSION, this, MODE_STATE)`, into `mParamList` (0x70), `mCmnEpvPath` (0x90) and `mCmnSePath` (0x98). After it, the load walks the groups and points a back-pointer at +344 (0x158) in each nested shell parameter at its owning list; this part of the reconstructed body is approximate. Each `cShlGroupParam` holds `mShlList` (0x8, the `cShlParamBase` objects), `name`, `epvPath[2]`, `sePath[2]`, `colPath`, `ddoVersion`, `seOption` and `isNoArc`. `rShlParamList::save` (0x6e5880) is its mirror, `serializeBinary` with the class's DTI.

## References

```mermaid
--8<-- "diagrams/classes-shlparamlist.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rEffectProvider](../effect/rEffectProvider.md) (effect) | path: 167 references in 24 of 24 sampled files |
| loads or holds | [rObjCollision](../collision-and-physics/rObjCollision.md) (collision and physics) | path: 166 references in 24 of 24 sampled files |
| loads or holds | [rSoundBank](../sound/rSoundBank.md) (sound) | path: 161 references in 22 of 24 sampled files |
| loads or holds | [rSoundRequest](../sound/rSoundRequest.md) (sound) | path: 163 references in 23 of 24 sampled files |
| loads or holds | [rModel](../model-and-mesh/rModel.md) or [rMaterial](../texture-and-material/rMaterial.md) (model) | path: 9 references in 1 of 24 sampled files (`SHL/SHL_common_GR5/param/common.shl`); the path names a model folder, so the class is one of the two |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 325 loaded by the harness; 4 refused |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 56 in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 141 in `lng_jpn.lrc` |

## Algorithms

The XFS family ([XFS](../../formats/xfs.md)); the paths inside are game paths without extension.

## Layout differences

The PC files are 32-bit XFS; the host rewrites them to the PS4's 64-bit layout at staging with `xfs::to_ps4` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010103/obj/em/em010103/params/em_010103_00.shl` | 13,980 | `EM/EM010103/obj/em/em010103/params` |
| `nativePC/rom/SHL/SHL_job03_GR7/obj/pl/pl000000/param/shellparam/job03.shl` | 116,311 | `SHL/SHL_job03_GR7/obj/pl/pl000000/param/shellparam` |
| `base.arc:param\common` | 3,512 packed, 38,857 unpacked | `.` |
