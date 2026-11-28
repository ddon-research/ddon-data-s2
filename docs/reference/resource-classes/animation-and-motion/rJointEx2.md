---
status: reconstructed
---

# rJointEx2

Extra joint rules of a model: joints that follow a reference joint's rotation at a rate, with a twist share, an added rotation and limits per axis *(inferred from the record fields `mRefJntNo`, `mRate`, `mTwistRate`, `mRotAdd`, `mLimitMin`, `mLimitMax` and the files' folder `model`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.jex2` |
| Version | 3 (`u32` at 0x0, the rTbl2 version) |
| DTI id | `0x36c4af0b` |
| Base chain | `rJointEx2 : rTbl2Base : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rJointEx2.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 120 loose files; 120 archive entries |
| Load and save code | load: out of line; save: absent (only `cResource::save`) |
| Load | 120 of 120 files |
| Save | derived 120 of 120 (an inverted derived save) |
| Status | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cJointEx2` records; `rJointEx2::loadCore` (0x68f360) is the plain `rTbl2<cJointEx2>::loadCore`. `rJointEx2::loadData` (0x68f230, a recorded body) reads per record `mJntNo`, `mRefJntNo`, `mAxis`, `mLimitAxis`, `mRate`, `mTwistRate`, `mRotAdd` (three floats), `mLimitMin` and `mLimitMax`.

## Sample values

`nativePC/rom/EM/EM010205/obj/em/em010204/model/em010204.jex2` (264 bytes): 8 records of `cJointEx2` (64 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mJntNo` | `mRefJntNo` | `mAxis` | `mLimitAxis` | `mRate` | `mTwistRate` | `mLimitMin` | `mLimitMax` |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 68 | 16 | 7 | 0 | 0.5 | 0 | 0 | 0 |
| 69 | 20 | 7 | 0 | 0.5 | 0 | 0 | 0 |
| 70 | 8 | 7 | 0 | 0.5 | 0 | 0 | 0 |
| 71 | 12 | 7 | 0 | 0.5 | 0 | 0 | 0 |
| 72 | 17 | 7 | 0 | 0.5 | 0 | 0 | 0 |

1 member the dump does not print and the extractor does not name is left out.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 15 and 34 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries of the enemies' `.arc` and `Human.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010205/obj/em/em010204/model/em010204.jex2` | 264 | `EM/EM010205/obj/em/em010204/model` |
| `nativePC/rom/EM/EM015310/obj/em/em015306/model/em015306.jex2` | 520 | `EM/EM015310/obj/em/em015306/model` |
| `Human.arc:obj\pl\pl000000\model\pl000000` | 40 packed, 136 unpacked | `nativePC/rom` |
