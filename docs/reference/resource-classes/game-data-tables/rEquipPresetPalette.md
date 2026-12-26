---
status: reconstructed
---

# rEquipPresetPalette

The character editor's palette of equipment presets: each entry is a palette item with a preset tag, an option and an icon, one palette each for the player, the [pawn](../../glossary.md#pawn) and the salon (`pl_`, `pw_`, `salon_equipPresetPalette.epp`) *([inferred](../../glossary.md#inferred) from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.epp` |
| Version | `u32` at 0x0 = 34 (`getDataVersion()`, `cEquipPresetPalette::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x39283cc0` |
| [Base chain](../../glossary.md#base-chain) | `rEquipPresetPalette : rTbl2<cEquipPresetPalette> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEquipPresetPalette.h`](/recompilation/src/DD_ONLINE/prog/rEquipPresetPalette.h) |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEquipPresetPalette>::load` (0x1a8d010), the default `loadCore` (0x1a8d120), then `rEquipPresetPalette::loadData` (0x671610) per record, 24 bytes on disk (`pl_equipPresetPalette.epp`: 3 records, 80 bytes; `salon_equipPresetPalette.epp`: 1 record, 32 bytes). `cEquipPresetPalette` derives from `cCharacterEditPaletteBase`:

| Order | Field | Type | In memory |
| --- | --- | --- | --- |
| 1 | `mIconNo`, `mReleaseVersion`, `mFlag` | `u32` each, by `cCharacterEditPaletteBase::loadData` (0x4cd70) | 0x8, 0xc, 0x10 |
| 2 | `mPresetTagID` | `u32` | 0x14 |
| 3 | `mPresetOption` | `u32` | 0x18 |
| 4 | `mIconID` | `u32` | 0x1c |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/character_edit/obj/pl/pl000000/edit/palette/common/pl_equipPresetPalette.epp` (80 bytes): 3 records of `cEquipPresetPalette` (32 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mPresetTagID` | `mPresetOption` | `mIconID` |
| --- | --- | --- |
| 1716648674 | 1 | 1 |
| 2287967182 | 0 | 2 |
| 372969069 | 0 | 3 |

## Data model

An `rEquipPresetPalette` (`pl_`, `pw_` and `salon_equipPresetPalette.epp`) lists the outfits offered in the editor: a tag, an option and an icon each.

<!-- data-model:generated begin -->
The classes `rEquipPresetPalette` holds its data in: 3 types with 6 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEquipPresetPalette.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEquipPresetPalette`](../../data-classes/game-data-tables/cEquipPresetPalette.md) | One preset the editor offers. | `cCharacterEditPaletteBase` | 3 |
| `rEquipPresetPalette::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rEquipPresetPalette`

No data members.

### Nested types

#### `rEquipPresetPalette::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCharacterEditPaletteBase` | 3 | 24 | [`cCharacterEditPaletteBase`](../../data-classes/game-data-tables/cCharacterEditPaletteBase.md) |
| `cEquipPresetPalette` | 3 | 32 | [`cEquipPresetPalette`](../../data-classes/game-data-tables/cEquipPresetPalette.md) |

### Readers

- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditModelPalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditPresetPalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditTexturePalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditVoicePalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEquipPresetPalette`, which the export leaves out
- `uCharacterEdit::moveLoadUnit` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 7 records of `cEquipPresetPalette` in 3 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 3 | 7 | 1 | 3 | 3 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/character_edit/obj/pl/pl#/edit/palette/common/*.epp` | 3 | 7 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mPresetTagID` | 0x14 | 7 | 5 | `0` | `4284001112` | `2287967182` (2), `372969069` (2), `0` (1) |
| `mPresetOption` | 0x18 | 7 | 3 | `0` | `2` | `0` (4), `1` (2), `2` (1) |
| `mIconID` | 0x1c | 7 | 5 | `1` | `5` | `2` (2), `3` (2), `1` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/character_edit/obj/pl/pl000000/edit/palette/common/pl_equipPresetPalette.epp`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 3 entries in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit/obj/pl/pl000000/edit/palette/common/pl_equipPresetPalette.epp` | 80 | `character_edit/obj/pl/pl000000/edit/palette/common` |
| `nativePC/rom/character_edit/obj/pl/pl000000/edit/palette/common/salon_equipPresetPalette.epp` | 32 | `character_edit/obj/pl/pl000000/edit/palette/common` |
| `character_edit.arc:obj\pl\pl000000\edit\palette\common\salon_equipPresetPalette` | 24 packed, 32 unpacked | `.` |

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit/obj/pl/pl000000/edit/palette/common/pl_equipPresetPalette.epp.json`](/client/02030004-v2/character_edit/obj/pl/pl000000/edit/palette/common/pl_equipPresetPalette.epp.json).
