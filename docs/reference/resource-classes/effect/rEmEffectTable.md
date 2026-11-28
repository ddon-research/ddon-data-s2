---
status: reconstructed
---

# rEmEffectTable

The effects attached to an enemy: per entry which effect index and element of its effect provider to play, on which bone and offset, when it syncs and ends, and whether it plays on death *(inferred from the record fields `mEffectIndexNo`, `mEffectElementNo`, `mBoneNo`, `mOffsetPos`, `mEffectSyncBitNo`, `mEffectEndType`, `mDieNoCall` and the files' folder `obj/em/.../params`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.eef` |
| Version | `cEmEffectTable::DATA_VERSION` 258 (`u16` at 0x4, after the `rTable` magic `TBL\0`) |
| DTI id | `0x24a96715` |
| Base chain | `rEmEffectTable : rTable : cResource : MtObject` |
| Category | [Effect](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rEmEffectTable.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 141 loose files; 141 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 141 of 141 files |
| Save | own 141 of 141 |
| Status | whole |

## Inner workings

An `rTable` table, not an rTbl2 one. `rEmEffectTable::load` (0x1a86ae0) opens an `MtDataReader` and calls `loadData(MtDataReader&)` (0x1a86c80, a recorded body):

1. `u32` magic, which must equal `rTable::mMagic`, and `u16` version, which must equal `cEmEffectTable::DATA_VERSION`; then a `u16` that is skipped.
2. `u32` record count; per record a new `cEmEffectTable`, read by `loadData(in, pData)` (0x666db0) and added to `mArray`.

Each record holds `mIdx`, `mEffectSyncBitNo`, `mEffectResNo` (`u32`), `mEffectEndType`, `mEffectIndexNo`, `mEffectElementNo` (`s32`), `mBoneNo` (`u32`), `mOffsetPos` (three floats) and `mDieNoCall` (one byte).

`rEmEffectTable::save` (0x1a86b50, a recorded body) opens an `MtDataWriter` and calls `saveData`; the per-record `saveData` (0x666e80, an approximate body) writes the fields in the same order.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 17 and 105 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries of the enemies' `.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010105/obj/em/em010105/params/em010105.eef` | 53 | `EM/EM010105/obj/em/em010105/params` |
| `nativePC/rom/EM/EM015017/obj/em/em015017/params/em015017.eef` | 12 | `EM/EM015017/obj/em/em015017/params` |
| `EM/EM010105.arc:obj\em\em010105\params\em010105` | 32 packed, 53 unpacked | `nativePC/rom/EM` |
