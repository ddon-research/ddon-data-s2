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
| Header | `recompilation/src/DD_ONLINE/prog/rStageAdjoinList.h` |

## Status

| | |
| --- | --- |
| In scope | yes: only some files differ, and the host translates them |
| Files | 297 loose files; 297 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 297 of 297 files |
| Save | 297 of 297 [round-trip](../../glossary.md#round-trip) through its own save |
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
The classes `rStageAdjoinList` holds its data in, from the DWARF layout records: 7 types with 8 fields, 7 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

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

- `nDDOIO::readMtArray` (`rStageAdjoinList/rStageAdjoinList.cpp`)
- `nDDOIO::writeMtArray` (`rStageAdjoinList/rStageAdjoinList.cpp`)
- `~MtTypedArray` (`rStageAdjoinList/rStageAdjoinList.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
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
