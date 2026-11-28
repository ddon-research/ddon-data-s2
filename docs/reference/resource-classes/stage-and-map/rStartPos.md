---
status: reconstructed
---

# rStartPos

The places a player can enter a [stage](../../glossary.md#stage): per start position, a position, an angle and seven offset positions and angles *([inferred](../../glossary.md#inferred) from the members of `rStartPos::Info`; seven offsets would suit a party of up to eight, also inferred)*. One file per stage, beside its [rStageInfo](rStageInfo.md).

## At a glance

| | |
| --- | --- |
| Extension | `.stp` |
| Version | `DATA_VERSION` 2, as the [XFS](../../formats/xfs.md) minor version (`u16` at 0x6); the PC files are [XFS](../../glossary.md#xfs) 15.2 |
| [DTI](../../glossary.md#dti) id | `0x671f21da` |
| [Base chain](../../glossary.md#base-chain) | `rStartPos : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rStartPos.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 289 loose files; 289 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 289 of 289 files, after translation |
| Save | 289 of 289 [round-trip](../../glossary.md#round-trip) through its own save |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rStartPos::load` (0x707cd0, rendered) is one call: `MtSerializer::deserializeBinary` with version 2 and `MODE_STATE`, into the object itself ([XFS](../../formats/xfs.md)). The file fills `mInfoList`, an `MtArray` of `Info` objects, each with `mPos`, `mAng`, `mOfsPos[7]` and `mOfsAng[7]`. `rStartPos::save` (0x707d60, rendered) is `serializeBinary` with the same version and mode.

## Sample values

`nativePC/rom/stage/st0100/st0100/scr/st0100/etc/st0100.stp` (36,781 bytes): 198 records in the extractor's `InfoList` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `Ang` | `OfAng` | `OfPos` | `Pos` |
| --- | --- | --- | --- |
| 1.17358 | [0, 0, 0.070282, 0, …] (7) | [7 entries] | {X: -149569, Y: 5800.1, Z: -111420} |
| 3.00801 | [0, 0, 0, 0, …] (7) | [7 entries] | {X: -136810, Y: 3694.86, Z: -55095} |
| -2.1561 | [0, 0, 0, 0, …] (7) | [7 entries] | {X: -85189.4, Y: 4627.2, Z: -55884.7} |
| 0.194195 | [0, 0, 0, 0, …] (7) | [7 entries] | {X: -111111, Y: 3658.07, Z: -113483} |
| -0.274631 | [0, -0.188451, 0, 0, …] (7) | [7 entries] | {X: -92203.1, Y: 5879.16, Z: -127134} |

## Data model

Start positions are where players appear when they enter a stage: each record is a position and a facing, with seven more offsets for the rest of the party. A warp names its destination by a stage and a start position number (`cSetInfoOmWarp::mStartPosNo`, [rWarpLocation](rWarpLocation.md)'s `mPosNo`), and that number indexes this list.

<!-- data-model:generated begin -->
The classes `rStartPos` holds its data in, from the DWARF layout records: 3 types with 4 fields, 3 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rStartPos.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rStartPos::Info` | One start position with the slots of the party members around it. | `MtObject` | 4 |
| `rStartPos::Info::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rStartPos::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rStartPos`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mInfoList` | `MtArray` | 32 | The start positions; a warp's or a stage's start position number indexes it *(inferred: `cSetInfoOmWarp::mStartPosNo`)*. |

### Nested types

#### `rStartPos::Info`

A class of 192 bytes (0xc0); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mPos` | `MtVector3` | 16 | Where the player appears, in world units. |
| 0x20 | `mAng` | `f32` |  | The player's facing there *(inferred: the name)*. |
| 0x30 | `mOfsPos` | `MtVector3[7]` | 112 | Seven offsets for the others who arrive with the player *(inferred: a party of eight, from the count)*. |
| 0xa0 | `mOfsAng` | `f32[7]` |  | Their seven facings *(inferred: the name)*. |

#### `rStartPos::Info::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStartPos::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `rStageInfo::setStartPos` (`rStageInfo/rStageInfo.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded by | [rStageInfo](rStageInfo.md) | member `rStageInfo::mprStartPos` @0xd0; 27 paths in 24 of 24 sampled files; 289 on the harness |
| held by | [rArchive](../archive-and-container/rArchive.md) | one entry per `stage/st*.arc` |

## Layout differences

The PC files are 32-bit XFS: 4-byte offsets and smaller property records. The host converts them to the PS4 layout with `xfs::to_ps4` before the PS4 load reads them ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0100/st0100/scr/st0100/etc/st0100.stp` | 36,781 | `stage/st0100/st0100/scr/st0100/etc` |
| `nativePC/rom/stage/st0435/st0435/scr/st0435/etc/st0435.stp` | 1,085 | `stage/st0435/st0435/scr/st0435/etc` |
| `stage/st0100/st0100.arc:scr\st0100\etc\st0100` | 9,528 packed, 36,781 unpacked | `nativePC/rom/stage/st0100` |
