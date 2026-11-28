---
status: reconstructed
---

# rWaypoint

A [stage](../../glossary.md#stage)'s waypoint graph: points with a radius, and routes that join up to four points with a weight each, for characters to move along *([inferred](../../glossary.md#inferred) from the members and the file name `st0405_waypoint`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.wpt` |
| Version | 2 (`DATA_VERSION`): `u32` at 0x4 after the magic `WPT\0` (0x545057); 2 in the one file |
| [DTI](../../glossary.md#dti) id | `0x682be5bc` |
| [Base chain](../../glossary.md#base-chain) | `rWaypoint : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rWaypoint.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 |
| Save | own 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rWaypoint::load` (0x710b10) reads through a 4,096-byte `MtDataReader`: the magic 0x545057 and the version 2 (either wrong returns false), then `mPointList` (0x70) and `mRouteList` (0x90) with `nDDOIO::readMtArray`. Each `cPoint` is `mPos` (`MtVector3`) and `mRadius` (`f32`); each `cRoute` is `mPointIdx[4]` (`s32`) and `mWeight[4]` (`f32`), each array stored as a `u32` count (4) and its 16 bytes.

`rWaypoint::save` (0x710bd0) writes the same in the same order: magic, version, the point count and each point as a 3-float vector and a radius, the route count and each route's two counted arrays.

## Sample values

`nativePC/rom/stage/st0405/st0405/scr/st0405/etc/st0405_waypoint.wpt` (10,936 bytes): 195 records in the extractor's `PointList` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `Pos` | `Radius` |
| --- | --- |
| {X: 113.198, Y: 0, Z: 983.921} | 100 |
| {X: 108.711, Y: 0, Z: -448.517} | 100 |
| {X: -1287.04, Y: 0.109487, Z: -393.057} | 100 |
| {X: -2442.75, Y: 0.109486, Z: -444.252} | 100 |
| {X: -3374.06, Y: 0.109486, Z: -401.839} | 100 |

## Data model

A network of waypoints that units walk along: each point is a position with a radius, and each point's route lists up to four next points with weights, so a walker picks its next point at random by weight. Quests use it through the FSM process `SetWaypoint(Quest)`. *(inferred: the names and the process name)*

<!-- data-model:generated begin -->
The classes `rWaypoint` holds its data in, from the DWARF layout records: 5 types with 4 fields, 5 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rWaypoint.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rWaypoint::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |
| `rWaypoint::cPoint` | A waypoint: a position and a radius. *(inferred)* | `MtObject` | 2 |
| `rWaypoint::cPoint::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |
| `rWaypoint::cRoute` | Up to four links from a point to others, with weights. *(inferred)* | `MtObject` | 2 |
| `rWaypoint::cRoute::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rWaypoint`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mPointList` | `MtTypedArray<rWaypoint::cPoint>` | 32 | The waypoints. *(inferred: the name)* |
| 0x90 | `mRouteList` | `MtTypedArray<rWaypoint::cRoute>` | 32 | The routes, one per point *(inferred: the name and the extractor's `WaypointRoute`)*. |

### Nested types

#### `rWaypoint::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rWaypoint::cPoint`

A class of 48 bytes (0x30); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mPos` | `MtVector3` | 16 | The point's position in the stage. *(inferred: the name)* |
| 0x20 | `mRadius` | `f32` |  | The radius within which a unit counts as at the point. *(inferred: the name)* |

#### `rWaypoint::cPoint::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rWaypoint::cRoute`

A class of 40 bytes (0x28); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mPointIdx` | `s32[4]` |  | Up to four indices into `mPointList`: the points a unit may go to next, -1 for none. *(inferred: the name)* |
| 0x18 | `mWeight` | `f32[4]` |  | The weight of each of those choices. *(inferred: the name)* |

#### `rWaypoint::cRoute::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `cpWaypoint::getNextPoint` (`rLayout/cpWaypoint.cpp`)
- `nDDOIO::readMtArray` (`shared/rWaypoint.cpp`)
- `rWaypoint2::save` (`rWaypoint2/rWaypoint2.cpp`)
- `~MtTypedArray` (`shared/rWaypoint.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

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
