---
status: reconstructed
---

# rStartPosArea

A table from start positions to area ids for one stage *(inferred from the members `mStartPosNo` and `mAreaId` of `cStartPosArea`)*. The client has one, for stage st0100.

## At a glance

| | |
| --- | --- |
| Extension | `.sta` |
| Version | 0 (`u32` at 0x0, compared by `rTbl2<T>::loadRoot` with `getDataVersion()`) |
| DTI id | `0x55b04125` |
| Base chain | `rStartPosArea : rTbl2<cStartPosArea> : rTbl2Base : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rStartPosArea.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 1 archive entry |
| Load and save code | load: out of line; save: absent |
| Load | 1 of 1 file |
| Save | 1 of 1 round-trips through a derived save |
| Status | whole |

## Inner workings

The [rTbl2](../../formats/rtbl2.md) table loads through `rTbl2<cStartPosArea>::load` (0x1aa9300, rendered) and `loadCore` (0x1aa9410), which call `rStartPosArea::loadData` (0x6c4bd0, rendered) once per record: `mStartPosNo`, then `mAreaId`. The game cannot write the table; the derived save inverts the load.

## Sample values

`nativePC/rom/ui/gui_cmn/scr/st0100/etc/st0100.sta` (800 bytes): 198 records of `cStartPosArea` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mStartPosNo` | `mAreaId` |
| --- | --- |
| 0 | 1 |
| 1 | 1 |
| 2 | 1 |
| 3 | 1 |
| 4 | 1 |

ddon-extractor's JSON agrees on all 396 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | `ui/gui_cmn.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/scr/st0100/etc/st0100.sta` | 800 | `ui/gui_cmn/scr/st0100/etc` |
| `ui/gui_cmn.arc:scr\st0100\etc\st0100` | 424 packed, 800 unpacked | `nativePC/rom/ui` |
