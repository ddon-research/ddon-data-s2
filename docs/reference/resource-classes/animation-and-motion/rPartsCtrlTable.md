---
status: reconstructed
---

# rPartsCtrlTable

Which model parts an enemy shows in each state: per parts key, 16 display values *(inferred from the record fields `mPartsKeyNo`, `mPartsDisp[16]` and the files' folder `params`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ptc` |
| Version | 256 (`u32` at 0x0, the rTbl2 version) |
| DTI id | `0x5362a636` |
| Base chain | `rPartsCtrlTable : rTbl2Base : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rPartsCtrlTable.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 85 archive entries |
| Load and save code | load: out of line; save: absent (only `cResource::save`) |
| Load | 1 of 1 loose files; the harness loads 85 as archive entries |
| Save | derived 1 of 1 (an inverted derived save) |
| Status | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cPartsCtrlTable` records, read by `rTbl2<cPartsCtrlTable>::load` (0x1aab050) and `loadCore` (0x1aab160). `rPartsCtrlTable::loadData` (0x6c9570) reads per record `mPartsKeyNo` (`s32`), then `mPartsDisp[0]` to `[15]` (`u32` each).

## Sample values

`nativePC/rom/EM/EM010300/obj/em/em010300/params/em010300.ptc` (76 bytes): 1 record of `cPartsCtrlTable` (80 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 |
| --- | --- |
| `mPartsKeyNo` | 0 |
| `mPartsDisp` † | [4095, 0, 64, 0, …] (16) |

† ddon-extractor's value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 1 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 10 and 97 DTI ids |
| held by | [rArchive](../../formats/archive.md) | 85 entries of the enemies' `.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010300/obj/em/em010300/params/em010300.ptc` | 76 | `EM/EM010300/obj/em/em010300/params` |
| `EM/EM010210.arc:obj\em\em010210\params\em010210` | 32 packed, 144 unpacked | `nativePC/rom/EM` |
