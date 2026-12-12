---
status: reconstructed
---

# rGUIIconInfo

The button icons text can embed: a list of icon names, each with the character code that stands for it, one file per controller set (`ddobtn`, `ddobtn_pc`) *([inferred](../../glossary.md#inferred) from the layout and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.gii` |
| Version | 0x10000 (65,536, `VERSION`): `u32` at 0x4 after the magic `GII\0` (0x494947); the same in 3 of 3 files |
| [DTI](../../glossary.md#dti) id | `0x07f768af` |
| [Base chain](../../glossary.md#base-chain) | `rGUIIconInfo : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | [`recompilation/src/XFramework/rGUIIconInfo.h`](/recompilation/src/XFramework/rGUIIconInfo.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 3 loose; 3 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 3 of 3 files |
| Save | own 3 of 3 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rGUIIconInfo::load` (0x1377a30, a [recorded body](../../glossary.md#recorded-body)) reads the magic, `mVersion` and the icon count. With no icons it allocates one empty `nGUI::ICON_INFO` as the terminator. Otherwise it allocates count + 1 `ICON_INFO` entries in `mpIconInfo`, reads count `u32` codes, then the size of the name buffer and the buffer (`mpNameBuffer`, the names one after the other, each zero-terminated), and points each entry's `iconName` into it; the last entry stays empty.

`rGUIIconInfo::save` (0x1377d20) writes the magic, the version, the count, each code, the name buffer's size and the buffer.

## Data model

The icons that can appear inside text: each icon's name and the character code that draws it, so a message can show a button or item icon as if it were a letter. *(inferred: the names)*

<!-- data-model:generated begin -->
The classes `rGUIIconInfo` holds its data in: 2 types with 2 fields; of the types, its own code names 1 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rGUIIconInfo.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rGUIIconInfo::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rGUIIconInfo`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mVersion` | `u32` |  | The file's format version. |
| 0x78 | `mpIconInfo` | `nGUI::ICON_INFO*` |  | The icons, each a name and the character code that draws it. *(inferred: the type `nGUI::ICON_INFO`)* |
| 0x80 | `mpNameBuffer` | `MT_CHAR*` |  | The icon names, zero-terminated. *(inferred: the name)* |

### Nested types

#### `rGUIIconInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `nGUI::ICON_INFO` | 2 | 16 | [`nGUI::ICON_INFO`](../../data-classes/gui-and-text/nGUI.ICON_INFO.md) |

### Readers

- `sGUI::analyzeTagIcon` (`recompilation/src/XFramework/sGUI.cpp`)
- `sGUI::setIconInfo` (`recompilation/src/XFramework/sGUI.cpp`)
- `sGUIExt::analyzeTagIcon` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- `sGUIExt::setupIconFont` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 3 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 3 loaded by the [harness](../../glossary.md#harness) |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/ui/00_font/ddobtn.gii` | 1,442 | `ui/gui_cmn/ui/00_font` |
| `nativePC/rom/ui/gui_cmn/ui/00_font/ddobtn_pc.gii` | 1,074 | `ui/gui_cmn/ui/00_font` |
| `launcher/ui/l_gui_cmn.arc:ui\00_font\ddobtn` | 576 packed, 1,295 unpacked | `launcher/ui` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/launcher/ui/l_gui_cmn/ui/00_font/ddobtn.gii.json`](/client/02030004-v2/launcher/ui/l_gui_cmn/ui/00_font/ddobtn.gii.json).
