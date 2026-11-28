---
status: reconstructed
---

# rAIPawnEmParam

How pawns treat one enemy: per enemy status, its weak and disabled attack groups, where to aim, which core region is active and the priority to add; one file per enemy, in its `params` folder *(inferred from the members and the folders)*.

## At a glance

| | |
| --- | --- |
| Extension | `.pep` |
| Version | 15: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 15 in 64 of 64 sampled files |
| DTI id | `0x7eec78aa` |
| Base chain | `rAIPawnEmParam : rTbl2<cAIPawnEmNode> : rTbl2Base : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rAIPawnEmParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 357 loose; 357 archive entries, each with a loose twin |
| Load and save code | load: out-of-line (`loadCore`, `loadData`, `rTbl2<T>::load`; `loadRoot` inlined); save: absent |
| Load | 357 of 357 |
| Save | own 0; derived 357 of 357 |
| Status | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table with a header of its own. After the version, `loadCore` (0x63fec0) reads `mDistance` (0x7c, `f32`), `mRangeSize` (0x80, `f32`) and `mRootPoint` (0x84, `u32`), then calls the default `rTbl2<T>::loadCore` for the count and the records. `loadData` (0x63fd70) reads each `cAIPawnEmNode`:

| Order | Member | Offset | Read |
| --- | --- | --- | --- |
| 1 | `mEmStatusNo` | 0x8 | `u32` |
| 2 | `mWeakAttrFlag` | 0xc | word count, then the words |
| 3 | `mDisableAttrFlag` | 0x1c | word count, then the words |
| 4 | `mTargetPosFlag` | 0x2c | word count, then the words |
| 5 | `mActiveCoreRegionNo`, `mAddPrio` | 0x34, 0x38 | `s32` each |
| 6 | `mAIPawnEmParamFlag` | 0x3c | word count, then the words |
| 7 | `mFlgDefaultAttr`, `mAttackNoInterval` | 0x40, 0x41 | one byte each |
| 8 | `mLayer`, `mActiveMaskEffectResionNo`, `mEmSpStatus` | 0x44 to 0x4c | `s32` each |

The class has no `save`; the round trip uses the reconstruction's derived save.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.pep` (364 bytes): 4 records of `cAIPawnEmNode` (80 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 | Record 1 | Record 2 | Record 3 |
| --- | --- | --- | --- | --- |
| `mEmStatusNo` | 1 | 1 | 1 | 1 |
| `mWeakAttrFlag` † | [96, 0, 0, 0] | [0, 0, 0, 0] | [64, 0, 0, 0] | [8, 0, 0, 0] |
| `mDisableAttrFlag` † | [0, 0, 0, 0] | [0, 0, 0, 0] | [0, 0, 0, 0] | [0, 0, 0, 0] |
| `mTargetPosFlag` † | [2, 0] | [2, 0] | [0, 0] | [0, 0] |
| `mActiveCoreRegionNo` | -1 | -1 | -1 | -1 |
| `mAddPrio` | 4 | 3 | 3 | 2 |
| `mAIPawnEmParamFlag` † | [0] | [0] | [0] | [0] |
| `mFlgDefaultAttr` | false | false | false | false |

The first 8 of 12 members. † ddon-extractor's value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 28 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 357 loaded by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 36 in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 215 in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.pep` | 364 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM015701/obj/em/em015701/params/em015701.pep` | 3,030 | `EM/EM015701/obj/em/em015701/params` |
| `game_common.arc:pw\pw_emprm_def` | 48 packed, 106 unpacked | `.` |

How pawns use this class: [Pawns](../../../explanation/features/pawns.md).
