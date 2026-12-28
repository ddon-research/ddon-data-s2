---
status: reconstructed
---

# rWaypoint2

The second form of [rWaypoint](rWaypoint.md): the same points, with routes that join up to eight points *([inferred](../../glossary.md#inferred) from the members and the file name `st0211_waypoint2`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.wp2` |
| Version | 1 (`DATA_VERSION`): `u32` at 0x4 after the magic `WP2\0` (0x325057); 1 in the one file |
| [DTI](../../glossary.md#dti) id | `0x0ae885c2` |
| [Base chain](../../glossary.md#base-chain) | `rWaypoint2 : rWaypoint : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rWaypoint2.h`](/recompilation/src/DD_ONLINE/prog/rWaypoint2.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 file |
| Save | own 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rWaypoint2::load` (0x711910) reads the magic 0x325057 and the version 1, then the inherited `mPointList` (as in rWaypoint) and `mRouteList2` (0xb0). Each `cRoute2` holds `mPointIdx[8]` (`s32`) and `mWeight[8]` (`f32`, `ROUTE_PARAM_NUM2 = 8`), each stored as a `u32` count (8) and its 32 bytes.

`rWaypoint2::save` (0x7119d0) writes magic, version, the points (each by `rWaypoint::cPoint::save`) and the routes with their two counted arrays.

## Sample values

`nativePC/rom/stage/st0211/st0211/scr/st0211/etc/st0211_waypoint2.wp2` (1,864 bytes): 21 records in the extractor's `PointList` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `Pos` | `Radius` |
| --- | --- |
| {X: 311.514, Y: -29.8929, Z: -469.195} | 209 |
| {X: -342.997, Y: 0.102982, Z: -800.917} | 146 |
| {X: -207.796, Y: 0.107074, Z: 343.613} | 144 |
| {X: 17.9857, Y: 0.10707, Z: 719.962} | 153 |
| {X: 375.348, Y: 0.10707, Z: 788.795} | 156 |

## Data model

The second waypoint format: the same points as [rWaypoint](rWaypoint.md), with routes of up to eight next points. *(inferred: the names)*

<!-- data-model:generated begin -->
The classes `rWaypoint2` holds its data in: 4 types with 4 fields; of the types, its own code names 4 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rWaypoint2.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rWaypoint2::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |
| `rWaypoint2::cRoute2` | Up to eight links from a point to others, with weights. *(inferred)* | `MtObject` | 2 |
| `rWaypoint2::cRoute2::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |
| [`rWaypoint::cPoint`](rWaypoint.md) | A waypoint: a position and a radius (inherited from `rWaypoint`). *(inferred)* | `MtObject` | 2 |

### Fields of `rWaypoint2`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0xb0 | `mRouteList2` | `MtTypedArray<rWaypoint2::cRoute2>` | 32 | The eight-way routes that replace `rWaypoint`'s four-way ones. *(inferred: the name)* |

### Nested types

#### `rWaypoint2::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rWaypoint2::cRoute2`

A class of 72 bytes (0x48); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mPointIdx` | `s32[8]` |  | Up to eight indices into the point list: the points a unit may go to next. *(inferred: the name)* |
| 0x28 | `mWeight` | `f32[8]` |  | The weight of each choice. *(inferred: the name)* |

#### `rWaypoint2::cRoute2::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `rWaypoint::cPoint` | 2 | 48 | [`rWaypoint::cPoint`](rWaypoint.md) |

### Readers

- `cTalkStatePartnerPawn::routineRoom` (`recompilation/src/DD_ONLINE/prog/cTalkStatePartnerPawn.cpp`)
- `cpWaypoint::calcGotoPoint` (`recompilation/src/DD_ONLINE/prog/cpWaypoint.cpp`)
- `cpWaypoint::calcNextPoint` (`recompilation/src/DD_ONLINE/prog/cpWaypoint.cpp`)
- `cpWaypoint::checkGoal` (`recompilation/src/DD_ONLINE/prog/cpWaypoint.cpp`)
- `cpWaypoint::getNextPoint` (`recompilation/src/DD_ONLINE/prog/cpWaypoint.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 1 record in 1 file. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 1 | 1 | 1 | 1 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/stage/st#/st#/scr/st#/etc/*.wp2` | 1 | 1 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `PointList[].Pos.X` |  | 21 | 21 | `-342.99747` | `2066.8782` | `-207.79617` (1), `-342.99747` (1), `-49.372623` (1) |
| `PointList[].Pos.Y` |  | 21 | 13 | `-71.21239` | `0.107074` | `-71.2083` (6), `-71.20829` (2), `0.10707` (2) |
| `PointList[].Pos.Z` |  | 21 | 21 | `-860.80194` | `788.7951` | `-133.86328` (1), `-219.87944` (1), `-405.53024` (1) |
| `PointList[].Radius` |  | 21 | 19 | `80.0` | `210.0` | `100.0` (2), `153.0` (2), `134.0` (1) |
| `RouteList[].PointIdx` |  | 21 | 20 |  |  | `[17, -1, -1, -1, -1, -1, …]` (2), `[1, 0, 5, 2, 16, -1, …]` (1), `[11, 12, 10, -1, -1, -1, …]` (1) |
| `RouteList[].Weight` |  | 21 | 21 |  |  | `[1.281237, 1.225016, 0.0, 0.0, 0.0, 0.0, …]` (1), `[1.473622, 2.136182, 1.684409, 0.0, 0.0, 0.0, …]` (1), `[1.559925, 2.602422, 1.772775, 1.281237, 0.0, 0.0, …]` (1) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `Waypoint` | 1 |
| `WaypointPoint` | 21 |
| `WaypointRoute` | 21 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/stage/st0211/st0211/scr/st0211/etc/st0211_waypoint2.wp2`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0211/st0211/scr/st0211/etc/st0211_waypoint2.wp2` | 1,864 | `stage/st0211/st0211/scr/st0211/etc` |
| `stage/st0211/st0211.arc:scr\st0211\etc\st0211_waypoint2` | 744 packed, 1,864 unpacked | `stage/st0211` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0211/st0211/scr/st0211/etc/st0211_waypoint2.wp2.json`](/client/02030004-v2/stage/st0211/st0211/scr/st0211/etc/st0211_waypoint2.wp2.json).
