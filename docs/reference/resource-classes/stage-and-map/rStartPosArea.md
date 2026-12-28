---
status: reconstructed
---

# rStartPosArea

A table from start positions to area ids for one [stage](../../glossary.md#stage) *([inferred](../../glossary.md#inferred) from the members `mStartPosNo` and `mAreaId` of `cStartPosArea`)*. The client has one, for stage st0100.

## At a glance

| | |
| --- | --- |
| Extension | `.sta` |
| Version | 0 (`u32` at 0x0, compared by `rTbl2<T>::loadRoot` with `getDataVersion()`) |
| [DTI](../../glossary.md#dti) id | `0x55b04125` |
| [Base chain](../../glossary.md#base-chain) | `rStartPosArea : rTbl2<cStartPosArea> : rTbl2Base : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rStartPosArea.h`](/recompilation/src/DD_ONLINE/prog/rStartPosArea.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | derived 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2](../../formats/rtbl2.md) table loads through `rTbl2<cStartPosArea>::load` (0x1aa9300, rendered) and `loadCore` (0x1aa9410), which call `rStartPosArea::loadData` (0x6c4bd0, rendered) once per record: `mStartPosNo`, then `mAreaId`. The game cannot write the table; the derived save inverts the load.

## Sample values

`nativePC/rom/ui/gui_cmn/scr/st0100/etc/st0100.sta` (800 bytes): 198 records of `cStartPosArea` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mStartPosNo` | `mAreaId` |
| --- | --- |
| 0 | 1 |
| 1 | 1 |
| 2 | 1 |
| 3 | 1 |
| 4 | 1 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 396 values compared.

## Data model

Start-position areas say which area of the world each start position lies in: 198 start positions, each with an area id from 1 to 11. The area ids are those of [rLandInfo](rLandInfo.md), so 1 is Hidell Plains and 5 Dowe Valley.

<!-- data-model:generated begin -->
The classes `rStartPosArea` holds its data in: 2 types with 2 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rStartPosArea.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cStartPosArea`](../../data-classes/stage-and-map/cStartPosArea.md) | Which area a start position lies in. | `MtObject` | 2 |
| `rStartPosArea::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rStartPosArea`

No data members.

### Nested types

#### `rStartPosArea::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cStartPosArea` | 2 | 16 | [`cStartPosArea`](../../data-classes/stage-and-map/cStartPosArea.md) |

### Readers

- `sGUIExt::loadResidentResource` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- `sGUIExt::setLoadingAreaNo` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rStartPosArea`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 198 records of `cStartPosArea` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 396 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 198 | 198 | 198 | 198 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/scr/st#/etc/*.sta` | 1 | 198 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mStartPosNo` | 0x8 | 198 | 198 | `0` | `197` | `0` (1), `1` (1), `10` (1) |
| `mAreaId` | 0xa | 198 | 11 | `1` (Hidell Plains) | `11` (Eastern Zandora) | `5` (Dowe Valley) (29), `1` (Hidell Plains) (27), `4` (Volden Mines) (21) |

The names come from the game's message files (`area_list.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/ui/gui_cmn/scr/st0100/etc/st0100.sta`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | `ui/gui_cmn.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/scr/st0100/etc/st0100.sta` | 800 | `ui/gui_cmn/scr/st0100/etc` |
| `ui/gui_cmn.arc:scr\st0100\etc\st0100` | 424 packed, 800 unpacked | `nativePC/rom/ui` |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/gui_cmn/scr/st0100/etc/st0100.sta.json`](/client/02030004-v2/ui/gui_cmn/scr/st0100/etc/st0100.sta.json).
