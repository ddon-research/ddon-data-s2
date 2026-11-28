---
status: reconstructed
---

# rStageMap

The map screen's description of each stage: its number, how many map parts it has, a vertical offset, flags and a list of per-part parameters *(inferred from the members of `cStageMap` it reads)*. One table, `ui/gui_cmn/param/stage_map.smp`.

## At a glance

| | |
| --- | --- |
| Extension | `.smp` |
| Version | 1 (`u32` at 0x0, compared by `rTbl2<T>::loadRoot` with `getDataVersion()`) |
| DTI id | `0x34ce45c5` |
| Base chain | `rStageMap : rTbl2<cStageMap> : rTbl2Base : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rStageMap.h` |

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

The [rTbl2](../../formats/rtbl2.md) table loads through the shared `rTbl2<cStageMap>` machinery: `rTbl2<cStageMap>::load` (0x1aa88a0, rendered) reads the version and the record count, and `loadCore` (0x1aa89b0) calls the class's own `loadData` once per record.

`rStageMap::loadData` (0x6c3740, a recorded body) reads one `cStageMap`:

1. `mStageNo`, `mPartsNum`, `mOffsetY`, `mStageFlag`.
2. A `u32` count, then that many `cStageMap::cParam` records, each by `cParam::load`, added with `addParam`.

The game cannot write the table; the derived save inverts the load.

## Sample values

`nativePC/rom/ui/gui_cmn/param/stage_map.smp` (17,313 bytes): 181 records of `cStageMap` (56 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mStageNo` | `mPartsNum` | `mOffsetY` | `mStageFlag` | `mParamList` † |
| --- | --- | --- | --- | --- |
| 100 | 24 | 0 | 34 | [24 entries] |
| 200 | 1 | 0 | 0 | [1 entries] |
| 201 | 1 | 0 | 128 | [1 entries] |
| 202 | 1 | 0 | 1408 | [1 entries] |
| 203 | 1 | 0 | 0 | [1 entries] |

† ddon-extractor's value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 543 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | `ui/gui_cmn.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/param/stage_map.smp` | 17,313 | `ui/gui_cmn/param` |
| `ui/gui_cmn.arc:param\stage_map` | 2,936 packed, 17,313 unpacked | `nativePC/rom/ui` |
