---
status: reconstructed
---

# rGUIDogmaOrb

One page of the Dogma Orb board: per element its parameter type, id and value, the orbs it costs and its icon; one file per board and job tier (`dgmorbres_<pl|pawn>_<n>_br<m>`) *([inferred](../../glossary.md#inferred) from the members and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.dgm` |
| Version | 1: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 1 in 40 of 40 files |
| [DTI](../../glossary.md#dti) id | `0x7cb7ef59` |
| [Base chain](../../glossary.md#base-chain) | `rGUIDogmaOrb : rTbl2<cGUIDogmaOrbRes> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rGUIDogmaOrb.h`](/recompilation/src/DD_ONLINE/prog/rGUIDogmaOrb.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 40 loose; 40 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 40 of 40 files |
| Save | own 0; derived 40 of 40 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (8 in 32 of 40 files), then the records. `loadData` (0x67be60) reads each `cGUIDogmaOrbRes` with `nDDOIO::readData`: `mElementId`, `mParamType`, `mParamId`, `mParamValue`, `mRequireOrb`, `mIconNo`. The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/ui/uGUIDogmaOrb/ui/00_param/orb_devote/dgmorbres_pawn_1_br1.dgm` (200 bytes): 8 records of `cGUIDogmaOrbRes` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mElementId` | `mParamType` | `mParamId` | `mParamValue` | `mRequireOrb` | `mIconNo` |
| --- | --- | --- | --- | --- | --- |
| 169 | 1 | 0 | 30 | 10 | 0 |
| 170 | 9 | 232 | 2 | 30 | 1 |
| 171 | 2 | 0 | 20 | 10 | 2 |
| 172 | 1 | 0 | 50 | 25 | 3 |
| 173 | 1 | 0 | 60 | 40 | 4 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 48 values compared.

## Data model

The dogma orb board, one file per board and page (40 files, for players and [pawns](../../glossary.md#pawn)): each element costs orbs and gives a reward, a stat raise or an ability. *(inferred: the names and the file names)*

<!-- data-model:generated begin -->
The classes `rGUIDogmaOrb` holds its data in: 2 types with 6 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rGUIDogmaOrb.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cGUIDogmaOrbRes`](../../data-classes/gui-and-text/cGUIDogmaOrbRes.md) | One element of the dogma orb board: what it gives and the orbs it costs. *(inferred)* | `MtObject` | 6 |
| `rGUIDogmaOrb::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rGUIDogmaOrb`

No data members.

### Nested types

#### `rGUIDogmaOrb::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cGUIDogmaOrbRes` | 6 | 32 | [`cGUIDogmaOrbRes`](../../data-classes/gui-and-text/cGUIDogmaOrbRes.md) |

### Readers

- the reconstruction's [derived save](../../glossary.md#derived-save) of `rGUIDogmaOrb`, which the export leaves out
- `uGUIDogmaOrb::loadResource` (`recompilation/src/DD_ONLINE/prog/uGUIDogmaOrb.cpp`)
- `uGUIDogmaOrb::setOrbInfo` (`recompilation/src/DD_ONLINE/prog/uGUIDogmaOrb.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 296 records of `cGUIDogmaOrbRes` in 40 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 1,776 values compared in 40 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 40 | 296 | 5 | 8 | 8 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/ui/uGUIDogmaOrb/ui/#_param/orb_devote/*.dgm` | 40 | 296 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mElementId` | 0x8 | 296 | 296 | `1` | `296` | `1` (1), `10` (1), `100` (1) |
| `mParamType` | 0xc | 296 | 17 | `1` | `19` | `2` (61), `1` (39), `9` (32) |
| `mParamId` | 0x10 | 296 | 21 | `0` | `245` | `0` (251), `227` (3), `228` (3) |
| `mParamValue` | 0x14 | 296 | 27 | `0` | `100000` | `2` (60), `3` (34), `5` (31) |
| `mRequireOrb` | 0x18 | 296 | 66 | `0` | `5000` | `30` (14), `15` (13), `1500` (13) |
| `mIconNo` | 0x1c | 296 | 128 | `0` | `127` | `0` (4), `1` (4), `10` (4) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/ui/uGUIDogmaOrb/ui/00_param/orb_devote/dgmorbres_pawn_1_br1.dgm`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 40 loaded by the harness |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 40 in `lng_jpn.lrc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/uGUIDogmaOrb/ui/00_param/orb_devote/dgmorbres_pawn_1_br1.dgm` | 200 | `ui/uGUIDogmaOrb/ui/00_param/orb_devote` |
| `nativePC/rom/ui/uGUIDogmaOrb/ui/00_param/orb_devote/dgmorbres_pl_2_br2.dgm` | 200 | `ui/uGUIDogmaOrb/ui/00_param/orb_devote` |
| `ui/uGUIDogmaOrb.arc:ui\00_param\orb_devote\dgmorbres_pawn_2_br1` | 104 packed, 200 unpacked | `ui` |

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/uGUIDogmaOrb/ui/00_param/orb_devote/dgmorbres_pawn_1_br1.dgm.json`](/client/02030004-v2/ui/uGUIDogmaOrb/ui/00_param/orb_devote/dgmorbres_pawn_1_br1.dgm.json).
