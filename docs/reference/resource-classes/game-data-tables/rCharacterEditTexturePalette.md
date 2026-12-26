---
status: reconstructed
---

# rCharacterEditTexturePalette

The character editor's texture palettes (eyebrows, scars, and so on, for players and NPCs): each entry names the texture to apply, its id and a random-pick weight *([inferred](../../glossary.md#inferred) from the members and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.edt_tex_pal` |
| Version | `u32` at 0x0 = 34 (`getDataVersion()`, `cCharacterEditTexturePalette::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x02c13f1d` |
| [Base chain](../../glossary.md#base-chain) | `rCharacterEditTexturePalette : rTbl2<cCharacterEditTexturePalette> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCharacterEditTexturePalette.h`](/recompilation/src/DD_ONLINE/prog/rCharacterEditTexturePalette.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 7 loose files; 7 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 7 of 7 files |
| Save | own 0; derived 7 of 7 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md), with the class's own `loadCore` (0x654800, recorded), the default one written out in the unit. `rCharacterEditTexturePalette::loadData` (0x6547b0) reads each record, 28 bytes on disk (`eyebrow`: 28 records, 792 bytes):

| Order | Field | Type | In memory |
| --- | --- | --- | --- |
| 1 | `mIconNo`, `mReleaseVersion`, `mFlag` | `u32` each, by `cCharacterEditPaletteBase::loadData` (0x4cd70) | 0x8, 0xc, 0x10 |
| 2 | `mUID` | `u32` | 0x14 |
| 3 | `mPath` | `cResPath<rTexture>`, 8 bytes on disk with rTexture's DTI id | 0x18 |
| 4 | `mRandom` | `u32` | 0x20 |

No `save` of its own; the reconstruction's derived save inverts `loadData`. The model counterpart is [rCharacterEditModelPalette](rCharacterEditModelPalette.md), with the same record shape.

## Sample values

`nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/eyebrow.edt_tex_pal` (792 bytes): 28 records of `cCharacterEditTexturePalette` (40 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mUID` | `mRandom` |
| --- | --- |
| 0 | 0 |
| 1 | 0 |
| 2 | 0 |
| 3 | 0 |
| 4 | 0 |

1 member the dump does not print and the extractor does not name is left out. [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 56 values compared.

## Data model

An `rCharacterEditTexturePalette` lists textures the editor paints on the face: `eyebrow`, `pl_makeup`, `pl_scar` and their NPC twins, 186 entries, each a number, a texture path and the random flag.

<!-- data-model:generated begin -->
The classes `rCharacterEditTexturePalette` holds its data in: 3 types with 6 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCharacterEditTexturePalette.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cCharacterEditTexturePalette`](../../data-classes/game-data-tables/cCharacterEditTexturePalette.md) | One make-up, scar or eyebrow texture. | `cCharacterEditPaletteBase` | 3 |
| `rCharacterEditTexturePalette::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rCharacterEditTexturePalette`

No data members.

### Nested types

#### `rCharacterEditTexturePalette::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCharacterEditPaletteBase` | 3 | 24 | [`cCharacterEditPaletteBase`](../../data-classes/game-data-tables/cCharacterEditPaletteBase.md) |
| `cCharacterEditTexturePalette` | 3 | 40 | [`cCharacterEditTexturePalette`](../../data-classes/game-data-tables/cCharacterEditTexturePalette.md) |

### Other resources it names

- [`rTexture`](../texture-and-material/rTexture.md)

### Readers

- `cpCharacterEdit::findTexturePalette` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `rTbl2<cCharacterEditTexturePalette>::allocData` (`recompilation/src/DD_ONLINE/prog/rCharacterEditTexturePalette.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditModelPalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditPresetPalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditTexturePalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditVoicePalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEquipPresetPalette`, which the export leaves out
- `uCharacterEdit::loadPaletteNum` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 186 records of `cCharacterEditTexturePalette` in 7 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 372 values compared in 7 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 7 | 186 | 23 | 27 | 28 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl#/edit/palette/np/*.edt_tex_pal` | 2 | 54 |
| `nativePC/rom/character_edit_common/obj/pl/pl#/edit/palette/np_one/*.edt_tex_pal` | 2 | 55 |
| `nativePC/rom/character_edit_common/obj/pl/pl#/edit/palette/pl/*.edt_tex_pal` | 2 | 49 |
| `nativePC/rom/character_edit_common/obj/pl/pl#/edit/palette/common/*.edt_tex_pal` | 1 | 28 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mUID` | 0x14 | 186 | 55 | `0` | `126` | `0` (7), `1` (4), `10` (4) |
| `mRandom` | 0x20 | 186 | 2 | `0` | `2` | `0` (172), `2` (14) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/eyebrow.edt_tex_pal`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rTexture](../texture-and-material/rTexture.md) | DTI in files: 186 hits in 7 of 7 files (`mPath`) |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 7 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 7 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/common/eyebrow.edt_tex_pal` | 792 | `character_edit_common/obj/pl/pl000000/edit/palette/common` |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/np/npc_scar.edt_tex_pal` | 792 | `character_edit_common/obj/pl/pl000000/edit/palette/np` |
| `character_edit_common.arc:obj\pl\pl000000\edit\palette\common\eyebrow` | 272 packed, 792 unpacked | rom root |

**See also:** how the game uses this class in [Character creation](../../../explanation/features/character-creation.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/palette/common/eyebrow.edt_tex_pal.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/palette/common/eyebrow.edt_tex_pal.json).
