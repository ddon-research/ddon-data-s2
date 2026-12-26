---
status: reconstructed
---

# rTutorialList

The list of tutorial guides: per guide its id, sort order, title message index, category and the [quest](../../glossary.md#quest) that opens it *([inferred](../../glossary.md#inferred) from the members and the file name `tutorial_guide_list`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.tlt` |
| Version | 5: `u32` at 0x4 after the magic `TLT\0` (0x544c54); 5 in the one file |
| [DTI](../../glossary.md#dti) id | `0x4cdcd5b5` |
| [Base chain](../../glossary.md#base-chain) | `rTutorialList : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rTutorialList.h`](/recompilation/src/DD_ONLINE/prog/rTutorialList.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 file |
| Save | own 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rTutorialList::load` (0x70e7e0, a [rendered body](../../glossary.md#rendered-body)) reads the magic and the version (either wrong returns false), then `mArray` (0x70) with `nDDOIO::readMtArray`: a count and that many `cTutorialNode`, five `u32` each: `mId` (0x8), `mSortNo` (0xc), `mTitleGmdIdx` (0x10), `mCategory` (0x14) and `mOpenQuestId` (0x18). `rTutorialList::save` (0x70e6b0, an [approximate body](../../glossary.md#approximate-body)) writes the magic, 5, the count and the five fields of each node.

## Sample values

`nativePC/rom/tutorial_guide/ui/00_param/tutorial_guide/tutorial_guide_list.tlt` (3,492 bytes): 174 records in the extractor's `TutorialList` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `Category` | `CategoryName` | `Id` | `OpenQuestId` | `OpenQuestName` | `SortNo` | `TitleGmdIdx` | `TutorialTitleName` |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 3 | {En: "About Quests", Jp: "About Quests"} | 8 | 2 | {En: "The Slumbering God", Jp: "The Slumbering God"} | 210 | 0 | {En: "Main Quests", Jp: "Main Quests"} |
| 5 | {En: "Menu Functions", Jp: "Menu Functions"} | 24 | 3 | {En: "Envoy of Reconciliation", Jp: "Envoy of Reconciliation"} | 54 | 1 | {En: "Using the Area Map", Jp: "Using the Area Map"} |
| 0 | {En: "The Arisen", Jp: "The Arisen"} | 27 | 1 | {En: "Resolutions and Omens", Jp: "Resolutions and Omens"} | 2 | 2 | {En: "Basic Abilities", Jp: "Basic Abilities"} |
| 5 | {En: "Menu Functions", Jp: "Menu Functions"} | 29 | 25 | {En: "The Crimson Crystal", Jp: "The Crimson Crystal"} | 57 | 3 | {En: "Shortcut Bar", Jp: "Shortcut Bar"} |
| 1 | {En: "Adventuring Basics", Jp: "Adventuring Basics"} | 31 | 60020003 | {En: "Breya Coast Request: Troubled Shores 2", Jp: "Breya Coast Request: Troubled Shores 2"} | 258 | 4 | {En: "Hazardous Locations", Jp: "Hazardous Locations"} |

## Data model

The guide's tutorial pages: 174, each with its title, category and the quest that opens it ("Main Quests", in "About Quests", opens with "The Slumbering God"; the names resolve through the guide's messages and the quest list). [Tutorials and guides](../../../explanation/features/tutorials.md) explains them.

<!-- data-model:generated begin -->
The classes `rTutorialList` holds its data in: 3 types with 5 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rTutorialList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rTutorialList::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |
| `rTutorialList::cTutorialNode` | One tutorial page of the guide: 174 in `tutorial_guide_list.tlt`, as 8 "Main Quests" in the category "About Quests" *(names: ddon-extractor's GMD lookup)*. | `MtObject` | 5 |
| `rTutorialList::cTutorialNode::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rTutorialList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mArray` | `MtTypedArray<rTutorialList::cTutorialNode>` | 32 | The 174 pages. |

### Nested types

#### `rTutorialList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rTutorialList::cTutorialNode`

A class of 32 bytes (0x20); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mId` | `u32` |  | The page's id. *(inferred: the name)* |
| 0xc | `mSortNo` | `u32` |  | Its place in the guide's order. *(inferred: the name)* |
| 0x10 | `mTitleGmdIdx` | `u32` |  | The message number of its title. *(names: ddon-extractor)* |
| 0x14 | `mCategory` | `u32` |  | Its category: 0 "The Arisen", 3 "About Quests", 5 "Menu Functions" *(names: ddon-extractor)*. |
| 0x18 | `mOpenQuestId` | `u32` |  | The quest whose progress opens the page: 2 "The Slumbering God", 3 "Envoy of Reconciliation" *(names: ddon-extractor's quest lookup)*. |

#### `rTutorialList::cTutorialNode::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `sTutorialGuide::createResouce` (`recompilation/src/DD_ONLINE/prog/sTutorialGuide.cpp`)
- `sTutorialGuide::getGuideName` (`recompilation/src/DD_ONLINE/prog/sTutorialGuide.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 174 records in 1 file. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 174 | 174 | 174 | 174 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/tutorial_guide/ui/#_param/tutorial_guide/*.tlt` | 1 | 174 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `Category` |  | 174 | 10 | `0` | `9` | `2` (33), `4` (30), `1` (23) |
| `CategoryName.En` |  | 174 | 10 |  |  | `"Job Roles"` (33), `"Establishments and Locations"` (30), `"Adventuring Basics"` (23) |
| `CategoryName.Jp` |  | 174 | 10 |  |  | `"Job Roles"` (33), `"Establishments and Locations"` (30), `"Adventuring Basics"` (23) |
| `Id` |  | 174 | 174 | `8` | `337` | `100` (1), `102` (1), `103` (1) |
| `OpenQuestId` |  | 174 | 74 | `1` | `90020401` | `60000012` (9), `3` (8), `60000014` (7) |
| `OpenQuestName.En` |  | 174 | 72 |  |  | `"The Arisen's Abilities"` (9), `"Envoy of Reconciliation"` (8), `"Reliable Source of Information"` (7) |
| `OpenQuestName.Jp` |  | 174 | 72 |  |  | `"The Arisen's Abilities"` (9), `"Envoy of Reconciliation"` (8), `"Reliable Source of Information"` (7) |
| `SortNo` |  | 174 | 172 | `1` | `1006` | `137` (2), `138` (2), `1` (1) |
| `TitleGmdIdx` |  | 174 | 174 | `0` | `173` | `0` (1), `1` (1), `10` (1) |
| `TutorialTitleName.En` |  | 174 | 174 |  |  | `"Achievements"` (1), `"Acquiring Combat Manuevers"` (1), `"Advanced Tactics: Alchemist"` (1) |
| `TutorialTitleName.Jp` |  | 174 | 174 |  |  | `"Achievements"` (1), `"Acquiring Combat Manuevers"` (1), `"Advanced Tactics: Alchemist"` (1) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `TutorialNode` | 174 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/tutorial_guide/ui/00_param/tutorial_guide/tutorial_guide_list.tlt`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/tutorial_guide/ui/00_param/tutorial_guide/tutorial_guide_list.tlt` | 3,492 | `tutorial_guide/ui/00_param/tutorial_guide` |
| `tutorial_guide.arc:ui\00_param\tutorial_guide\tutorial_guide_list` | 1,584 packed, 3,492 unpacked | `.` |

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md) and [Tutorials and guides](../../../explanation/features/tutorials.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/tutorial_guide/ui/00_param/tutorial_guide/tutorial_guide_list.tlt.json`](/client/02030004-v2/tutorial_guide/ui/00_param/tutorial_guide/tutorial_guide_list.tlt.json).
