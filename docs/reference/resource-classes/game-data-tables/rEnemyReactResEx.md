---
status: reconstructed
---

# rEnemyReactResEx

One reaction rule of an enemy: when it applies (overall conditions, where on the body, HP, sequence, guard, named, anger and other play types), what it counts and when the count resets, and what it does then (a think table or an action), with a table of count ranges and percentages. Files are named for the reaction (`em010100_at00.era`, `em011110_dodge.era`) *([inferred](../../glossary.md#inferred) from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.era` |
| Version | `u32` at 0x0 = 6 (`getDataVersion()`, `cEnemyReactRes::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x0303719b` |
| [Base chain](../../glossary.md#base-chain) | `rEnemyReactResEx : rTbl2<cEnemyReactRes> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEnemyReactResEx.h`](/recompilation/src/DD_ONLINE/prog/rEnemyReactResEx.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 69 loose files; 69 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 69 of 69 files |
| Save | own 0; derived 69 of 69 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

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

So the `u32` at 0x4 is `mOverallConditionsType`, not a count. Then the [rTbl2](../../glossary.md#rtbl2) count and records: `rEnemyReactResEx::loadData` (0x66d7c0) reads each `cEnemyReactRes` as 20 bytes, `mCountStart`, `mCountEnd` (`u32`, 0x8, 0xc), `mPercent` (`f32`, 0x10), `mParam0`, `mParam1` (`s32`, 0x14, 0x18). Every sample is 211 bytes: 4 (version) + 183 (header) + 4 (count) + 1 record of 20.

No `save` of its own; the reconstruction's derived save inverts `loadCore` and `loadData`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100_at00.era` (211 bytes): 1 record of `cEnemyReactRes` (32 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 |
| --- | --- |
| `mCountStart` | 2 |
| `mCountEnd` | 0 |
| `mPercent` | 0 |
| `mParam0` | 0 |
| `mParam1` | 0 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON names none of the printed members: not compared.

## Data model

An `rEnemyReactResEx` (`.era`, 69 files such as `em010300_01.era`) lists an enemy's counted reactions to attacks: a start and an end hit count and a chance in percent (`cpEnemyReact::checkCountConditions` reads the attack side) *(inferred from the names)*.

<!-- data-model:generated begin -->
The classes `rEnemyReactResEx` holds its data in: 2 types with 5 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEnemyReactResEx.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEnemyReactRes`](../../data-classes/game-data-tables/cEnemyReactRes.md) | A counted reaction: from which hit count, to which, and its chance. | `MtObject` | 5 |
| `rEnemyReactResEx::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rEnemyReactResEx`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x7c | `mOverallConditionsType` | `u32` |  |  |
| 0x80 | `mOverallConditions0` | `f32` |  |  |
| 0x84 | `mOverallConditions1` | `f32` |  |  |
| 0x88 | `mOverallConditionsBit` | `u64` |  |  |
| 0x90 | `mOverallConditionsBitMode` | `bool` |  |  |
| 0x91 | `mOverallConditionsReverse` | `bool` |  |  |
| 0x94 | `mWhereType` | `u32[8]` |  |  |
| 0xb4 | `mWhereNo` | `s32[8]` |  |  |
| 0xd4 | `mWhereNoRev` | `bool` |  |  |
| 0xd5 | `mPlayTypeHP` | `bool` |  |  |
| 0xd8 | `mPlayTypeHPParam` | `f32[2]` |  |  |
| 0xe0 | `mPlayTypeHPParamReverse` | `bool` |  |  |
| 0xe4 | `mPlayTypeUseSeq` | `u32` |  |  |
| 0xe8 | `mPlayTypeUseSeqWorkNo` | `u32` |  |  |
| 0xec | `mPlayTypeSeqNo` | `u32` |  |  |
| 0xf0 | `mPlayTypeSeqWorkNo` | `u32` |  |  |
| 0xf4 | `mPlayTypeGuard` | `u32` |  |  |
| 0xf8 | `mPlayTypeNamed` | `u32` |  |  |
| 0xfc | `mPlayTypeAnger` | `u32` |  |  |
| 0x100 | `mPlayTypeNanteki` | `u32` |  |  |
| 0x104 | `mPlayTypeYojinoboriAttack` | `u32` |  |  |
| 0x108 | `mCountType` | `bool[12]` |  |  |
| 0x114 | `mResetTypeBlow` | `bool` |  |  |
| 0x118 | `mResetTypeBlowCount` | `u32` |  |  |
| 0x11c | `mResetTypeShrink` | `bool` |  |  |
| 0x120 | `mResetTypeShrinkCount` | `u32` |  |  |
| 0x124 | `mResetTypeDown` | `bool` |  |  |
| 0x128 | `mResetTypeDownCount` | `u32` |  |  |
| 0x12c | `mResetType` | `u32` |  |  |
| 0x130 | `mFResetParam` | `f32` |  |  |
| 0x134 | `mUResetParam` | `u32` |  |  |
| 0x138 | `mResultThinkTable` | `bool` |  |  |
| 0x13c | `mResultThinkTableNo` | `s32` |  |  |
| 0x140 | `mResultThinkTableActionGet` | `bool` |  |  |
| 0x141 | `mResultAction` | `bool` |  |  |
| 0x144 | `mResultActionNo` | `u32` |  |  |

### Nested types

#### `rEnemyReactResEx::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEnemyReactRes` | 5 | 32 | [`cEnemyReactRes`](../../data-classes/game-data-tables/cEnemyReactRes.md) |

### Readers

- `cpEnemyReact::checkCountConditions` (`recompilation/src/DD_ONLINE/prog/cpEnemyReact.cpp`)
- `cpEnemyReact::checkPlayType` (`recompilation/src/DD_ONLINE/prog/cpEnemyReact.cpp`)
- `cpEnemyReact::setResource` (`recompilation/src/DD_ONLINE/prog/cpEnemyReact.cpp`)
- `rTbl2<cEnemyReactRes>::allocData` (`recompilation/src/DD_ONLINE/prog/rEnemyReactResEx.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEnemyReactResEx`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 82 records of `cEnemyReactRes` in 68 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 68 | 82 | 1 | 1 | 3 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.era` | 68 | 82 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mCountStart` | 0x8 | 82 | 14 | `1` | `31` | `2` (38), `4` (8), `5` (8) |
| `mCountEnd` | 0xc | 82 | 9 | `0` | `30` | `0` (62), `5` (5), `11` (3) |
| `mPercent` | 0x10 | 82 | 10 | `0` | `100` | `30` (31), `10` (9), `20` (9) |
| `mParam0` | 0x14 | 82 | 1 | `0` | `0` | `0` (82) |
| `mParam1` | 0x18 | 82 | 1 | `0` | `0` | `0` (82) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100_at00.era`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 69 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 6 hits in 6 of 24 sampled `.ala` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100_at00.era` | 211 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM011112/obj/em/em011110/params/em011110_dodge.era` | 211 | `EM/EM011112/obj/em/em011110/params` |
| `EM/EM010100.arc:obj\em\em010100\params\em010100_at00` | 64 packed, 211 unpacked | `EM` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100_at00.era.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100_at00.era.json).
