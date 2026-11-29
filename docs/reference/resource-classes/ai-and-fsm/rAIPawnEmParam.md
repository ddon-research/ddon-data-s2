---
status: reconstructed
---

# rAIPawnEmParam

How [pawns](../../glossary.md#pawn) treat one enemy: per enemy status, its weak and disabled attack groups, where to aim, which core region is active and the priority to add; one file per enemy, in its `params` folder *([inferred](../../glossary.md#inferred) from the members and the folders)*.

## At a glance

| | |
| --- | --- |
| Extension | `.pep` |
| Version | 15: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 15 in 64 of 64 sampled files |
| [DTI](../../glossary.md#dti) id | `0x7eec78aa` |
| [Base chain](../../glossary.md#base-chain) | `rAIPawnEmParam : rTbl2<cAIPawnEmNode> : rTbl2Base : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rAIPawnEmParam.h`](/recompilation/src/DD_ONLINE/prog/rAIPawnEmParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 357 loose; 357 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (`loadCore`, `loadData`, `rTbl2<T>::load`; `loadRoot` inlined); save: absent |
| Load | 357 of 357 files |
| Save | own 0; derived 357 of 357 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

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

The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.pep` (364 bytes): 4 records of `cAIPawnEmNode` (80 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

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

The first 8 of 12 members. † [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 28 values compared.

## Data model

What pawns know about enemies: per enemy status, the action groups that work well, the ones that do not work at all, the parts worth aiming at and the enemy's core (weak point). This is how a pawn "learns" to fight a monster; the file also sets the distance pawns keep. *(inferred: the names)*

<!-- data-model:generated begin -->
The classes `rAIPawnEmParam` holds its data in, from the DWARF layout records: 6 types with 15 fields, 2 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rAIPawnEmParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cAIPawnEmNode`](../../data-classes/ai-and-fsm/cAIPawnEmNode.md) | What a pawn knows about one enemy status: its weak and useless action groups, the parts to aim at and its core. *(inferred)* | `cAIResource` | 12 |
| `rAIPawnEmParam::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rAIPawnEmParam`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x7c | `mDistance` | `f32` |  | A distance the pawn keeps to the enemy. *(inferred: the name)* |
| 0x80 | `mRangeSize` | `f32` |  | The size of the enemy's range. *(inferred: the name)* |
| 0x84 | `mRootPoint` | `u32` |  | The enemy's root point (joint). *(inferred: the name)* |

### Nested types

#### `rAIPawnEmParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cAIPawnEmNode` | 12 | 80 | [`cAIPawnEmNode`](../../data-classes/ai-and-fsm/cAIPawnEmNode.md) |
| `cAIResource` | 0 | 8 | [`cAIResource`](../../data-classes/ai-and-fsm/cAIResource.md) |
| `nDDOUtility::cBitSet<128>` | 1 | 16 | [`nDDOUtility::cBitSet<128>`](../../data-classes/ai-and-fsm/nDDOUtility.cBitSet-128.md) |
| `nDDOUtility::cBitSet<64>` | 1 | 8 | [`nDDOUtility::cBitSet<64>`](../../data-classes/ai-and-fsm/nDDOUtility.cBitSet-64.md) |
| `nDDOUtility::cBitSet<6>` | 1 | 4 | [`nDDOUtility::cBitSet<6>`](../../data-classes/ai-and-fsm/nDDOUtility.cBitSet-6.md) |

### Readers

- `allocData` (`shared/rAIPawnEmParam.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cAIFSM::Core::ClearTransitionFromAllOnceParam::MyDTI::newInstance` (`rAIFSM/cAIFSM.cpp`)
- `cAIPawnEmNode::MyDTI::newInstance` (`shared/rAIPawnEmParam.cpp`)
- `cAIResource::MyDTI::newInstance` (`shared/cAIObject.cpp`)
- `cpAIPawnEmChecker::getActiveAIPawnEmPrmNode` (`rPriorityThink/cpAIPawnEmChecker.cpp`)
- `cpAIPawnEmChecker::getActivePrmNode` (`rPriorityThink/cpAIPawnEmChecker.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rAIPawnEmParam.cpp`)
- `getDataNum` (`shared/rAIPawnEmParam.cpp`)
- `load` (`shared/rAIPawnEmParam.cpp`)
- `loadCore` (`shared/rAIPawnEmParam.cpp`)
- `save` (`derived/rAIPawnEmParam.save.cpp`)
- `~MtTypedArray` (`rPriorityThink/cpAIPawnEmChecker.cpp`)
- `~rTbl2` (`shared/rAIPawnEmParam.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 4430 records of `cAIPawnEmNode` in 357 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON differs on 1628 of 31010 values compared in 357 files; the dump's values stand (the first 10 listed):

| File | Record | Field | Key | Dump | Extractor |
| --- | --- | --- | --- | --- | --- |
| `nativePC/rom/EM/EM010150/obj/em/em010150/params/em010150.pep` | 0 | `mEmStatusNo` | `EmStatusNo` | `4294967295` | `-1` |
| `nativePC/rom/EM/EM010150/obj/em/em010150/params/em010150.pep` | 1 | `mEmStatusNo` | `EmStatusNo` | `4294967295` | `-1` |
| `nativePC/rom/EM/EM010150/obj/em/em010150/params/em010150.pep` | 2 | `mEmStatusNo` | `EmStatusNo` | `4294967295` | `-1` |
| `nativePC/rom/EM/EM010150/obj/em/em010150/params/em010150.pep` | 3 | `mEmStatusNo` | `EmStatusNo` | `4294967295` | `-1` |
| `nativePC/rom/EM/EM010150/obj/em/em010150/params/em010150.pep` | 4 | `mEmStatusNo` | `EmStatusNo` | `4294967295` | `-1` |
| `nativePC/rom/EM/EM010150/obj/em/em010150/params/em010150.pep` | 5 | `mEmStatusNo` | `EmStatusNo` | `4294967295` | `-1` |
| `nativePC/rom/EM/EM010151/obj/em/em010150/params/em010150.pep` | 0 | `mEmStatusNo` | `EmStatusNo` | `4294967295` | `-1` |
| `nativePC/rom/EM/EM010151/obj/em/em010150/params/em010150.pep` | 1 | `mEmStatusNo` | `EmStatusNo` | `4294967295` | `-1` |
| `nativePC/rom/EM/EM010151/obj/em/em010150/params/em010150.pep` | 2 | `mEmStatusNo` | `EmStatusNo` | `4294967295` | `-1` |
| `nativePC/rom/EM/EM010151/obj/em/em010150/params/em010150.pep` | 3 | `mEmStatusNo` | `EmStatusNo` | `4294967295` | `-1` |

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 357 | 4430 | 1 | 6 | 59 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.pep` | 300 | 4365 |
| `nativePC/rom/EM/EM#/obj/hmem/em#/params/*.pep` | 56 | 64 |
| `nativePC/rom/game_common/pw/*.pep` | 1 | 1 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mEmStatusNo` | 0x8 | 4430 | 8 | `0` | `4294967295` | `4294967295` (1628), `2` (1344), `4` (679) |
| `mActiveCoreRegionNo` | 0x34 | 4430 | 32 | `-1` | `160` | `-1` (3978), `11` (56), `5` (52) |
| `mAddPrio` | 0x38 | 4430 | 29 | `-2` | `37` | `13` (548), `14` (486), `3` (415) |
| `mFlgDefaultAttr` | 0x40 | 4430 | 2 |  |  | `false` (3280), `true` (1150) |
| `mAttackNoInterval` | 0x41 | 4430 | 2 |  |  | `false` (3109), `true` (1321) |
| `mLayer` | 0x44 | 4430 | 31 | `-1` | `56` | `-1` (4123), `5` (24), `56` (24) |
| `mActiveMaskEffectResionNo` | 0x48 | 4430 | 4 | `-1` | `6` | `-1` (4424), `1` (2), `4` (2) |
| `mEmSpStatus` | 0x4c | 4430 | 2 | `0` | `3` | `0` (4292), `3` (138) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.pep`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 357 loaded by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 36 in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 215 in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.pep` | 364 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM015701/obj/em/em015701/params/em015701.pep` | 3,030 | `EM/EM015701/obj/em/em015701/params` |
| `game_common.arc:pw\pw_emprm_def` | 48 packed, 106 unpacked | `.` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md) and [Pawns](../../../explanation/features/pawns.md).
