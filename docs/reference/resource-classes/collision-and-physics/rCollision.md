---
status: reconstructed
---

# rCollision

Static collision geometry: triangles and vertices in parts, each part with its bounding box and its own space division (a bounding-volume hierarchy or a grid), plus a space division over the parts *(inferred from the members of `rCollision::Header` and `PartsInfo`)*. Stages, stage parts and objects use it; with 3,350 files it is the largest class in this category.

## At a glance

| | |
| --- | --- |
| Extension | `.sbc` |
| Version | 2011120600 plus a sub-version below 100 (`u32` at 0x4, after the id `SBC`) |
| DTI id | `0x51fc779f` |
| Base chain | `rCollision : cResource : MtObject` |
| Category | [Collision and physics](index.md) |
| Header | `recompilation/src/XFramework/rCollision.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit collision parts, `pc32`) |
| Files | 3,350 loose files; 3,350 archive entries |
| Load and save code | load: out of line; save: absent |
| Load | 3,350 of 3,350 files, after translation |
| Save | 3,350 of 3,350 round-trip through a derived save |
| Status | whole |

## Inner workings

`rCollision::load` (0x1207410, rendered) sizes an `MtDataReader` from `sResource`'s `mRCollisionDataReaderBufferSizeKB` and calls `loadCore` (0x1b95980, a recorded body):

1. The `Header` in one block: `Id` (`SBC`), `Version`, `SpaceDivisionTypeParts`, `SpaceDivisionTypeTriangle`, `PartsInfoNum`, `MaterialInfoNum`, the total leaf, triangle, vertex and modify counts, and `TotalAABB`. The version less its last two digits must be 2011120600.
2. A `u32` buffer size for the broad phase, then `bulkAllocateMemoryAll` takes one buffer for everything that follows.
3. `PartsInfoNum` `PartsInfo` records in one block (bounding box, leaf, triangle and vertex ranges, an id); their three pointers are cleared after the read.
4. Per part, by `SpaceDivisionTypeTriangle`: types 0 and 1 load a `cBVHCollision`, type 2 a `cGridCollision` with one register record per leaf.
5. The space division over the parts, by `SpaceDivisionTypeParts`, the same way, and then the material, leaf, triangle and vertex arrays.

The game cannot write these files; the derived save is written by hand.

## References

```mermaid
--8<-- "diagrams/classes-collision.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loaded by | [rStageInfo](../stage-and-map/rStageInfo.md) | members `rStageInfo::mprScrSbc[3]` @0x88 and `mprEffSbc`; 23 paths in 10 of 24 sampled files; 262 on the harness |
| named by | [rStageCustomPartsEx](../stage-and-map/rStageCustomPartsEx.md) | 1,230 paths in 24 of 24 files |
| named by | [rStageJoint](../stage-and-map/rStageJoint.md) | 814 paths in 8 of 8 files |
| named by | [rStageCustomParts](../stage-and-map/rStageCustomParts.md) | 40 paths in 5 of 5 files |
| named by | [rOmParam](../game-data-tables/rOmParam.md) | 900 DTI ids in 2 of 2 files |
| held by | [rArchive](../archive-and-container/rArchive.md) | `game_common.arc`, the `om/*.arc` and `stage/*.arc` archives |

## Layout differences

The PC files store `PartsInfo` with 4-byte pointer slots, where the PS4 record has 8-byte ones (`pBvh`, `pGrid`, `pGridRegistInfo`). The host widens the records with `pc32` before the PS4 load reads them ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/obj/om/om522540/collision/om522540_h00.sbc` | 686 | `game_common/obj/om/om522540/collision` |
| `nativePC/rom/stage/pd010/pd010_ver2_12/scr/pd/pd010/collision/pd010_12_e00.sbc` | 227,312 | `stage/pd010/pd010_ver2_12/scr/pd/pd010/collision` |
| `om/om500000.arc:obj\om\om500000\collision\om500000_h00` | 600 packed, 1,634 unpacked | `nativePC/rom/om` |
