---
status: reconstructed
---

# rEmblemColorTable

The colours a [clan](../../glossary.md#clan) emblem may use: one RGBA colour per row *([inferred](../../glossary.md#inferred) from the member and the file name `emblemColorTable` in `ui/02_clan`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ect` |
| Version | 3: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 3 in the one file |
| [DTI](../../glossary.md#dti) id | `0x05092448` |
| [Base chain](../../glossary.md#base-chain) | `rEmblemColorTable : rTbl2<cEmblemColorTable> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEmblemColorTable.h`](/recompilation/src/DD_ONLINE/prog/rEmblemColorTable.h) |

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

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (32), then the records. `loadData` (0x65cc30) reads four `s32` values, red, green, blue and alpha, and packs them into one word, `mColor.rgba`: red in the low byte, then green, blue, and alpha in the high byte. So each record is 16 bytes on disk and 4 in memory. The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/ui/menu_cmn/ui/02_clan/emblemColorTable.ect` (520 bytes): 32 records of `cEmblemColorTable` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mColorNo` |
| --- |
| 0 |
| 0 |
| 0 |
| 0 |
| 0 |

1 member the dump does not print and the extractor does not name is left out.

## Data model

The colours a clan emblem can be painted in, by number. *(inferred: the names)*

<!-- data-model:generated begin -->
The classes `rEmblemColorTable` holds its data in: 2 types with 2 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEmblemColorTable.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEmblemColorTable`](../../data-classes/gui-and-text/cEmblemColorTable.md) | One colour a clan emblem can take. *(inferred)* | `MtObject` | 2 |
| `rEmblemColorTable::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rEmblemColorTable`

No data members.

### Nested types

#### `rEmblemColorTable::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEmblemColorTable` | 2 | 16 | [`cEmblemColorTable`](../../data-classes/gui-and-text/cEmblemColorTable.md) |

### Readers

- `sGUIExt::getClanEmblemColor` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEmblemColorTable`, which the export leaves out
- `uGUIBase::loadResourceBase` (`recompilation/src/DD_ONLINE/prog/uGUIBase.cpp`)
- `uGUIEmblemEdit::evTabMove` (`recompilation/src/DD_ONLINE/prog/uGUIEmblemEdit.cpp`)
- `uGUIEmblemEdit::updateParts` (`recompilation/src/DD_ONLINE/prog/uGUIEmblemEdit.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 32 records of `cEmblemColorTable` in 1 file. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 32 | 32 | 32 | 32 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/ui/menu_cmn/ui/#_clan/*.ect` | 1 | 32 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mColorNo` | 0x8 | 32 | 1 | `0` | `0` | `0` (32) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/ui/menu_cmn/ui/02_clan/emblemColorTable.ect`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/menu_cmn/ui/02_clan/emblemColorTable.ect` | 520 | `ui/menu_cmn/ui/02_clan` |
| `ui/menu_cmn.arc:ui\02_clan\emblemColorTable` | 208 packed, 520 unpacked | `ui` |

**See also:** how the game uses this class in [Clans](../../../explanation/features/clans.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/menu_cmn/ui/02_clan/emblemColorTable.ect.json`](/client/02030004-v2/ui/menu_cmn/ui/02_clan/emblemColorTable.ect.json).
