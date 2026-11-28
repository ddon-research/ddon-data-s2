---
status: reconstructed
---

# rDungeonMarker

A dungeon [stage](../../glossary.md#stage)'s warp points: for each group of positions, the stage and group it leads to *([inferred](../../glossary.md#inferred) from the member names `mWarpStageNo`, `mTargetStageNo`, `mTargetGroupNo`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.dmi` |
| Version | 1 (`u32` at 0x4, after the magic `DMI\0`) |
| [DTI](../../glossary.md#dti) id | `0x25169b11` |
| [Base chain](../../glossary.md#base-chain) | `rDungeonMarker : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rDungeonMarker.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 2 loose files; 2 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 2 of 2 files |
| Save | 2 of 2 [round-trip](../../glossary.md#round-trip) through its own save |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rDungeonMarker::load` (0x65ba80) reads through an `MtDataReader`:

1. `u32` magic, 0x494D44 (`DMI\0`).
2. `u32` version, 1.
3. `mWarpStageNo`, a `u16`.
4. `mWarpInfoList` through `nDDOIO::readMtArray`: a count, then `cWarpInfo` entries, each with an index list (`mPosIndex`), `mGroupNo` (`s16`), `mTargetStageNo` (`u16`) and `mTargetGroupNo` (`s16`).
5. `mPositionList`: a count, then one `cPosition` per entry, three floats (`mPos`).

`rDungeonMarker::save` (0x65bb50, a [recorded body](../../glossary.md#recorded-body)) writes the same: the warp list through `nDDOIO::writeMtArray`, and the positions as one `writeV3` each.

## Sample values

`nativePC/rom/marker/st0830_marker/scr/st0830/etc/st0830_dungeon.dmi` (64 bytes): 2 records in the extractor's `PositionList` list. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `Pos` |
| --- |
| {X: 2572, Y: 800, Z: -606} |
| {X: 3453, Y: 51, Z: -13503} |

## Data model

Dungeon markers describe the warps inside a dungeon stage: each warp starts in a layout group, uses some marker positions and leads to a stage and group. The names show this much; the evidence stops there.

<!-- data-model:generated begin -->
The classes `rDungeonMarker` holds its data in, from the DWARF layout records: 7 types with 6 fields, 7 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rDungeonMarker.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rDungeonMarker::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rDungeonMarker::cPosition` | One marker position. | `MtObject` | 1 |
| `rDungeonMarker::cPosition::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rDungeonMarker::cWarpInfo` | A warp out of a dungeon group: the positions it uses and the stage and group it leads to. | `MtObject` | 4 |
| `rDungeonMarker::cWarpInfo::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rDungeonMarker::cWarpInfo::cIndex` | An index into `mPositionList`. | `MtObject` | 1 |
| `rDungeonMarker::cWarpInfo::cIndex::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rDungeonMarker`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mWarpInfoList` | `rDungeonMarker::WarpInfoArray` | 32 | The warps *(inferred: the name)*. |
| 0x90 | `mPositionList` | `rDungeonMarker::PositionArray` | 32 | The marker positions the warps index. |
| 0xb0 | `mWarpStageNo` | `u16` |  | The dungeon stage the file is for *(inferred: the name)*. |

### Nested types

#### `rDungeonMarker::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rDungeonMarker::cPosition`

A class of 32 bytes (0x20); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mPos` | `MtVector3` | 16 | The position, in world units. |

#### `rDungeonMarker::cPosition::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rDungeonMarker::cWarpInfo`

A class of 48 bytes (0x30); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mPosIndex` | `rDungeonMarker::cWarpInfo::IndexArray` | 32 | The positions this warp uses, indices into `mPositionList`. |
| 0x28 | `mGroupNo` | `s16` |  | The layout group the warp starts in *(inferred: the name)*. |
| 0x2a | `mTargetStageNo` | `u16` |  | The stage it leads to. |
| 0x2c | `mTargetGroupNo` | `s16` |  | The group it leads to *(inferred: the name)*. |

#### `rDungeonMarker::cWarpInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rDungeonMarker::cWarpInfo::cIndex`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mIndex` | `u8` |  | The index, a `u8`. |

#### `rDungeonMarker::cWarpInfo::cIndex::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `nDDOIO::readMtArray` (`rDungeonMarker/rDungeonMarker.cpp`)
- `nDDOIO::writeMtArray` (`rDungeonMarker/rDungeonMarker.cpp`)
- `~MtTypedArray` (`rDungeonMarker/rDungeonMarker.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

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
