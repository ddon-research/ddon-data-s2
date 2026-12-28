---
status: reconstructed
---

# rCraftElementExp

Crafting experience curves: per level, the experience total and the price, in several files (`craft_exp`, `craft_color_exp`) *([inferred](../../glossary.md#inferred) from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cee` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cCraftElementExpData::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x2a8e3f37` |
| [Base chain](../../glossary.md#base-chain) | `rCraftElementExp : rTbl2<cCraftElementExpData> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCraftElementExp.h`](/recompilation/src/DD_ONLINE/prog/rCraftElementExp.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 9 loose files; 9 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 9 of 9 files |
| Save | own 0; derived 9 of 9 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCraftElementExpData>::load` (0x1a816a0), the default `loadCore` (0x1a817b0), then `rCraftElementExp::loadData` (0x6594d0) per record, 12 bytes on disk (`craft_color_exp`: 75 records, 908 bytes):

| Field | Type | Offset in `cCraftElementExpData` |
| --- | --- | --- |
| `mExp` | `u64` | 0x8 |
| `mPrice` | `u32` | 0x10 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/craft_common/craft/craft_color_exp.cee` (908 bytes): 75 records of `cCraftElementExpData` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mExp` | `mPrice` |
| --- | --- |
| 30 | 100 |
| 50 | 200 |
| 70 | 350 |
| 90 | 800 |
| 110 | 1500 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 150 values compared.

## Data model

An `rCraftElementExp` (`.cee`) is a rank curve: row `rank` holds the experience for the next rank and a price. Three files use the class: `craft_exp` (the [pawns](../../glossary.md#pawn)' craft rank, 50 rows up to 186,457), `craft_element_exp` (crests, 80 rows) and `craft_color_exp` (colours, 75 rows); `sCraftManager` holds them as `mpCraftExp`, `mpCraftElementExp` and `mpCraftColorExp`.

<!-- data-model:generated begin -->
The classes `rCraftElementExp` holds its data in: 2 types with 2 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCraftElementExp.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cCraftElementExpData`](../../data-classes/game-data-tables/cCraftElementExpData.md) | The experience of one rank, and its price. | `MtObject` | 2 |
| `rCraftElementExp::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rCraftElementExp`

No data members.

### Nested types

#### `rCraftElementExp::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCraftElementExpData` | 2 | 24 | [`cCraftElementExpData`](../../data-classes/game-data-tables/cCraftElementExpData.md) |

### Readers

- `sCraftManager::getCraftColorExpData` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- `sCraftManager::getCraftColorGold` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- `sCraftManager::getCraftElementExpData` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- `sCraftManager::getCraftElementGold` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- `sCraftManager::getPawnCraftNextExp` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- `sCraftManager::loadCraftResource` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCraftElementExp`, which the export leaves out
- `uGUICharacter::loadResource` (`recompilation/src/DD_ONLINE/prog/uGUICharacter.cpp`)
- `uGUIPopCraftDetail::setupCrestInfo` (`recompilation/src/DD_ONLINE/prog/uGUIPopCraftDetail.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 615 records of `cCraftElementExpData` in 9 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 1,230 values compared in 9 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 9 | 615 | 50 | 75 | 80 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/craft_common/craft/*.cee` | 3 | 205 |
| `nativePC/rom/ui/uGUICharacter/craft/*.cee` | 3 | 205 |
| `nativePC/rom/ui/uGUIWarehouseSelect/craft/*.cee` | 3 | 205 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mExp` | 0x8 | 615 | 62 | `0` | `186457` | `350` (399), `110` (6), `140` (6) |
| `mPrice` | 0x10 | 615 | 18 | `0` | `30000` | `30000` (291), `1` (147), `21000` (30) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/craft_common/craft/craft_color_exp.cee`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 9 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 3 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/craft_common/craft/craft_color_exp.cee` | 908 | `craft_common/craft` |
| `nativePC/rom/ui/uGUICharacter/craft/craft_color_exp.cee` | 908 | `ui/uGUICharacter/craft` |
| `craft_common.arc:craft\craft_exp` | 208 packed, 608 unpacked | rom root |

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/craft_common/craft/craft_color_exp.cee.json`](/client/02030004-v2/craft_common/craft/craft_color_exp.cee.json).
