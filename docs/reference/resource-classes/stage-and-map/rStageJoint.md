---
status: reconstructed
---

# rStageJoint

How a large field stage is split into a grid of areas and which parts each area joins: a grid parameter (start, cell size, cell counts and an area index per cell), a list of part records and a record kept for the whole stage *(inferred from the members of `rStageJoint::Param`, `Info` and `mPersistentInfo`)*. Only 8 field stages have one.

## At a glance

| | |
| --- | --- |
| Extension | `.sja` |
| Version | `DATA_VERSION` 19 (at 0x4, after the magic `sja\0`) |
| DTI id | `0x5d25e20a` |
| Base chain | `rStageJoint : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rStageJoint.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 8 loose files; 8 archive entries |
| Load and save code | load: out of line; save: absent |
| Load | 8 of 8 files |
| Save | 8 of 8 round-trip through a derived save |
| Status | whole |

## Inner workings

`rStageJoint::load` (0x6f7810, a recorded body) reads through an `MtDataReader`:

1. `u32` magic, 0x616a73 (`sja\0`), and `u32` version, 19.
2. `mParam` by `Param::load`: `mStartX`, `mStartZ`, `mDeltaX`, `mDeltaZ` (`f32`), `mAreaNumX`, `mAreaNumZ` (`u32`) and the area grid `mpArea`.
3. A `u32` count, then that many `Info` records by `Info::load`, into `mpArrayInfo` and `mArrayInfoNum`.
4. `mPersistentInfo`, one more `Info`.

The game cannot write these files: the class inherits `cResource::save`.

## References

```mermaid
--8<-- "diagrams/classes-stagejoint.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| names | [rCollision](../collision-and-physics/rCollision.md) | 814 paths in 8 of 8 files |
| names | [rEffectProvider](../effect/rEffectProvider.md) | 72 paths in 3 of 8 files |
| names | [rScheduler](../event-and-camera/rScheduler.md) | 56 paths in 8 of 8 files |
| names | [rNavigationMesh](rNavigationMesh.md) | 28 paths in 3 of 8 files |
| names | [rPlantTree](rPlantTree.md) | 28 paths in 3 of 8 files |
| names | [rSoundAreaInfo](../sound/rSoundAreaInfo.md) | 28 paths in 3 of 8 files |
| named by | [rStageInfo](rStageInfo.md) | 3 paths in 2 of 24 sampled files |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the field `stage/*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0100/st0100/scr/st0100/etc/st0100.sja` | 11,960 | `stage/st0100/st0100/scr/st0100/etc` |
| `nativePC/rom/stage/st0122/st0122/scr/st0122/etc/st0122.sja` | 18,240 | `stage/st0122/st0122/scr/st0122/etc` |
| `stage/st0100/st0100.arc:scr\st0100\etc\st0100` | 1,336 packed, 11,960 unpacked | `nativePC/rom/stage/st0100` |
