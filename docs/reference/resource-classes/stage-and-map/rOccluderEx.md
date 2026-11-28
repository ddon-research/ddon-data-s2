---
status: partial
---

# rOccluderEx

The game's list of occluder areas for a stage: an XFS object graph whose entries name the [rOccluder](rOccluder.md) files to use per area *(inferred from the member `mAreaList` and the 46 `.occ` paths in its files)*.

## At a glance

| | |
| --- | --- |
| Extension | `.oce` |
| Version | `DATA_VERSION` 1, as the [XFS](../../formats/xfs.md) minor version (`u16` at 0x6); the PC files are XFS 15.1 |
| DTI id | `0x151b711a` |
| Base chain | `rOccluderEx : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rOccluderExt.h` |

## Status

!!! warning "Partial"
    Out of the census's scope only because its PC files are 32-bit XFS. After the host translates them (`xfs::to_ps4`), every file loads and round-trips.

| | |
| --- | --- |
| In scope | no: the PC layout differs (32-bit XFS) |
| Files | 17 loose files; 17 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 17 of 17 files, after translation |
| Save | 17 of 17 round-trip through its own save |
| Status | out of scope; would be whole |

## Inner workings

`rOccluderEx::load` (0x6b16b0) is one call: `MtSerializer::deserializeBinary` with version 1 and `MODE_STATE`, into the object itself, so the file sets `mAreaList` and the rest of the object's properties ([XFS](../../formats/xfs.md)). `rOccluderEx::save` (0x6b1740) is `serializeBinary` with the same version and mode.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| names | [rOccluder](rOccluder.md) | 46 paths in 17 of 17 files; inner resource (46 on the harness) |
| held by | [rStageInfo](rStageInfo.md) | member `rStageInfo::mprOCC`; inner resource (17 on the harness) |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `stage/*.arc` archives |

## Layout differences

The PC files are 32-bit XFS: 4-byte offsets and smaller property records. The host converts them to the PS4 layout with `xfs::to_ps4` before the PS4 load reads them ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0200/st0200/scr/lb/lb000/etc/lb000_occ00.oce` | 2,934 | `stage/st0200/st0200/scr/lb/lb000/etc` |
| `nativePC/rom/stage/st0213/st0213/scr/lb/lb011/etc/st0213.oce` | 495 | `stage/st0213/st0213/scr/lb/lb011/etc` |
| `stage/st0200/st0200.arc:scr\lb\lb000\etc\lb000_occ00` | 1,024 packed, 2,934 unpacked | `nativePC/rom/stage/st0200` |
