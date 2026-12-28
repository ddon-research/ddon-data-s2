---
status: reconstructed
---

# rFieldAreaAdjoinList

A field area's connections: for each exit, the [stage](../../glossary.md#stage) it leads to, the next stage on the way, the positions of the exit and a priority *([inferred](../../glossary.md#inferred) from the member names `mDestinationStageNo`, `mNextStageNo`, `mPositions`, `mPriority`)*. One file per field area.

## At a glance

| | |
| --- | --- |
| Extension | `.faa` |
| Version | 2 (`u32` at 0x4, after the magic `FAA\0`) |
| [DTI](../../glossary.md#dti) id | `0x4c801568` |
| [Base chain](../../glossary.md#base-chain) | `rFieldAreaAdjoinList : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rFieldAreaAdjoinList.h`](/recompilation/src/DD_ONLINE/prog/rFieldAreaAdjoinList.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 5 loose files; 5 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 5 of 5 files |
| Save | own 5 of 5 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rFieldAreaAdjoinList::load` (0x675650, a [harness-verified body](../../glossary.md#harness-verified)) reads through an `MtDataReader`:

1. `u32` magic, 0x414146 (`FAA\0`).
2. `u32` version, 2.
3. `mFieldAreaId`, an `s16`.
4. A `u32` count, then per `cAdjoinInfo`: `mDestinationStageNo` and `mNextStageNo` (`s16` each), `mPositions` through `nDDOIO::readMtArray` (a count, then `cVector3` entries holding `mPos`, `mQuestId` and `mFlagId`), and `mPriority` (`u8`).

`rFieldAreaAdjoinList::save` (0x6758a0, a [harness-verified](../../glossary.md#harness-verified) body) writes the same fields in the same order.

## Sample values

`nativePC/rom/FieldArea/FieldArea001_marker/etc/FieldArea/FieldArea001_adjoin.faa` (9,227 bytes): 277 records in the extractor's `Array` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `DestinationStageName` | `DestinationStageNo` | `NextStageName` | `NextStageNo` | `Positions` | `Priority` |
| --- | --- | --- | --- | --- | --- |
| {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | 200 | {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | 200 | [1 entries] | 0 |
| {En: "Audience Chamber", Jp: "Audience Chamber"} | 201 | {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | 200 | [1 entries] | 0 |
| {En: "Craft Room", Jp: "Craft Room"} | 202 | {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | 200 | [1 entries] | 0 |
| {En: "Cave Harbor", Jp: "Cave Harbor"} | 203 | {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | 200 | [1 entries] | 0 |
| {En: "House", Jp: "House"} | 300 | {En: "House", Jp: "House"} | 300 | [1 entries] | 0 |

## Data model

A field area's adjoin list is the route table of one field area: for each stage that can be reached from it, the next stage on the way and the exits that lead there, some opened only by a [quest](../../glossary.md#quest) flag. 1,153 routes over the five field areas *(inferred: what the guide uses to point the way, from `Destination` and `Next`)*. [rStageAdjoinList](rStageAdjoinList.md) is the same idea per stage.

<!-- data-model:generated begin -->
The classes `rFieldAreaAdjoinList` holds its data in: 5 types with 7 fields; of the types, its own code names 5 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rFieldAreaAdjoinList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rFieldAreaAdjoinList::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rFieldAreaAdjoinList::cAdjoinInfo` | A route out of a field area: the stage it reaches, the next stage on the way and the exits. | `MtObject` | 4 |
| `rFieldAreaAdjoinList::cAdjoinInfo::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rFieldAreaAdjoinList::cAdjoinInfo::cVector3` | One exit position, gated by a quest flag. | `MtObject` | 3 |
| `rFieldAreaAdjoinList::cAdjoinInfo::cVector3::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rFieldAreaAdjoinList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArray` | `rFieldAreaAdjoinList::cAdjoinInfo*` |  | The routes, 1,153 over the 5 files (one per field area). |
| 0x78 | `mArrayNum` | `u32` |  | Their count. |
| 0x7c | `mFieldAreaId` | `s16` |  | The field area, 1 to 5 (`rFieldAreaList`). |

### Nested types

#### `rFieldAreaAdjoinList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rFieldAreaAdjoinList::cAdjoinInfo`

A class of 48 bytes (0x30); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mPositions` | `MtTypedArray<rFieldAreaAdjoinList::cAdjoinInfo::cVector3>` | 32 | The exits toward the next stage, in world units *(inferred: the names)*. |
| 0x28 | `mDestinationStageNo` | `s16` |  | The stage the route reaches, 100 to 952. |
| 0x2a | `mNextStageNo` | `s16` |  | The next stage on the way: 410 Mergoda Ruins: Lower Level (272), 411 Mergoda Security District, 203 Cave Harbor. |
| 0x2c | `mPriority` | `u8` |  | Always 0. |

#### `rFieldAreaAdjoinList::cAdjoinInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rFieldAreaAdjoinList::cAdjoinInfo::cVector3`

A class of 48 bytes (0x30); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mPos` | `MtVector3` | 16 | The exit's position. |
| 0x20 | `mQuestId` | `u32` |  | The quest that opens it: 0, or 70020001 (412). |
| 0x24 | `mFlagId` | `u32` |  | That quest's flag: 0, or 1523. |

#### `rFieldAreaAdjoinList::cAdjoinInfo::cVector3::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `sMarker::getFieldAreaAdjoinMarkerInfo` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `sMarker::loadResourceFieldArea` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 1,153 records in 5 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 5 | 1,153 | 50 | 276 | 277 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/FieldArea/FieldArea#_marker/etc/FieldArea/*.faa` | 5 | 1,153 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `DestinationStageName.En` |  | 1,148 | 242 |  |  | `"House"` (60), `"Ancient Place of Rituals"` (16), `"Shadolean Great Temple"` (15) |
| `DestinationStageName.Jp` |  | 1,148 | 242 |  |  | `"House"` (60), `"Ancient Place of Rituals"` (16), `"Shadolean Great Temple"` (15) |
| `DestinationStageNo` |  | 1,153 | 278 | `100` | `952` | `432` (5), `433` (5), `434` (5) |
| `NextStageName.En` |  | 1,152 | 179 |  |  | `"Mergoda Security District"` (279), `"Mergoda Ruins: Lower Level"` (272), `"Cave Harbor"` (206) |
| `NextStageName.Jp` |  | 1,152 | 179 |  |  | `"Mergoda Security District"` (279), `"Mergoda Ruins: Lower Level"` (272), `"Cave Harbor"` (206) |
| `NextStageNo` |  | 1,153 | 209 | `120` | `952` | `410` (272), `411` (267), `203` (206) |
| `Positions[].FlagId` |  | 2,266 | 2 | `0` | `1523` | `0` (1,854), `1523` (412) |
| `Positions[].Pos.X` |  | 2,266 | 233 | `-280083.0` | `111618.75` | `-12030.862` (544), `-8757.708` (544), `-3797.1782` (266) |
| `Positions[].Pos.Y` |  | 2,266 | 230 | `-2838.6467` | `41602.016` | `-210.6919` (544), `994.3506` (544), `1512.4055` (266) |
| `Positions[].Pos.Z` |  | 2,266 | 234 | `-365007.75` | `195274.17` | `-22017.459` (544), `-30568.342` (544), `1514.5396` (266) |
| `Positions[].QuestId` |  | 2,266 | 2 | `0` | `70020001` | `0` (1,854), `70020001` (412) |
| `Priority` |  | 1,153 | 1 | `0` | `0` | `0` (1,153) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `AdjoinInfo` | 1,153 |
| `AdjoinInfoVector3` | 2,266 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/FieldArea/FieldArea001_marker/etc/FieldArea/FieldArea001_adjoin.faa`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of each `FieldArea/FieldArea*_marker.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/FieldArea/FieldArea001_marker/etc/FieldArea/FieldArea001_adjoin.faa` | 9,227 | `FieldArea/FieldArea001_marker/etc/FieldArea` |
| `nativePC/rom/FieldArea/FieldArea004_marker/etc/FieldArea/FieldArea004_adjoin.faa` | 12,091 | `FieldArea/FieldArea004_marker/etc/FieldArea` |
| `FieldArea/FieldArea001_marker.arc:etc\FieldArea\FieldArea001_adjoin` | 3,144 packed, 9,227 unpacked | `nativePC/rom/FieldArea` |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/FieldArea/FieldArea001_marker/etc/FieldArea/FieldArea001_adjoin.faa.json`](/client/02030004-v2/FieldArea/FieldArea001_marker/etc/FieldArea/FieldArea001_adjoin.faa.json).
