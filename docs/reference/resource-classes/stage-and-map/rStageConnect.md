---
status: reconstructed
---

# rStageConnect

How the parts of a [stage](../../glossary.md#stage) connect: connector points (type, position, part number, map group) and the connections between them, each a start, a goal and a list of indices *([inferred](../../glossary.md#inferred) from the members of `rStageConnect::Data` and `Connect`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.scc` |
| Version | `DATA_VERSION` 1 (`u32` at 0x4, after the magic `scc\0`) |
| [DTI](../../glossary.md#dti) id | `0x170feb3e` |
| [Base chain](../../glossary.md#base-chain) | `rStageConnect : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rStageConnect.h`](/recompilation/src/DD_ONLINE/prog/rStageConnect.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 46 loose files; 46 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 46 of 46 files |
| Save | derived 46 of 46 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rStageConnect::load` (0x6be430, a [recorded body](../../glossary.md#recorded-body)) reads through an `MtDataReader`:

1. `u32` magic, 0x636373 (`scc\0`), and `u32` version, 1.
2. A `u32` count, then per `Data`: `mType` (`u32`), `mPos` (three floats), `mPartsNo` and `mMapGroup` (`u32`), into `mpConnectorArray` and `mConnectorNum`.
3. A `u32` count, then per `Connect`: `mIndexNum` (`u32`), then a `u32` count and that many `s16` into `mIndex[6]`, into `mpConnectionArray` and `mConnectionNum`. `mStart` and `mGoal` are not read from the file.

The game cannot write these files: the class inherits `cResource::save`.

## Sample values

`nativePC/rom/stage/st0565/st0565/scr/st0565/etc/st0565.scc` (2,160 bytes): 100 records in the extractor's `ConnectionArray` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `Goal` | `Index` | `IndexNum` | `Start` |
| --- | --- | --- | --- |
| 0 | [-1, -1, -1, -1, …] (6) | 6 | 0 |
| 0 | [-1, -1, -1, -1, …] (6) | 6 | 0 |
| 0 | [-1, -1, -1, -1, …] (6) | 6 | 0 |
| 0 | [-1, -1, -1, -1, …] (6) | 6 | 0 |
| 0 | [0, -1, -1, -1, …] (6) | 6 | 1 |

## Data model

Stage connect describes the points where a stage's parts meet and the paths between them: connectors, each a typed point in a part and map group, and connections from one connector to another through up to six on the way. 46 files in the client *(inferred: the members' names)*.

<!-- data-model:generated begin -->
The classes `rStageConnect` holds its data in: 6 types with 12 fields; of the types, its own code names 6 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rStageConnect.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`nMarker::cMarkerInfo`](../../data-classes/stage-and-map/nMarker.cMarkerInfo.md) | A marker list: positions with control flags in one stage. | `MtObject` | 4 |
| `rStageConnect::Connect` | A connection from one connector to another through up to six others. | `MtObject` | 4 |
| `rStageConnect::Connect::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rStageConnect::Data` | A connector: a point of a given type in a stage part and map group. | `MtObject` | 4 |
| `rStageConnect::Data::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rStageConnect::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rStageConnect`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpConnectorArray` | `rStageConnect::Data*` |  | The connectors. |
| 0x78 | `mConnectorNum` | `u32` |  | Their count. |
| 0x80 | `mpConnectionArray` | `rStageConnect::Connect*` |  | The connections. |
| 0x88 | `mConnectionNum` | `u32` |  | Their count. |

### Nested types

#### `rStageConnect::Connect`

A class of 32 bytes (0x20); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStart` | `s16` |  | The connector the connection starts at, an index into `mpConnectorArray` *(inferred: the name)*. |
| 0xa | `mGoal` | `s16` |  | The connector it ends at *(inferred: the name)*. |
| 0xc | `mIndex` | `s16[6]` |  | Up to six connectors on the way *(inferred: the name)*. |
| 0x18 | `mIndexNum` | `u32` |  | How many of `mIndex` are used. |

#### `rStageConnect::Connect::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageConnect::Data`

A class of 48 bytes (0x30); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mType` | `u32` |  | The connector's kind *(inferred: the name)*. |
| 0x10 | `mPos` | `MtVector3` | 16 | Its position, in world units. |
| 0x20 | `mPartsNo` | `u32` |  | The stage part it is in *(inferred: the name)*. |
| 0x24 | `mMapGroup` | `u32` |  | The map group it is in *(inferred: the name)*. |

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

- `nQuest::cQuestMarker::getMarkerInfo` (`recompilation/src/DD_ONLINE/prog/nQuest.cpp`)
- `nQuest::cQuestMarker::getMarkerInfoPtr` (`recompilation/src/DD_ONLINE/prog/nQuest.cpp`)
- `sMarker::getFieldAreaAdjoinMarkerInfo` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `sMarker::getFieldAreaAdjoinMarkerInfoFromCache` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `sMarker::getMarkerInfoFieldArea` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `sMarker::getMarkerInfoStage` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `sMarker::getMarkerInfoStageWarp` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `sMarker::getStageAdjoinMarkerInfo` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- `sMarker::getStageWarpAdjoinMarkerInfo` (`recompilation/src/DD_ONLINE/prog/sMarker.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rStageConnect`, which the export leaves out
- `uGUIMap::getNearPlayerPosCalc` (`recompilation/src/DD_ONLINE/prog/uGUIMap.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 46 records in 46 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 46 | 46 | 1 | 1 | 1 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/stage/st#/st#/scr/st#/etc/*.scc` | 46 | 46 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `ConnectionArray[].Goal` |  | 5,621 | 1 | `0` | `0` | `0` (5,621) |
| `ConnectionArray[].Index` |  | 5,621 | 36 |  |  | `[-1, -1, -1, -1, -1, -1]` (3,970), `[0, -1, -1, -1, -1, -1]` (314), `[1, -1, -1, -1, -1, -1]` (184) |
| `ConnectionArray[].IndexNum` |  | 5,621 | 1 | `6` | `6` | `6` (5,621) |
| `ConnectionArray[].Start` |  | 5,621 | 7 | `0` | `6` | `0` (3,970), `1` (1,139), `2` (457) |
| `ConnectorArray[].MapGroup` |  | 308 | 7 | `0` | `6` | `1` (98), `0` (97), `2` (62) |
| `ConnectorArray[].PartsNo` |  | 308 | 14 | `0` | `14` | `1` (42), `2` (40), `6` (36) |
| `ConnectorArray[].Pos.X` |  | 308 | 280 | `-10400.62` | `16260.201` | `0.0` (16), `-12.822929` (4), `-6012.332` (3) |
| `ConnectorArray[].Pos.Y` |  | 308 | 247 | `-5598.5034` | `21007.34` | `0.0` (11), `5400.0` (5), `3000.0` (4) |
| `ConnectorArray[].Pos.Z` |  | 308 | 283 | `-114657.98` | `-3191.171` | `-27447.043` (4), `-43465.97` (4), `-14000.0` (3) |
| `ConnectorArray[].Type` |  | 308 | 2 | `0` | `3` | `0` (306), `3` (2) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `StageConnect` | 46 |
| `StageConnectConnect` | 5,621 |
| `StageConnectData` | 308 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/stage/st0565/st0565/scr/st0565/etc/st0565.scc`.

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

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0565/st0565/scr/st0565/etc/st0565.scc.json`](/client/02030004-v2/stage/st0565/st0565/scr/st0565/etc/st0565.scc.json).
