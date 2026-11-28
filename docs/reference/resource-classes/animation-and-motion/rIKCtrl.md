---
status: reconstructed
---

# rIKCtrl

The inverse-kinematics setup of a character or enemy: which IK constraint drives each arm and leg, the full-body IK to use, and each limb's IK type *(from the members `mCnsIKResPath_RArm` to `_LLeg`, `mFullbodyIKResPath` and `mRArmType` to `mLLegType`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ikctrl` |
| Version | 2 (`u32` at 0x0, the rTbl2 version) |
| DTI id | `0x1d44d227` |
| Base chain | `rIKCtrl : rTbl2Base : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rIKCtrl.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 260 loose files; 260 archive entries |
| Load and save code | load: out of line; save: absent (only `cResource::save`) |
| Load | 260 of 260 files |
| Save | derived 260 of 260 (an inverted derived save) |
| Status | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table with a header of its own. After the version, `rIKCtrl::loadCore` (0x67f7d0, a recorded body) reads:

1. Four `cResPath<rCnsIK>`, `mCnsIKResPath_RArm`, `_LArm`, `_RLeg`, `_LLeg`: each a DTI id and a path.
2. `mFullbodyIKResPath`, a `cResPath<rFullbodyIKHuman2>`.
3. `mRArmType`, `mLArmType`, `mRLegType`, `mLLegType`.
4. The record count; it allocates that many `cIKCtrl` and reads each with `rIKCtrl::loadData` (0x67f7b0), which reads its one field `mDummy`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/ik/em010100.ikctrl` (64 bytes): 0 records of `cIKCtrl` (16 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

The file holds no record.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| names | [rCnsIK](rCnsIK.md) | four `cResPath<rCnsIK>` members (the first at 0x80); 70 DTI ids in 23 of 24 sampled files |
| names | [rFullbodyIKHuman2](rFullbodyIKHuman2.md) | member `mFullbodyIKResPath` at 0xa0 |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 28 and 20 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries of the enemies' `.arc` and `Human.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/ik/em010100.ikctrl` | 64 | `EM/EM010100/obj/em/em010100/ik` |
| `nativePC/rom/EM/EM015814/obj/em/em015800/ik/em015800.ikctrl` | 64 | `EM/EM015814/obj/em/em015800/ik` |
| `Human.arc:obj\pl\pl000000\ik\human_no_fbik` | 48 packed, 64 unpacked | `nativePC/rom` |
