---
status: reconstructed
---

# rCharacterEditColorDef

The colour palettes of the character editor: one file each for hair, make-up and skin colours, each entry a colour, its UI swatch colour and the palette entry's icon and release version *([inferred](../../glossary.md#inferred) from the members and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.edt_color_def` |
| Version | `u32` at 0x0 = 34 (`getDataVersion()`, `cCharacterEditColorDef::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x19581ab6` |
| [Base chain](../../glossary.md#base-chain) | `rCharacterEditColorDef : rTbl2<cCharacterEditColorDef> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCharacterEditColorDef.h`](/recompilation/src/DD_ONLINE/prog/rCharacterEditColorDef.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 3 loose files; 3 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 3 of 3 files |
| Save | own 0; derived 3 of 3 [round trips](../../glossary.md#round-trip) (written route) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCharacterEditColorDef>::load` (0x1a7d410), the default `loadCore` (0x1a7d520), then `rCharacterEditColorDef::loadData` (0x652e40, a [proven body](../../glossary.md#body)) per record, 45 bytes on disk (`color_hair`: 130 records, 5,858 bytes):

| Order | Field | Type on disk | In memory |
| --- | --- | --- | --- |
| 1 | `mIconNo`, `mReleaseVersion`, `mFlag` | `u32` each, read by `cCharacterEditPaletteBase::loadData` (0x4cd70) | 0x8, 0xc, 0x10 |
| 2 | `mUse` | `bool` | 0x14 |
| 3 | `mColor` | four `f32` (x, y, z, w) | `MtVector4` at 0x20 |
| 4 | `mUIColor` | four `u32` (r, g, b, a), packed into `rgba`: r in bits 0-7, g in 8-15, b in 16-23, a in 24-31 | `MtColor` at 0x30 |

No `save` of its own; the reconstruction's derived save writes the same fields back (the written route).

## Sample values

`nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/color_hair.edt_color_def` (5,858 bytes): 130 records of `cCharacterEditColorDef` (64 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mUse` | `mUIColor` † |
| --- | --- |
| true | {A: 255, B: 192, G: 199, R: 255} |
| true | {A: 255, B: 187, G: 205, R: 255} |
| true | {A: 255, B: 179, G: 210, R: 255} |
| true | {A: 255, B: 192, G: 229, R: 255} |
| true | {A: 255, B: 189, G: 238, R: 255} |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. 1 member the dump does not print and the extractor does not name is left out. ddon-extractor's JSON agrees on all 130 values compared.

## Data model

An `rCharacterEditColorDef` is a colour palette of the character editor: `color_hair`, `color_makeup` and `color_skin` (`character_edit_common/obj/pl/pl000000/edit/palette/common/`), 130, 90 and 95 entries. Each entry is offered (`mUse`), and holds the colour as floats for the model and as a packed colour for the swatch, beside the palette base's icon, release version and flags ([cCharacterEditPaletteBase](../../data-classes/game-data-tables/cCharacterEditPaletteBase.md)). [Character edit palettes](../../../explanation/resources/character-edit-palettes.md) explains the family.

<!-- data-model:generated begin -->
The classes `rCharacterEditColorDef` holds its data in: 3 types with 6 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCharacterEditColorDef.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cCharacterEditColorDef`](../../data-classes/game-data-tables/cCharacterEditColorDef.md) | One colour of the edit screen's palette: the model colour and its swatch. | `cCharacterEditPaletteBase` | 3 |
| `rCharacterEditColorDef::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rCharacterEditColorDef`

No data members.

### Nested types

#### `rCharacterEditColorDef::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCharacterEditColorDef` | 3 | 64 | [`cCharacterEditColorDef`](../../data-classes/game-data-tables/cCharacterEditColorDef.md) |
| `cCharacterEditPaletteBase` | 3 | 24 | [`cCharacterEditPaletteBase`](../../data-classes/game-data-tables/cCharacterEditPaletteBase.md) |

### Readers

- `cpCharacterEdit::setColorDef` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::updateBody` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditColorDef`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditModelPalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditPresetPalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditTexturePalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditVoicePalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEquipPresetPalette`, which the export leaves out
- `uGUICharacterEdit::createPartsColorCore` (`recompilation/src/DD_ONLINE/prog/uGUICharacterEdit.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 315 records of `cCharacterEditColorDef` in 3 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 315 values compared in 3 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 3 | 315 | 90 | 95 | 130 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl#/edit/palette/common/*.edt_color_def` | 3 | 315 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mUse` | 0x14 | 315 | 1 |  |  | `true` (315) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/color_hair.edt_color_def`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 3 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 3 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/color_hair.edt_color_def` | 5,858 | `character_edit_common/obj/pl/pl000000/edit/palette/common` |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/color_skin.edt_color_def` | 4,283 | `character_edit_common/obj/pl/pl000000/edit/palette/common` |
| `character_edit_common.arc:obj\pl\pl000000\edit\palette\common\color_hair` | 2,328 packed, 5,858 unpacked | rom root |

**See also:** how the game uses this class in [Character creation](../../../explanation/features/character-creation.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/palette/common/color_hair.edt_color_def.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/palette/common/color_hair.edt_color_def.json).
