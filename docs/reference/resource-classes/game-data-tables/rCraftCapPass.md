---
status: reconstructed
---

# rCraftCapPass

The crafting level caps: per recipe, the level it starts at, its cap, the game version and round that raised it, and a type *([inferred](../../glossary.md#inferred) from the member names)*. The same file ships with the crafting data and with two UI archives.

## At a glance

| | |
| --- | --- |
| Extension | `.ccp` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cCraftCapPassData::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x72490158` |
| [Base chain](../../glossary.md#base-chain) | `rCraftCapPass : rTbl2<cCraftCapPassData> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCraftCapPass.h`](/recompilation/src/DD_ONLINE/prog/rCraftCapPass.h) |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCraftCapPassData>::load` (0x1a811d0), the default `loadCore` (0x1a812e0), then `rCraftCapPass::loadData` (0x659040) per record, 12 bytes on disk (the samples: 8 records, 104 bytes):

| Field | Type | Offset in `cCraftCapPassData` |
| --- | --- | --- |
| `mRecipeId` | `u32` | 0x8 |
| `mStartLv` | `u16` | 0xc |
| `mLvCap` | `u16` | 0xe |
| `mVer` | `u16` | 0x10 |
| `mRound` | `u8` | 0x12 |
| `mType` | `u8` | 0x13 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/craft_common/craft/craf_cap.ccp` (104 bytes): 8 records of `cCraftCapPassData` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mRecipeId` | `mStartLv` | `mLvCap` | `mVer` | `mRound` | `mType` |
| --- | --- | --- | --- | --- | --- |
| 1406 | 8 | 16 | 100 | 1 | 1 |
| 1488 | 16 | 21 | 110 | 2 | 1 |
| 1490 | 21 | 26 | 120 | 3 | 1 |
| 1523 | 26 | 31 | 130 | 4 | 1 |
| 1841 | 31 | 36 | 200 | 5 | 1 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 48 values compared.

## Data model

An `rCraftCapPass` (`craft_common/craft/craf_cap.ccp`, with copies in two UI archives) holds the steps of the crafting level cap: 8 rows, each a recipe number (the server's), the level the step starts at, the cap it sets (16, 21, 26, ... 51, each cap the next row's start), the game version that raised it (1.0 to 2.3) and its order. `sCraftManager::getCraftCapDataFromStartLv` and `getCraftCapDataFromCapLv` find a row by either level. [Crafting tables](../../../explanation/resources/crafting-tables.md); the crafting feature: [Items, equipment and crafting](../../../explanation/features/items.md).

<!-- data-model:generated begin -->
The classes `rCraftCapPass` holds its data in: 2 types with 6 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCraftCapPass.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cCraftCapPassData`](../../data-classes/game-data-tables/cCraftCapPassData.md) | One raise of the craft level cap: the recipe, the level it starts at, the new cap and the version that raised it. | `MtObject` | 6 |
| `rCraftCapPass::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rCraftCapPass`

No data members.

### Nested types

#### `rCraftCapPass::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCraftCapPassData` | 6 | 24 | [`cCraftCapPassData`](../../data-classes/game-data-tables/cCraftCapPassData.md) |

### Readers

- `cCraftRecipe::getCapRecipeFromCapLv` (`recompilation/src/DD_ONLINE/prog/cCraftRecipe.cpp`)
- `cCraftRecipe::getCapRecipeFromLimit` (`recompilation/src/DD_ONLINE/prog/cCraftRecipe.cpp`)
- `sCraftManager::getCapPassNum` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- `sCraftManager::getCapRecipeToPawnId` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- `sCraftManager::getCraftCapDataFromCapLv` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- `sCraftManager::getCraftCapDataFromStartLv` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- `sCraftManager::loadCraftResource` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCraftCapPass`, which the export leaves out
- `uGUICraft::setupExamSub` (`recompilation/src/DD_ONLINE/prog/uGUICraft.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 24 records of `cCraftCapPassData` in 3 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 144 values compared in 3 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 3 | 24 | 8 | 8 | 8 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/craft_common/craft/*.ccp` | 1 | 8 |
| `nativePC/rom/ui/uGUICharacter/craft/*.ccp` | 1 | 8 |
| `nativePC/rom/ui/uGUIWarehouseSelect/craft/*.ccp` | 1 | 8 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mRecipeId` | 0x8 | 24 | 8 | `1406` | `2283` | `1406` (3), `1488` (3), `1490` (3) |
| `mStartLv` | 0xc | 24 | 8 | `8` | `46` | `16` (3), `21` (3), `26` (3) |
| `mLvCap` | 0xe | 24 | 8 | `16` | `51` | `16` (3), `21` (3), `26` (3) |
| `mVer` | 0x10 | 24 | 8 | `100` | `230` | `100` (3), `110` (3), `120` (3) |
| `mRound` | 0x12 | 24 | 8 | `1` | `8` | `1` (3), `2` (3), `3` (3) |
| `mType` | 0x13 | 24 | 1 | `1` | `1` | `1` (24) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/craft_common/craft/craf_cap.ccp`.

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
| `nativePC/rom/craft_common/craft/craf_cap.ccp` | 104 | `craft_common/craft` |
| `nativePC/rom/ui/uGUICharacter/craft/craf_cap.ccp` | 104 | `ui/uGUICharacter/craft` |
| `ui/uGUICharacter.arc:craft\craf_cap` | 96 packed, 104 unpacked | `ui` |

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/craft_common/craft/craf_cap.ccp.json`](/client/02030004-v2/craft_common/craft/craf_cap.ccp.json).
