---
status: reconstructed
---

# rShotReqInfo2

Where an enemy fires its shots from, three requests per record: each request says whether it is used, carries shot flags, a shot group and index, a target mode, a joint, an offset position and direction, and adds a live-region number, an enchant element, an absolute-position switch and two HP-rate limits *(the purpose is inferred from the member names)*. The one-request table is [rShotReqInfo](rShotReqInfo.md).

## At a glance

| | |
| --- | --- |
| Extension | `.sri2` |
| Version | `u32` at 0x0 = 9 (`getDataVersion()`; `cShotReqInfo2::DATA_VERSION` is a `u16` 9) |
| DTI id | `0x607320f8` |
| Base chain | `rShotReqInfo2 : rTbl2<cShotReqInfo2> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rShotReqInfo2.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 27 loose files; 27 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 27 of 27 files (all-roots run t649; golden t661 the same) |
| Save | own 0; derived 27 of 27 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cShotReqInfo2>::load` (0x1aa6210), the default `loadCore` (0x1aa6320), then `rShotReqInfo2::loadData` (0x6bbc70, a recorded body) per record. A record holds `mData` (0x10), an `nDDOUtility::cArray<cShotReqInfo2::stShotReq2Param, 3>`, and `loadData` loops `MAX_REQ_NUM` (3) times, reading each `stShotReq2Param` with `nDDOIO::readData` at each field's DWARF width, 64 bytes on disk. A record is 192 bytes (`em010155.sri2`: 3 records, 584 bytes; `em015720.sri2`: 20 records, 3,848 bytes). The read order differs from the member order: the shot fields come before `mIsConst` and `mIsLockOnTarget`.

| Order | Field of `stShotReq2Param` | On disk | Offset in the element |
| --- | --- | --- | --- |
| 1 | `mIsUse` | `bool` (1 byte) | 0x0 |
| 2 | `mShotFlag`, `mShotGroup`, `mShotIndex`, `mSetTarget`, `mJointNo` | `u32` each | 0x4 to 0x14 |
| 3 | `mIsConst` | `bool` | 0x2 |
| 4 | `mOffsetPos`, `mOffsetDir` | `MtVector3` (`readV3`, 12 bytes each) | 0x20, 0x30 |
| 5 | `mIsLockOnTarget` | `bool` | 0x1 |
| 6 | `mLiveRegionNo` | `u32` | 0x40 |
| 7 | `mEnchantElementType` | `s32` | 0x44 |
| 8 | `mUseAbsolutePos` | `bool` | 0x48 |
| 9 | `mHpRateLimit1`, `mHpRateLimit2` | `f32` | 0x4c, 0x50 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010155/obj/em/em010155/params/em010155.sri2` (584 bytes): 3 records of `cShotReqInfo2` (304 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

Every member (1) is a type the dump does not print, and no extractor JSON names them: no value to show.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 27 entries in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010155/obj/em/em010155/params/em010155.sri2` | 584 | `EM/EM010155/obj/em/em010155/params` |
| `nativePC/rom/EM/EM015720/obj/em/em015720/params/em015720.sri2` | 3,848 | `EM/EM015720/obj/em/em015720/params` |
| `EM/EM010155.arc:obj\em\em010155\params\em010155` | 48 packed, 584 unpacked | `EM` |
