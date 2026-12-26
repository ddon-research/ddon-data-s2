---
status: reconstructed
---

# rCharacterEditPresetPalette

The character editor's face-part presets (eyes, mouth, nose): each entry names a facial joint preset to apply *([inferred](../../glossary.md#inferred) from the members and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.edt_pset_pal` |
| Version | `u32` at 0x0 = 34 (`getDataVersion()`, `cCharacterEditPresetPalette::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x5b5257e6` |
| [Base chain](../../glossary.md#base-chain) | `rCharacterEditPresetPalette : rTbl2<cCharacterEditPresetPalette> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCharacterEditPresetPalette.h`](/recompilation/src/DD_ONLINE/prog/rCharacterEditPresetPalette.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 3 loose files; 3 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 3 of 3 files |
| Save | own 0; derived 3 of 3 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md), with the class's own `loadCore` (0x654010, recorded), the default one written out in the unit. `rCharacterEditPresetPalette::loadData` (0x653fd0) reads each record, 24 bytes on disk (`preset_eye`: 36 records, 872 bytes):

| Order | Field | Type | In memory |
| --- | --- | --- | --- |
| 1 | `mIconNo`, `mReleaseVersion`, `mFlag` | `u32` each, by `cCharacterEditPaletteBase::loadData` (0x4cd70) | 0x8, 0xc, 0x10 |
| 2 | `mUID` | `u32` | 0x14 |
| 3 | `mPath` | `cResPath<rFacialEditJointPreset>`, 8 bytes on disk with the preset class's DTI id | 0x18 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/preset_eye.edt_pset_pal` (872 bytes): 36 records of `cCharacterEditPresetPalette` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mUID` |
| --- |
| 0 |
| 1 |
| 2 |
| 3 |
| 4 |

1 member the dump does not print and the extractor does not name is left out.

## Data model

An `rCharacterEditPresetPalette` lists the face presets: `preset_eye` (36 entries), `preset_nose` and `preset_mouth` (24 each), each a number and a facial joint preset (`rFacialEditJointPreset`).

<!-- data-model:generated begin -->
The classes `rCharacterEditPresetPalette` holds its data in: 3 types with 5 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCharacterEditPresetPalette.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cCharacterEditPresetPalette`](../../data-classes/game-data-tables/cCharacterEditPresetPalette.md) | One eye, nose or mouth preset. | `cCharacterEditPaletteBase` | 2 |
| `rCharacterEditPresetPalette::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rCharacterEditPresetPalette`

No data members.

### Nested types

#### `rCharacterEditPresetPalette::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCharacterEditPaletteBase` | 3 | 24 | [`cCharacterEditPaletteBase`](../../data-classes/game-data-tables/cCharacterEditPaletteBase.md) |
| `cCharacterEditPresetPalette` | 2 | 32 | [`cCharacterEditPresetPalette`](../../data-classes/game-data-tables/cCharacterEditPresetPalette.md) |

### Other resources it names

- [`rFacialEditJointPreset`](../animation-and-motion/rFacialEditJointPreset.md)

### Readers

- `cpCharacterEdit::findPresetPalette` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `rTbl2<cCharacterEditPresetPalette>::allocData` (`recompilation/src/DD_ONLINE/prog/rCharacterEditPresetPalette.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditModelPalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditPresetPalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditTexturePalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditVoicePalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEquipPresetPalette`, which the export leaves out
- `uCharacterEdit::loadPaletteNum` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 84 records of `cCharacterEditPresetPalette` in 3 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 3 | 84 | 24 | 24 | 36 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl#/edit/palette/common/*.edt_pset_pal` | 3 | 84 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mUID` | 0x14 | 84 | 36 | `0` | `35` | `0` (3), `1` (3), `10` (3) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/preset_eye.edt_pset_pal`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rFacialEditJointPreset](../animation-and-motion/rFacialEditJointPreset.md) | DTI in files: 84 hits in 3 of 3 files (`mPath`) |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 3 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 3 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/preset_eye.edt_pset_pal` | 872 | `character_edit_common/obj/pl/pl000000/edit/palette/common` |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/preset_mouth.edt_pset_pal` | 584 | `character_edit_common/obj/pl/pl000000/edit/palette/common` |
| `character_edit_common.arc:obj\pl\pl000000\edit\palette\common\preset_nose` | 232 packed, 584 unpacked | rom root |

**See also:** how the game uses this class in [Character creation](../../../explanation/features/character-creation.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/palette/common/preset_eye.edt_pset_pal.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/palette/common/preset_eye.edt_pset_pal.json).
