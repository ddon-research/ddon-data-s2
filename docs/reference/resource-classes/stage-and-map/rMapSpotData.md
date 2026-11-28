---
status: reconstructed
---

# rMapSpotData

The spots a stage's map screen labels: each a position with a message id, a floor and a group, and whether the floor is checked *(inferred from the members of `rMapSpotData::Data`)*. One file per stage, in `scr/msd`.

## At a glance

| | |
| --- | --- |
| Extension | `.msd` |
| Version | `DATA_VERSION` 0 (`u32` at 0x4, after the magic `msd\0`) |
| DTI id | `0x71b58247` |
| Base chain | `rMapSpotData : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rMapSpotData.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 13 loose files; 13 archive entries |
| Load and save code | load: out of line; save: absent |
| Load | 13 of 13 files |
| Save | 13 of 13 round-trip through a derived save |
| Status | whole |

## Inner workings

`rMapSpotData::load` (0x6a4180, a recorded body) reads through an `MtDataReader`:

1. `u32` magic, 0x64736d (`msd\0`).
2. `u32` version, `DATA_VERSION`, 0.
3. A `u32` count, then that many `Data` records, each by `Data::load`, into `mpArray` and `mArrayNum`: `mPos`, `mMessId`, `mFloorNo`, `mGroupNo`, `mFloorCheck`. `DISABLE_NO`, -9999, marks an unused floor or group *(inferred from the name)*.

The game cannot write these files: the class inherits `cResource::save`.

## Sample values

`nativePC/rom/scr/msd/st0200/scr/msd/st0200.msd` (212 bytes): 8 records of `rMapSpotData::Data` (48 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mPos` † | `mMessId` | `mFloorNo` | `mGroupNo` | `mFloorCheck` |
| --- | --- | --- | --- | --- |
| {X: -6300, Y: 12398.2, Z: -4600} | 534 | -9999 | -9999 | false |
| {X: 1500, Y: 12398.2, Z: 5000} | 535 | -9999 | -9999 | false |
| {X: 1500, Y: 12398.2, Z: -7000} | 536 | -9999 | -9999 | false |
| {X: 2550, Y: 12398.2, Z: 3} | 537 | -9999 | -9999 | false |
| {X: -120, Y: 12398.2, Z: -13900} | 538 | -9999 | -9999 | false |

† ddon-extractor's value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 32 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | one entry per `scr/msd/st*.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/scr/msd/st0200/scr/msd/st0200.msd` | 212 | `scr/msd/st0200/scr/msd` |
| `nativePC/rom/scr/msd/st0412/scr/msd/st0412.msd` | 37 | `scr/msd/st0412/scr/msd` |
| `scr/msd/st0200.arc:scr\msd\st0200` | 120 packed, 212 unpacked | `nativePC/rom/scr/msd` |
