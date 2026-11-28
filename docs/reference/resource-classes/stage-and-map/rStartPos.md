---
status: partial
---

# rStartPos

The places a player can enter a stage: per start position, a position, an angle and seven offset positions and angles *(inferred from the members of `rStartPos::Info`; seven offsets would suit a party of up to eight, also inferred)*. One file per stage, beside its [rStageInfo](rStageInfo.md).

## At a glance

| | |
| --- | --- |
| Extension | `.stp` |
| Version | `DATA_VERSION` 2, as the [XFS](../../formats/xfs.md) minor version (`u16` at 0x6); the PC files are XFS 15.2 |
| DTI id | `0x671f21da` |
| Base chain | `rStartPos : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rStartPos.h` |

## Status

!!! warning "Partial"
    Out of the census's scope only because its PC files are 32-bit XFS. After the host translates them (`xfs::to_ps4`), every file loads and round-trips.

| | |
| --- | --- |
| In scope | no: the PC layout differs (32-bit XFS) |
| Files | 289 loose files; 289 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 289 of 289 files, after translation |
| Save | 289 of 289 round-trip through its own save |
| Status | out of scope; would be whole |

## Inner workings

`rStartPos::load` (0x707cd0, rendered) is one call: `MtSerializer::deserializeBinary` with version 2 and `MODE_STATE`, into the object itself ([XFS](../../formats/xfs.md)). The file fills `mInfoList`, an `MtArray` of `Info` objects, each with `mPos`, `mAng`, `mOfsPos[7]` and `mOfsAng[7]`. `rStartPos::save` (0x707d60, rendered) is `serializeBinary` with the same version and mode.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded by | [rStageInfo](rStageInfo.md) | member `rStageInfo::mprStartPos` @0xd0; 27 paths in 24 of 24 sampled files; 289 on the harness |
| held by | [rArchive](../archive-and-container/rArchive.md) | one entry per `stage/st*.arc` |

## Layout differences

The PC files are 32-bit XFS: 4-byte offsets and smaller property records. The host converts them to the PS4 layout with `xfs::to_ps4` before the PS4 load reads them ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0100/st0100/scr/st0100/etc/st0100.stp` | 36,781 | `stage/st0100/st0100/scr/st0100/etc` |
| `nativePC/rom/stage/st0435/st0435/scr/st0435/etc/st0435.stp` | 1,085 | `stage/st0435/st0435/scr/st0435/etc` |
| `stage/st0100/st0100.arc:scr\st0100\etc\st0100` | 9,528 packed, 36,781 unpacked | `nativePC/rom/stage/st0100` |
