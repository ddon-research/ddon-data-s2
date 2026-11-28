---
status: reconstructed
---

# rMotionParam

The per-motion settings that go with a motion list: for each motion its blend frames, whether it continues, and its IK flags *(inferred from the record fields `mInterFrame`, `mIsContinue`, `mIKFlag`, `mIKFlagFSM` and the files' folder `motion`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.motparam` |
| Version | 21 (`u32` at 0x0, the rTbl2 version) |
| DTI id | `0x7f99f211` |
| Base chain | `rMotionParam : rTbl2Base : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rMotionParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1,183 loose files; 1,183 archive entries |
| Load and save code | load: out of line; save: absent (only `cResource::save`) |
| Load | 1,183 of 1,183 files |
| Save | derived 1,183 of 1,183 (an inverted derived save) |
| Status | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cMotionParam` records, read by `rTbl2<cMotionParam>::load` (0x1a9d110) and `loadCore` (0x1a9d220). `rMotionParam::loadData` (0x6a5060) reads per record `mInterFrame`, `mIsContinue`, `mIKFlag` and `mIKFlagFSM`. Every sampled file is 3,336 bytes with 256 records (`u32` at 0x4 in 64 of 64).

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/motion/em010100_at/em010100_at.motparam` (3,336 bytes): 256 records of `cMotionParam` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mInterFrame` | `mIsContinue` | `mIKFlag` | `mIKFlagFSM` |
| --- | --- | --- | --- |
| -1 | false | 4 | 4 |
| -1 | false | 4 | 4 |
| -1 | false | 4 | 4 |
| -1 | false | 4 | 4 |
| -1 | false | 4 | 4 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 120 and 233 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries of the enemies' `.arc`, `Human.arc` and `character_edit_select.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/motion/em010100_at/em010100_at.motparam` | 3,336 | `EM/EM010100/obj/em/em010100/motion/em010100_at` |
| `nativePC/rom/EM/EM011053/obj/pl/pl000000/motion/m0000/m0000_em/m0000_em.motparam` | 3,336 | `EM/EM011053/obj/pl/pl000000/motion/m0000/m0000_em` |
| `Human.arc:obj\pl\pl000000\motion\m0000\m0000_co\m0000_co` | 128 packed, 3,336 unpacked | `nativePC/rom` |
