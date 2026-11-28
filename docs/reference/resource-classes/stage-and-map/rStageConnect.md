---
status: reconstructed
---

# rStageConnect

How the parts of a stage connect: connector points (type, position, part number, map group) and the connections between them, each a start, a goal and a list of indices *(inferred from the members of `rStageConnect::Data` and `Connect`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.scc` |
| Version | `DATA_VERSION` 1 (`u32` at 0x4, after the magic `scc\0`) |
| DTI id | `0x170feb3e` |
| Base chain | `rStageConnect : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rStageConnect.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 46 loose files; 46 archive entries |
| Load and save code | load: out of line; save: absent |
| Load | 46 of 46 files |
| Save | 46 of 46 round-trip through a derived save |
| Status | whole |

## Inner workings

`rStageConnect::load` (0x6be430, a recorded body) reads through an `MtDataReader`:

1. `u32` magic, 0x636373 (`scc\0`), and `u32` version, 1.
2. A `u32` count, then per `Data`: `mType` (`u32`), `mPos` (three floats), `mPartsNo` and `mMapGroup` (`u32`), into `mpConnectorArray` and `mConnectorNum`.
3. A `u32` count, then per `Connect`: `mIndexNum` (`u32`), then a `u32` count and that many `s16` into `mIndex[6]`, into `mpConnectionArray` and `mConnectionNum`. `mStart` and `mGoal` are not read from the file.

The game cannot write these files: the class inherits `cResource::save`.

## Sample values

`nativePC/rom/stage/st0565/st0565/scr/st0565/etc/st0565.scc` (2,160 bytes): 100 records in the extractor's `ConnectionArray` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `Goal` | `Index` | `IndexNum` | `Start` |
| --- | --- | --- | --- |
| 0 | [-1, -1, -1, -1, …] (6) | 6 | 0 |
| 0 | [-1, -1, -1, -1, …] (6) | 6 | 0 |
| 0 | [-1, -1, -1, -1, …] (6) | 6 | 0 |
| 0 | [-1, -1, -1, -1, …] (6) | 6 | 0 |
| 0 | [0, -1, -1, -1, …] (6) | 6 | 1 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rStageInfo](rStageInfo.md) | 4 paths in 4 of 24 sampled files |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `stage/*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0565/st0565/scr/st0565/etc/st0565.scc` | 2,160 | `stage/st0565/st0565/scr/st0565/etc` |
| `nativePC/rom/stage/st0821/st0821/scr/st0821/etc/st0821.scc` | 1,780 | `stage/st0821/st0821/scr/st0821/etc` |
| `stage/st0565/st0565.arc:scr\st0565\etc\st0565` | 184 packed, 2,160 unpacked | `nativePC/rom/stage/st0565` |
