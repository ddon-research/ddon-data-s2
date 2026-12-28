---
status: reconstructed
---

# rCraftQuality

Crafting quality bonuses: per item, a bonus, a rank limit and a level *([inferred](../../glossary.md#inferred) from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cqr` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cCraftQualityData::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x5cb51b78` |
| [Base chain](../../glossary.md#base-chain) | `rCraftQuality : rTbl2<cCraftQualityData> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCraftQuality.h`](/recompilation/src/DD_ONLINE/prog/rCraftQuality.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCraftQualityData>::load` (0x1a81b60), the default `loadCore` (0x1a81c70), then `rCraftQuality::loadData` (0x659a80) per record, 11 bytes on disk (the sample: 6 records, 74 bytes):

| Field | Type | Offset in `cCraftQualityData` |
| --- | --- | --- |
| `mItemNo` | `u32` | 0x8 |
| `mBonus` | `u32` | 0xc |
| `mRankLimit` | `u16` | 0x10 |
| `mLv` | `u8` | 0x12 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/craft/craft_quality.cqr` (74 bytes): 6 records of `cCraftQualityData` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mItemNo` | `mBonus` | `mRankLimit` | `mLv` |
| --- | --- | --- | --- |
| 8035 | 0 | 255 | 1 |
| 8036 | 0 | 255 | 2 |
| 8052 | 0 | 255 | 2 |
| 8067 | 0 | 255 | 1 |
| 8068 | 0 | 255 | 2 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 24 values compared.

## Data model

An `rCraftQuality` (`craft_quality.cqr`) lists the six upgrade rocks by item id (`itemlist.ipa`): "Attack Upgrade Rock", "Quality Attack Upgrade Rock" and "White Dragon Attack Upgrade Rock", and the three defence ones, each with a bonus, a rank limit and its quality level (1 or 2). `cCraftPlusItem::getQualityResource(itemID)` finds the row.

<!-- data-model:generated begin -->
The classes `rCraftQuality` holds its data in: 2 types with 4 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCraftQuality.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cCraftQualityData`](../../data-classes/game-data-tables/cCraftQualityData.md) | One upgrade item and the quality level it gives. | `MtObject` | 4 |
| `rCraftQuality::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rCraftQuality`

No data members.

### Nested types

#### `rCraftQuality::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCraftQualityData` | 4 | 24 | [`cCraftQualityData`](../../data-classes/game-data-tables/cCraftQualityData.md) |

### Readers

- `cCraftPlusItem::getQualityResource` (`recompilation/src/DD_ONLINE/prog/cCraftPlusItem.cpp`)
- `cCraftPlusItem::setQualityResource` (`recompilation/src/DD_ONLINE/prog/cCraftPlusItem.cpp`)
- `sCraftManager::createPlusItemListSub` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- `sCraftManager::loadCommonCraftResource` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCraftQuality`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 6 records of `cCraftQualityData` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 24 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 6 | 6 | 6 | 6 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/craft/*.cqr` | 1 | 6 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mItemNo` | 0x8 | 6 | 6 | `8035` | `8084` | `8035` (1), `8036` (1), `8052` (1) |
| `mBonus` | 0xc | 6 | 1 | `0` | `0` | `0` (6) |
| `mRankLimit` | 0x10 | 6 | 1 | `255` | `255` | `255` (6) |
| `mLv` | 0x12 | 6 | 2 | `1` | `2` | `2` (4), `1` (2) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/craft/craft_quality.cqr`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/craft/craft_quality.cqr` | 74 | `game_common/craft` |
| `game_common.arc:craft\craft_quality` | 40 packed, 74 unpacked | rom root |

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/craft/craft_quality.cqr.json`](/client/02030004-v2/game_common/craft/craft_quality.cqr.json).
