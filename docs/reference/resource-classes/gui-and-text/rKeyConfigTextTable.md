---
status: reconstructed
---

# rKeyConfigTextTable

The rows of the key configuration screen: per key assignment its id, the message that describes it, its sort order and the message of its group *([inferred](../../glossary.md#inferred) from the members and the file name `KeyConfigTextTable`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.kctt` |
| Version | 1: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 1 in the one file |
| [DTI](../../glossary.md#dti) id | `0x48dd2e14` |
| [Base chain](../../glossary.md#base-chain) | `rKeyConfigTextTable : rTbl2<nKeyConfigTextTable::cKeyText> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rKeyConfigTextTable.h`](/recompilation/src/DD_ONLINE/prog/rKeyConfigTextTable.h) |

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

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (79), then the records. `loadData` (0x690df0) reads four `u32` values into each `cKeyText`: `mKeyCustom`, `mDetailMsgId`, `mSortNo`, `mGroupMsgId`. The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/ui/uGUIKeyConfig/ui/00_param/KeyConfigTextTable.kctt` (1,272 bytes): 79 records of `nKeyConfigTextTable::cKeyText` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mKeyCustom` | `mDetailMsgId` | `mSortNo` | `mGroupMsgId` | `mSerialNumber` | `mCustomSortNo` |
| --- | --- | --- | --- | --- | --- |
| 28 | 0 | 1000 | 0 | 0 | 0 |
| 29 | 1 | 1001 | 0 | 0 | 0 |
| 30 | 2 | 1002 | 0 | 0 | 0 |
| 31 | 3 | 1003 | 0 | 0 | 0 |
| 32 | 4 | 1040 | 0 | 0 | 0 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 316 values compared.

## Data model

The key configuration screen's rows: each assignable action, its description and the heading it is listed under, in display order.

<!-- data-model:generated begin -->
The classes `rKeyConfigTextTable` holds its data in: 3 types with 6 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rKeyConfigTextTable.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`nKeyConfigTextTable::cKeyText`](../../data-classes/gui-and-text/nKeyConfigTextTable.cKeyText.md) | One assignable action of the key configuration screen. *(inferred)* | `cUIObject` | 6 |
| `rKeyConfigTextTable::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rKeyConfigTextTable`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x80 | `mSortedArray` | `nKeyConfigTextTable::KeyTexts` |  | The actions, sorted for the screen. *(inferred: the name)* |

### Nested types

#### `rKeyConfigTextTable::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cUIObject` | 0 | 8 | [`cUIObject`](../../data-classes/gui-and-text/cUIObject.md) |
| `nKeyConfigTextTable::cKeyText` | 6 | 32 | [`nKeyConfigTextTable::cKeyText`](../../data-classes/gui-and-text/nKeyConfigTextTable.cKeyText.md) |

### Readers

- `CustomPredicate` (`recompilation/src/DD_ONLINE/prog/rKeyConfigTextTable.cpp`)
- `GroupPredicate` (`recompilation/src/DD_ONLINE/prog/rKeyConfigTextTable.cpp`)
- `nKeyConfigTextTable::CustomPredicate` (`recompilation/src/DD_ONLINE/prog/rKeyConfigTextTable.cpp`)
- `nKeyConfigTextTable::GroupPredicate` (`recompilation/src/DD_ONLINE/prog/rKeyConfigTextTable.cpp`)
- `nMenuKeyConfig::KeyListItems::getDetail` (`recompilation/src/DD_ONLINE/prog/nMenuKeyConfig.cpp`)
- `nMenuKeyConfig::KeyListItems::getGroupId` (`recompilation/src/DD_ONLINE/prog/nMenuKeyConfig.cpp`)
- `nMenuKeyConfig::KeyListItems::getKeyCustom` (`recompilation/src/DD_ONLINE/prog/nMenuKeyConfig.cpp`)
- `nMenuKeyConfig::KeyListItems::getKeyCustomData` (`recompilation/src/DD_ONLINE/prog/nMenuKeyConfig.cpp`)
- `nMenuKeyConfig::KeyListItems::getOption` (`recompilation/src/DD_ONLINE/prog/nMenuKeyConfig.cpp`)
- `nMenuKeyConfig::KeyListItems::getOverlapSerialNumber` (`recompilation/src/DD_ONLINE/prog/nMenuKeyConfig.cpp`)
- `nMenuKeyConfig::KeyListItems::getSerialNumber` (`recompilation/src/DD_ONLINE/prog/nMenuKeyConfig.cpp`)
- `nMenuKeyConfig::KeyListItems::getState` (`recompilation/src/DD_ONLINE/prog/nMenuKeyConfig.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rKeyConfigTextTable`, which the export leaves out
- `uGUIKeyConfig::getResTextTable` (`recompilation/src/DD_ONLINE/prog/uGUIKeyConfig.cpp`)
- `uGUIKeyConfig::setupAfterLoad` (`recompilation/src/DD_ONLINE/prog/uGUIKeyConfig.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 79 records of `nKeyConfigTextTable::cKeyText` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 316 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 79 | 79 | 79 | 79 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/ui/uGUIKeyConfig/ui/#_param/*.kctt` | 1 | 79 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mKeyCustom` | 0x8 | 79 | 79 | `1` | `129` | `1` (1), `10` (1), `105` (1) |
| `mDetailMsgId` | 0xc | 79 | 79 | `0` | `80` | `0` (1), `1` (1), `10` (1) |
| `mSortNo` | 0x10 | 79 | 79 | `1000` | `4403` | `1000` (1), `1001` (1), `1002` (1) |
| `mGroupMsgId` | 0x14 | 79 | 4 | `0` | `3` | `2` (29), `0` (18), `1` (16) |
| `mSerialNumber` | 0x18 | 79 | 1 | `0` | `0` | `0` (79) |
| `mCustomSortNo` | 0x1c | 79 | 1 | `0` | `0` | `0` (79) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/ui/uGUIKeyConfig/ui/00_param/KeyConfigTextTable.kctt`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/uGUIKeyConfig/ui/00_param/KeyConfigTextTable.kctt` | 1,272 | `ui/uGUIKeyConfig/ui/00_param` |
| `ui/uGUIKeyConfig.arc:ui\00_param\KeyConfigTextTable` | 512 packed, 1,272 unpacked | `ui` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/uGUIKeyConfig/ui/00_param/KeyConfigTextTable.kctt.json`](/client/02030004-v2/ui/uGUIKeyConfig/ui/00_param/KeyConfigTextTable.kctt.json).
