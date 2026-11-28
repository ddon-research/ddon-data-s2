---
status: reconstructed
---

# rParentRegionStatusParam

The large body parts ("parent regions") of an enemy or human: per region, its category, whether it regenerates, its HP, its shrink, blow, down and shake gauges with their speeds and reset timers, a rage threshold, whether damage passes to the main body, a break reaction, and a nested table of the joints that lock on and off when it breaks *(the purpose is inferred from the member names)*. The finer hit regions are [rChildRegionStatusParam](rChildRegionStatusParam.md)'s.

## At a glance

| | |
| --- | --- |
| Extension | `.prs` |
| Version | `u32` at 0x0 = 65 (`getDataVersion()`) |
| DTI id | `0x25f75acf` |
| Base chain | `rParentRegionStatusParam : rTbl2<cParentRegionStatusParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rRegionStatusParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 374 loose files; 374 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 374 of 374 files (all-roots run t649) |
| Save | own 0; derived 374 of 374 round trips (a written derived save) |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cParentRegionStatusParam>::load` (0x1aafad0), the default `loadCore` (0x1aafbe0, a proven instance), then `rParentRegionStatusParam::loadData` (0x6e3530, a recorded body) per record, which reads each field with `nDDOIO::readData` at its DWARF width. Of 64 sampled files, 40 hold one record and 8 hold two.

| Order | Field | Type | Offset in `cParentRegionStatusParam` |
| --- | --- | --- | --- |
| 1 | `mNo` | `u32` | 0x8 |
| 2 | `mRegionCategory` | `u32` | 0xc |
| 3 | `mIsReGenerate` | `bool` | 0x10 |
| 4 | `mRegenerateProprirty` | `u32` | 0x14 |
| 5 | `mHPForEdit[5]` | `u32` each | 0x68 |
| 6 | `mShPMax`, `mShPSpeed`, `mShPResetTimerMax` | `f32` | 0x20 to 0x28 |
| 7 | `mBlPMax`, `mBlPSpeed`, `mBlResetTimerMax` | `f32` | 0x2c to 0x34 |
| 8 | `mDownPMax`, `mDownPSpeed`, `mDownPResetTimerMax` | `f32` | 0x38 to 0x40 |
| 9 | `mShakePMax`, `mShakePSpeed`, `mShakeResetTimerMax` | `f32` | 0x44 to 0x4c |
| 10 | `mRageShrinkMax` | `f32` | 0x50 |
| 11 | `mIsDamageToMain` | `bool` | 0x54 |
| 12 | `mBreakReactionNo` | `u32` | 0x58 |
| 13 | `mpBreakInfo->loadRoot(in)` | a nested rTbl2 | 0x60 (pointer) |

That is 90 bytes of fields, then the nested table. The HP is stored as five base-10,000 digit groups: after reading them, `loadData` sets `mHpMax` (`HP_DATATYPE`, 0x18) from `getHpMaxFromHpEdit()`, which sums `mHPForEdit[DIGIT_ZERO]` + `[DIGIT_MAN]` x 10^4 + `[DIGIT_OKU]` x 10^8 + `[DIGIT_THOU]` x 10^12 + `[DIGIT_KEI]` x 10^16. `mRegenerateProprirty` is DWARF's spelling.

**The nested break info.** The record's constructor allocates `mpBreakInfo = new (16u) rRegionBreakInfo()`, an `rTbl2<cRegionBreakInfo>` (extension `erb`, version 2) that has no root files of its own. Its `loadRoot` reads its own `u32` version and count from the same stream, then `rRegionBreakInfo::loadData` (0x6b99f0) reads 12 bytes per record: `mLockOffJointID`, `mLockOnJointID` and `mSoundJointNo` (`s32` each; offsets 0xc, 0x8, 0x10, so the first two are read in reverse member order). `loadData` returns that `loadRoot`'s result. With an empty break table a record is 98 bytes: `em010100.prs` is 8 + 98 = 106 bytes, and `em015710.prs` (792 bytes) fits 8 such records.

No `save` of its own; the reconstruction writes a derived save for this class, nested table included.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.prs` (106 bytes): 1 record of `cParentRegionStatusParam` (128 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 |
| --- | --- |
| `mNo` | 0 |
| `mRegionCategory` | 0 |
| `mIsReGenerate` | false |
| `mRegenerateProprirty` | 25 |
| `mHpMax` | 180 |
| `mShPMax` | 10 |
| `mShPSpeed` | 2 |
| `mShPResetTimerMax` | 30 |

The first 8 of 21 members. 1 member the dump does not print and the extractor does not name is left out. ddon-extractor's JSON agrees on all 18 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 374 entries in ARCC tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 37 hits in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 186 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.prs` | 106 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM015710/obj/em/em015710/params/em015710.prs` | 792 | `EM/EM015710/obj/em/em015710/params` |
| `Human.arc:obj\pl\pl000000\param\region\HumanParentRegionParam` | 88 packed, 400 unpacked | rom root |
