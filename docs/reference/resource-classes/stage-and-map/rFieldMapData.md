---
status: reconstructed
---

# rFieldMapData

The points the map screen shows for a field or a stage: each with a type, message ids, a stage, a point on the map and a position in the world, and whether the wide map shows it *(inferred from the members of `rFieldMapData::Data` and from the files' folders, `ui/02_map` and `scr/lm`, landmarks)*.

## At a glance

| | |
| --- | --- |
| Extension | `.fmd` |
| Version | `DATA_VERSION` 18 (`u32` at 0x4, after the magic `fmd\0`) |
| DTI id | `0x34ff7212` |
| Base chain | `rFieldMapData : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rFieldMapData.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 77 loose files; 77 archive entries |
| Load and save code | load: out of line; save: absent |
| Load | 77 of 77 files |
| Save | 77 of 77 round-trip through a derived save (the load inverted); the class has no save of its own |
| Status | whole |

## Inner workings

`rFieldMapData::load` (0x678fd0, a recorded body) reads through an `MtDataReader`:

1. `u32` magic, 0x646d66 (`fmd\0`).
2. `u32` version, equal to `DATA_VERSION`, 18.
3. A `u32` count, then that many `Data` records, each read by `Data::load`, into `mpArrayData` and `mArrayDataNum`. A record holds `mType`, `mMessId`, `mSpotMessId`, `mID`, `mStageNo`, `mPoint` (two floats), `mWorldPos`, `mDispWideMap`, `mVersion` and `mQuestId`.

The game cannot write these files: `rFieldMapData` inherits `cResource::save`, which returns false.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `ui/02_map/map/*.arc`, `scr/lm/*.arc` and `ui/gui_cmn.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/scr/lm/landMarkField01/scr/lm/landMarkField01.fmd` | 8,499 | `scr/lm/landMarkField01/scr/lm` |
| `nativePC/rom/ui/02_map/map/field003/field003_m00_0100_0000/ui/02_map/map/field003/field003_m00_0100_0000.fmd` | 381 | `ui/02_map/map/field003/…` |
| `ui/gui_cmn.arc:scr\st0100\etc\st0100` | 2,560 packed, 4,194 unpacked | `nativePC/rom/ui` |
