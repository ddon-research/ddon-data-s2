---
status: partial
---

# rZone

A set of shapes laid out in space, grouped and indexed for fast lookup, that the game uses to switch behaviour by place: sound zones, light and fog zones, effect zones, indoor zones *(inferred from the members `mpLayoutElements`, `mpGroupManagerArray`, `mpGrid` and from the members that hold it, such as `rStageInfo::mprSoundZone` and `rSoundAreaInfo::mpSndZoneRes`)*. With 3,141 files it is the most common class in this category.

## At a glance

| | |
| --- | --- |
| Extension | `.zon` |
| Version | `DATA_VERSION` 2016020100 (`u32` at 0x4, after the magic `DATA_MAGIC`, 0x6e6f7a, `zon\0`) |
| DTI id | `0x1b520b68` |
| Base chain | `rZone : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/XFramework/rZone.h` |

## Status

!!! warning "Partial"
    2,742 of 3,141 files load; the other 399 read past their end. Every file round-trips through the derived save.

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 3,141 loose files; 3,141 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 2,742 of 3,141 files, after translation; 399 end in an empty read |
| Save | 2,687 round-trip through its own save; 3,141 of 3,141 through the derived save |
| Status | partial: 2,742 of 3,141 files load |

## Inner workings

`rZone::load` (0x1220020, an approximate body that the harness verifies) reads through an `MtDataReader`:

1. `u32` magic and `u32` version, compared with `DATA_MAGIC` and `DATA_VERSION`.
2. `mBroadPhaseMode` (`u32`), then the category: a `u32` length and that many characters into `mCategoryName`, `mCategoryDtiID` and `mCategoryAttribute`.
3. A `cMemoryHeader` by its own `load`, from which `bulkMemoryAllocate` and `divideMemory` size every array that follows.
4. `mContentsPool`, then each of `mLayoutElementsNum` layout elements by `loadBinary`, then each of `mGroupManagerArrayNum` group managers by `loadBinary`.
5. When `mBroadPhaseMode` is 2: the grid (`mpGrid->load`) and one grid register record per layout element.
6. `mpGlobalLayoutIndexArray` and `mpUniqueIDTable`, each a block of `u32`.

`rZone::save` (0x1221000, a recorded body) writes the same, rebuilding the memory header from the object with `importMemoryInfo`.

## References

rZone has 12 resource neighbours, too many for one diagram; the category graph on [About how the resources connect](../../../explanation/resources/connectedness.md) shows the links between [the categories](../index.md#the-categories) instead.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rSoundBank](../sound/rSoundBank.md), [rSoundRequest](../sound/rSoundRequest.md), [rSoundReverb](../sound/rSoundReverb.md) | 21, 21 and 15 paths in 7, 7 and 5 of 24 sampled files |
| loads | [rSoundStreamRequest](../sound/rSoundStreamRequest.md) | 20 paths in 1 of 24 files |
| loaded by | [rStageInfo](rStageInfo.md) | member `rStageInfo::mprSoundZone[3]` @0x120 and five more; 64 paths in 24 of 24 sampled files |
| loaded by | [rSoundAreaInfo](../sound/rSoundAreaInfo.md) | member `rSoundAreaInfo::mpSndZoneRes[3]` @0xb8, created in `rSoundAreaInfo::load`; 72 paths in 24 of 24 files |
| named by | [rStageCustomPartsEx](rStageCustomPartsEx.md) | 562 DTI ids in 24 of 24 files |
| named by | [rStageCustomParts](rStageCustomParts.md) | 30 DTI ids in 5 of 5 files |
| named by | [rOmParam](../game-data-tables/rOmParam.md) | 4 DTI ids in 2 of 2 files |
| held by | [rArchive](../archive-and-container/rArchive.md) | the `om/*.arc` and `stage/*.arc` archives |

## Layout differences

The census records the PC files as 32-bit XFS, which the host converts with `xfs::to_ps4` before the PS4 load reads them ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)). The 399 files that still fail read beyond their end after the last group; the census records no cause yet.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/om/om502530/obj/om/om502530/etc/tri_om502530.zon` | 2,843 | `om/om502530/obj/om/om502530/etc` |
| `nativePC/rom/stage/st0401/st0401/scr/rm/rm101/etc/rm101_light00.zon` | 4,009 | `stage/st0401/st0401/scr/rm/rm101/etc` |
| `stage/pd000/pd000_00.arc:scr\pd\pd000\etc\pd000_light00` | 440 packed, 1,049 unpacked | `nativePC/rom/stage/pd000` |
