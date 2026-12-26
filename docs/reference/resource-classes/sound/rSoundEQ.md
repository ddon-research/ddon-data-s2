---
status: reconstructed
---

# rSoundEQ

The game's list of sound equalizer settings: per entry an id, a category and an `sSound::EQParameter` block *(from the load; the use is [inferred](../../glossary.md#inferred) from the class name and the file `sound/set/eq/snd_int_eq_list.equr`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.equr` |
| Version | `NativeFileVersion = 1`: `HEADER::Version`, a `u8` at 0x4 after the magic `EQUR` (`NativeFileMagic`); `HEADER::ArrayNum` (`u16` at 0x6) follows, so the `u32` at 0x4 reads 0x90001 (version 1, 9 entries) in its one file |
| [DTI](../../glossary.md#dti) id | `0x2b40ae8f` |
| [Base chain](../../glossary.md#base-chain) | `rSoundEQ : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | [`recompilation/src/XFramework/rSoundEQ.h`](/recompilation/src/XFramework/rSoundEQ.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent (only `cResource::save`) |
| Load | 1 of 1 file |
| Save | derived 1 of 1 (a written derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rSoundEQ::load` (0x13712a0, a [harness-verified](../../glossary.md#harness-verified) [approximate body](../../glossary.md#approximate-body)) reads the whole file into a temporary buffer from the shared allocator and checks the `HEADER`'s `Magic` and `Version`; a mismatch frees it and fails. It copies the header into `mHeader`, deletes the previous entries and, for each of `ArrayNum` entries, reads a `u32` id, a `u32` category and an `sSound::EQParameter`, and adds a `cEQData` that copies them under the name `NONE`. `createIdToIndexTbl` builds the id lookup. There is no own save; a written derived save makes the [round trip](../../glossary.md#round-trip).

## Data model

The equalizer list holds the game's equalizer presets, each an id, a category and the settings of four bands (`sSound::EQParameter`: each band's frequency, gain and width, and the shapes of the outer two). Requests and sub-mixers name a preset by its id.

<!-- data-model:generated begin -->
The classes `rSoundEQ` holds its data in: 5 types with 22 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rSoundEQ.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSoundEQ::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rSoundEQ::cEQData` | One equalizer preset: its id, category and the band settings. | `MtObject` | 3 |
| `rSoundEQ::cEQData::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rSoundEQ`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mHeader` | `rSoundEQ::HEADER` | 12 | A copy of the file's header. |
| 0x80 | `mSoundEQ` | `MtTypedArray<rSoundEQ::cEQData>` | 32 | The presets, one `cEQData` per entry. |
| 0xa0 | `mpIdToIndexTbl` | `u16*` |  | The lookup from a preset's id to its index. |
| 0xa8 | `mIdToIndexTblNum` | `u16` |  | The size of that lookup. |

### Nested types

#### `rSoundEQ::HEADER`

A struct of 12 bytes (0xc); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `Magic` | `u32` |  | The file's magic, checked by `load`. |
| 0x4 | `Version` | `u8` |  | The format version, checked by `load`. |
| 0x6 | `ArrayNum` | `u16` |  | The number of presets. |
| 0x8 | `OneSize` | `u16` |  | The size of one preset in the file. *(inferred: the name)* |

#### `rSoundEQ::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rSoundEQ::cEQData`

A class of 80 bytes (0x50); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mId` | `u32` |  | The preset's id, which sub-mixers and requests name (`mEQPreset`, `mEqNo`). *(inferred: the names)* |
| 0xc | `mCategory` | `u32` |  | The preset's category. *(inferred: the name)* |
| 0x10 | `mEQData` | `sSound::EQParameter` | 60 | The band settings, an `sSound::EQParameter`. |

#### `rSoundEQ::cEQData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `sSound::EQParameter` | 15 | 60 | [`sSound::EQParameter`](../../data-classes/sound/sSound.EQParameter.md) |

### Readers

- `nSoundTrigger::cEQContents::copyAToB` (`recompilation/src/DD_ONLINE/prog/uSoundTrigger.cpp`)
- `nSoundTrigger::cEQContents::copyBToA` (`recompilation/src/DD_ONLINE/prog/uSoundTrigger.cpp`)
- `sSound::NativeSystemPS4::EQResourceWorkPS4::move` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::setEQ` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::setEQId` (`recompilation/src/XFramework/sSound.cpp`)
- `sSoundExt::loadCommonData` (`recompilation/src/DD_ONLINE/prog/sSoundExt.cpp`)
- `sSoundExt::releaseCommonData` (`recompilation/src/DD_ONLINE/prog/sSoundExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rSoundEQ`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 1 file of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `sound/sound_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/sound/sound_common/sound/set/eq/snd_int_eq_list.equr` | 624 | `sound/sound_common/sound/set/eq` |
| `sound/sound_common.arc:sound\set\eq\snd_int_eq_list` | 120 packed, 624 unpacked | `nativePC/rom/sound` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/sound/sound_common/sound/set/eq/snd_int_eq_list.equr.json`](/client/02030004-v2/sound/sound_common/sound/set/eq/snd_int_eq_list.equr.json).
