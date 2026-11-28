---
status: reconstructed
---

# rJointInfo

Per-joint information of a character, enemy or object: a joint number, attributes, a radius, an offset position and an id *(inferred from the record fields `mJntNo`, `mAttr`, `mRadius`, `mOfsPos`, `mJointInfoID` and the files' folder `params`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.jnt_info` |
| Version | 259 (`u32` at 0x0, the rTbl2 version) |
| DTI id | `0x46c399c4` |
| Base chain | `rJointInfo : rTbl2Base : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rJointInfo.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 326 loose files; 326 archive entries |
| Load and save code | load: out of line; save: absent (only `cResource::save`) |
| Load | 326 of 326 files |
| Save | derived 326 of 326 (an inverted derived save) |
| Status | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cJointInfo` records, read by `rTbl2<cJointInfo>::load` (0x1a96c90) and `loadCore` (0x1a96da0). `rJointInfo::loadData` (0x68f9a0) reads per record `mJntNo` and `mAttr` (`u16`), `mRadius` (`f32`), `mOfsPos` (three floats) and `mJointInfoID`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100_jnt.jnt_info` (52 bytes): 2 records of `cJointInfo` (48 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| `mJntNo` | `mAttr` | `mRadius` | `mOfsPos` † | `mJointInfoID` |
| --- | --- | --- | --- | --- |
| 2 | 1 | 40 | {X: 0, Y: 0, Z: 0} | 0 |
| 4 | 3 | 30 | {X: 0, Y: 0, Z: 0} | 1 |

† ddon-extractor's value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 8 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rOmParam](../game-data-tables/rOmParam.md) | 4 DTI ids in 2 of 2 `.omp` |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 34 and 139 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries of the enemies' `.arc` and `Human.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100_jnt.jnt_info` | 52 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM018200/obj/em/em018200/params/em018200_jnt.jnt_info` | 30 | `EM/EM018200/obj/em/em018200/params` |
| `Human.arc:obj\pl\pl000000\param\etc\pl` | 24 packed, 30 unpacked | `nativePC/rom` |
