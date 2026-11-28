---
status: reconstructed
---

# rTutorialList

The list of tutorial guides: per guide its id, sort order, title message index, category and the quest that opens it *([inferred](../../glossary.md#inferred) from the members and the file name `tutorial_guide_list`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.tlt` |
| Version | 5: `u32` at 0x4 after the magic `TLT\0` (0x544c54); 5 in the one file |
| [DTI](../../glossary.md#dti) id | `0x4cdcd5b5` |
| Base chain | `rTutorialList : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rTutorialList.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 |
| Save | own 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rTutorialList::load` (0x70e7e0, a rendered body) reads the magic and the version (either wrong returns false), then `mArray` (0x70) with `nDDOIO::readMtArray`: a count and that many `cTutorialNode`, five `u32` each: `mId` (0x8), `mSortNo` (0xc), `mTitleGmdIdx` (0x10), `mCategory` (0x14) and `mOpenQuestId` (0x18). `rTutorialList::save` (0x70e6b0, an [approximate body](../../glossary.md#body)) writes the magic, 5, the count and the five fields of each node.

## Sample values

`nativePC/rom/tutorial_guide/ui/00_param/tutorial_guide/tutorial_guide_list.tlt` (3,492 bytes): 174 records in the extractor's `TutorialList` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `Category` | `CategoryName` | `Id` | `OpenQuestId` | `OpenQuestName` | `SortNo` | `TitleGmdIdx` | `TutorialTitleName` |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 3 | {En: "About Quests", Jp: "About Quests"} | 8 | 2 | {En: "The Slumbering God", Jp: "The Slumbering God"} | 210 | 0 | {En: "Main Quests", Jp: "Main Quests"} |
| 5 | {En: "Menu Functions", Jp: "Menu Functions"} | 24 | 3 | {En: "Envoy of Reconciliation", Jp: "Envoy of Reconciliation"} | 54 | 1 | {En: "Using the Area Map", Jp: "Using the Area Map"} |
| 0 | {En: "The Arisen", Jp: "The Arisen"} | 27 | 1 | {En: "Resolutions and Omens", Jp: "Resolutions and Omens"} | 2 | 2 | {En: "Basic Abilities", Jp: "Basic Abilities"} |
| 5 | {En: "Menu Functions", Jp: "Menu Functions"} | 29 | 25 | {En: "The Crimson Crystal", Jp: "The Crimson Crystal"} | 57 | 3 | {En: "Shortcut Bar", Jp: "Shortcut Bar"} |
| 1 | {En: "Adventuring Basics", Jp: "Adventuring Basics"} | 31 | 60020003 | {En: "Breya Coast Request: Troubled Shores 2", Jp: "Breya Coast Request: Troubled Shores 2"} | 258 | 4 | {En: "Hazardous Locations", Jp: "Hazardous Locations"} |

## Data model

<!-- data-model:generated begin -->
The classes `rTutorialList` holds its data in, from the DWARF layout records: 3 types with 5 fields, 3 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rTutorialList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rTutorialList::MyDTI` |  | `MtDTI` | 0 |
| `rTutorialList::cTutorialNode` |  | `MtObject` | 5 |
| `rTutorialList::cTutorialNode::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rTutorialList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mArray` | `MtTypedArray<rTutorialList::cTutorialNode>` | 32 |  |

### Nested types

#### `rTutorialList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rTutorialList::cTutorialNode`

A class of 32 bytes (0x20); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mId` | `u32` |  |  |
| 0xc | `mSortNo` | `u32` |  |  |
| 0x10 | `mTitleGmdIdx` | `u32` |  |  |
| 0x14 | `mCategory` | `u32` |  |  |
| 0x18 | `mOpenQuestId` | `u32` |  |  |

#### `rTutorialList::cTutorialNode::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `nDDOIO::readMtArray` (`shared/rTutorialList.cpp`)
- `sTutorialGuide::createResouce` (`shared/sTutorialGuide.cpp`)
- `~MtTypedArray` (`shared/rTutorialList.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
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
