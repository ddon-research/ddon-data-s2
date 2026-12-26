---
status: reconstructed
---

# rSoundCurveSet

The game's set of sound curves: lists that refer to curves, each curve a series of value pairs, used to shape volumes and effects over distance or time *(from the load's `List` and `Curve` records and the save's pairs of floats; the use is [inferred](../../glossary.md#inferred) from the class name and the file `sound/set/cv/snd_int_cv_set.scsr`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.scsr` |
| Version | `NativeFileVersion = 2` (`u32` at 0x4, after the magic `SCSR`); 2 in its one file |
| [DTI](../../glossary.md#dti) id | `0x0ecd7df4` |
| [Base chain](../../glossary.md#base-chain) | `rSoundCurveSet : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | [`recompilation/src/XFramework/rSoundCurveSet.h`](/recompilation/src/XFramework/rSoundCurveSet.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit record tables, `pc32`) |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 file |
| Save | own 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rSoundCurveSet::load` (0x13708b0, a [recorded body](../../glossary.md#recorded-body)) reads the whole file into one block and checks the `NATIVE_FILE_HEADER`'s `Magic` and `Version`; a mismatch frees the block and fails. The block replaces `mpRawData`, then:

1. `mpLists` follows the header: `ListNum` `List` records.
2. `mpCurveRefs` follows the lists: `CurveNum` offsets, each relocated into a `Curve*`.
3. `mpCurves` follows the references; `mCurveNum` and `mListNum` take the counts.

`rSoundCurveSet::save` (0x1370a40, a recorded body) writes the header, the lists, a label per curve reference, and per curve its `Curve` record followed by `mElementNum` pairs of `f32`.

## Data model

The curve set holds the curves that shape a sound over distance: each list an id that requests name, with a curve for the volume, one for the effect send and one for the low-frequency send; each curve a series of points up to its maximum distance.

<!-- data-model:generated begin -->
The classes `rSoundCurveSet` holds its data in: 3 types with 8 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rSoundCurveSet.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSoundCurveSet::Curve` |  |  | 4 |
| `rSoundCurveSet::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rSoundCurveSet`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mListNum` | `u32` |  | The number of lists. |
| 0x74 | `mCurveNum` | `u32` |  | The number of curves. |
| 0x78 | `mpLists` | `rSoundCurveSet::List*` |  | The lists, after the file's header. |
| 0x80 | `mpCurves` | `rSoundCurveSet::Curve*` |  | The curves, after the references. |
| 0x88 | `mpCurveRefs` | `rSoundCurveSet::Curve* *` |  | One pointer per curve, relocated from the file's offsets. |
| 0x90 | `mpRawData` | `void*` |  | The whole file as one block. |
| 0x98 | `mCurveDataSize` | `u32` |  | The size of the curve data. *(inferred: the name)* |

### Nested types

#### `rSoundCurveSet::Curve`

A struct of 16 bytes (0x10); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mElementNum` | `u32` |  | The number of value pairs after the curve. |
| 0x4 | `mMaxDistance` | `f32` |  | The distance the curve ends at. *(inferred: the name)* |
| 0x8 | `mZeroDistValue` | `f32` |  | The value at distance 0. *(inferred: the name)* |
| 0xc | `mMaxDistValue` | `f32` |  | The value at the end distance. *(inferred: the name)* |

#### `rSoundCurveSet::List`

A struct of 8 bytes (0x8); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mID` | `s16` |  | The list's id, which a request's curve ids name. *(inferred: the name, as `rSoundRequest::Element::mVolumeCurveID`)* |
| 0x2 | `mVolumeCurve` | `s16` |  | The curve for the volume over distance. *(inferred: the name)* |
| 0x4 | `mEffectSendCurve` | `s16` |  | The curve for the effect send. *(inferred: the name)* |
| 0x6 | `mLFECurve` | `s16` |  | The curve for the low-frequency send. *(inferred: the name)* |

#### `rSoundCurveSet::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `nSoundTrigger::cCurveSetContents::copyAToB` (`recompilation/src/DD_ONLINE/prog/uSoundTrigger.cpp`)
- `nSoundTrigger::cCurveSetContents::copyBToA` (`recompilation/src/DD_ONLINE/prog/uSoundTrigger.cpp`)
- `sSound::setSoundCurveSet` (`recompilation/src/XFramework/sSound.cpp`)
- `sSoundExt::loadCommonData` (`recompilation/src/DD_ONLINE/prog/sSoundExt.cpp`)
- `sSoundExt::releaseCommonData` (`recompilation/src/DD_ONLINE/prog/sSoundExt.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 1 file of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `sound/sound_common.arc` |

## Layout differences

The curve references are pointer-sized: 4 bytes on the PC, 8 on the PS4. The host's `pc32` translation widens them at staging ([PS4 and PC](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/sound/sound_common/sound/set/cv/snd_int_cv_set.scsr` | 97,604 | `sound/sound_common/sound/set/cv` |
| `sound/sound_common.arc:sound\set\cv\snd_int_cv_set` | 3,936 packed, 97,604 unpacked | `nativePC/rom/sound` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/sound/sound_common/sound/set/cv/snd_int_cv_set.scsr.json`](/client/02030004-v2/sound/sound_common/sound/set/cv/snd_int_cv_set.scsr.json).
