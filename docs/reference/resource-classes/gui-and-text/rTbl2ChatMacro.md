---
status: reconstructed
---

# rTbl2ChatMacro

The chat macros: per macro its text, the chat command it runs and its help message. The shipped file is empty (no rows) *([inferred](../../glossary.md#inferred) from the members and the file name `chat_macro`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.tcm` |
| Version | 256: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 256 in the one file |
| [DTI](../../glossary.md#dti) id | `0x6ed89a4a` |
| [Base chain](../../glossary.md#base-chain) | `rTbl2ChatMacro : rTbl2<cTbl2ChatMacro> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rTbl2ChatMacro.h`](/recompilation/src/DD_ONLINE/prog/rTbl2ChatMacro.h) |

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

A default [rTbl2](../../formats/rtbl2.md) table: version and record count; the one file is 8 bytes with a count of 0. `loadData` (0x709210, a [recorded body](../../glossary.md#recorded-body)) reads each `cTbl2ChatMacro`: a string of up to 63 characters into a 64-byte buffer, copied into `mMacro` (`MtString`), then `mCmdId` and `mHelpMsgId` (`u32`). The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/ui/gui_cmn/ui/00_param/chat_macro.tcm` (8 bytes): 0 records of `cTbl2ChatMacro` (24 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

The file holds no record.

## Data model

The chat commands a player can type and their help texts. The one file of the season-2 client holds no records. *(inferred: the names)*

<!-- data-model:generated begin -->
The classes `rTbl2ChatMacro` holds its data in: 2 types with 3 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rTbl2ChatMacro.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cTbl2ChatMacro`](../../data-classes/gui-and-text/cTbl2ChatMacro.md) | One chat command: its text, the command it runs and its help. *(inferred)* | `MtObject` | 3 |
| `rTbl2ChatMacro::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rTbl2ChatMacro`

No data members.

### Nested types

#### `rTbl2ChatMacro::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cTbl2ChatMacro` | 3 | 24 | [`cTbl2ChatMacro`](../../data-classes/gui-and-text/cTbl2ChatMacro.md) |

### Readers

- `sGUIExt::cChatMacro::analyzeCmdPart` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- `sGUIExt::loadResidentResource` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rTbl2ChatMacro`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 0 records in 1 file. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 0 | 0 | 0 | 0 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/ui/#_param/*.tcm` | 1 | 0 |

#### Field values

No field holds a printed value.

#### Decoded sample

No file holds a record.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/ui/00_param/chat_macro.tcm` | 8 | `ui/gui_cmn/ui/00_param` |
| `ui/gui_cmn.arc:ui\00_param\chat_macro` | 16 packed, 8 unpacked | `ui` |

**See also:** how the game uses this class in [Friends, mail, chat and the Caplink](../../../explanation/features/social.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/gui_cmn/ui/00_param/chat_macro.tcm.json`](/client/02030004-v2/ui/gui_cmn/ui/00_param/chat_macro.tcm.json).
