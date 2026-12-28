---
status: reconstructed
---

# rEquipPreset

An equipment preset for the character editor: the list of item ids a job or a coordinate outfit puts on the character. Every file holds ten items (`job05.equip_preset`, `coordinate01.equip_preset`) *([inferred](../../glossary.md#inferred) from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.equip_preset` |
| Version | `u32` at 0x0 = 7 (`getDataVersion()`, `cEquipPreset::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x7106d076` |
| [Base chain](../../glossary.md#base-chain) | `rEquipPreset : rTbl2<cEquipPreset> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEquipPreset.h`](/recompilation/src/DD_ONLINE/prog/rEquipPreset.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 21 loose files; 21 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 21 of 21 files |
| Save | own 0; derived 21 of 21 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md), with the class's own `loadCore` (0x6710f0, recorded), the default one written out in the unit; `rTbl2<cEquipPreset>::load` (0x1a8cb30) checks the version. `rEquipPreset::loadData` (0x6710d0) reads each record, 4 bytes on disk: `mItemId` (`u32`, 0x8, through `nDDOIO::readData`). Every file holds 10 records, 48 bytes.

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/character_edit/obj/pl/pl000000/edit/preset/equip/coordinate01.equip_preset` (48 bytes): 10 records of `cEquipPreset` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mItemId` |
| --- |
| 0 |
| 0 |
| 0 |
| 0 |
| 490 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 10 values compared.

## Data model

An `rEquipPreset` (`.equip_preset`, 21 files: `job01` to `job09`, `coordinate01` to `04`) is an outfit for the character editor's preview: ten item ids, one per slot (`job01` the Fighter's "Benefit Sword", "Benefit Shield", "Benefit Helm" ...). [Character edit palettes](../../../explanation/resources/character-edit-palettes.md).

<!-- data-model:generated begin -->
The classes `rEquipPreset` holds its data in: 2 types with 1 field; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEquipPreset.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEquipPreset`](../../data-classes/game-data-tables/cEquipPreset.md) | One equipment slot of a preset outfit. | `MtObject` | 1 |
| `rEquipPreset::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rEquipPreset`

No data members.

### Nested types

#### `rEquipPreset::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEquipPreset` | 1 | 16 | [`cEquipPreset`](../../data-classes/game-data-tables/cEquipPreset.md) |

### Readers

- `cpEquip::setEquipPreset` (`recompilation/src/DD_ONLINE/prog/cpEquip.cpp`)
- `rTbl2<cEquipPreset>::allocData` (`recompilation/src/DD_ONLINE/prog/rEquipPreset.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEquipPreset`, which the export leaves out
- `uCharacterEdit::changeCoordinate` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEdit::changeEquip` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 210 records of `cEquipPreset` in 21 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 210 values compared in 21 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 21 | 210 | 10 | 10 | 10 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/equip_preset_job#/obj/pl/pl#/edit/preset/equip/*.equip_preset` | 9 | 90 |
| `nativePC/rom/character_edit/obj/pl/pl#/edit/preset/equip/*.equip_preset` | 8 | 80 |
| `nativePC/rom/equip_preset_coordinate#/obj/pl/pl#/edit/preset/equip/*.equip_preset` | 4 | 40 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mItemId` | 0x8 | 210 | 70 | `0` | `9902` (Benefit Cloak) | `0` (65), `997` (Limber Metal Hose) (7), `1012` (Wiseman Cloak) (4) |

The names come from the game's message files (`item_name.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/character_edit/obj/pl/pl000000/edit/preset/equip/coordinate01.equip_preset`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 21 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 13 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit/obj/pl/pl000000/edit/preset/equip/coordinate01.equip_preset` | 48 | `character_edit/obj/pl/pl000000/edit/preset/equip` |
| `nativePC/rom/equip_preset_job03/obj/pl/pl000000/edit/preset/equip/job03.equip_preset` | 48 | `equip_preset_job03/obj/pl/pl000000/edit/preset/equip` |
| `equip_preset_coordinate01.arc:obj\pl\pl000000\edit\preset\equip\coordinate01` | 24 packed, 48 unpacked | `.` |

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit/obj/pl/pl000000/edit/preset/equip/coordinate01.equip_preset.json`](/client/02030004-v2/character_edit/obj/pl/pl000000/edit/preset/equip/coordinate01.equip_preset.json).
