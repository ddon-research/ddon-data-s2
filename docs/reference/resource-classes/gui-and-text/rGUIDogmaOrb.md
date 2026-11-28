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
| Header | `recompilation/src/DD_ONLINE/prog/rGUIDogmaOrb.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 40 loose; 40 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 40 of 40 |
| Save | own 0; derived 40 of 40 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (8 in 32 of 40 files), then the records. `loadData` (0x67be60) reads each `cGUIDogmaOrbRes` with `nDDOIO::readData`: `mElementId`, `mParamType`, `mParamId`, `mParamValue`, `mRequireOrb`, `mIconNo`. The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/ui/uGUIDogmaOrb/ui/00_param/orb_devote/dgmorbres_pawn_1_br1.dgm` (200 bytes): 8 records of `cGUIDogmaOrbRes` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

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
The classes `rGUIDogmaOrb` holds its data in, from the DWARF layout records: 2 types with 6 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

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

- `allocData` (`shared/rTbl2.cpp`)
- `cGUIDogmaOrbRes::MyDTI::newInstance` (`rGUIDogmaOrb/rGUIDogmaOrb.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rGUIDogmaOrb/rGUIDogmaOrb.cpp`)
- `getDataNum` (`rGUIDogmaOrb/rGUIDogmaOrb.cpp`)
- `load` (`rGUIDogmaOrb/rGUIDogmaOrb.cpp`)
- `loadCore` (`rGUIDogmaOrb/rGUIDogmaOrb.cpp`)
- `save` (`derived/rGUIDogmaOrb.save.cpp`)
- `~rTbl2` (`rGUIDogmaOrb/rGUIDogmaOrb.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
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
