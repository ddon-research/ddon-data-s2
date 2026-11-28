---
status: reconstructed
---

# rStageAdjoinList

A stage's exits: for each exit, the stage it leads to, the next stage on the way, the exit's position indices and a priority, plus the jump positions with their quests *(inferred from the members of `cAdjoinInfo` and `cJumpPosition`)*. One file per stage, in `marker/st*_marker`.

## At a glance

| | |
| --- | --- |
| Extension | `.sal` |
| Version | 4 (`u32` at 0x4, after the magic `SAL\0`) |
| DTI id | `0x09ec0f2e` |
| Base chain | `rStageAdjoinList : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rStageAdjoinList.h` |

## Status

| | |
| --- | --- |
| In scope | yes: only some files differ, and the host translates them |
| Files | 297 loose files; 297 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 297 of 297 files |
| Save | 297 of 297 round-trip through its own save |
| Status | whole |

## Inner workings

`rStageAdjoinList::load` (0x6f1550) reads through an `MtDataReader`:

1. `u32` magic, 0x4C4153 (`SAL\0`).
2. `u32` version, 4.
3. `mStageNo`, a `u16`.
4. `mAdjoinInfo` through `nDDOIO::readMtArray`: per `cAdjoinInfo`, an index list (`mIndex`, `u16` each), `mDestinationStageNo`, `mNextStageNo` (`u16`) and `mPriority` (`u8`).
5. `mJumpPosition`: a count, then per `cJumpPosition` a position (three floats) and `mQuestId` (`u32`).

`rStageAdjoinList::save` (0x6f1620, a recorded body) writes the same, with version 4.

## Sample values

`nativePC/rom/marker/st0100_marker/scr/st0100/etc/st0100_adjoin.sal` (6,403 bytes): 277 records in the extractor's `AdjoinInfoArray` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `DestinationStageName` | `DestinationStageNo` | `IndexArray` | `NextStageName` | `NextStageNo` | `Priority` |
| --- | --- | --- | --- | --- | --- |
| {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | 200 | [1 entries] | {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | 200 | 0 |
| {En: "Audience Chamber", Jp: "Audience Chamber"} | 201 | [1 entries] | {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | 200 | 0 |
| {En: "Craft Room", Jp: "Craft Room"} | 202 | [1 entries] | {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | 200 | 0 |
| {En: "Cave Harbor", Jp: "Cave Harbor"} | 203 | [1 entries] | {En: "The White Dragon Temple", Jp: "The White Dragon Temple"} | 200 | 0 |
| {En: "House", Jp: "House"} | 300 | [1 entries] | {En: "House", Jp: "House"} | 300 | 0 |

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
