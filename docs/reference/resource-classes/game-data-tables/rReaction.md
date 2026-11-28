---
status: reconstructed
---

# rReaction

An enemy's scripted reactions: each record gives a trigger, up to four conditions (all or any of them), up to four weighted actions, each with a land, air and down action number, and a forced-reaction and option flag *(the purpose is inferred from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.rac` |
| Version | `u32` at 0x0 = 13 (`getDataVersion()`; `cReaction::DATA_VERSION` is a `u16` 13) |
| DTI id | `0x7f20baca` |
| Base chain | `rReaction : rTbl2<cReaction> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rReaction.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 25 loose files; 25 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 25 of 25 files (all-roots run t649) |
| Save | own 0; derived 25 of 25 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cReaction>::load` (0x1aa3cb0), the default `loadCore` (0x1aa3dc0), then `rReaction::loadData` (0x6b9380, a recorded body) per record, 189 bytes on disk (`em015310.rac`: 5 records, 953 bytes; `em022000.rac`: 2 records, 386 bytes; an empty table is 8 bytes). The trigger comes first, before the conditions it sits after in memory:

| Order | Field | On disk | Offset in `cReaction` |
| --- | --- | --- | --- |
| 1 | `mReactTrigger`: `mTrigger`, `mParam`, `mParam1`, `mCount` | `u32` each, 16 bytes | 0xb0 |
| 2 | `mReactCondition[4]` (`REACT_COND_NUM`), each `mCondition` (`u32`), `mParam0` and `mParam1` (`u64`), `mCkAndOR` (`u32`), `mReverse` (`u8`, nonzero is true) | 25 bytes each | 0x8 |
| 3 | `mAllCondition` | `u8`, nonzero is true | 0xa8 |
| 4 | `mReactAction[4]` (`REACT_ACT_NUM`), each `mPercent`, `mActNoLand`, `mActNoAir`, `mActNoDown` | `u32` each, 16 bytes | 0xc8 |
| 5 | `mForceReaction` | `u32` | 0x128 |
| 6 | `mOptionFlg` | `u32` | 0x130 |

`mActPrio` (`u32`, 0x12c) is not read. The two flags are read byte by byte from the reader's buffer, refilling it when empty (an inlined read).

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM015310/obj/em/em015310/params/em015310.rac` (953 bytes): 5 records of `cReaction` (312 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| `mReactCondition` † | `mAllCondition` | `mReactTrigger` † | `mReactAction` † | `mForceReaction` | `mActPrio` | `mOptionFlg` |
| --- | --- | --- | --- | --- | --- | --- |
| [4 entries] | true | {Count: 0, Param: 0, Param1: 0, Trigger: 17, …} | [4 entries] | 4 | 1 | 0 |
| [4 entries] | true | {Count: 0, Param: 0, Param1: 0, Trigger: 16, …} | [4 entries] | 2 | 1 | 0 |
| [4 entries] | true | {Count: 0, Param: 1, Param1: 0, Trigger: 16, …} | [4 entries] | 2 | 1 | 0 |
| [4 entries] | true | {Count: 0, Param: 2, Param1: 0, Trigger: 16, …} | [4 entries] | 2 | 1 | 0 |
| [4 entries] | true | {Count: 0, Param: 3, Param1: 0, Trigger: 16, …} | [4 entries] | 2 | 1 | 0 |

† ddon-extractor's value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 15 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 25 entries in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM015310/obj/em/em015310/params/em015310.rac` | 953 | `EM/EM015310/obj/em/em015310/params` |
| `nativePC/rom/EM/EM022000/obj/em/em022000/params/em022000.rac` | 386 | `EM/EM022000/obj/em/em022000/params` |
| `EM/EM010210.arc:obj\em\em010210\params\em010210` | 16 packed, 8 unpacked | `EM` |
