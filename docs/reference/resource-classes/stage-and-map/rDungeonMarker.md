---
status: reconstructed
---

# rDungeonMarker

A dungeon stage's warp points: for each group of positions, the stage and group it leads to *(inferred from the member names `mWarpStageNo`, `mTargetStageNo`, `mTargetGroupNo`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.dmi` |
| Version | 1 (`u32` at 0x4, after the magic `DMI\0`) |
| DTI id | `0x25169b11` |
| Base chain | `rDungeonMarker : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rDungeonMarker.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 2 loose files; 2 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 2 of 2 files |
| Save | 2 of 2 round-trip through its own save |
| Status | whole |

## Inner workings

`rDungeonMarker::load` (0x65ba80) reads through an `MtDataReader`:

1. `u32` magic, 0x494D44 (`DMI\0`).
2. `u32` version, 1.
3. `mWarpStageNo`, a `u16`.
4. `mWarpInfoList` through `nDDOIO::readMtArray`: a count, then `cWarpInfo` entries, each with an index list (`mPosIndex`), `mGroupNo` (`s16`), `mTargetStageNo` (`u16`) and `mTargetGroupNo` (`s16`).
5. `mPositionList`: a count, then one `cPosition` per entry, three floats (`mPos`).

`rDungeonMarker::save` (0x65bb50, a recorded body) writes the same: the warp list through `nDDOIO::writeMtArray`, and the positions as one `writeV3` each.

## Sample values

`nativePC/rom/marker/st0830_marker/scr/st0830/etc/st0830_dungeon.dmi` (64 bytes): 2 records in the extractor's `PositionList` list. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `Pos` |
| --- |
| {X: 2572, Y: 800, Z: -606} |
| {X: 3453, Y: 51, Z: -13503} |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of each `marker/st*_marker.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/marker/st0830_marker/scr/st0830/etc/st0830_dungeon.dmi` | 64 | `marker/st0830_marker/scr/st0830/etc` |
| `nativePC/rom/marker/st0840_marker/scr/st0840/etc/st0840_dungeon.dmi` | 86 | `marker/st0840_marker/scr/st0840/etc` |
| `marker/st0830_marker.arc:scr\st0830\etc\st0830_dungeon` | 64 | `nativePC/rom/marker` |
