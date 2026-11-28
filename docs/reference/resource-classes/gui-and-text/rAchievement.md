---
status: reconstructed
---

# rAchievement

The achievement list: per achievement its id, the count to reach, its message, its category and its trophy grade *([inferred](../../glossary.md#inferred) from the members and the file name `achievement`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.acv` |
| Version | 2: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 2 in the one file |
| [DTI](../../glossary.md#dti) id | `0x37336731` |
| [Base chain](../../glossary.md#base-chain) | `rAchievement : rTbl2<cAchievementData> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rAchievement.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 1 of 1 |
| Save | own 0; derived 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (1,318), then the records. `loadData` (0x63d440) reads each `cAchievementData`: `mID`, `mTargetNum`, `mMessageIndex` (`u32`, 0x8 to 0x10), `mCategory` and `mTrophy` (`u8`, 0x14 and 0x15). The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save. The totals per category are in [rAchievementHeader](rAchievementHeader.md).

## Sample values

`nativePC/rom/ui/gui_cmn/ui/00_param/achievement.acv` (18,460 bytes): 1318 records of `cAchievementData` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| `mID` | `mTargetNum` | `mMessageIndex` | `mCategory` | `mTrophy` |
| --- | --- | --- | --- | --- |
| 450 | 1 | 0 | 1 | 4 |
| 519 | 1 | 1 | 1 | 4 |
| 520 | 1 | 2 | 1 | 4 |
| 521 | 1 | 3 | 1 | 4 |
| 522 | 1 | 4 | 1 | 4 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 6,590 values compared.

## Data model

The achievements: each has an id, the count to reach, a category, a trophy grade and one message index that names it in `achievement_name.gmd` and describes it in `achievement_info.gmd`. The first of the 1,318 records is "The Slumbering God", "Clear quest "The Slumbering God"", in the category "Adventure". See [Achievements](../../../explanation/features/achievements.md).

<!-- data-model:generated begin -->
The classes `rAchievement` holds its data in, from the DWARF layout records: 3 types with 5 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rAchievement.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cAchievementData`](../../data-classes/gui-and-text/cAchievementData.md) | One achievement: its target count, text, category and trophy grade. | `cUIResource` | 5 |
| `rAchievement::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rAchievement`

No data members.

### Nested types

#### `rAchievement::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cAchievementData` | 5 | 24 | [`cAchievementData`](../../data-classes/gui-and-text/cAchievementData.md) |
| `cUIResource` | 0 | 8 | [`cUIResource`](../../data-classes/shared/cUIResource.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cAchievementData::MyDTI::newInstance` (`shared/rAchievement.cpp`)
- `cUIResource::MyDTI::newInstance` (`shared/cUIObject.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rAchievement.cpp`)
- `getDataNum` (`shared/rAchievement.cpp`)
- `load` (`shared/rAchievement.cpp`)
- `loadCore` (`shared/rAchievement.cpp`)
- `sGUIExt::getAchievementData` (`shared/sGUIExt.cpp`)
- `save` (`derived/rAchievement.save.cpp`)
- `~rTbl2` (`shared/rAchievement.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/ui/00_param/achievement.acv` | 18,460 | `ui/gui_cmn/ui/00_param` |
| `ui/gui_cmn.arc:ui\00_param\achievement` | 6,776 packed, 18,460 unpacked | `ui` |
