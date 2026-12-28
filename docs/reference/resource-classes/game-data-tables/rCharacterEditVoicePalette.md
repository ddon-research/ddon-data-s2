---
status: reconstructed
---

# rCharacterEditVoicePalette

The character editor's voice choices, one file per kind and sex (`hm_f`, `hm_m` for players, `pw_f`, `pw_m` for [pawns](../../glossary.md#pawn)): each entry a voice id, its flags and the index of its display name *([inferred](../../glossary.md#inferred) from the members and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.edt_voice_pal` |
| Version | `u32` at 0x0 = 34 (`getDataVersion()`, `cCharacterEditVoicePalette::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x3642de00` |
| [Base chain](../../glossary.md#base-chain) | `rCharacterEditVoicePalette : rTbl2<cCharacterEditVoicePalette> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCharacterEditVoicePalette.h`](/recompilation/src/DD_ONLINE/prog/rCharacterEditVoicePalette.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 4 loose files; 4 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 4 of 4 files |
| Save | own 0; derived 4 of 4 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md), with the class's own `loadCore` (0x654c20, recorded), the default one written out in the unit. `rCharacterEditVoicePalette::loadData` (0x654bd0) reads each record, 22 bytes on disk (`hm_f`: 12 records, 272 bytes):

| Order | Field | Type | In memory |
| --- | --- | --- | --- |
| 1 | `mIconNo`, `mReleaseVersion`, `mFlag` | `u32` each, by `cCharacterEditPaletteBase::loadData` (0x4cd70) | 0x8, 0xc, 0x10 |
| 2 | `mUID` | `u32` | 0x14 |
| 3 | `mVoiceFlag` | `u32` | 0x18 |
| 4 | `mNameIndex` | `u16` | 0x1c |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/hm_f.edt_voice_pal` (272 bytes): 12 records of `cCharacterEditVoicePalette` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mUID` | `mVoiceFlag` | `mNameIndex` |
| --- | --- | --- |
| 1 | 0 | 0 |
| 2 | 0 | 0 |
| 3 | 0 | 0 |
| 4 | 0 | 0 |
| 5 | 0 | 0 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 36 values compared.

## Data model

An `rCharacterEditVoicePalette` lists the voices: `hm_m`, `hm_f` for the player and `pw_m`, `pw_f` for pawns, voices 1 to 12, each with flags and a name message.

<!-- data-model:generated begin -->
The classes `rCharacterEditVoicePalette` holds its data in: 3 types with 6 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCharacterEditVoicePalette.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cCharacterEditVoicePalette`](../../data-classes/game-data-tables/cCharacterEditVoicePalette.md) | One voice the editor offers. | `cCharacterEditPaletteBase` | 3 |
| `rCharacterEditVoicePalette::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rCharacterEditVoicePalette`

No data members.

### Nested types

#### `rCharacterEditVoicePalette::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCharacterEditPaletteBase` | 3 | 24 | [`cCharacterEditPaletteBase`](../../data-classes/game-data-tables/cCharacterEditPaletteBase.md) |
| `cCharacterEditVoicePalette` | 3 | 32 | [`cCharacterEditVoicePalette`](../../data-classes/game-data-tables/cCharacterEditVoicePalette.md) |

### Readers

- `cpCharacterEdit::findVoicePalette` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::getVoicePalette` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `rTbl2<cCharacterEditVoicePalette>::allocData` (`recompilation/src/DD_ONLINE/prog/rCharacterEditVoicePalette.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditModelPalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditPresetPalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditTexturePalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditVoicePalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEquipPresetPalette`, which the export leaves out
- `uGUICharacterEdit::resetVoiceIdx` (`recompilation/src/DD_ONLINE/prog/uGUICharacterEdit.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 42 records of `cCharacterEditVoicePalette` in 4 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 126 values compared in 4 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 4 | 42 | 9 | 12 | 12 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl#/edit/palette/common/*.edt_voice_pal` | 4 | 42 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mUID` | 0x14 | 42 | 12 | `1` | `12` | `1` (4), `2` (4), `3` (4) |
| `mVoiceFlag` | 0x18 | 42 | 2 | `0` | `3` | `0` (30), `3` (12) |
| `mNameIndex` | 0x1c | 42 | 13 | `0` | `12` | `0` (30), `1` (1), `10` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/hm_f.edt_voice_pal`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 4 entries in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/hm_f.edt_voice_pal` | 272 | `character_edit_common/obj/pl/pl000000/edit/palette/common` |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/pw_f.edt_voice_pal` | 206 | `character_edit_common/obj/pl/pl000000/edit/palette/common` |
| `character_edit_common.arc:obj\pl\pl000000\edit\palette\common\pw_m` | 64 packed, 206 unpacked | rom root |

**See also:** how the game uses this class in [Character creation](../../../explanation/features/character-creation.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/palette/common/hm_f.edt_voice_pal.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/palette/common/hm_f.edt_voice_pal.json).
