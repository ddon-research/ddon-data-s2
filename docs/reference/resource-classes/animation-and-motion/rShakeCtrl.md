---
status: reconstructed
---

# rShakeCtrl

How a character's or enemy's joints shake when it takes damage: a frame count, cycle and rate, and per joint the shake's rotation, axis and translation and how it passes to a child joint *(inferred from the members `mFrame`, `mCycle`, `mRate`, the record fields `mShakeRot`, `mJntNoChild`, `mChildRate` and the file names `*_damage`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.shake_ctrl` |
| Version | 15 (`u32` at 0x0, the rTbl2 version) |
| DTI id | `0x3b6c453c` |
| Base chain | `rShakeCtrl : rTbl2Base : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rShakeCtrl.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 405 loose files; 405 archive entries |
| Load and save code | load: out of line; save: absent (only `cResource::save`) |
| Load | 405 of 405 files |
| Save | derived 405 of 405 (an inverted derived save) |
| Status | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table with a header of its own. After the version, `rShakeCtrl::loadCore` (0x6bb160, a recorded body) reads `mFrame`, `mCycle` and `mRate`, then the record count and that many `cShakeCtrl` records. `rShakeCtrl::loadData` (0x6bb0c0) reads per record `mJntNo`, `mShakeRot`, `mShakeAxis`, `mShakeTrans`, `mJntNoChild`, `mChildRate`, `mAxis`, `mFlag` and `mIK`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/ik/em010100_damage.shake_ctrl` (56 bytes): 1 record of `cShakeCtrl` (48 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 |
| --- | --- |
| `mJntNo` | 0 |
| `mShakeRot` | 5 |
| `mShakeAxis` | 5 |
| `mShakeTrans` | 5 |
| `mJntNoChild` | -1 |
| `mChildRate` | 1 |
| `mAxis` | 1 |
| `mFlag` | 1 |

The first 8 of 9 members.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 48 and 37 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries of the enemies' `.arc` and `Human.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/ik/em010100_damage.shake_ctrl` | 56 | `EM/EM010100/obj/em/em010100/ik` |
| `nativePC/rom/EM/EM015920/obj/em/em020600/ik/em020600_shake.shake_ctrl` | 236 | `EM/EM015920/obj/em/em020600/ik` |
| `Human.arc:obj\pl\pl000000\ik\human_damage` | 40 packed, 56 unpacked | `nativePC/rom` |
