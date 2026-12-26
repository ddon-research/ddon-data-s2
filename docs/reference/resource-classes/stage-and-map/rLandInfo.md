---
status: reconstructed
---

# rLandInfo

The list of lands, each with the areas it holds: the level above areas in the world's hierarchy *([inferred](../../glossary.md#inferred) from the members `mLandId` and `mAreaArray` of `mAreaId`s)*.

## At a glance

| | |
| --- | --- |
| Extension | `.lai` |
| Version | 2 (`u32` at 0x4, after the magic `LAI\0`) |
| [DTI](../../glossary.md#dti) id | `0x00e36e23` |
| [Base chain](../../glossary.md#base-chain) | `rLandInfo : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rLandInfo.h`](/recompilation/src/DD_ONLINE/prog/rLandInfo.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 file |
| Save | own 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rLandInfo::load` (0x6923b0) reads through an `MtDataReader`:

1. `u32` magic, 0x49414C (`LAI\0`).
2. `u32` version, 2.
3. `mLandInfo` through `nDDOIO::readMtArray`: a count, then per `cLandInfo` its `mLandId` (`u32`) and `mAreaArray`, a count and one `u32` `mAreaId` per `cLandAreaInfo`.

`rLandInfo::save` (0x692270, a [harness-verified body](../../glossary.md#harness-verified)) writes the same fields in the same order.

## Sample values

`nativePC/rom/game_common/scr/land_list.lai` (104 bytes): 3 records in the extractor's `LandInfo` list. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `AreaArray` | `LandId` | `LandName` |
| --- | --- | --- |
| [12 entries] | 1 | {En: "Lestania", Jp: "Lestania"} |
| [1 entries] | 2 | {En: "Bloodbane Isle", Jp: "Bloodbane Isle"} |
| [4 entries] | 3 | {En: "Phindym", Jp: "Phindym"} |

## Data model

Land info is the top of the world's geography: three lands, [Lestania](../../glossary.md#lestania), Bloodbane Isle and Phindym, and the 17 areas that make them up, from Hidell Plains (1) to the later ones. The other tables name areas by these ids.

<!-- data-model:generated begin -->
The classes `rLandInfo` holds its data in: 5 types with 3 fields; of the types, its own code names 5 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rLandInfo.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rLandInfo::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rLandInfo::cLandInfo` | A land (Lestania, Bloodbane Isle, Phindym) and its areas. | `MtObject` | 2 |
| `rLandInfo::cLandInfo::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rLandInfo::cLandInfo::cLandAreaInfo` | One area of a land. | `MtObject` | 1 |
| `rLandInfo::cLandInfo::cLandAreaInfo::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rLandInfo`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mLandInfo` | `MtTypedArray<rLandInfo::cLandInfo>` | 32 | The lands, 3. |

### Nested types

#### `rLandInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rLandInfo::cLandInfo`

A class of 48 bytes (0x30); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mLandId` | `u32` |  | The land: 1 Lestania, 2 Bloodbane Isle, 3 Phindym (ddon-extractor's names from the GMD). |
| 0x10 | `mAreaArray` | `MtTypedArray<rLandInfo::cLandInfo::cLandAreaInfo>` | 32 | The land's areas, 17 in all. |

#### `rLandInfo::cLandInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rLandInfo::cLandInfo::cLandAreaInfo`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mAreaId` | `u32` |  | An area, 1 to 17: 1 Hidell Plains, 2 Breya Coast, 3 Mysree Forest, 4 Volden Mines, 5 Dowe Valley. |

#### `rLandInfo::cLandInfo::cLandAreaInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `sGame::createAreaInfoResource` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- `sGame::getEnableAreaNumInLand` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- `sGame::getLandId` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- `sGame::getLandIdFromIdx` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 3 records in 1 file. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 3 | 3 | 3 | 3 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/scr/*.lai` | 1 | 3 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `AreaArray[].AreaId` |  | 17 | 17 | `1` | `17` | `1` (1), `10` (1), `11` (1) |
| `AreaArray[].AreaName.En` |  | 17 | 17 |  |  | `"Betland Plains"` (1), `"Bloodbane Isle"` (1), `"Breya Coast"` (1) |
| `AreaArray[].AreaName.Jp` |  | 17 | 17 |  |  | `"Betland Plains"` (1), `"Bloodbane Isle"` (1), `"Breya Coast"` (1) |
| `LandId` |  | 3 | 3 | `1` | `3` | `1` (1), `2` (1), `3` (1) |
| `LandName.En` |  | 3 | 3 |  |  | `"Bloodbane Isle"` (1), `"Lestania"` (1), `"Phindym"` (1) |
| `LandName.Jp` |  | 3 | 3 |  |  | `"Bloodbane Isle"` (1), `"Lestania"` (1), `"Phindym"` (1) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `LandAreaInfo` | 17 |
| `LandInfo` | 3 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/scr/land_list.lai`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `game_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/scr/land_list.lai` | 104 | `game_common/scr` |
| `game_common.arc:scr\land_list` | 64 packed, 104 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/scr/land_list.lai.json`](/client/02030004-v2/game_common/scr/land_list.lai.json).
