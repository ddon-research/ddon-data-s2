---
status: reconstructed
---

# rSoundDirectionalSet

The game's set of directional sound curves: per id a curve that gives a value from the angle to the listener, with its values at zero and at pi radians and its elements *(from the load's `List` and `DirectionalCurve` records and the fields `mZeroRadianValue`, `mPiRadianValue`; the use is [inferred](../../glossary.md#inferred) from the class name and the file `snd_int_di_set.sdsr`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sdsr` |
| Version | `NativeFileVersion = 2` (`u32` at 0x4, after the magic `SDSR`); 2 in its one file |
| [DTI](../../glossary.md#dti) id | `0x0315e81f` |
| [Base chain](../../glossary.md#base-chain) | `rSoundDirectionalSet : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | [`recompilation/src/XFramework/rSoundDirectionalSet.h`](/recompilation/src/XFramework/rSoundDirectionalSet.h) |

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

`rSoundDirectionalSet::load` (0x11fa990, a [recorded body](../../glossary.md#recorded-body)) reads the whole file into one block and checks `Magic` and `Version` as [rSoundCurveSet](rSoundCurveSet.md) does. The block replaces `mpRawData`; `mListNum` `List` records follow the header and `mCurveNum` `DirectionalCurve` records follow the lists. Each list's `mpCurve` and each curve's `mpElementData` offset is relocated into the block, an all-ones offset becoming null. `createIdToIndexTbl` then builds the id lookup.

`rSoundDirectionalSet::save` (0x11fb280, a recorded body) writes the header; per list `mID`, `mPadding` and a label for its curve (or -1); per curve `mElementNum`, `mZeroRadianValue`, `mPiRadianValue`, `mPadding` and a label for its elements (or -1); then the element arrays.

## Data model

The directional set holds the curves that shape a sound by the angle between the source and the listener: each list an id that requests name and a curve of points from straight ahead (0) to straight behind (pi).

<!-- data-model:generated begin -->
The classes `rSoundDirectionalSet` holds its data in: 4 types with 10 fields; of the types, its own code names 1 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rSoundDirectionalSet.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSoundDirectionalSet::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rSoundDirectionalSet`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mListNum` | `u32` |  | The number of lists. |
| 0x74 | `mCurveNum` | `u32` |  | The number of curves. |
| 0x78 | `mpLists` | `rSoundDirectionalSet::List*` |  | The lists, after the file's header. |
| 0x80 | `mpCurves` | `rSoundDirectionalSet::DirectionalCurve*` |  | The curves, after the lists. |
| 0x88 | `mpRawData` | `void*` |  | The whole file as one block. |
| 0x90 | `mpIdToIndexTbl` | `u16*` |  | The lookup from a list's id to its index, built by `createIdToIndexTbl`. |
| 0x98 | `mIdToIndexTblNum` | `u16` |  | The size of that lookup. |

### Nested types

#### `rSoundDirectionalSet::DirectionalCurve`

A struct of 24 bytes (0x18); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mElementNum` | `u32` |  | The number of points at `mpElementData`. |
| 0x4 | `mZeroRadianValue` | `f32` |  | The value straight ahead (angle 0). |
| 0x8 | `mPiRadianValue` | `f32` |  | The value straight behind (angle pi). |
| 0xc | `mPadding` | `u32` |  | Padding. |
| 0x10 | `mpElementData` | `rSoundDirectionalSet::Element*` |  | The curve's points, relocated by `load`; an all-ones offset becomes null. |

#### `rSoundDirectionalSet::Element`

A struct of 8 bytes (0x8); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mAngle` | `f32` |  | The point's angle, in radians. *(inferred: the name)* |
| 0x4 | `mValue` | `f32` |  | The value at that angle. *(inferred: the name)* |

#### `rSoundDirectionalSet::List`

A struct of 16 bytes (0x10); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mID` | `u32` |  | The id a request's `mDirectionalCurveID` names. *(inferred: the names)* |
| 0x4 | `mPadding` | `u32` |  | Padding. |
| 0x8 | `mpCurve` | `rSoundDirectionalSet::DirectionalCurve*` |  | The list's curve, relocated by `load`; an all-ones offset becomes null. |

#### `rSoundDirectionalSet::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `nSoundTrigger::cDirectionalSetContents::copyAToB` (`recompilation/src/DD_ONLINE/prog/uSoundTrigger.cpp`)
- `nSoundTrigger::cDirectionalSetContents::copyBToA` (`recompilation/src/DD_ONLINE/prog/uSoundTrigger.cpp`)
- `sSound::setSoundDirectionalSet` (`recompilation/src/XFramework/sSound.cpp`)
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

The list and curve offsets are pointer-sized: 4 bytes on the PC, 8 on the PS4. The host's `pc32` translation widens them at staging ([PS4 and PC](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/sound/sound_common/sound/set/cv/snd_int_di_set.sdsr` | 344 | `sound/sound_common/sound/set/cv` |
| `sound/sound_common.arc:sound\set\cv\snd_int_di_set` | 152 packed, 344 unpacked | `nativePC/rom/sound` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/sound/sound_common/sound/set/cv/snd_int_di_set.sdsr.json`](/client/02030004-v2/sound/sound_common/sound/set/cv/snd_int_di_set.sdsr.json).
