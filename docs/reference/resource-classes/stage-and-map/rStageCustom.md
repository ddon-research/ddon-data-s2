---
status: reconstructed
---

# rStageCustom

Which set of parts a customizable [stage](../../glossary.md#stage) uses, and the areas it has: a reference to one parts resource ([rStageCustomParts](rStageCustomParts.md) or [rStageCustomPartsEx](rStageCustomPartsEx.md)) and a list of areas with an area number, a filter and a group *([inferred](../../glossary.md#inferred) from the members `mprParts` and `rStageCustom::Area`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sca` |
| Version | `DATA_VERSION` 9 (`u32` at 0x4, after the magic `sca\0`) |
| [DTI](../../glossary.md#dti) id | `0x59f75535` |
| [Base chain](../../glossary.md#base-chain) | `rStageCustom : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rStageCustom.h`](/recompilation/src/DD_ONLINE/prog/rStageCustom.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 159 loose files; 159 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 159 of 159 files |
| Save | own 159 of 159 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rStageCustom::load` (0x6f2960, a [harness-verified body](../../glossary.md#harness-verified)) reads through an `MtDataReader`:

1. `u32` magic, 0x616373 (`sca\0`), and `u32` version, 9.
2. A string of up to 64 characters: the parts resource's class name. When it is not empty, the load finds its DTI with `MtDTI::from(name, cResource::DTI)`, reads a second string, the path, and creates the parts resource at once with `sResource::create(dti, path, MODE_BLOCKING)` into `mprParts`.
3. A `u32` count, then that many `Area` records, each by `Area::load`: `mAreaNo` (`s8`), `mFilterNo` (`u8`), `mGroupNo` (`s32`).
4. `setPartsResNumber` sets `mPartsDataNo`.

`rStageCustom::save` (0x6f2c10, a [harness-verified](../../glossary.md#harness-verified) body) writes the magic, the version, the parts reference and the areas.

## Sample values

`nativePC/rom/stage/st0500/st0500/scr/st0500/etc/st0500.sca` (96 bytes): 6 records in the extractor's `ArrayArea` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `AreaName` | `AreaNo` | `FilterNo` | `GroupNo` |
| --- | --- | --- | --- |
| {En: "Farana Plains", Jp: "Farana Plains"} | 15 | 0 | -1 |
| {En: "Mysree Grove", Jp: "Mysree Grove"} | 6 | 0 | -1 |
| {En: "Deenan Woods", Jp: "Deenan Woods"} | 7 | 0 | -1 |
| {En: "Volden Mines", Jp: "Volden Mines"} | 4 | 0 | -1 |
| {En: "Betland Plains", Jp: "Betland Plains"} | 8 | 0 | -1 |

## Data model

A customizable stage is built from interchangeable parts, and this file is its plan: the parts resource to build from ([rStageCustomParts](rStageCustomParts.md) or [rStageCustomPartsEx](rStageCustomPartsEx.md)), created as soon as the file loads, and the list of areas, each with an area number, a filter and a layout group. 159 stages have one. [How a stage is put together](../../../explanation/resources/stage-structure.md) shows how the three files work together.

<!-- data-model:generated begin -->
The classes `rStageCustom` holds its data in: 6 types with 28 fields; of the types, its own code names 4 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rStageCustom.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rStageCustom::Area` | One area of the stage: which area number, filter and layout group it uses. | `MtObject` | 3 |
| `rStageCustom::Area::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rStageCustom::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| [`rStageCustomParts::Info`](rStageCustomParts.md) | A part of the stage, from the parts resource `mprParts` names. | `MtObject` | 24 |

### Fields of `rStageCustom`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mprParts` | `rStageCustomParts*` |  | The parts resource (`rStageCustomParts` or `rStageCustomPartsEx`): a class name and a path, created at once with `MODE_BLOCKING`. |
| 0x78 | `mpArrayArea` | `rStageCustom::Area*` |  | The areas, each by `Area::load`. |
| 0x80 | `mArrayAreaNum` | `u32` |  | Their count. |
| 0x84 | `mPartsDataNo` | `s32` |  | Not in the file: set by `setPartsResNumber` after the areas *(inferred: which parts data the stage uses)*. |

### Nested types

#### `rStageCustom::Area`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mAreaNo` | `s8` |  | The area's number, an `s8`: a part's `rStageCustomParts::Info::mAreaNo` *(inferred: the names)*. |
| 0x9 | `mFilterNo` | `u8` |  | The filter it uses, a `u8` index into the parts' filters *(inferred: the name)*. |
| 0xc | `mGroupNo` | `s32` |  | The layout group of the area, an `s32` *(inferred: the name)*. |

#### `rStageCustom::Area::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageCustom::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cResPathBase` | 1 | 8 | [`cResPathBase`](../../data-classes/stage-and-map/cResPathBase.md) |
| `cResPathEx` | 0 | 8 | [`cResPathEx`](../../data-classes/stage-and-map/cResPathEx.md) |
| `rStageCustomParts::Info` | 24 | 832 | [`rStageCustomParts::Info`](rStageCustomParts.md) |

### Other resources it names

- [`rStageCustomParts`](rStageCustomParts.md)

### Readers

- `cStageCtrl::createCustomArea` (`recompilation/src/DD_ONLINE/prog/cStageCtrl.cpp`)
- `rStageCustomParts::getInfo` (`recompilation/src/DD_ONLINE/prog/rStageCustomParts.cpp`)
- `rStageCustomParts::searchInfo` (`recompilation/src/DD_ONLINE/prog/rStageCustomParts.cpp`)
- `rStageCustomPartsEx::getInfo` (`recompilation/src/DD_ONLINE/prog/rStageCustomPartsEx.cpp`)
- `rStageCustomPartsEx::searchInfo` (`recompilation/src/DD_ONLINE/prog/rStageCustomPartsEx.cpp`)
- `uStagePartsCtrl::addAndLoadSplitArc` (`recompilation/src/DD_ONLINE/prog/uStageParts.cpp`)
- `uStagePartsCtrl::getAreaSize` (`recompilation/src/DD_ONLINE/prog/uStageParts.cpp`)
- `uStagePartsCtrl::getMdlSdlPath` (`recompilation/src/DD_ONLINE/prog/uStageParts.cpp`)
- `uStagePartsCtrl::getPartsEdgePos` (`recompilation/src/DD_ONLINE/prog/uStageParts.cpp`)
- `uStagePartsCtrl::getPartsGroupNo` (`recompilation/src/DD_ONLINE/prog/uStageParts.cpp`)
- `uStagePartsCtrl::getSplitBgmInfo` (`recompilation/src/DD_ONLINE/prog/uStageParts.cpp`)
- `uStagePartsCtrl::getStartPos` (`recompilation/src/DD_ONLINE/prog/uStageParts.cpp`)
- `uStagePartsCtrl::setResource` (`recompilation/src/DD_ONLINE/prog/uStageParts.cpp`)
- `uStagePartsCtrl::uStageCustomCtrlSetup` (`recompilation/src/DD_ONLINE/prog/uStageParts.cpp`)
- `uStagePartsCtrl::uStageCustomCtrlUpdateLightFog` (`recompilation/src/DD_ONLINE/prog/uStageParts.cpp`)
- `uStagePartsCtrl::uStageCustomCtrlUpdateOccluder` (`recompilation/src/DD_ONLINE/prog/uStageParts.cpp`)
- `uStagePartsMdl::loadResource` (`recompilation/src/DD_ONLINE/prog/uStageParts.cpp`)
- `uStagePartsMdl::setup` (`recompilation/src/DD_ONLINE/prog/uStageParts.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 912 records in 159 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 159 | 912 | 1 | 5 | 22 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/stage/st#/st#/scr/st#/etc/*.sca` | 159 | 912 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `AreaName.En` |  | 637 | 17 |  |  | `"Hidell Plains"` (63), `"Breya Coast"` (45), `"Mergoda Ruins"` (45) |
| `AreaName.Jp` |  | 637 | 17 |  |  | `"Hidell Plains"` (63), `"Breya Coast"` (45), `"Mergoda Ruins"` (45) |
| `AreaNo` |  | 912 | 41 | `0` | `40` | `1` (63), `0` (48), `12` (45) |
| `FilterNo` |  | 912 | 4 | `0` | `3` | `0` (845), `1` (48), `2` (18) |
| `GroupNo` |  | 912 | 11 | `-1` | `9` | `-1` (423), `0` (186), `1` (143) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `StageCustomArea` | 912 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/stage/st0500/st0500/scr/st0500/etc/st0500.sca`.

<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-stagecustom.mmd"
```

Green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rStageCustomPartsEx](rStageCustomPartsEx.md) | 23 paths in 23 of 24 sampled files; inner resource (154 on the harness) |
| loads | [rStageCustomParts](rStageCustomParts.md) | `rStageCustom::load` creates it; member `mprParts`; inner resource (5 on the harness) |
| named by | [rStageInfo](rStageInfo.md) | 13 paths in 12 of 24 sampled files |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `stage/*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0500/st0500/scr/st0500/etc/st0500.sca` | 96 | `stage/st0500/st0500/scr/st0500/etc` |
| `nativePC/rom/stage/st0810/st0810/scr/st0810/etc/st0810.sca` | 72 | `stage/st0810/st0810/scr/st0810/etc` |
| `stage/st0500/st0500.arc:scr\st0500\etc\st0500` | 80 packed, 96 unpacked | `nativePC/rom/stage/st0500` |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0500/st0500/scr/st0500/etc/st0500.sca.json`](/client/02030004-v2/stage/st0500/st0500/scr/st0500/etc/st0500.sca.json).
