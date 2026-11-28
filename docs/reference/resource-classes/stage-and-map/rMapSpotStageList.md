---
status: reconstructed
---

# rMapSpotStageList

The list of stage numbers that have map-spot data ([rMapSpotData](rMapSpotData.md)) *(inferred from the name and its one member, `mStageNo`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.msl` |
| Version | `DATA_VERSION` 0 (`u32` at 0x4, after the magic `msl\0`) |
| DTI id | `0x531bbe21` |
| Base chain | `rMapSpotStageList : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rMapSpotStageList.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 1 archive entry |
| Load and save code | load: out of line; save: absent |
| Load | 1 of 1 files |
| Save | 1 of 1 round-trips through a derived save |
| Status | whole |

## Inner workings

`rMapSpotStageList::load` (0x6a4a50, a recorded body) reads through an `MtDataReader`:

1. `u32` magic, 0x6c736d (`msl\0`).
2. `u32` version, 0.
3. A `u32` count, then that many `Data` records, each by `Data::load`: one `s32` `mStageNo`.

The game cannot write the file: the class inherits `cResource::save`.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `ui/gui_cmn.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/scr/msd/mapSpotStageList.msl` | 64 | `ui/gui_cmn/scr/msd` |
| `ui/gui_cmn.arc:scr\msd\mapSpotStageList` | 56 packed, 64 unpacked | `nativePC/rom/ui` |
