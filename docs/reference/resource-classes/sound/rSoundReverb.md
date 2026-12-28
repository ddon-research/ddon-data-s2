---
status: reconstructed
---

# rSoundReverb

A list of reverb settings: per entry an id, an output level and an `sSound::ReverbParameter` block, shared by the game and copied into the [stages](../../glossary.md#stage) that override it *(from the load; the use is [inferred](../../glossary.md#inferred) from the class name, the file name `snd_reverb_list.revr` in `sound/set/rv` and in the stages, and the zones that name it)*.

## At a glance

| | |
| --- | --- |
| Extension | `.revr` |
| Version | `NativeFileVersion = 1`: `HEADER::Version`, a `u8` at 0x4 after the magic `REVR` (`NativeFileMagic`); `HEADER::ArrayNum` (`u16` at 0x6) follows, so the `u32` at 0x4 reads 0x4b0001 (version 1, 75 entries) in 64 of 64 sampled files |
| [DTI](../../glossary.md#dti) id | `0x232e228c` |
| [Base chain](../../glossary.md#base-chain) | `rSoundReverb : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | [`recompilation/src/XFramework/rSoundReverb.h`](/recompilation/src/XFramework/rSoundReverb.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 354 loose files; 354 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent (only `cResource::save`) |
| Load | 354 of 354 files |
| Save | derived 354 of 354 (a written derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rSoundReverb::load` (0x1201a20, a [harness-verified](../../glossary.md#harness-verified) [approximate body](../../glossary.md#approximate-body)) checks the object's current `mHeader` magic and version, reads the whole file into a temporary buffer and checks the file's `HEADER` too; any mismatch fails. It copies the header into `mHeader`, deletes the previous `mReverb` entries and, for each of `ArrayNum` entries, reads a `u32` id, an `f32` output level and an `sSound::ReverbParameter`, adding a `cSoundReverbData` that copies them under the name `NONE`. `createIdToIndexTbl` builds the id lookup. There is no own save; a written derived save makes the [round trip](../../glossary.md#round-trip).

## Data model

A reverb list holds reverb presets, each an id, an output level and the reverb's settings (`sSound::ReverbParameter`, the room, decay, reflection and diffusion values of a standard reverb model). The game has one list in `sound/set/rv`, and 353 stage archives, in 268 stage folders, carry their own copy *(the override is inferred from the paths)*.

<!-- data-model:generated begin -->
The classes `rSoundReverb` holds its data in: 5 types with 21 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rSoundReverb.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSoundReverb::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rSoundReverb::cSoundReverbData` | One reverb preset: its id, the reverb settings and an output level. | `MtObject` | 3 |
| `rSoundReverb::cSoundReverbData::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rSoundReverb`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mHeader` | `rSoundReverb::HEADER` | 12 | A copy of the file's header. |
| 0x80 | `mReverb` | `MtTypedArray<rSoundReverb::cSoundReverbData>` | 32 | The presets, one `cSoundReverbData` per entry. |
| 0xa0 | `mpIdToIndexTbl` | `u16*` |  | The lookup from a preset's id to its index. |
| 0xa8 | `mIdToIndexTblNum` | `u16` |  | The size of that lookup. |

### Nested types

#### `rSoundReverb::HEADER`

A struct of 12 bytes (0xc); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `Magic` | `u32` |  | The file's magic, checked by `load`. |
| 0x4 | `Version` | `u8` |  | The format version, checked by `load`. |
| 0x6 | `ArrayNum` | `u16` |  | The number of presets. |
| 0x8 | `OneSize` | `u16` |  | The size of one preset in the file. *(inferred: the name)* |

#### `rSoundReverb::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rSoundReverb::cSoundReverbData`

A class of 72 bytes (0x48); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mId` | `u32` |  | The preset's id, which sub-mixers and zones name. *(inferred: the names)* |
| 0xc | `mReverbData` | `sSound::ReverbParameter` | 56 | The reverb settings, an `sSound::ReverbParameter`. |
| 0x44 | `mOutputLevel` | `f32` |  | The reverb's output level. *(inferred: the name)* |

#### `rSoundReverb::cSoundReverbData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `sSound::ReverbParameter` | 14 | 56 | [`sSound::ReverbParameter`](../../data-classes/sound/sSound.ReverbParameter.md) |

### Readers

- `nSoundTrigger::cReverbContents::copyAToB` (`recompilation/src/DD_ONLINE/prog/uSoundTrigger.cpp`)
- `nSoundTrigger::cReverbContents::copyBToA` (`recompilation/src/DD_ONLINE/prog/uSoundTrigger.cpp`)
- `sSound::NativeSystemPS4::ReverbResourceWorkPS4::move` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::getReverbResource` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::setReverb` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::setReverbResource` (`recompilation/src/XFramework/sSound.cpp`)
- `sSoundExt::loadCommonData` (`recompilation/src/DD_ONLINE/prog/sSoundExt.cpp`)
- `sSoundExt::releaseCommonData` (`recompilation/src/DD_ONLINE/prog/sSoundExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rSoundReverb`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 354 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-soundreverb.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loaded by | [rSoundAreaInfo](rSoundAreaInfo.md), [rZone](../stage-and-map/rZone.md), [rStageInfo](../stage-and-map/rStageInfo.md) | inner resources (353, 353 and 261 loads); 15 paths in 5 of 24 sampled `.zon` |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries such as `sound/sound_common.arc` and the stages' `.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/sound/sound_common/sound/set/rv/snd_reverb_list.revr` | 4,812 | `sound/sound_common/sound/set/rv` |
| `nativePC/rom/stage/st0306/st0306/sound/set/rv/snd_reverb_list.revr` | 4,812 | `stage/st0306/st0306/sound/set/rv` |
| `stage/pd000/pd000_00.arc:sound\set\rv\snd_reverb_list` | 840 packed, 4,812 unpacked | `nativePC/rom/stage/pd000` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/sound/sound_common/sound/set/rv/snd_reverb_list.revr.json`](/client/02030004-v2/sound/sound_common/sound/set/rv/snd_reverb_list.revr.json).
