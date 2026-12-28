---
status: reconstructed
---

# rGrassWind

A wind effect on grass, played by effect lists: a target class, a frame count, priority, loop and auto-death flags, and named parameter sets with a range and a list of parameters *([inferred](../../glossary.md#inferred) from the members `mMaxFrame`, `mLoop`, `mAutoDeath`, `mParamSetArray`, the class name and the files' folder `effect/grw`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.grw` |
| Version | `DATA_VERSION` 3396 (`u16` at 0x4, after the magic `GRW\0`) |
| [DTI](../../glossary.md#dti) id | `0x0437bcf2` |
| [Base chain](../../glossary.md#base-chain) | `rGrassWind : cResource : MtObject` |
| Category | [Effect](index.md) |
| Header | [`recompilation/src/XFramework/rGrassWind.h`](/recompilation/src/XFramework/rGrassWind.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 179 loose files; 179 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 179 of 179 files |
| Save | own 179 of 179 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rGrassWind::load` (0x11d15e0, a [recorded body](../../glossary.md#recorded-body)) reads raw from the stream:

1. A `HEADER`; `magic` must be `HEADER_MAGIC` and `version` `DATA_VERSION`.
2. `mDTI`, `mMaxFrame`, `mPriority` (`u32` each), `mLoop` and `mAutoDeath` (one byte each).
3. A `u32` count, then that many `cParamSet`, each read by `cParamSet::load` (0x11d2060) and added to `mParamSetArray`: a `u32` name length and the name with its terminator (into a 256-byte buffer, then `mName`), `mMax` and `mMin` (`f32`), `mParamNum` (`u32`), and `mParamNum` `cParams` records as raw bytes into `mpParams`.

`rGrassWind::save` (0x11d1860, a recorded body) writes the header with a zero `dummy`, the same fields, and only the enabled parameter sets, each by `cParamSet::save` (0x11d1f70).

## Data model

A grass wind is a wind that effect lists play over grass: a target class, a length in frames, a priority, loop and self-ending flags, and named parameter sets, each a range and a series of key values (a frame and a value each) that drives one property of the target over time. 179 files.

<!-- data-model:generated begin -->
The classes `rGrassWind` holds its data in: 6 types with 18 fields; of the types, its own code names 4 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rGrassWind.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rGrassWind::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rGrassWind::cParamSet` | One named set of parameters: its range and its key values. | `MtObject` | 5 |
| `rGrassWind::cParamSet::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rGrassWind::cParamSetSync` | The run-time state that plays a wind on a unit: the frame, the resource, the unit and up to 32 properties it drives; not in the file. *(inferred: the names)* |  | 5 |

### Fields of `rGrassWind`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mParamSetArray` | `MtArray` | 32 | The named parameter sets, each read by `cParamSet::load`. |
| 0x90 | `mMaxFrame` | `u32` |  | The wind's length in frames. *(inferred: the name)* |
| 0x94 | `mDTI` | `u32` |  | The class id of the object the wind drives. *(inferred: the name)* |
| 0x98 | `mLoop` | `bool` |  | Whether the wind loops. *(inferred: the name)* |
| 0x99 | `mAutoDeath` | `bool` |  | Whether it ends by itself at its last frame. *(inferred: the name)* |
| 0x9c | `mPriority` | `u32` |  | Its priority. *(inferred: the name)* |

### Nested types

#### `rGrassWind::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rGrassWind::cParamSet`

A class of 40 bytes (0x28); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mName` | `MtString` | 8 | The set's name, the property of the driven class it sets. *(inferred: the name and `syncParams::mProp`)* |
| 0x10 | `mMax` | `f32` |  | The highest value. *(inferred: the name)* |
| 0x14 | `mMin` | `f32` |  | The lowest value. *(inferred: the name)* |
| 0x18 | `mParamNum` | `u32` |  | The number of key values at `mpParams`. |
| 0x20 | `mpParams` | `rGrassWind::cParams*` |  | The key values, read as raw bytes. |

#### `rGrassWind::cParamSet::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rGrassWind::cParamSetSync`

A class of 3872 bytes (0xf20); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mCurrentFrame` | `f32` |  | The frame being played. |
| 0x8 | `mpResource` | `rGrassWind*` |  | The wind being played. |
| 0x10 | `mpUnit` | `cUnit*` |  | The unit it drives. |
| 0x18 | `mPropNum` | `u32` |  | The number of driven properties. |
| 0x20 | `mProps` | `rGrassWind::cParamSetSync::syncParams[32]` | 3840 | The driven properties, each with its parameter set. |

#### `rGrassWind::cParamSetSync::syncParams`

A struct of 120 bytes (0x78); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mProp` | `MtProperty` | 112 | The property of the unit that is driven. |
| 0x70 | `mpParams` | `rGrassWind::cParamSet*` |  | The parameter set that drives it. |

#### `rGrassWind::cParams`

A class of 4 bytes (0x4); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `rGrassWind::cParams::anonymous_type` |  | A union: the fields after it at the same offset read the same word as one key or as its bit-fields. |
| 0x0 | `(anonymous)` | `anonymous_type` |  | A union: the fields after it at the same offset read the same word as one key or as its bit-fields. |
| 0x0, bit 0 | `mSelect` | `u32 : 1` | 1 bits | One bit: whether the key is used. *(inferred: the name)* |
| 0x0, bit 1 | `mValue` | `u32 : 16` | 16 bits | The key's value, 16 bits. *(inferred: the name)* |
| 0x0, bit 17 | `mFrameNo` | `u32 : 15` | 15 bits | The key's frame, 15 bits. *(inferred: the name)* |
| 0x0 | `mKey` | `u32` |  | The three bit-fields as one word. |

### Other resources it names

- `rGrassWind`

### Readers

- `cParticleGeneratorForce::initParticle` (`recompilation/src/XFramework/cParticleGeneratorForce.cpp`)
- `uGrassEffect::getResource` (`recompilation/src/XFramework/uGrassEffect.cpp`)
- `uGrassEffect::setResource` (`recompilation/src/XFramework/uGrassEffect.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 179 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-grasswind.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loaded by | [rEffectList](rEffectList.md) | load-call in `ResourceInfo::createParticleResources` (0x11f2fa0); 186 inner loads |
| loaded by | [rEffectProvider](rEffectProvider.md), [rScheduler](../event-and-camera/rScheduler.md) | inner resources (176 and 7 loads) |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries such as `Human.arc` and `game_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM020601/effect/grw/g_cm00_02.grw` | 223 | `EM/EM020601/effect/grw` |
| `nativePC/rom/event/st0112/st0112ev010/effect/grw/g_cm00_00.grw` | 223 | `event/st0112/st0112ev010/effect/grw` |
| `game_common.arc:effect\grw\g_cm00_00` | 192 packed, 223 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM020601/effect/grw/g_cm00_02.grw.json`](/client/02030004-v2/EM/EM020601/effect/grw/g_cm00_02.grw.json).
