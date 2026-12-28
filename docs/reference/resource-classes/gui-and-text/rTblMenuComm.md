---
status: reconstructed
---

# rTblMenuComm

The entries of a communication menu (emotes, [pawn](../../glossary.md#pawn) commands, simple chat texts): lists by category, each entry two ids and a voice id; three files, one per menu *([inferred](../../glossary.md#inferred) from the members and the file names `emotion_text`, `pawn_command_text`, `simple_text`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.tmc` |
| Version | [XFS](../../glossary.md#xfs) 15, minor version 3 (`DATA_VERSION = 3`); `u16` at 0x6 is 3 in 3 of 3 files |
| [DTI](../../glossary.md#dti) id | `0x2ad9e88a` |
| [Base chain](../../glossary.md#base-chain) | `rTblMenuComm : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rTblMenuComm.h`](/recompilation/src/DD_ONLINE/prog/rTblMenuComm.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 3 loose; 3 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 3 of 3 files |
| Save | own 3 of 3 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rTblMenuComm::load` (0x70a410) is an [XFS](../../formats/xfs.md) object load, `deserializeBinary(in, 3, this, MODE_STATE)`; `rTblMenuComm::save` (0x70a4a0) is its mirror, `serializeBinary(out, 3, this, MODE_STATE, &DTI)`. The properties fill `mResourceType` (0x70) and `mArray` (0x78), a list of `cDataList` (`mCtgrId` and `mList`), each list of `cData` (`mId`, `mId2`, `mVoiceId`).

## Data model

The communication menu's entries (emotes and set phrases), in categories, each with a voice. *(inferred: the names)*

<!-- data-model:generated begin -->
The classes `rTblMenuComm` holds its data in: 5 types with 5 fields; of the types, its own code names 5 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rTblMenuComm.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rTblMenuComm::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |
| `rTblMenuComm::cData` | One entry of a communication menu: two ids and a voice. *(inferred)* | `MtObject` | 3 |
| `rTblMenuComm::cData::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |
| `rTblMenuComm::cDataList` | One category of the menu. *(inferred)* | `MtObject` | 2 |
| `rTblMenuComm::cDataList::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rTblMenuComm`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mResourceType` | `u32` |  | Which communication menu the file is for. *(inferred: the name)* |
| 0x78 | `mArray` | `MtTypedArray<rTblMenuComm::cDataList>` | 32 | The categories. |

### Nested types

#### `rTblMenuComm::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rTblMenuComm::cData`

A class of 24 bytes (0x18); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mId` | `u32` |  | The entry's id. *(inferred: the name)* |
| 0xc | `mId2` | `u32` |  | A second id. *(inferred: the name)* |
| 0x10 | `mVoiceId` | `u32` |  | The voice played with the entry. *(inferred: the name)* |

#### `rTblMenuComm::cData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rTblMenuComm::cDataList`

A class of 48 bytes (0x30); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mCtgrId` | `u32` |  | The category's id. *(inferred: the name)* |
| 0x10 | `mList` | `MtTypedArray<rTblMenuComm::cData>` | 32 | The category's entries. |

#### `rTblMenuComm::cDataList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `sGUIExt::loadResidentResource` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 3 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 3 loaded by the [harness](../../glossary.md#harness) |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 3 in `lng_jpn.lrc` |

## Algorithms

The XFS family ([XFS](../../formats/xfs.md)).

## Layout differences

The PC files are 32-bit XFS; the host rewrites them to the PS4's 64-bit layout at staging with `xfs::to_ps4` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/ui/00_param/emotion_text.tmc` | 2,794 | `ui/gui_cmn/ui/00_param` |
| `nativePC/rom/ui/gui_cmn/ui/00_param/simple_text.tmc` | 7,535 | `ui/gui_cmn/ui/00_param` |
| `ui/gui_cmn.arc:ui\00_param\emotion_text` | 720 packed, 2,794 unpacked | `ui` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/gui_cmn/ui/00_param/emotion_text.tmc.json`](/client/02030004-v2/ui/gui_cmn/ui/00_param/emotion_text.tmc.json).
