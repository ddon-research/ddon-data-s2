---
status: partial
---

# rBowActParamList

The bow actions' parameters for one job, as a serialized list; one file per bow job (`job03_bow_param`, `job08_bow_param`) *(inferred from the class and file names; the properties are not examined here)*.

## At a glance

| | |
| --- | --- |
| Extension | `.bap` |
| Version | XFS 15, minor version 20 (`DATA_VERSION = 20`); `u16` at 0x6 is 20 in 2 of 2 files |
| DTI id | `0x5b334013` |
| Base chain | `rBowActParamList : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rBowActParamList.h` |

## Status

!!! warning "Partial"
    Out of the census's scope: the PC files are 32-bit XFS. The host translates them at staging (`xfs::to_ps4`), and then every file loads and round-trips through the class's own save, so the class would be whole.

| | |
| --- | --- |
| In scope | no: a whole-root line in `format-census.txt` (differs: 32-bit XFS) |
| Files | 2 loose; 2 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 2 of 2 |
| Save | own 2 of 2 |
| Status | out of scope (differs: 32-bit XFS); would be whole |

## Inner workings

`rBowActParamList::load` (0x648a00) is an [XFS](../../formats/xfs.md) object load, `deserializeBinary(in, 20, this, MODE_STATE)`, which fills `mParamList` (0x70, `MtArray`) with the parameter objects the file holds; `rBowActParamList::save` (0x648a90) is its mirror, `serializeBinary(out, 20, this, MODE_STATE, &DTI)`.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entries, 2 loaded by the harness |

## Algorithms

The XFS family ([XFS](../../formats/xfs.md)).

## Layout differences

The PC files are 32-bit XFS; the host rewrites them to the PS4's 64-bit layout at staging with `xfs::to_ps4` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/obj/pl/pl000000/param/bowparam/job03_bow_param.bap` | 42,151 | `game_common/obj/pl/pl000000/param/bowparam` |
| `nativePC/rom/game_common/obj/pl/pl000000/param/bowparam/job08_bow_param.bap` | 48,223 | `game_common/obj/pl/pl000000/param/bowparam` |
| `game_common.arc:obj\pl\pl000000\param\bowparam\job03_bow_param` | 4,136 packed, 42,151 unpacked | `.` |
