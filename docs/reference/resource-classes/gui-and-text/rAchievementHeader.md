---
status: reconstructed
---

# rAchievementHeader

The achievement totals the Arisen card shows: a short list of counts *([inferred](../../glossary.md#inferred) from the one member and the file name `AchievementTotalInfo`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ach` |
| Version | 3: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 3 in 2 of 2 files |
| [DTI](../../glossary.md#dti) id | `0x7f92d75b` |
| [Base chain](../../glossary.md#base-chain) | `rAchievementHeader : rTbl2<cAchievementHeaderData> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rAchievement.h`](/recompilation/src/DD_ONLINE/prog/rAchievement.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 2 loose; 2 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 2 of 2 files |
| Save | own 0; derived 2 of 2 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (5 in both files), then the records. `loadData` (0x63d4e0) reads one `u32` per record into `cAchievementHeaderData::mNum` (0x8). The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/ui/uGUIArisenCard/ui/00_param/AchievementTotalInfo.ach` (28 bytes): 5 records of `cAchievementHeaderData` (16 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mNum` |
| --- |
| 45 |
| 280 |
| 98 |
| 70 |
| 35 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 5 values compared.

## Data model

A short table of counts used by the achievement summary, one number per row (`AchievementTotalInfo.ach` holds five). *(inferred: the names and the file name)*

<!-- data-model:generated begin -->
The classes `rAchievementHeader` holds its data in: 3 types with 1 field; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rAchievementHeader.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cAchievementHeaderData`](../../data-classes/gui-and-text/cAchievementHeaderData.md) | One count of a summary table. *(inferred)* | `cUIResource` | 1 |
| `rAchievementHeader::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rAchievementHeader`

No data members.

### Nested types

#### `rAchievementHeader::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cAchievementHeaderData` | 1 | 16 | [`cAchievementHeaderData`](../../data-classes/gui-and-text/cAchievementHeaderData.md) |
| `cUIResource` | 0 | 8 | [`cUIResource`](../../data-classes/shared/cUIResource.md) |

### Readers

- the reconstruction's [derived save](../../glossary.md#derived-save) of `rAchievementHeader`, which the export leaves out
- `uGUIArisenCard::loadResource` (`recompilation/src/DD_ONLINE/prog/uGUIArisenCard.cpp`)
- `uGUIArisenCardPop::loadResource` (`recompilation/src/DD_ONLINE/prog/uGUIArisenCardPop.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 10 records of `cAchievementHeaderData` in 2 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 10 values compared in 2 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 2 | 10 | 5 | 5 | 5 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/ui/uGUIArisenCard/ui/#_param/*.ach` | 1 | 5 |
| `nativePC/rom/ui/uGUIArisenCardPop/ui/#_param/*.ach` | 1 | 5 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mNum` | 0x8 | 10 | 5 | `35` | `280` | `280` (2), `35` (2), `45` (2) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/ui/uGUIArisenCard/ui/00_param/AchievementTotalInfo.ach`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 2 loaded by the harness |

The achievements themselves are in [rAchievement](rAchievement.md).

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/uGUIArisenCard/ui/00_param/AchievementTotalInfo.ach` | 28 | `ui/uGUIArisenCard/ui/00_param` |
| `nativePC/rom/ui/uGUIArisenCardPop/ui/00_param/AchievementTotalInfo.ach` | 28 | `ui/uGUIArisenCardPop/ui/00_param` |
| `ui/uGUIArisenCard.arc:ui\00_param\AchievementTotalInfo` | 32 packed, 28 unpacked | `ui` |

**See also:** how the game uses this class in [Achievements, stamps and rankings](../../../explanation/features/achievements.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/uGUIArisenCard/ui/00_param/AchievementTotalInfo.ach.json`](/client/02030004-v2/ui/uGUIArisenCard/ui/00_param/AchievementTotalInfo.ach.json).
