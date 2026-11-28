---
status: reconstructed
---

# rHeadCtrl

How a character or enemy turns its head toward a target: the base joint's turn speed and limits, a safe range, and per joint its share of the yaw and pitch and their limits *(inferred from the members `mBaseAngleSpeed`, `mBasePitchLimit`, `mSafeRange` and the record fields `mAngleBlend`, `mPitchLimit`, and the files' folder `ik`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.head_ctrl` |
| Version | 1 (`u32` at 0x0, the rTbl2 version) |
| DTI id | `0x481bb632` |
| Base chain | `rHeadCtrl : rTbl2Base : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rHeadCtrl.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 266 loose files; 266 archive entries |
| Load and save code | load: out of line; save: absent (only `cResource::save`) |
| Load | 266 of 266 files |
| Save | derived 266 of 266 (an inverted derived save) |
| Status | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table with a header of its own. After the version, `rHeadCtrl::loadCore` (0x67e0f0, a harness-verified approximate body) reads the class's fields, then the records:

1. `mBaseJntNo` (`s32`), `mBaseAngleSpeed`, `mBaseAngleLimit` (x, y), `mPitchSpeed`, `mBasePitchLimit` (x, y), `mSafeRange` (x, y), all `f32`.
2. `mMotionSync`, `mSeqPage`, `mSeqNo` (`u32`).
3. `rTbl2<cHeadCtrl>::loadCore`: the record count and the `cHeadCtrl` records.

`rHeadCtrl::loadData` (0x67e030) reads per record `mJntNo` (`s32`), `mAngleBlend`, `mAngleLimit` (x, y), `mLocal`, `mLocalAxis` (`u32`), `mPitchBlend` and `mPitchLimit` (x, y).

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/ik/em010100.head_ctrl` (122 bytes): 2 records of `cHeadCtrl` (48 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| `mJntNo` | `mAngleBlend` | `mLocal` | `mLocalAxis` | `mPitchBlend` |
| --- | --- | --- | --- | --- |
| 4 | 0 | false | 1 | 1 |
| 2 | 0 | false | 1 | 0 |

2 members the dump does not print and the extractor does not name are left out.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 28 and 23 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries of the enemies' `.arc` and `Human.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/ik/em010100.head_ctrl` | 122 | `EM/EM010100/obj/em/em010100/ik` |
| `nativePC/rom/EM/EM010601/obj/em/em010600/ik/em010600.head_ctrl` | 155 | `EM/EM010601/obj/em/em010600/ik` |
| `Human.arc:obj\pl\pl000000\ik\human` | 96 packed, 188 unpacked | `nativePC/rom` |
