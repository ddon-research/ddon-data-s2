---
status: reconstructed
---

# rLegCtrl

The foot and hand placement on uneven ground for a character or enemy: how far the legs may adjust, the speeds, the heights and toe and heel offsets of hands and feet, and the leg type *(inferred from the members `mDiffMax`, `mFootHeight`, `mFootToe`, `mHandHeel`, `mLegType` and the files' folder `ik`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.leg_ctrl` |
| Version | 12 (`u32` at 0x0, the rTbl2 version) |
| DTI id | `0x077c9d9a` |
| Base chain | `rLegCtrl : rTbl2Base : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rLegCtrl.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 246 loose files; 246 archive entries |
| Load and save code | load: out of line; save: absent (only `cResource::save`) |
| Load | 246 of 246 files |
| Save | derived 246 of 246 (an inverted derived save) |
| Status | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table with a header of its own. After the version, `rLegCtrl::loadCore` (0x69d070, a recorded body) reads, in order: `mDisablePS3`, `mDiffMax`, `mDiffMin`, `mCOGMin`, `mDiffSpeed`, `mPitchSpeed`, `mFootDiffSpeed`, `mResetDiffSpeed`, `mResetFootDiffSpeed`, `mHandBlend`, `mHandHeight`, `mHandToe`, `mHandHeel`, `mFootBlend`, `mFootHeight`, `mFootToe`, `mFootHeel`, `mCheckHeight`, `mCheckHeightHand`, `mLegType` and `mFlag`; then the record count, and that many `cLegCtrl` records, each read by `rLegCtrl::loadData` (0x69d050) as its one field `mValue`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/ik/em010100.leg_ctrl` (89 bytes): 0 records of `cLegCtrl` (16 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

The file holds no record.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 26 and 17 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries of the enemies' `.arc` and `Human.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/ik/em010100.leg_ctrl` | 89 | `EM/EM010100/obj/em/em010100/ik` |
| `nativePC/rom/EM/EM015820/obj/em/em015800/ik/em015800.leg_ctrl` | 89 | `EM/EM015820/obj/em/em015800/ik` |
| `Human.arc:obj\pl\pl000000\ik\human` | 56 packed, 89 unpacked | `nativePC/rom` |
