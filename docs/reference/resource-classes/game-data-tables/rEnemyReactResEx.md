---
status: reconstructed
---

# rEnemyReactResEx

One reaction rule of an enemy: when it applies (overall conditions, where on the body, HP, sequence, guard, named, anger and other play types), what it counts and when the count resets, and what it does then (a think table or an action), with a table of count ranges and percentages. Files are named for the reaction (`em010100_at00.era`, `em011110_dodge.era`) *(inferred from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.era` |
| Version | `u32` at 0x0 = 6 (`getDataVersion()`, `cEnemyReactRes::DATA_VERSION`) |
| DTI id | `0x0303719b` |
| Base chain | `rEnemyReactResEx : rTbl2<cEnemyReactRes> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rEnemyReactResEx.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 69 loose files; 69 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 69 of 69 files (all-roots run t649; golden t661 the same) |
| Save | own 0; derived 69 of 69 round trips |
| Status | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) with a header of its own between the version and the record count. `rTbl2<cEnemyReactRes>::load` (0x1a8bc20) checks the version; then the class's own `rEnemyReactResEx::loadCore` (0x66d820, approximate: load and round trip exact on all 69 files) reads the header fields into the resource itself, all through `nDDOIO::readData`, and ends by calling `rTbl2<cEnemyReactRes>::loadCore` for the count and the records. The header, 183 bytes on disk, in read order:

1. `mOverallConditionsType` (`u32`, 0x7c), `mOverallConditions0` and `mOverallConditions1` (`f32`, 0x80, 0x84), then `mOverallConditionsReverse` (0x91) before `mOverallConditionsBitMode` (0x90), one byte each;
2. for i = 0 to 7 (`REACT_WHERE_NUM`): `mWhereType[i]` (`u32`, 0x94) and `mWhereNo[i]` (`s32`, 0xb4), interleaved; then `mWhereNoRev` (`bool`, 0xd4);
3. `mPlayTypeGuard`, `mPlayTypeNamed`, `mPlayTypeAnger`, `mPlayTypeNanteki`, `mPlayTypeYojinoboriAttack` (`u32`, 0xf4 to 0x104);
4. `mPlayTypeHP` (`bool`, 0xd5), `mPlayTypeHPParam[0..1]` (`f32`, 0xd8), `mPlayTypeHPParamReverse` (`bool`, 0xe0);
5. `mPlayTypeUseSeq`, `mPlayTypeUseSeqWorkNo`, `mPlayTypeSeqNo`, `mPlayTypeSeqWorkNo` (`u32`, 0xe4 to 0xf0);
6. `mCountType[0..11]` (`bool` x 12, 0x108);
7. the resets: `mResetTypeBlow` and `mResetTypeBlowCount`, `mResetTypeShrink` and `mResetTypeShrinkCount`, `mResetTypeDown` and `mResetTypeDownCount` (a `bool` and a `u32` each, 0x114 to 0x128), `mResetType` (`u32`, 0x12c), `mFResetParam` (`f32`, 0x130), `mUResetParam` (`u32`, 0x134);
8. the results: `mResultThinkTable` (`bool`, 0x138), `mResultThinkTableNo` (`s32`, 0x13c), `mResultThinkTableActionGet` and `mResultAction` (`bool`, 0x140, 0x141), `mResultActionNo` (`u32`, 0x144);
9. last, `mOverallConditionsBit` (`u64`, 0x88).

So the `u32` at 0x4 is `mOverallConditionsType`, not a count. Then the rTbl2 count and records: `rEnemyReactResEx::loadData` (0x66d7c0) reads each `cEnemyReactRes` as 20 bytes, `mCountStart`, `mCountEnd` (`u32`, 0x8, 0xc), `mPercent` (`f32`, 0x10), `mParam0`, `mParam1` (`s32`, 0x14, 0x18). Every sample is 211 bytes: 4 (version) + 183 (header) + 4 (count) + 1 record of 20.

No `save` of its own; the reconstruction's derived save inverts `loadCore` and `loadData`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100_at00.era` (211 bytes): 1 record of `cEnemyReactRes` (32 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 |
| --- | --- |
| `mCountStart` | 2 |
| `mCountEnd` | 0 |
| `mPercent` | 0 |
| `mParam0` | 0 |
| `mParam1` | 0 |

ddon-extractor's JSON names none of the printed members: not compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 69 entries in ARCC tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 6 hits in 6 of 24 sampled `.ala` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100_at00.era` | 211 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM011112/obj/em/em011110/params/em011110_dodge.era` | 211 | `EM/EM011112/obj/em/em011110/params` |
| `EM/EM010100.arc:obj\em\em010100\params\em010100_at00` | 64 packed, 211 unpacked | `EM` |
