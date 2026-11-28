---
status: reconstructed
---

# rEmSoundTable

The sounds attached to an enemy: per entry which sound resource and number to play, on which bone and offset, how it is requested and attached, and whether it plays on death *(inferred from the record fields `mSoundResNo`, `mSoundNo`, `mBoneNo`, `mOffsetPos`, `mRequestType`, `mAttachFlag`, `mDieIsNoCall` and the files' folder `obj/em/.../params`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.esn` |
| Version | 261 (`u32` at 0x0, the rTbl2 version) |
| DTI id | `0x15ccaa0c` |
| Base chain | `rEmSoundTable : rTbl2Base : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rEmSoundTable.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 126 loose files; 126 archive entries |
| Load and save code | load: out of line; save: absent (only `cResource::save`) |
| Load | 126 of 126 files |
| Save | derived 126 of 126 (an inverted derived save) |
| Status | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cEmSoundTable` records, read by `rTbl2<cEmSoundTable>::load` (0x1a889c0) and `loadCore` (0x1a88ad0). `rEmSoundTable::loadData` (0x669d30) reads per record `mIdx`, `mSoundResNo`, `mSoundNo`, `mAttachFlag`, `mRequestType` (`u32`), `mBoneNo` (`s32`), `mOffsetPos` (three floats) and `mDieIsNoCall`. Its effect counterpart is [rEmEffectTable](../effect/rEmEffectTable.md).

## Sample values

`nativePC/rom/EM/EM010211/obj/em/em010211/params/em010211.esn` (76 bytes): 2 records of `cEmSoundTable` (64 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| `mIdx` | `mDieIsNoCall` | `mSoundResNo` | `mSoundNo` | `mAttachFlag` | `mRequestType` | `mBoneNo` | `mOffsetPos` † |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | true | 0 | 360 | true | 0 | 2 | {X: 0, Y: 0, Z: 0} |
| 2 | false | 0 | 370 | true | 0 | 2 | {X: 0, Y: 0, Z: 0} |

† ddon-extractor's value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 14 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 16 and 103 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries of the enemies' `.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010211/obj/em/em010211/params/em010211.esn` | 76 | `EM/EM010211/obj/em/em010211/params` |
| `nativePC/rom/EM/EM015104/obj/em/em015104/params/em015104.esn` | 314 | `EM/EM015104/obj/em/em015104/params` |
| `EM/EM010211.arc:obj\em\em010211\params\em010211` | 40 packed, 76 unpacked | `nativePC/rom/EM` |
