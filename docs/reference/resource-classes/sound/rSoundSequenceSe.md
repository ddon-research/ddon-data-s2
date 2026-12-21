---
status: reconstructed
---

# rSoundSequenceSe

A sequenced ambient sound of a [stage](../../glossary.md#stage) area, such as distant birds, waves or night sounds, as an [XFS](../../glossary.md#xfs) object that names the sound request it plays *([inferred](../../glossary.md#inferred) from the member `mpRequest`, the file names `pd001_far_bird1`, `st0112_wave_s`, `st0430_night_a` and their folder `sound/se/st/.../seq`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ssqr` |
| Version | 1, the XFS minor version (`u16` at 0x6); the load passes 1 as a literal |
| [DTI](../../glossary.md#dti) id | `0x271d08fe` |
| [Base chain](../../glossary.md#base-chain) | `rSoundSequenceSe : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rSoundSequenceSe.h`](/recompilation/src/DD_ONLINE/prog/rSoundSequenceSe.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 670 loose files; 670 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent (only `cResource::save`) |
| Load | 670 of 670 files |
| Save | derived 670 of 670 (a written derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rSoundSequenceSe::load` (0x6fc300) deserializes the [XFS](../../formats/xfs.md) database into `this` with an `MtSerializer` (64 KiB), version 1, `MODE_STATE`. When the deserialized `mpRequest` is an intermediate resource, it is replaced by its native resource through `sResource::createNative` and the intermediate one is released.

## Data model

A sequenced sound plays an ambient sound of a stage area, such as distant birds, waves or night sounds: each sequence a request number of the [rSoundRequest](rSoundRequest.md) the file names, and a list of commands with two values each. It is stored as an XFS object; what each command does is not in the evidence. 670 files.

<!-- data-model:generated begin -->
The classes `rSoundSequenceSe` holds its data in: 6 types with 8 fields; of the types, its own code names 5 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rSoundSequenceSe.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSoundSequenceSe::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rSoundSequenceSe::SequenceSe` | One sequenced sound: the request number it plays and its list of commands. | `MtObject` | 4 |
| `rSoundSequenceSe::SequenceSe::Command` | One command of a sequence with two values, such as a wait or a volume. *(inferred: the names)* | `MtObject` | 2 |
| `rSoundSequenceSe::SequenceSe::Command::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rSoundSequenceSe::SequenceSe::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rSoundSequenceSe`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpRequest` | `rSoundRequest*` |  | The [rSoundRequest](rSoundRequest.md) whose requests the sequences play; an intermediate one is replaced by its native one on load. |
| 0x78 | `mPauseStatus` | `s32` |  | Whether the sequence is paused, set while it plays. *(inferred: the name)* |
| 0x7c | `mHeader` | `rSoundSequenceSe::HEADER` | 8 | The file's magic and version. |
| 0x88 | `mSeqSe` | `MtTypedArray<rSoundSequenceSe::SequenceSe>` | 32 | The sequences, deserialized from the XFS data. |

### Nested types

#### `rSoundSequenceSe::HEADER`

A struct of 8 bytes (0x8); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `Magic` | `u32` |  | The file's magic. |
| 0x4 | `Version` | `u8` |  | The format version. |

#### `rSoundSequenceSe::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rSoundSequenceSe::SequenceSe`

A class of 56 bytes (0x38); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpToolAdrs` | `MtObject*` |  | A pointer for the editing tool, not used by the game. *(inferred: the name)* |
| 0x10 | `mRequestNo` | `u16` |  | The request number to play. *(inferred: the name)* |
| 0x12 | `mIndex` | `u16` |  | The sequence's index. *(inferred: the name)* |
| 0x18 | `mCommand` | `MtTypedArray<rSoundSequenceSe::SequenceSe::Command>` | 32 | The sequence's commands. |

#### `rSoundSequenceSe::SequenceSe::Command`

A class of 24 bytes (0x18); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mCommand` | `u8` |  | The command's kind. *(inferred: the name)* |
| 0xc | `mValue` | `f32[2]` |  | The command's two values. *(inferred: the name)* |

#### `rSoundSequenceSe::SequenceSe::Command::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rSoundSequenceSe::SequenceSe::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Other resources it names

- [`rSoundRequest`](rSoundRequest.md)

### Readers

- `nSoundTrigger::cPlaySeqSeContents::copyAToB` (`recompilation/src/DD_ONLINE/prog/uSoundTrigger.cpp`)
- `nSoundTrigger::cPlaySeqSeContents::copyBToA` (`recompilation/src/DD_ONLINE/prog/uSoundTrigger.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rSoundSequenceSe`, which the export leaves out
- `uSoundSequenceSe::playSequenceSe` (`recompilation/src/DD_ONLINE/prog/uSoundSequenceSe.cpp`)
- `uSoundSequenceSe::requestSe` (`recompilation/src/DD_ONLINE/prog/uSoundSequenceSe.cpp`)
- `uSoundSequenceSe::setSequenceSe` (`recompilation/src/DD_ONLINE/prog/uSoundSequenceSe.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 670 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-soundsequencese.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); grey: rSoundSourceMSADPCM, which has no [DWARF](../../glossary.md#dwarf); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rSoundRequest](rSoundRequest.md) | member `mpRequest` at 0x70; 24 paths in 24 of 24 sampled files; 670 inner loads |
| loads | [rSoundBank](rSoundBank.md) | 19 paths in 19 of 24 sampled files (the request's bank) |
| loaded by | [rSoundAreaInfo](rSoundAreaInfo.md), [rZone](../stage-and-map/rZone.md), [rStageInfo](../stage-and-map/rStageInfo.md) | inner resources (670, 670 and 461 loads); 2 paths in a `.zon` file |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the stages' `.arc` |

## Layout differences

The PC files are 32-bit XFS databases; the host widens them with `xfs::to_ps4` at staging ([XFS, PS4 and PC](../../formats/xfs.md#ps4-and-pc)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/pd001/pd001_ver2_29/sound/se/st/pd001/seq/pd001_far_bird1.ssqr` | 653 | `stage/pd001/pd001_ver2_29/sound/se/st/pd001/seq` |
| `nativePC/rom/stage/st0430/st0430/sound/se/st/st0430/seq/st0430_night_a.ssqr` | 655 | `stage/st0430/st0430/sound/se/st/st0430/seq` |
| `stage/pd001/pd001_ver2_29.arc:sound\se\st\pd001\seq\pd001_far_bird1` | 328 packed, 653 unpacked | `nativePC/rom/stage/pd001` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/pd001/pd001_ver2_29/sound/se/st/pd001/seq/pd001_far_bird1.ssqr.json`](/client/02030004-v2/stage/pd001/pd001_ver2_29/sound/se/st/pd001/seq/pd001_far_bird1.ssqr.json).
