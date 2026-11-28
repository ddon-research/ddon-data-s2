---
status: reconstructed
---

# rWaypoint2

The second form of [rWaypoint](rWaypoint.md): the same points, with routes that join up to eight points *(inferred from the members and the file name `st0211_waypoint2`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.wp2` |
| Version | 1 (`DATA_VERSION`): `u32` at 0x4 after the magic `WP2\0` (0x325057); 1 in the one file |
| DTI id | `0x0ae885c2` |
| Base chain | `rWaypoint2 : rWaypoint : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rWaypoint2.h` |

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

`rWaypoint2::load` (0x711910) reads the magic 0x325057 and the version 1, then the inherited `mPointList` (as in rWaypoint) and `mRouteList2` (0xb0). Each `cRoute2` holds `mPointIdx[8]` (`s32`) and `mWeight[8]` (`f32`, `ROUTE_PARAM_NUM2 = 8`), each stored as a `u32` count (8) and its 32 bytes.

`rWaypoint2::save` (0x7119d0) writes magic, version, the points (each by `rWaypoint::cPoint::save`) and the routes with their two counted arrays.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0211/st0211/scr/st0211/etc/st0211_waypoint2.wp2` | 1,864 | `stage/st0211/st0211/scr/st0211/etc` |
| `stage/st0211/st0211.arc:scr\st0211\etc\st0211_waypoint2` | 744 packed, 1,864 unpacked | `stage/st0211` |
