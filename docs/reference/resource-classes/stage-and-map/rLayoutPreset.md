---
status: reconstructed
---

# rLayoutPreset

A table of layout presets: a keyword, a control type and an id per entry *([inferred](../../glossary.md#inferred) from the members of `cLayoutPreset`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.lop` |
| Version | 5 (`u32` at 0x0, `getDataVersion()`) |
| [DTI](../../glossary.md#dti) id | `0x61300877` |
| [Base chain](../../glossary.md#base-chain) | `rLayoutPreset : rTbl2<cLayoutPreset> : rTbl2Base : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rLayoutPreset.h`](/recompilation/src/DD_ONLINE/prog/rLayoutPreset.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (`loadData`; the [rTbl2](../../glossary.md#rtbl2) template's `load` and `loadCore`); save: absent |
| Load | 1 of 1 file |
| Save | derived 1 of 1 (the load inverted) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table with the default `loadCore`: the version 5, a `u32` count, then the records. `rLayoutPreset::loadData` (0x69ca60, a [recorded body](../../glossary.md#recorded-body)) reads each `cLayoutPreset` through `nDDOIO::readData`: `mKeyword`, `mCtrlType`, `mID`. The template's `rTbl2<cLayoutPreset>::load` is at 0x1a9ac20 and its `loadCore` at 0x1a9ad30.

## Sample values

`nativePC/rom/base/param/preset.lop` (6,570 bytes): 386 records of `cLayoutPreset` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mKeyword` † | `mCtrlType` | `mID` |
| --- | --- | --- |
| "em010100" | 32 | 65792 |
| "em010101" | 32 | 65793 |
| "em010102" | 32 | 65794 |
| "em010103" | 32 | 65795 |
| "em010104" | 32 | 65796 |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 386 values compared.

## Data model

The layout preset table lists 386 presets, each a keyword with a control type (always 32) and an id. The names show this much; what uses a preset is not traced here.

<!-- data-model:generated begin -->
The classes `rLayoutPreset` holds its data in: 2 types with 3 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rLayoutPreset.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cLayoutPreset`](../../data-classes/stage-and-map/cLayoutPreset.md) | A preset: a keyword with a control type and an id. | `MtObject` | 3 |
| `rLayoutPreset::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rLayoutPreset`

No data members.

### Nested types

#### `rLayoutPreset::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cLayoutPreset` | 3 | 24 | [`cLayoutPreset`](../../data-classes/stage-and-map/cLayoutPreset.md) |

### Readers

- `cLayoutSetEnemy::createUnitEnemy` (`recompilation/src/DD_ONLINE/prog/cLayoutSetEnemy.cpp`)
- `cLayoutSetEnemy::getEnemySetTblIndex` (`recompilation/src/DD_ONLINE/prog/cLayoutSetEnemy.cpp`)
- `cLayoutSetEnemy::setLayoutUnitSever` (`recompilation/src/DD_ONLINE/prog/cLayoutSetEnemy.cpp`)
- `sSetManager::loadCmnResource` (`recompilation/src/DD_ONLINE/prog/sSetManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rLayoutPreset`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 386 records of `cLayoutPreset` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 386 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 386 | 386 | 386 | 386 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/base/param/*.lop` | 1 | 386 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mCtrlType` | 0x10 | 386 | 1 | `32` | `32` | `32` (386) |
| `mID` | 0x14 | 386 | 386 | `65792` | `1048837` | `100096` (1), `100352` (1), `102400` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/base/param/preset.lop`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `base.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/base/param/preset.lop` | 6,570 | `base/param` |
| `base.arc:param\preset` | 1,400 packed, 6,570 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/base/param/preset.lop.json`](/client/02030004-v2/base/param/preset.lop.json).
