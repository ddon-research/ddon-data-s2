---
status: reconstructed
---

# rFieldAreaMarkerInfo

Marker positions in a field area: each a position with its stage, group and unique id. The field areas and the quests both use them, for objects, NPCs and other kinds of markers *(inferred from the members and from the file names, such as `_marker_om` and `_marker_npc`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.fmi` |
| Version | 1 (`u32` at 0x4, after the magic `FMI\0`) |
| DTI id | `0x1aa9cd93` |
| Base chain | `rFieldAreaMarkerInfo : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rFieldAreaMarkerInfo.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 191 loose files; 191 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 191 of 191 files |
| Save | 191 of 191 round-trip through its own save |
| Status | whole |

## Inner workings

`rFieldAreaMarkerInfo::load` (0x677c30) reads through an `MtDataReader`:

1. `u32` magic, 0x494D46 (`FMI\0`).
2. `u32` version, 1.
3. `mFieldAreaId`, a `u32`.
4. `mMarkerInfoList` through `nDDOIO::readMtArray`: a count, then `cMarkerInfo` entries, each read by its own `load` (slot 6) into `mPos`, `mStageNo`, `mGroupNo` and `mUniqueId`.

`rFieldAreaMarkerInfo::save` (0x677cf0, a recorded body) writes the magic, the version, the id and the count, then calls each marker's `save`.

## Sample values

`nativePC/rom/FieldArea/FieldArea001_marker/etc/FieldArea/FieldArea001_marker_ect.fmi` (11,848 bytes): 493 records in the extractor's `MarkerInfoArray` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `GroupNo` | `Pos` | `StageName` | `StageNo` | `UniqueId` |
| --- | --- | --- | --- | --- |
| 0 | {X: -143808, Y: 1137.41, Z: -111713} | {En: "Lestania", Jp: "Lestania"} | 100 | 0 |
| 1 | {X: -139582, Y: 2008.04, Z: -105188} | {En: "Lestania", Jp: "Lestania"} | 100 | 0 |
| 2 | {X: -132744, Y: 1346.81, Z: -99041.6} | {En: "Lestania", Jp: "Lestania"} | 100 | 0 |
| 3 | {X: -142539, Y: 1688.23, Z: -102815} | {En: "Lestania", Jp: "Lestania"} | 100 | 0 |
| 4 | {X: -125171, Y: 1273.85, Z: -91821.3} | {En: "Lestania", Jp: "Lestania"} | 100 | 0 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `FieldArea/FieldArea*_marker.arc` and `quest/q*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/FieldArea/FieldArea001_marker/etc/FieldArea/FieldArea001_marker_ect.fmi` | 11,848 | `FieldArea/FieldArea001_marker/etc/FieldArea` |
| `nativePC/rom/quest/q20000002/quest/20000002/fa001_marker_npc.fmi` | 40 | `quest/q20000002/quest/20000002` |
| `quest/q00000003.arc:quest\00000003\fa001_marker_npc` | 96 packed, 136 unpacked | `nativePC/rom/quest` |
