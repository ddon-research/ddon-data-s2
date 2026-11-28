---
status: reconstructed
---

# rMotionFilter

The player model's one motion filter table: per entry a minimum, middle and maximum value *(inferred from the record fields `mMin`, `mMiddle`, `mMax` and the file name `motion_filter`; what is filtered is not in the evidence)*.

## At a glance

| | |
| --- | --- |
| Extension | `.mot_filter` |
| Version | 2 (`u32` at 0x0, the rTbl2 version) |
| DTI id | `0x5349c868` |
| Base chain | `rMotionFilter : rTbl2Base : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rMotionFilter.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 1 archive entry |
| Load and save code | load: out of line; save: absent (only `cResource::save`) |
| Load | 1 of 1 files |
| Save | derived 1 of 1 (an inverted derived save) |
| Status | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cMotionFilter` records, read by `rTbl2<cMotionFilter>::load` (0x1a9cc50) and `loadCore` (0x1a9cd60). `rMotionFilter::loadData` (0x6a4dd0) reads per record `mMin`, `mMiddle` and `mMax`.

## Sample values

`nativePC/rom/Human/obj/pl/pl000000/param/etc/motion_filter.mot_filter` (44 bytes): 3 records of `cMotionFilter` (24 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| `mMin` | `mMiddle` | `mMax` |
| --- | --- | --- |
| -1 | 0 | 0.5 |
| -1 | -0.5 | 0.25 |
| -0.25 | 0 | 0.5 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../../formats/archive.md) | an entry of `Human.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/Human/obj/pl/pl000000/param/etc/motion_filter.mot_filter` | 44 | `Human/obj/pl/pl000000/param/etc` |
| `Human.arc:obj\pl\pl000000\param\etc\motion_filter` | 32 packed, 44 unpacked | `nativePC/rom` |
