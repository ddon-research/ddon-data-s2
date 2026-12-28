---
status: reconstructed
---

# rOutlineParamList

The outline effects drawn around characters: per entry its priority, length and looping, weather rate, blend and colour types, key-framed outer and inner colours and balance, and optional shader parameters *([inferred](../../glossary.md#inferred) from the members of `cOutlineParam` and the file name `outline.olp`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.olp` |
| Version | [XFS](../../glossary.md#xfs) 15, minor version 1 (`DATA_VERSION = 1`); `u16` at 0x6 is 1 in the one file |
| [DTI](../../glossary.md#dti) id | `0x069a1911` |
| [Base chain](../../glossary.md#base-chain) | `rOutlineParamList : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rOutlineParamList.h`](/recompilation/src/DD_ONLINE/prog/rOutlineParamList.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 file |
| Save | own 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rOutlineParamList::load` (0x6c9020) is an [XFS](../../formats/xfs.md) object load, `deserializeBinary(in, 1, this, MODE_STATE)`, which fills `mParamList` (0x70, `MtArray`) with `cOutlineParam` objects; `rOutlineParamList::save` (0x6c90b0) is its mirror, `serializeBinary(out, 1, this, MODE_STATE, &DTI)`. A `cOutlineParam` holds `mPriority`, `mFrame`, `mIsLoop`, `mIsOWAgain`, `mEndFrame`, `mWeatherRate`, `mOutlineBlendType`, `mOutlineColorType`, the key-framed `mOutlineOColor` and `mOutlineIColor` (`cKeyFrameValueColor`) and `mOutlineBalanceOffset`, `mOutlineBalanceScale`, `mOutlineBalance` (`cKeyFrameValueF32`), and `mIsUseShaderParam`, `mShaderMode`, `mShaderBlendRate`, `mShaderBasePower`.

## Data model

The outline effects drawn around characters: priority, timing, colours and balance as key-framed values, and an optional shader mode. The names are the evidence; no reader is examined.

<!-- data-model:generated begin -->
The classes `rOutlineParamList` holds its data in: 2 types with 17 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rOutlineParamList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cOutlineParam`](../../data-classes/game-data-other/cOutlineParam.md) | One outline effect: colours, balance and timing as key-framed values. | `MtObject` | 17 |
| `rOutlineParamList::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rOutlineParamList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mParamList` | `MtArray` | 32 | The outline effects. *(inferred: the name)* |

### Nested types

#### `rOutlineParamList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cOutlineParam` | 17 | 928 | [`cOutlineParam`](../../data-classes/game-data-other/cOutlineParam.md) |

### Readers

- `cOutlineCtrl::request` (`recompilation/src/DD_ONLINE/prog/rOutlineParamList.cpp`)
- `cpOcdCtrl::setupOcdCycleEffect` (`recompilation/src/DD_ONLINE/prog/cpOcdCtrl.cpp`)
- `sEffectExt::createCommonResource` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- `sEffectExt::getOutlineParam` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 1 file of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the [harness](../../glossary.md#harness) |

## Algorithms

The XFS family ([XFS](../../formats/xfs.md)).

## Layout differences

The PC file is 32-bit XFS; the host rewrites it to the PS4's 64-bit layout at staging with `xfs::to_ps4` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/effect_common/param/outline.olp` | 48,641 | `effect_common/param` |
| `effect_common.arc:param\outline` | 4,816 packed, 48,641 unpacked | `.` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/effect_common/param/outline.olp.json`](/client/02030004-v2/effect_common/param/outline.olp.json).
