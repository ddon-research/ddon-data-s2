---
status: reconstructed
---

# rCharacterEditModelPalette

The character editor's model palettes: for each choice (beards, hair, and so on, for players and NPCs), the model to load, its id and a random-pick weight *([inferred](../../glossary.md#inferred) from the members and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.edt_mod_pal` |
| Version | `u32` at 0x0 = 34 (`getDataVersion()`, `cCharacterEditModelPalette::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x52637ee3` |
| [Base chain](../../glossary.md#base-chain) | `rCharacterEditModelPalette : rTbl2<cCharacterEditModelPalette> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCharacterEditModelPalette.h`](/recompilation/src/DD_ONLINE/prog/rCharacterEditModelPalette.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 6 loose files; 6 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 6 of 6 files |
| Save | own 0; derived 6 of 6 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md), with the class's own `loadCore` (0x6532f0, recorded), the default one written out in the unit: the `u32` count, `new (16u) cCharacterEditModelPalette[count]`, then `rCharacterEditModelPalette::loadData` (0x6532a0) per record:

| Order | Field | Type | In memory |
| --- | --- | --- | --- |
| 1 | `mIconNo`, `mReleaseVersion`, `mFlag` | `u32` each, by `cCharacterEditPaletteBase::loadData` (0x4cd70) | 0x8, 0xc, 0x10 |
| 2 | `mUID` | `u32` | 0x14 |
| 3 | `mPath` | `cResPath<rModel>`: a model path with rModel's DTI id beside it | 0x18 |
| 4 | `mRandom` | `u32` | 0x20 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/np/npc_beard.edt_mod_pal` (708 bytes): 25 records of `cCharacterEditModelPalette` (40 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mUID` | `mRandom` |
| --- | --- |
| 0 | 0 |
| 1 | 0 |
| 2 | 0 |
| 3 | 0 |
| 4 | 0 |

1 member the dump does not print and the extractor does not name is left out.

## Data model

An `rCharacterEditModelPalette` lists the hair and beard models the editor offers: `pl_hair`, `pl_beard` for players and `npc_hair`, `npc_beard`, `npc_one_*` for NPCs, 268 entries (76 player hair styles, 25 player beards). Each is a number, a model path and whether the random button may pick it.

<!-- data-model:generated begin -->
The classes `rCharacterEditModelPalette` holds its data in: 3 types with 6 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCharacterEditModelPalette.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cCharacterEditModelPalette`](../../data-classes/game-data-tables/cCharacterEditModelPalette.md) | One hair or beard model the editor offers. | `cCharacterEditPaletteBase` | 3 |
| `rCharacterEditModelPalette::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rCharacterEditModelPalette`

No data members.

### Nested types

#### `rCharacterEditModelPalette::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCharacterEditModelPalette` | 3 | 40 | [`cCharacterEditModelPalette`](../../data-classes/game-data-tables/cCharacterEditModelPalette.md) |
| `cCharacterEditPaletteBase` | 3 | 24 | [`cCharacterEditPaletteBase`](../../data-classes/game-data-tables/cCharacterEditPaletteBase.md) |

### Other resources it names

- [`rModel`](../model-and-mesh/rModel.md)

### Readers

- `cpCharacterEdit::findModelPalette` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `rTbl2<cCharacterEditModelPalette>::allocData` (`recompilation/src/DD_ONLINE/prog/rCharacterEditModelPalette.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditModelPalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditPresetPalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditTexturePalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditVoicePalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEquipPresetPalette`, which the export leaves out
- `uCharacterEdit::loadPaletteNum` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 268 records of `cCharacterEditModelPalette` in 6 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 6 | 268 | 25 | 26 | 91 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl#/edit/palette/np/*.edt_mod_pal` | 2 | 50 |
| `nativePC/rom/character_edit_common/obj/pl/pl#/edit/palette/np_one/*.edt_mod_pal` | 2 | 117 |
| `nativePC/rom/character_edit_common/obj/pl/pl#/edit/palette/pl/*.edt_mod_pal` | 2 | 101 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mUID` | 0x14 | 268 | 119 | `0` | `2023` | `0` (5), `1` (5), `10` (5) |
| `mRandom` | 0x20 | 268 | 4 | `0` | `3` | `0` (200), `1` (40), `2` (24) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/np/npc_beard.edt_mod_pal`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rModel](../model-and-mesh/rModel.md) | DTI in files: 268 hits in 6 of 6 files (`mPath`) |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 6 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 6 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); resource paths in files are rom-relative game paths beside the DTI id that picks the class.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/np/npc_beard.edt_mod_pal` | 708 | `character_edit_common/obj/pl/pl000000/edit/palette/np` |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/palette/pl/pl_beard.edt_mod_pal` | 708 | `character_edit_common/obj/pl/pl000000/edit/palette/pl` |
| `character_edit_common.arc:obj\pl\pl000000\edit\palette\np\npc_hair` | 264 packed, 708 unpacked | rom root |

**See also:** how the game uses this class in [Character creation](../../../explanation/features/character-creation.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/palette/np/npc_beard.edt_mod_pal.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/palette/np/npc_beard.edt_mod_pal.json).
