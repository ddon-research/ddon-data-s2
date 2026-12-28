---
status: reconstructed
---

# rStageAdjoinList

A [stage](../../glossary.md#stage)'s exits: for each exit, the stage it leads to, the next stage on the way, the exit's position indices and a priority, plus the jump positions with their [quests](../../glossary.md#quest) *([inferred](../../glossary.md#inferred) from the members of `cAdjoinInfo` and `cJumpPosition`)*. One file per stage, in `marker/st*_marker`.

## At a glance

| | |
| --- | --- |
| Extension | `.sal` |
| Version | 4 (`u32` at 0x4, after the magic `SAL\0`) |
| [DTI](../../glossary.md#dti) id | `0x09ec0f2e` |
| [Base chain](../../glossary.md#base-chain) | `rStageAdjoinList : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rStageAdjoinList.h`](/recompilation/src/DD_ONLINE/prog/rStageAdjoinList.h) |

## Status

| | |
| --- | --- |
| In scope | yes: only some files differ, and the host translates them |
| Files | 297 loose files; 297 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 297 of 297 files |
| Save | own 297 of 297 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rStageAdjoinList::load` (0x6f1550) reads through an `MtDataReader`:

1. `u32` magic, 0x4C4153 (`SAL\0`).
2. `u32` version, 4.
3. `mStageNo`, a `u16`.
4. `mAdjoinInfo` through `nDDOIO::readMtArray`: per `cAdjoinInfo`, an index list (`mIndex`, `u16` each), `mDestinationStageNo`, `mNextStageNo` (`u16`) and `mPriority` (`u8`).
5. `mJumpPosition`: a count, then per `cJumpPosition` a position (three floats) and `mQuestId` (`u32`).

`rStageAdjoinList::save` (0x6f1620, a [recorded body](../../glossary.md#recorded-body)) writes the same, with version 4.

## Sample values

`nativePC/rom/marker/st0100_marker/scr/st0100/etc/st0100_adjoin.sal` (6,403 bytes): 277 records in the extractor's `AdjoinInfoArray` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `DestinationStageName` | `DestinationStageNo` | `IndexArray` | `NextStageName` | `NextStageNo` | `Priority` |
| --- | --- | --- | --- | --- | --- |
| {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | 200 | [1 entries] | {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | 200 | 0 |
| {En: "Audience Chamber", Jp: "Audience Chamber"} | 201 | [1 entries] | {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | 200 | 0 |
| {En: "Craft Room", Jp: "Craft Room"} | 202 | [1 entries] | {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | 200 | 0 |
| {En: "Cave Harbor", Jp: "Cave Harbor"} | 203 | [1 entries] | {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | 200 | 0 |
| {En: "House", Jp: "House"} | 300 | [1 entries] | {En: "House", Jp: "House"} | 300 | 0 |

## Data model

A stage's adjoin list is its route table: for every other stage, the next stage on the way there, and the jump positions where a player crossing in is put. 297 files, one per stage, with 67,623 routes; most of them pass through [Lestania](../../glossary.md#lestania) (stage 100). Together with [rFieldAreaAdjoinList](rFieldAreaAdjoinList.md) it is how the game knows the way from any stage to any other *(inferred: the names)*.

<!-- data-model:generated begin -->
The classes `rStageAdjoinList` holds its data in: 7 types with 8 fields; of the types, its own code names 7 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rStageAdjoinList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rStageAdjoinList::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rStageAdjoinList::cAdjoinInfo` | A route out of this stage: the stage it reaches, the next stage on the way and the jump positions to use. | `MtObject` | 4 |
| `rStageAdjoinList::cAdjoinInfo::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rStageAdjoinList::cAdjoinInfo::cIndex` | An index into `mJumpPosition`. | `MtObject` | 1 |
| `rStageAdjoinList::cAdjoinInfo::cIndex::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rStageAdjoinList::cJumpPosition` | A place a player is put at when crossing into the stage, gated by a quest flag. | `MtObject` | 3 |
| `rStageAdjoinList::cJumpPosition::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rStageAdjoinList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mAdjoinInfo` | `rStageAdjoinList::AdjoinInfoArray` | 32 | The routes; 67,623 over 297 files, one per stage *(inferred: the guide's route search, from `Destination` and `Next`)*. |
| 0x90 | `mJumpPosition` | `rStageAdjoinList::JumpPositionArray` | 32 | The jump positions, 731 over all files. |
| 0xb0 | `mStageNo` | `u16` |  | The stage the file is for, 0 to 952. |

### Nested types

#### `rStageAdjoinList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageAdjoinList::cAdjoinInfo`

A class of 48 bytes (0x30); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mIndex` | `rStageAdjoinList::cAdjoinInfo::IndexArray` | 32 | The jump positions of this route, indices into `mJumpPosition`. |
| 0x28 | `mDestinationStageNo` | `u16` |  | The stage the route reaches. |
| 0x2a | `mNextStageNo` | `u16` |  | The next stage on the way: 100 Lestania in 41,341 routes. |
| 0x2c | `mPriority` | `u8` |  | Always 0. |

#### `rStageAdjoinList::cAdjoinInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageAdjoinList::cAdjoinInfo::cIndex`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mIndex` | `u16` |  | An index into `mJumpPosition`, a `u16`. |

#### `rStageAdjoinList::cAdjoinInfo::cIndex::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageAdjoinList::cJumpPosition`

A class of 48 bytes (0x30); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mPos` | `MtVector3` | 16 | The jump position, in world units. |
| 0x20 | `mQuestId` | `u32` |  | The quest that opens it: 0, or 70020001 (2). |
| 0x24 | `mFlagId` | `u32` |  | That quest's flag: 0, or 1523. |

#### `rStageAdjoinList::cJumpPosition::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `sMarker::getStageAdjoinMarkerInfo` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `sMarker::loadResourceStage` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 1,760 records in 297 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 297 | 1,760 | 1 | 1 | 276 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/marker/st#_marker/scr/st#/etc/*.sal` | 297 | 1,760 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `AdjoinInfoArray[].DestinationStageName.En` |  | 64,109 | 243 |  |  | `"House"` (3,315), `"Ancient Place of Rituals"` (884), `"Shadolean Great Temple"` (827) |
| `AdjoinInfoArray[].DestinationStageName.Jp` |  | 64,109 | 243 |  |  | `"House"` (3,315), `"Ancient Place of Rituals"` (884), `"Shadolean Great Temple"` (827) |
| `AdjoinInfoArray[].DestinationStageNo` |  | 66,152 | 282 | `0` | `952` | `0` (1,772), `120` (276), `121` (276) |
| `AdjoinInfoArray[].IndexArray[].Index` |  | 86,987 | 161 | `0` | `160` | `0` (55,004), `1` (14,370), `2` (3,200) |
| `AdjoinInfoArray[].NextStageName.En` |  | 64,379 | 243 |  |  | `"Lestania"` (40,541), `"Dreed Castle"` (2,232), `"The White Dragon Temple"` (2,224) |
| `AdjoinInfoArray[].NextStageName.Jp` |  | 64,379 | 243 |  |  | `"Lestania"` (40,541), `"Dreed Castle"` (2,232), `"The White Dragon Temple"` (2,224) |
| `AdjoinInfoArray[].NextStageNo` |  | 66,152 | 282 | `0` | `952` | `100` (40,541), `403` (2,232), `200` (2,224) |
| `AdjoinInfoArray[].Priority` |  | 66,152 | 1 | `0` | `0` | `0` (66,152) |
| `JumpPositionArray[].FlagId` |  | 731 | 2 | `0` | `1523` | `0` (729), `1523` (2) |
| `JumpPositionArray[].Pos.X` |  | 731 | 673 | `-280083.0` | `111618.75` | `0.0` (19), `113.927864` (3), `-1.490509` (2) |
| `JumpPositionArray[].Pos.Y` |  | 731 | 571 | `-5750.0` | `41602.016` | `0.0` (29), `550.0` (23), `500.0` (17) |
| `JumpPositionArray[].Pos.Z` |  | 731 | 685 | `-365007.75` | `195274.17` | `0.0` (4), `-137.84305` (3), `-11917.225` (2) |
| `JumpPositionArray[].QuestId` |  | 731 | 2 | `0` | `70020001` | `0` (729), `70020001` (2) |
| `StageName.En` |  | 279 | 245 |  |  | `"House"` (15), `"Ancient Place of Rituals"` (4), `"Gritten Fort"` (4) |
| `StageName.Jp` |  | 279 | 245 |  |  | `"House"` (15), `"Ancient Place of Rituals"` (4), `"Gritten Fort"` (4) |
| `StageNo` |  | 289 | 281 | `0` | `952` | `0` (9), `100` (1), `101` (1) |
| `DestinationStageName.En` |  | 1,449 | 237 |  |  | `"House"` (75), `"Ancient Place of Rituals"` (20), `"Gritten Fort"` (16) |
| `DestinationStageName.Jp` |  | 1,449 | 237 |  |  | `"House"` (75), `"Ancient Place of Rituals"` (20), `"Gritten Fort"` (16) |
| `DestinationStageNo` |  | 1,471 | 276 | `100` | `952` | `120` (7), `121` (7), `122` (7) |
| `Index[].Index` |  | 5,884 | 1 | `0` | `0` | `0` (5,884) |
| `NextStageName.En` |  | 1,471 | 24 |  |  | `"Lestania"` (800), `"Bloodbane Isle"` (274), `"Mergoda Ruins: Royal Palace Level"` (223) |
| `NextStageName.Jp` |  | 1,471 | 24 |  |  | `"Lestania"` (800), `"Bloodbane Isle"` (274), `"Mergoda Ruins: Royal Palace Level"` (223) |
| `NextStageNo` |  | 1,471 | 31 | `100` | `905` | `100` (800), `110` (274), `418` (223) |
| `Positions[].FlagId` |  | 12,097 | 1 | `0` | `0` | `0` (12,097) |
| `Positions[].Pos.X` |  | 12,097 | 80 | `-280083.0` | `50943.336` | `109.34473` (275), `5.146976` (275), `-2694.0835` (274) |
| `Positions[].Pos.Y` |  | 12,097 | 78 | `170.39017` | `20063.861` | `170.3902` (324), `1500.0` (275), `557.6017` (275) |
| `Positions[].Pos.Z` |  | 12,097 | 80 | `-293054.22` | `166803.11` | `-110.60132` (275), `-465.776` (275), `-50.521694` (274) |
| `Positions[].QuestId` |  | 12,097 | 1 | `0` | `0` | `0` (12,097) |
| `Priority` |  | 1,471 | 1 | `0` | `0` | `0` (1,471) |
| `AdjoinInfoArray[].IndexArray` |  | 1,772 | 1 |  |  | `[]` (1,772) |
| `JumpPositionArray` |  | 9 | 1 |  |  | `[]` (9) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `AdjoinInfo` | 67,623 |
| `AdjoinInfoIndex` | 92,871 |
| `JumpPosition` | 12,828 |
| `StageAdjoinList` | 289 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/marker/st0100_marker/scr/st0100/etc/st0100_adjoin.sal`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | one entry per `marker/st*_marker.arc` |

## Layout differences

8 of the 297 PC files hold version 3, which the PS4 load refuses. The host converts them to version 4 when it stages them (`pc32`); the other 289 are read as they are ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/marker/st0100_marker/scr/st0100/etc/st0100_adjoin.sal` | 6,403 | `marker/st0100_marker/scr/st0100/etc` |
| `nativePC/rom/marker/st0704_marker/scr/st0704/etc/st0704_adjoin.sal` | 1,566 | `marker/st0704_marker/scr/st0704/etc` |
| `marker/st0100_marker.arc:scr\st0100\etc\st0100_adjoin` | 3,408 packed, 6,403 unpacked | `nativePC/rom/marker` |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/marker/st0100_marker/scr/st0100/etc/st0100_adjoin.sal.json`](/client/02030004-v2/marker/st0100_marker/scr/st0100/etc/st0100_adjoin.sal.json).
