---
status: reconstructed
---

# rJointEx2

Extra joint rules of a model: joints that follow a reference joint's rotation at a rate, with a twist share, an added rotation and limits per axis *([inferred](../../glossary.md#inferred) from the record fields `mRefJntNo`, `mRate`, `mTwistRate`, `mRotAdd`, `mLimitMin`, `mLimitMax` and the files' folder `model`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.jex2` |
| Version | 3 (`u32` at 0x0, the [rTbl2](../../glossary.md#rtbl2) version) |
| [DTI](../../glossary.md#dti) id | `0x36c4af0b` |
| [Base chain](../../glossary.md#base-chain) | `rJointEx2 : rTbl2Base : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rJointEx2.h`](/recompilation/src/DD_ONLINE/prog/rJointEx2.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 120 loose files; 120 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent (only `cResource::save`) |
| Load | 120 of 120 files |
| Save | derived 120 of 120 (an inverted derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cJointEx2` records; `rJointEx2::loadCore` (0x68f360) is the plain `rTbl2<cJointEx2>::loadCore`. `rJointEx2::loadData` (0x68f230, a [recorded body](../../glossary.md#recorded-body)) reads per record `mJntNo`, `mRefJntNo`, `mAxis`, `mLimitAxis`, `mRate`, `mTwistRate`, `mRotAdd` (three floats), `mLimitMin` and `mLimitMax`.

## Sample values

`nativePC/rom/EM/EM010205/obj/em/em010204/model/em010204.jex2` (264 bytes): 8 records of `cJointEx2` (64 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mJntNo` | `mRefJntNo` | `mAxis` | `mLimitAxis` | `mRate` | `mTwistRate` | `mLimitMin` | `mLimitMax` |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 68 | 16 | 7 | 0 | 0.5 | 0 | 0 | 0 |
| 69 | 20 | 7 | 0 | 0.5 | 0 | 0 | 0 |
| 70 | 8 | 7 | 0 | 0.5 | 0 | 0 | 0 |
| 71 | 12 | 7 | 0 | 0.5 | 0 | 0 | 0 |
| 72 | 17 | 7 | 0 | 0.5 | 0 | 0 | 0 |

1 member the dump does not print and the extractor does not name is left out.

## Data model

A joint rule file lists a model's helper joints, the ones no animation moves directly: each `cJointEx2` names a joint, the joint it follows, which of its rotation axes it takes and at what rate (0.5 in nearly every record), with a share of the twist and optional limits. A twist joint of a forearm, which turns half as far as the wrist, is the kind of joint this describes *(inferred from the fields and the values)*. 120 files.

<!-- data-model:generated begin -->
The classes `rJointEx2` holds its data in: 2 types with 9 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rJointEx2.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cJointEx2`](../../data-classes/animation-and-motion/cJointEx2.md) | One helper joint that follows another joint's rotation, such as a twist joint of a forearm: 1,102 over 120 models. | `MtObject` | 9 |
| `rJointEx2::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rJointEx2`

No data members.

### Nested types

#### `rJointEx2::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cJointEx2` | 9 | 64 | [`cJointEx2`](../../data-classes/animation-and-motion/cJointEx2.md) |

### Readers

- `cpJointEx2::setResource` (`recompilation/src/DD_ONLINE/prog/cpJointEx2.cpp`)
- `rTbl2<cJointEx2>::allocData` (`recompilation/src/DD_ONLINE/prog/rJointEx2.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rJointEx2`, which the export leaves out
- `uDDOActorModelEm::initEnemy` (`recompilation/src/DD_ONLINE/prog/uDDOActorModelEm.cpp`)
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 1,102 records of `cJointEx2` in 120 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 120 | 1,102 | 4 | 6 | 20 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/model/*.jex2` | 115 | 1,046 |
| `nativePC/rom/EM/EM#/obj/em/em#/model_org/*.jex2` | 4 | 52 |
| `nativePC/rom/Human/obj/pl/pl#/model/*.jex2` | 1 | 4 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mJntNo` | 0x8 | 1,102 | 33 | `54` | `251` | `58` (105), `54` (104), `57` (94) |
| `mRefJntNo` | 0x9 | 1,102 | 33 | `4` | `117` | `6` (116), `12` (110), `8` (110) |
| `mAxis` | 0xa | 1,102 | 6 | `1` | `7` | `7` (410), `1` (363), `2` (122) |
| `mLimitAxis` | 0xb | 1,102 | 2 | `0` | `3` | `0` (1,098), `3` (4) |
| `mRate` | 0xc | 1,102 | 2 | `0.5` | `1` | `0.5` (1,098), `1` (4) |
| `mTwistRate` | 0x10 | 1,102 | 3 | `0` | `0.8` | `0` (1,031), `0.25` (62), `0.8` (9) |
| `mLimitMin` | 0x30 | 1,102 | 2 | `-180` | `0` | `0` (1,100), `-180` (2) |
| `mLimitMax` | 0x34 | 1,102 | 2 | `0` | `180` | `0` (1,100), `180` (2) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010205/obj/em/em010204/model/em010204.jex2`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 15 and 34 DTI ids |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the enemies' `.arc` and `Human.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010205/obj/em/em010204/model/em010204.jex2` | 264 | `EM/EM010205/obj/em/em010204/model` |
| `nativePC/rom/EM/EM015310/obj/em/em015306/model/em015306.jex2` | 520 | `EM/EM015310/obj/em/em015306/model` |
| `Human.arc:obj\pl\pl000000\model\pl000000` | 40 packed, 136 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010205/obj/em/em010204/model/em010204.jex2.json`](/client/02030004-v2/EM/EM010205/obj/em/em010204/model/em010204.jex2.json).
