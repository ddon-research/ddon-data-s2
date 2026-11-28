---
status: reconstructed
---

# rStageConnect

How the parts of a stage connect: connector points (type, position, part number, map group) and the connections between them, each a start, a goal and a list of indices *([inferred](../../glossary.md#inferred) from the members of `rStageConnect::Data` and `Connect`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.scc` |
| Version | `DATA_VERSION` 1 (`u32` at 0x4, after the magic `scc\0`) |
| [DTI](../../glossary.md#dti) id | `0x170feb3e` |
| Base chain | `rStageConnect : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rStageConnect.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 46 loose files; 46 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: absent |
| Load | 46 of 46 files |
| Save | 46 of 46 round-trip through a derived save |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rStageConnect::load` (0x6be430, a [recorded body](../../glossary.md#body)) reads through an `MtDataReader`:

1. `u32` magic, 0x636373 (`scc\0`), and `u32` version, 1.
2. A `u32` count, then per `Data`: `mType` (`u32`), `mPos` (three floats), `mPartsNo` and `mMapGroup` (`u32`), into `mpConnectorArray` and `mConnectorNum`.
3. A `u32` count, then per `Connect`: `mIndexNum` (`u32`), then a `u32` count and that many `s16` into `mIndex[6]`, into `mpConnectionArray` and `mConnectionNum`. `mStart` and `mGoal` are not read from the file.

The game cannot write these files: the class inherits `cResource::save`.

## Sample values

`nativePC/rom/stage/st0565/st0565/scr/st0565/etc/st0565.scc` (2,160 bytes): 100 records in the extractor's `ConnectionArray` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `Goal` | `Index` | `IndexNum` | `Start` |
| --- | --- | --- | --- |
| 0 | [-1, -1, -1, -1, …] (6) | 6 | 0 |
| 0 | [-1, -1, -1, -1, …] (6) | 6 | 0 |
| 0 | [-1, -1, -1, -1, …] (6) | 6 | 0 |
| 0 | [-1, -1, -1, -1, …] (6) | 6 | 0 |
| 0 | [0, -1, -1, -1, …] (6) | 6 | 1 |

## Data model

<!-- data-model:generated begin -->
The classes `rStageConnect` holds its data in, from the DWARF layout records: 6 types with 12 fields, 6 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rStageConnect.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`nMarker::cMarkerInfo`](../../data-classes/stage-and-map/nMarker.cMarkerInfo.md) |  | `MtObject` | 4 |
| `rStageConnect::Connect` |  | `MtObject` | 4 |
| `rStageConnect::Connect::MyDTI` |  | `MtDTI` | 0 |
| `rStageConnect::Data` |  | `MtObject` | 4 |
| `rStageConnect::Data::MyDTI` |  | `MtDTI` | 0 |
| `rStageConnect::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rStageConnect`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpConnectorArray` | `rStageConnect::Data*` |  |  |
| 0x78 | `mConnectorNum` | `u32` |  |  |
| 0x80 | `mpConnectionArray` | `rStageConnect::Connect*` |  |  |
| 0x88 | `mConnectionNum` | `u32` |  |  |

### Nested types

#### `rStageConnect::Connect`

A class of 32 bytes (0x20); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStart` | `s16` |  |  |
| 0xa | `mGoal` | `s16` |  |  |
| 0xc | `mIndex` | `s16[6]` |  |  |
| 0x18 | `mIndexNum` | `u32` |  |  |

#### `rStageConnect::Connect::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageConnect::Data`

A class of 48 bytes (0x30); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mType` | `u32` |  |  |
| 0x10 | `mPos` | `MtVector3` | 16 |  |
| 0x20 | `mPartsNo` | `u32` |  |  |
| 0x24 | `mMapGroup` | `u32` |  |  |

#### `rStageConnect::Data::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageConnect::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `nMarker::cMarkerInfo` | 4 | 80 | [`nMarker::cMarkerInfo`](../../data-classes/stage-and-map/nMarker.cMarkerInfo.md) |

### Readers

- `nMarker::cMarkerInfo::MyDTI::newInstance` (`shared/nMarker.cpp`)
- `nQuest::cQuestMarker::getMarkerInfo` (`shared/nQuest.cpp`)
- `nQuest::cQuestMarker::getMarkerInfoPtr` (`shared/nQuest.cpp`)
- `sMarker::getFieldAreaAdjoinMarkerInfo` (`rCharacterEditCameraParam/sMarker.cpp`)
- `sMarker::getFieldAreaAdjoinMarkerInfoFromCache` (`rCharacterEditCameraParam/sMarker.cpp`)
- `sMarker::getMarkerInfoFieldArea` (`rCharacterEditCameraParam/sMarker.cpp`)
- `sMarker::getMarkerInfoStage` (`rCharacterEditCameraParam/sMarker.cpp`)
- `sMarker::getMarkerInfoStageWarp` (`rCharacterEditCameraParam/sMarker.cpp`)
- `sMarker::getStageAdjoinMarkerInfo` (`rCharacterEditCameraParam/sMarker.cpp`)
- `sMarker::getStageWarpAdjoinMarkerInfo` (`rCharacterEditCameraParam/sMarker.cpp`)
- `save` (`derived/rStageConnect.save.cpp`)
- `uGUIMap::getNearPlayerPosCalc` (`rCharacterEditCameraParam/uGUIMap.cpp`)
- `~MtTypedArray` (`rCharacterEditCameraParam/sMarker.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rStageInfo](rStageInfo.md) | 4 paths in 4 of 24 sampled files |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `stage/*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0565/st0565/scr/st0565/etc/st0565.scc` | 2,160 | `stage/st0565/st0565/scr/st0565/etc` |
| `nativePC/rom/stage/st0821/st0821/scr/st0821/etc/st0821.scc` | 1,780 | `stage/st0821/st0821/scr/st0821/etc` |
| `stage/st0565/st0565.arc:scr\st0565\etc\st0565` | 184 packed, 2,160 unpacked | `nativePC/rom/stage/st0565` |
