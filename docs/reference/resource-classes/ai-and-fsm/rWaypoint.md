---
status: reconstructed
---

# rWaypoint

A stage's waypoint graph: points with a radius, and routes that join up to four points with a weight each, for characters to move along *(inferred from the members and the file name `st0405_waypoint`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.wpt` |
| Version | 2 (`DATA_VERSION`): `u32` at 0x4 after the magic `WPT\0` (0x545057); 2 in the one file |
| DTI id | `0x682be5bc` |
| Base chain | `rWaypoint : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rWaypoint.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 1 loose; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 |
| Save | own 1 of 1 |
| Status | whole |

## Inner workings

`rWaypoint::load` (0x710b10) reads through a 4,096-byte `MtDataReader`: the magic 0x545057 and the version 2 (either wrong returns false), then `mPointList` (0x70) and `mRouteList` (0x90) with `nDDOIO::readMtArray`. Each `cPoint` is `mPos` (`MtVector3`) and `mRadius` (`f32`); each `cRoute` is `mPointIdx[4]` (`s32`) and `mWeight[4]` (`f32`), each array stored as a `u32` count (4) and its 16 bytes.

`rWaypoint::save` (0x710bd0) writes the same in the same order: magic, version, the point count and each point as a 3-float vector and a radius, the route count and each route's two counted arrays.

## Sample values

`nativePC/rom/stage/st0405/st0405/scr/st0405/etc/st0405_waypoint.wpt` (10,936 bytes): 195 records in the extractor's `PointList` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `Pos` | `Radius` |
| --- | --- |
| {X: 113.198, Y: 0, Z: 983.921} | 100 |
| {X: 108.711, Y: 0, Z: -448.517} | 100 |
| {X: -1287.04, Y: 0.109487, Z: -393.057} | 100 |
| {X: -2442.75, Y: 0.109486, Z: -444.252} | 100 |
| {X: -3374.06, Y: 0.109486, Z: -401.839} | 100 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

[rWaypoint2](rWaypoint2.md) derives from this class.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0405/st0405/scr/st0405/etc/st0405_waypoint.wpt` | 10,936 | `stage/st0405/st0405/scr/st0405/etc` |
| `stage/st0405/st0405.arc:scr\st0405\etc\st0405_waypoint` | 4,528 packed, 10,936 unpacked | `stage/st0405` |
