---
status: reconstructed
---

# rReplaceWardGmdList

A list of message packages, one path per row; the file name `same_letter_list` suggests the packages that hold words to replace in text *([inferred](../../glossary.md#inferred) from the class and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.repgmdlist` |
| Version | 1: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 1 in the one file |
| [DTI](../../glossary.md#dti) id | `0x0c151dd8` |
| [Base chain](../../glossary.md#base-chain) | `rReplaceWardGmdList : rTbl2<cReplaceWardGmdList> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rReplaceWardGmdList.h`](/recompilation/src/DD_ONLINE/prog/rReplaceWardGmdList.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (117), then the records. `loadData` (0x6b9c50) reads each record's `mGmdResPath` (`cResPath<rGUIMessage>`) with `nDDOIO::readData`: in the file, each path is stored with the [rGUIMessage](rGUIMessage.md) DTI id (the first at 0xc). The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/ui/gui_cmn/ui/00_param/same_letter_list.repgmdlist` (944 bytes): 117 records of `cReplaceWardGmdList` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

Every member (1) is a type the dump does not print, and no extractor JSON names them: no value to show.

## Data model

A list of message packages, by path, that take part in a word replacement (`same_letter_list.repgmdlist`, 117 packages). *(inferred: the names and the file name)*

<!-- data-model:generated begin -->
The classes `rReplaceWardGmdList` holds its data in: 2 types with 1 field; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rReplaceWardGmdList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cReplaceWardGmdList`](../../data-classes/gui-and-text/cReplaceWardGmdList.md) | One message package whose words are replaced. *(inferred)* | `MtObject` | 1 |
| `rReplaceWardGmdList::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rReplaceWardGmdList`

No data members.

### Nested types

#### `rReplaceWardGmdList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cReplaceWardGmdList` | 1 | 16 | [`cReplaceWardGmdList`](../../data-classes/gui-and-text/cReplaceWardGmdList.md) |

### Other resources it names

- [`rGUIMessage`](rGUIMessage.md)

### Readers

- `sGUIExt::loadResidentResource` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- `sGUIExt::setSameWordMap` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rReplaceWardGmdList`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 117 records of `cReplaceWardGmdList` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 0 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 117 | 117 | 117 | 117 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/ui/#_param/*.repgmdlist` | 1 | 117 |

#### Field values

No field holds a printed value.

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/ui/gui_cmn/ui/00_param/same_letter_list.repgmdlist`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rGUIMessage](rGUIMessage.md) | member `mGmdResPath` (`cResPath<rGUIMessage>`); DTI in files: 117 in the one file |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Algorithms

Paths are game paths without [extension](../../glossary.md#extension), backslash-separated, stored beside the DTI id that picks the class.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/ui/00_param/same_letter_list.repgmdlist` | 944 | `ui/gui_cmn/ui/00_param` |
| `ui/gui_cmn.arc:ui\00_param\same_letter_list` | 640 packed, 944 unpacked | `ui` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/gui_cmn/ui/00_param/same_letter_list.repgmdlist.json`](/client/02030004-v2/ui/gui_cmn/ui/00_param/same_letter_list.repgmdlist.json).
