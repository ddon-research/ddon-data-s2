---
status: reconstructed
---

# rStageList

The list of every stage in the game: per stage its number, type, recommended level, name message and a version *(inferred from the members of `rStageList::Info`)*. One file, `base/scr/stage_list.slt`.

## At a glance

| | |
| --- | --- |
| Extension | `.slt` |
| Version | `DATA_VERSION` 34 (at 0x4, after the magic `slt\0`) |
| DTI id | `0x21502841` |
| Base chain | `rStageList : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rStageList.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 1 archive entry |
| Load and save code | load: out of line; save: out of line |
| Load | 1 of 1 file |
| Save | 1 of 1 round-trips through its own save |
| Status | whole |

## Inner workings

`rStageList::load` (0x6c2940, a recorded body) reads through an `MtDataReader`:

1. `u32` magic, 0x746c73 (`slt\0`), and `u32` version, 34.
2. A `u32` count, then that many `Info` records by `Info::load`, into `mpArrayInfo` and `mArrayInfoNum`. An `Info` holds `mStageNo`, `mType` (`u32`), `mRecommendLevel` (`u8`), `mMessageId` and `mVersion` (`u32`).

`rStageList::save` (0x6c2b40, a recorded body) writes the same. `getInfo` and `getNum` give the records to the game.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | `base.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/base/scr/stage_list.slt` | 6,319 | `base/scr` |
| `base.arc:scr\stage_list` | 1,848 packed, 6,319 unpacked | `nativePC/rom` |
