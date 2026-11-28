---
status: reconstructed
---

# rOcdStatusParamRes

How each "Ocd" state behaves on a character: each record gives an Ocd id, whether it takes effect, its endurance, whether it recovers over time, its active time, its cure wait and cure value, and two free parameters. Enemies carry one file each, and the player and enemy commons one each *(the purpose is inferred from the member names; what "Ocd" stands for is not in DWARF)*.

## At a glance

| | |
| --- | --- |
| Extension | `.osp` |
| Version | `u32` at 0x0 = 23 (`getDataVersion()`) |
| DTI id | `0x7f9fe4e7` |
| Base chain | `rOcdStatusParamRes : rTbl2<cOcdStatusParamRes> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rOcdParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 376 loose files; 376 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 376 of 376 files (all-roots run t649) |
| Save | own 0; derived 376 of 376 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cOcdStatusParamRes>::load` (0x1aa9ca0), the default `loadCore` (0x1aa9db0), then `rOcdStatusParamRes::loadData` (0x6c5b50) per record, 30 bytes on disk (`em010100_status.osp`: 74 records, 2,228 bytes; of 64 sampled files, 50 hold 74 records and 14 hold 75):

| Field | On disk | Offset in `cOcdStatusParamRes` |
| --- | --- | --- |
| `mOcdUID` | `u32` | 0x8 |
| `mIsEffective` | `u8`, nonzero is true | 0xc |
| `mEndurance` | `f32`, through `setEndurance` | 0x10 |
| `mIsTimeRecover` | `u8`, nonzero is true | 0x14 |
| `mActiveTime` | `f32`, through `setActiveTime` | 0x18 |
| `mCureWaitTime` | `f32` | 0x1c |
| `mCureValue` | `f32`, through `setCureValue` | 0x20 |
| `mFreeParam0` | `f32`, through `setFreeParam0` | 0x24 |
| `mFreeParam1` | `f32`, through `setFreeParam1` | 0x28 |

Each setter (`cOcdStatusParamRes::setEndurance` at 0x3a90d0, `setActiveTime` 0x3a90e0, `setCureValue` 0x3a90f0, `setFreeParam0` 0x3a9100, `setFreeParam1` 0x3a9110, all proven bodies) stores the value twice: in the field and in its `…CheatCheck` copy (0x2c to 0x3c). The five copies are not on disk.

The class shares `rOcdParam.h` with [rOcdImmuneParamRes](rOcdImmuneParamRes.md). No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100_status.osp` (2,228 bytes): 74 records of `cOcdStatusParamRes` (64 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mOcdUID` | 1 | 2 | 3 | 4 | 5 |
| `mIsEffective` | true | true | true | true | true |
| `mEndurance` | 1000 | 1000 | 1000 | 1000 | 1000 |
| `mIsTimeRecover` | true | true | true | true | true |
| `mActiveTime` | 60 | 60 | 60 | 60 | 60 |
| `mCureWaitTime` | 5 | 5 | 5 | 5 | 5 |
| `mCureValue` | 0.5 | 0.5 | 0.5 | 0.5 | 0.5 |
| `mFreeParam0` | 0.3 | -0.3 | 0.3 | -0.3 | 1 |

The first 8 of 14 members. ddon-extractor's JSON agrees on all 666 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 376 entries in ARCC tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 37 hits in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 109 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100_status.osp` | 2,228 | `EM/EM010100/obj/em/em010100/params` |
| `Human.arc:obj\pl\pl000000\param\ocdparam\status_common` | 432 packed, 2,228 unpacked | rom root |
| `em_common.arc:obj\em\emParams\ocdCommonParam` | 432 packed, 2,228 unpacked | rom root |

How combat uses this class: [Combat](../../../explanation/features/combat.md#status-conditions).
