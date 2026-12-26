---
status: reconstructed
---

# rTblMenuOption

The layout of an options menu: categories, tabs, captions and the settings under each, with the control type and pull-down choices of each setting; one file per options screen *([inferred](../../glossary.md#inferred) from the members and the file names `MenuOption…`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.tmo` |
| Version | [XFS](../../glossary.md#xfs) 15, minor version 4 (`DATA_VERSION = 4`); `u16` at 0x6 is 4 in 3 of 3 files |
| [DTI](../../glossary.md#dti) id | `0x18b8fb84` |
| [Base chain](../../glossary.md#base-chain) | `rTblMenuOption : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rTblMenuOption.h`](/recompilation/src/DD_ONLINE/prog/rTblMenuOption.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 3 loose; 3 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 3 of 3 files |
| Save | own 3 of 3 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rTblMenuOption::load` (0x70b560) is an [XFS](../../formats/xfs.md) object load, `deserializeBinary(in, 4, this, MODE_STATE)`; `rTblMenuOption::save` (0x70b5f0) is its mirror. The properties fill a tree: `mCtgr` (0x70) of `cCtgr` (`mSortId`, `mCtgrId`, `mTab`), each tab `cTab` (`mSortId`, `mTabId`, `mCaption`), each caption `cCaption` (`mSortId`, `mCaptionId`, `mData`), each setting `cData` (`mSortId`, `mDataId`, `mCtrlType`, `mPulldown`), each choice `cPulldown` (`mSortId`, `mPulldownId`).

## Data model

The options menu's layout, five levels deep: categories hold tabs, tabs hold captions, captions hold settings, and a pull-down setting holds its choices; each level has its sort order. *(inferred: the names)*

<!-- data-model:generated begin -->
The classes `rTblMenuOption` holds its data in: 11 types with 15 fields; of the types, its own code names 11 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rTblMenuOption.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rTblMenuOption::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |
| `rTblMenuOption::cCaption` | A caption that heads a group of settings. *(inferred)* | `MtObject` | 3 |
| `rTblMenuOption::cCaption::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |
| `rTblMenuOption::cCtgr` | A category of the options menu. *(inferred)* | `MtObject` | 3 |
| `rTblMenuOption::cCtgr::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |
| `rTblMenuOption::cData` | One setting and its control. *(inferred)* | `MtObject` | 4 |
| `rTblMenuOption::cData::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |
| `rTblMenuOption::cPulldown` | One choice of a pull-down setting. *(inferred)* | `MtObject` | 2 |
| `rTblMenuOption::cPulldown::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |
| `rTblMenuOption::cTab` | A tab inside a category. *(inferred)* | `MtObject` | 3 |
| `rTblMenuOption::cTab::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rTblMenuOption`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mCtgr` | `MtTypedArray<rTblMenuOption::cCtgr>` | 32 | The menu's categories: category, tab, caption, setting, choice. |

### Nested types

#### `rTblMenuOption::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rTblMenuOption::cCaption`

A class of 48 bytes (0x30); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mSortId` | `u32` |  | The caption's place in its tab. |
| 0xc | `mCaptionId` | `u32` |  | The caption's id (its text). *(inferred: the name)* |
| 0x10 | `mData` | `MtTypedArray<rTblMenuOption::cData>` | 32 | The settings under the caption. |

#### `rTblMenuOption::cCaption::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rTblMenuOption::cCtgr`

A class of 48 bytes (0x30); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mSortId` | `u32` |  | The category's place in the menu. |
| 0xc | `mCtgrId` | `u32` |  | The category's id. *(inferred: the name)* |
| 0x10 | `mTab` | `MtTypedArray<rTblMenuOption::cTab>` | 32 | The category's tabs. |

#### `rTblMenuOption::cCtgr::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rTblMenuOption::cData`

A class of 56 bytes (0x38); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mSortId` | `u32` |  | The setting's place under its caption. |
| 0xc | `mDataId` | `u32` |  | The setting's id. *(inferred: the name)* |
| 0x10 | `mCtrlType` | `u32` |  | The kind of control: slider, switch or pull-down. *(inferred: the name and `mPulldown`)* |
| 0x18 | `mPulldown` | `MtTypedArray<rTblMenuOption::cPulldown>` | 32 | The choices of a pull-down setting. |

#### `rTblMenuOption::cData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rTblMenuOption::cPulldown`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mSortId` | `u32` |  | The choice's place in the list. |
| 0xc | `mPulldownId` | `u32` |  | The choice's id. *(inferred: the name)* |

#### `rTblMenuOption::cPulldown::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rTblMenuOption::cTab`

A class of 48 bytes (0x30); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mSortId` | `u32` |  | The tab's place in its category. |
| 0xc | `mTabId` | `u32` |  | The tab's id. *(inferred: the name)* |
| 0x10 | `mCaption` | `MtTypedArray<rTblMenuOption::cCaption>` | 32 | The tab's captions. |

#### `rTblMenuOption::cTab::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `uGUIOption::loadResource` (`recompilation/src/DD_ONLINE/prog/uGUIOption.cpp`)
- `uGUIOption::updateTab` (`recompilation/src/DD_ONLINE/prog/uGUIOption.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 3 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 3 loaded by the [harness](../../glossary.md#harness) |

## Algorithms

The XFS family ([XFS](../../formats/xfs.md)).

## Layout differences

The PC files are 32-bit XFS; the host rewrites them to the PS4's 64-bit layout at staging with `xfs::to_ps4` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/uGUIOption/ui/00_param/MenuOptionCharacter.tmo` | 6,738 | `ui/uGUIOption/ui/00_param` |
| `nativePC/rom/ui/uGUIOption/ui/00_param/MenuOptionSys_InTitle_win.tmo` | 5,609 | `ui/uGUIOption/ui/00_param` |
| `ui/uGUIOption.arc:ui\00_param\MenuOptionSys_InStage_win` | 1,448 packed, 5,508 unpacked | `ui` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/uGUIOption/ui/00_param/MenuOptionCharacter.tmo.json`](/client/02030004-v2/ui/uGUIOption/ui/00_param/MenuOptionCharacter.tmo.json).
