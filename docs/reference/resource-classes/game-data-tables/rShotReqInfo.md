---
status: reconstructed
---

# rShotReqInfo

Where an enemy fires its shots from: each record picks a shot by group and index, a target mode, a joint to fire from, an offset position and direction, and whether the offset is constant and the shot locks on *(the purpose is inferred from the member names)*. [rShotReqInfo2](rShotReqInfo2.md) holds three requests per record.

## At a glance

| | |
| --- | --- |
| Extension | `.sri` |
| Version | `u32` at 0x0 = 9 (`getDataVersion()`; `cShotReqInfo::DATA_VERSION` is a `u16` 9) |
| DTI id | `0x26c9e638` |
| Base chain | `rShotReqInfo : rTbl2<cShotReqInfo> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rShotReqInfo.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 138 loose files; 138 archive entries, each with a loose twin |
| Load and save code | load: out-of-line, every load body proven; save: absent |
| Load | 138 of 138 files (all-roots run t649) |
| Save | own 0; derived 138 of 138 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cShotReqInfo>::load` (0x1ab14a0), the default `loadCore` (0x1ab15b0), then `rShotReqInfo::loadData` (0x6e7ab0) per record, which reads each field with `nDDOIO::readData` at its DWARF width in member order, 42 bytes on disk with no padding (`em010103.sri`: 26 records, 1,100 bytes; `em015830.sri`: 3 records, 134 bytes):

| Field | Type | Offset in `cShotReqInfo` |
| --- | --- | --- |
| `mShotGroup` | `u32` | 0x8 |
| `mShotIndex` | `u32` | 0xc |
| `mSetTarget` | `u32` | 0x10 |
| `mJointNo` | `u32` | 0x14 |
| `mIsConst` | `bool` (1 byte) | 0x18 |
| `mOffsetPos` | `MtVector3` (`readV3`, 12 bytes) | 0x20 |
| `mOffsetDir` | `MtVector3` | 0x30 |
| `mIsLockOnTarget` | `bool` | 0x40 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010103/obj/em/em010103/params/em010103.sri` (1,100 bytes): 26 records of `cShotReqInfo` (80 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mShotGroup` | `mShotIndex` | `mSetTarget` | `mJointNo` | `mIsConst` | `mOffsetPos` † | `mOffsetDir` † | `mIsLockOnTarget` |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 255 | false | {X: 0, Y: 0, Z: 0} | {X: 0, Y: 0, Z: 0} | false |
| 0 | 0 | 0 | 255 | false | {X: 0, Y: 0, Z: 0} | {X: 0, Y: 0, Z: 0} | false |
| 0 | 0 | 0 | 255 | false | {X: 0, Y: 0, Z: 0} | {X: 0, Y: 0, Z: 0} | false |
| 0 | 0 | 0 | 255 | false | {X: 0, Y: 0, Z: 0} | {X: 0, Y: 0, Z: 0} | false |
| 0 | 0 | 0 | 255 | false | {X: 0, Y: 0, Z: 0} | {X: 0, Y: 0, Z: 0} | false |

† ddon-extractor's value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 156 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 138 entries in ARCC tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 17 hits in 9 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 76 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010103/obj/em/em010103/params/em010103.sri` | 1,100 | `EM/EM010103/obj/em/em010103/params` |
| `nativePC/rom/EM/EM015830/obj/em/em015830/params/em015830.sri` | 134 | `EM/EM015830/obj/em/em015830/params` |
| `EM/EM010103.arc:obj\em\em010103\params\em010103` | 48 packed, 1,100 unpacked | `EM` |
