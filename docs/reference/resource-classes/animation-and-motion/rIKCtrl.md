---
status: reconstructed
---

# rIKCtrl

The inverse-kinematics setup of a character or enemy: which IK constraint drives each arm and leg, the full-body IK to use, and each limb's IK type *(from the members `mCnsIKResPath_RArm` to `_LLeg`, `mFullbodyIKResPath` and `mRArmType` to `mLLegType`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ikctrl` |
| Version | 2 (`u32` at 0x0, the [rTbl2](../../glossary.md#rtbl2) version) |
| [DTI](../../glossary.md#dti) id | `0x1d44d227` |
| [Base chain](../../glossary.md#base-chain) | `rIKCtrl : rTbl2Base : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rIKCtrl.h`](/recompilation/src/DD_ONLINE/prog/rIKCtrl.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 260 loose files; 260 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent (only `cResource::save`) |
| Load | 260 of 260 files |
| Save | derived 260 of 260 (an inverted derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table with a header of its own. After the version, `rIKCtrl::loadCore` (0x67f7d0, a [recorded body](../../glossary.md#recorded-body)) reads:

1. Four `cResPath<rCnsIK>`, `mCnsIKResPath_RArm`, `_LArm`, `_RLeg`, `_LLeg`: each a DTI id and a path.
2. `mFullbodyIKResPath`, a `cResPath<rFullbodyIKHuman2>`.
3. `mRArmType`, `mLArmType`, `mRLegType`, `mLLegType`.
4. The record count; it allocates that many `cIKCtrl` and reads each with `rIKCtrl::loadData` (0x67f7b0), which reads its one field `mDummy`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/ik/em010100.ikctrl` (64 bytes): 0 records of `cIKCtrl` (16 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

The file holds no record.

## Data model

An IK control file says which inverse-kinematics (IK, the bending of a limb so that its end reaches a point) setups a body uses: one [rCnsIK](rCnsIK.md) constraint for each arm and leg, one [rFullbodyIKHuman2](rFullbodyIKHuman2.md) for the whole body, and a kind per limb. The resource's own members hold all of this; its record type `cIKCtrl` is a placeholder and the 260 files hold no record.

<!-- data-model:generated begin -->
The classes `rIKCtrl` holds its data in: 2 types with 1 field; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rIKCtrl.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cIKCtrl`](../../data-classes/animation-and-motion/cIKCtrl.md) | A placeholder record with one unused word; every file holds none. | `MtObject` | 1 |
| `rIKCtrl::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rIKCtrl`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x80 | `mCnsIKResPath_RArm` | `cResPath<rCnsIK>` | 8 | The right arm's IK constraint, an [rCnsIK](rCnsIK.md) named by class and path. |
| 0x88 | `mCnsIKResPath_LArm` | `cResPath<rCnsIK>` | 8 | The left arm's IK constraint. |
| 0x90 | `mCnsIKResPath_RLeg` | `cResPath<rCnsIK>` | 8 | The right leg's IK constraint. |
| 0x98 | `mCnsIKResPath_LLeg` | `cResPath<rCnsIK>` | 8 | The left leg's IK constraint. |
| 0xa0 | `mFullbodyIKResPath` | `cResPath<rFullbodyIKHuman2>` | 8 | The full-body IK, an [rFullbodyIKHuman2](rFullbodyIKHuman2.md). |
| 0xa8 | `mRArmType` | `u32` |  | The right arm's IK kind. *(inferred: the name)* |
| 0xac | `mLArmType` | `u32` |  | The left arm's IK kind. *(inferred: the name)* |
| 0xb0 | `mRLegType` | `u32` |  | The right leg's IK kind. *(inferred: the name)* |
| 0xb4 | `mLLegType` | `u32` |  | The left leg's IK kind. *(inferred: the name)* |

### Nested types

#### `rIKCtrl::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cIKCtrl` | 1 | 16 | [`cIKCtrl`](../../data-classes/animation-and-motion/cIKCtrl.md) |

### Other resources it names

- [`rCnsIK`](rCnsIK.md)
- [`rFullbodyIKHuman2`](rFullbodyIKHuman2.md)

### Readers

- `cpIKCtrl::setResource` (`recompilation/src/DD_ONLINE/prog/cpIKCtrl.cpp`)
- `rTbl2<cIKCtrl>::allocData` (`recompilation/src/DD_ONLINE/prog/rIKCtrl.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rIKCtrl`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 260 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| names | [rCnsIK](rCnsIK.md) | four `cResPath<rCnsIK>` members (the first at 0x80); 70 DTI ids in 23 of 24 sampled files |
| names | [rFullbodyIKHuman2](rFullbodyIKHuman2.md) | member `mFullbodyIKResPath` at 0xa0 |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 28 and 20 DTI ids |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the enemies' `.arc` and `Human.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/ik/em010100.ikctrl` | 64 | `EM/EM010100/obj/em/em010100/ik` |
| `nativePC/rom/EM/EM015814/obj/em/em015800/ik/em015800.ikctrl` | 64 | `EM/EM015814/obj/em/em015800/ik` |
| `Human.arc:obj\pl\pl000000\ik\human_no_fbik` | 48 packed, 64 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/ik/em010100.ikctrl.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/ik/em010100.ikctrl.json).
