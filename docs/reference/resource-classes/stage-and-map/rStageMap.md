---
status: reconstructed
---

# rStageMap

The map screen's description of each [stage](../../glossary.md#stage): its number, how many map parts it has, a vertical offset, flags and a list of per-part parameters *([inferred](../../glossary.md#inferred) from the members of `cStageMap` it reads)*. One table, `ui/gui_cmn/param/stage_map.smp`.

## At a glance

| | |
| --- | --- |
| Extension | `.smp` |
| Version | 1 (`u32` at 0x0, compared by `rTbl2<T>::loadRoot` with `getDataVersion()`) |
| [DTI](../../glossary.md#dti) id | `0x34ce45c5` |
| [Base chain](../../glossary.md#base-chain) | `rStageMap : rTbl2<cStageMap> : rTbl2Base : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rStageMap.h`](/recompilation/src/DD_ONLINE/prog/rStageMap.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: absent |
| Load | 1 of 1 file |
| Save | 1 of 1 [round-trips](../../glossary.md#round-trip) through a derived save |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2](../../formats/rtbl2.md) table loads through the shared `rTbl2<cStageMap>` machinery: `rTbl2<cStageMap>::load` (0x1aa88a0, rendered) reads the version and the record count, and `loadCore` (0x1aa89b0) calls the class's own `loadData` once per record.

`rStageMap::loadData` (0x6c3740, a [recorded body](../../glossary.md#recorded-body)) reads one `cStageMap`:

1. `mStageNo`, `mPartsNum`, `mOffsetY`, `mStageFlag`.
2. A `u32` count, then that many `cStageMap::cParam` records, each by `cParam::load`, added with `addParam`.

The game cannot write the table; the derived save inverts the load.

## Sample values

`nativePC/rom/ui/gui_cmn/param/stage_map.smp` (17,313 bytes): 181 records of `cStageMap` (56 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| `mStageNo` | `mPartsNum` | `mOffsetY` | `mStageFlag` | `mParamList` † |
| --- | --- | --- | --- | --- |
| 100 | 24 | 0 | 34 | [24 entries] |
| 200 | 1 | 0 | 0 | [1 entries] |
| 201 | 1 | 0 | 128 | [1 entries] |
| 202 | 1 | 0 | 1408 | [1 entries] |
| 203 | 1 | 0 | 0 | [1 entries] |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 543 values compared.

## Data model

The stage map tells the map screen how each stage is drawn: 181 stages, each with its parts and how they stack. A stage made of several parts ([Lestania](../../glossary.md#lestania) has 24) lists each part's area number, map model and the position where it joins the others, so the screen can lay the part maps out as one. The stage flags are the same bits as [rStageInfo](rStageInfo.md)'s, and `rStageMap::isField` and `isPartsStage` test them.

<!-- data-model:generated begin -->
The classes `rStageMap` holds its data in, from the DWARF layout records: 3 types with 9 fields, 3 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rStageMap.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cStageMap`](../../data-classes/stage-and-map/cStageMap.md) | One stage on the map screen: its parts and how they stack. | `MtObject` | 5 |
| [`cStageMap::cParam`](../../data-classes/stage-and-map/cStageMap.cParam.md) | One part of a stage on the map: its area, model and where it joins the others. | `MtObject` | 4 |
| `rStageMap::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rStageMap`

No data members.

### Nested types

#### `rStageMap::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cStageMap` | 5 | 56 | [`cStageMap`](../../data-classes/stage-and-map/cStageMap.md) |
| `cStageMap::cParam` | 4 | 48 | [`cStageMap::cParam`](../../data-classes/stage-and-map/cStageMap.cParam.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cStageMap::MyDTI::newInstance` (`rStageMap/rStageMap.cpp`)
- `cStageMap::cParam::MyDTI::newInstance` (`rStageMap/rStageMap.cpp`)
- `deleteData` (`rStageMap/rStageMap.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rStageMap/rStageMap.cpp`)
- `getDataNum` (`rStageMap/rStageMap.cpp`)
- `load` (`rStageMap/rStageMap.cpp`)
- `loadCore` (`rStageMap/rStageMap.cpp`)
- `save` (`derived/rStageMap.save.cpp`)
- `~MtTypedArray` (`rStageMap/rStageMap.cpp`)
- `~rTbl2` (`rStageMap/rStageMap.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 181 records of `cStageMap` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 543 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 181 | 181 | 181 | 181 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/param/*.smp` | 1 | 181 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mStageNo` | 0x8 | 181 | 181 | `100` | `733` | `100` (1), `101` (1), `200` (1) |
| `mPartsNum` | 0xa | 181 | 11 | `1` | `24` | `1` (95), `2` (21), `4` (18) |
| `mOffsetY` | 0xc | 181 | 3 | `-900` | `0` | `0` (163), `-400` (14), `-900` (4) |
| `mStageFlag` | 0x10 | 181 | 14 | `0` | `9216` | `8` (48), `1024` (38), `1032` (23) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/ui/gui_cmn/param/stage_map.smp`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | `ui/gui_cmn.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/param/stage_map.smp` | 17,313 | `ui/gui_cmn/param` |
| `ui/gui_cmn.arc:param\stage_map` | 2,936 packed, 17,313 unpacked | `nativePC/rom/ui` |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).
