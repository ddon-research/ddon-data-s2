---
status: reconstructed
---

# rFieldAreaAdjoinList

A field area's connections: for each exit, the stage it leads to, the next stage on the way, the positions of the exit and a priority *(inferred from the member names `mDestinationStageNo`, `mNextStageNo`, `mPositions`, `mPriority`)*. One file per field area.

## At a glance

| | |
| --- | --- |
| Extension | `.faa` |
| Version | 2 (`u32` at 0x4, after the magic `FAA\0`) |
| DTI id | `0x4c801568` |
| Base chain | `rFieldAreaAdjoinList : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rFieldAreaAdjoinList.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 5 loose files; 5 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 5 of 5 files |
| Save | 5 of 5 round-trip through its own save |
| Status | whole |

## Inner workings

`rFieldAreaAdjoinList::load` (0x675650, a harness-verified body) reads through an `MtDataReader`:

1. `u32` magic, 0x414146 (`FAA\0`).
2. `u32` version, 2.
3. `mFieldAreaId`, an `s16`.
4. A `u32` count, then per `cAdjoinInfo`: `mDestinationStageNo` and `mNextStageNo` (`s16` each), `mPositions` through `nDDOIO::readMtArray` (a count, then `cVector3` entries holding `mPos`, `mQuestId` and `mFlagId`), and `mPriority` (`u8`).

`rFieldAreaAdjoinList::save` (0x6758a0, a harness-verified body) writes the same fields in the same order.

## Sample values

`nativePC/rom/FieldArea/FieldArea001_marker/etc/FieldArea/FieldArea001_adjoin.faa` (9,227 bytes): 277 records in the extractor's `Array` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `DestinationStageName` | `DestinationStageNo` | `NextStageName` | `NextStageNo` | `Positions` | `Priority` |
| --- | --- | --- | --- | --- | --- |
| {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | 200 | {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | 200 | [1 entries] | 0 |
| {En: "Audience Chamber", Jp: "Audience Chamber"} | 201 | {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | 200 | [1 entries] | 0 |
| {En: "Craft Room", Jp: "Craft Room"} | 202 | {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | 200 | [1 entries] | 0 |
| {En: "Cave Harbor", Jp: "Cave Harbor"} | 203 | {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | 200 | [1 entries] | 0 |
| {En: "House", Jp: "House"} | 300 | {En: "House", Jp: "House"} | 300 | [1 entries] | 0 |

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
