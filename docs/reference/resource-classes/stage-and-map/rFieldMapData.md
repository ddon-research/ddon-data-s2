---
status: reconstructed
---

# rFieldMapData

The points the map screen shows for a field or a [stage](../../glossary.md#stage): each with a type, message ids, a stage, a point on the map and a position in the world, and whether the wide map shows it *([inferred](../../glossary.md#inferred) from the members of `rFieldMapData::Data` and from the files' folders, `ui/02_map` and `scr/lm`, landmarks)*.

## At a glance

| | |
| --- | --- |
| Extension | `.fmd` |
| Version | `DATA_VERSION` 18 (`u32` at 0x4, after the magic `fmd\0`) |
| [DTI](../../glossary.md#dti) id | `0x34ff7212` |
| [Base chain](../../glossary.md#base-chain) | `rFieldMapData : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rFieldMapData.h`](/recompilation/src/DD_ONLINE/prog/rFieldMapData.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 77 loose files; 77 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 77 of 77 files |
| Save | derived 77 of 77 (the load inverted); the class has no save of its own |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rFieldMapData::load` (0x678fd0, a [recorded body](../../glossary.md#recorded-body)) reads through an `MtDataReader`:

1. `u32` magic, 0x646d66 (`fmd\0`).
2. `u32` version, equal to `DATA_VERSION`, 18.
3. A `u32` count, then that many `Data` records, each read by `Data::load`, into `mpArrayData` and `mArrayDataNum`. A record holds `mType`, `mMessId`, `mSpotMessId`, `mID`, `mStageNo`, `mPoint` (two floats), `mWorldPos`, `mDispWideMap`, `mVersion` and `mQuestId`.

The game cannot write these files: `rFieldMapData` inherits `cResource::save`, which returns false.

## Sample values

`nativePC/rom/scr/lm/landMarkField01/scr/lm/landMarkField01.fmd` (8,499 bytes): 207 records of `rFieldMapData::Data` (80 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mType` | 7 | 7 | 7 | 7 | 7 |
| `mMessId` | 460 | 461 | 462 | 530 | 463 |
| `mSpotMessId` | 0 | 0 | 0 | 0 | 0 |
| `mID` | 0 | 0 | 0 | 0 | 0 |
| `mStageNo` | -1 | -1 | -1 | -1 | -1 |
| `mPoint` † | {X: 18.4617, Y: 41.0114} | {X: 7.54099, Y: 41.4917} | {X: 22.0522, Y: 33.437} | {X: 26.8317, Y: 26.47} | {X: 28.865, Y: 46.0005} |
| `mWorldPos` † | {X: -115383, Y: 3853.83, Z: -89885.7} | {X: -224590, Y: 0.007813, Z: -85082.9} | {X: -79477.8, Y: 5835.24, Z: -165630} | {X: -31683.2, Y: 14600.8, Z: -235300} | {X: -11350.2, Y: 11805.4, Z: -39994.7} |
| `mDispWideMap` | true | true | true | false | true |

The first 8 of 10 members. † [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 1,242 values compared.

## Data model

Field map data is what the field map draws on top of the terrain: text labels, caves, doors, area warps, water lines and other markers, 797 over 77 files. Each marker has a kind, a message, a position on the map and in the world, and a [quest](../../glossary.md#quest) that makes it appear; a door or cave can name the stage it leads to. Quest 1, which ddon-extractor names Resolutions and Omens through the quest [GMD](../../glossary.md#gmd), shows most of them.

<!-- data-model:generated begin -->
The classes `rFieldMapData` holds its data in: 3 types with 10 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rFieldMapData.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rFieldMapData::Data` | A marker on the field map: a text, a cave, a door, an area warp and the like. | `MtObject` | 10 |
| `rFieldMapData::Data::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rFieldMapData::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rFieldMapData`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArrayData` | `rFieldMapData::Data*` |  | The markers, 797 over 77 files. |
| 0x78 | `mArrayDataNum` | `u32` |  | Their count. |

### Nested types

#### `rFieldMapData::Data`

A class of 80 bytes (0x50); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mType` | `u32` |  | The marker's kind, 0 to 18; ddon-extractor names them (a lead): 7 text ×265, 11 cave ×131, 17 door ×74, 18 area warp ×71. |
| 0xc | `mMessId` | `s32` |  | Its text, a message number, -1 (none, 91) to 965 *(inferred: the name)*. |
| 0x10 | `mSpotMessId` | `u32` |  | Always 0. |
| 0x14 | `mID` | `u32` |  | An object id, `om` numbers such as 522154 and 511150 (0 in 264) *(inferred: the values match `cSetInfoOm::mUnitID`)*. |
| 0x18 | `mStageNo` | `s32` |  | The stage a door or cave leads to: -1 (775), 406, 200 (The White Dragon Temple), 510. |
| 0x1c | `mPoint` | `MtFloat2` | 8 | Its position on the map, 2 to 70 in both axes *(inferred: map units, from the range)*. |
| 0x30 | `mWorldPos` | `MtVector3` | 16 | Its position in the world. |
| 0x40 | `mDispWideMap` | `bool` |  | Shown on the wide map too; 120 markers *(inferred: the name)*. |
| 0x44 | `mVersion` | `u32` |  | Always 0. |
| 0x48 | `mQuestId` | `u32` |  | The quest that shows the marker: 1 (431), 20170 (The Village of Soldiers), 20040 (Exploring the Den of Monsters); ddon-extractor resolves them through the quest GMD (1 → Resolutions and Omens). |

#### `rFieldMapData::Data::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rFieldMapData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `sGUIExt::cMap::loadTextureNormal` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rFieldMapData`, which the export leaves out
- `uGUIMap::updateLandMarkerInfo` (`recompilation/src/DD_ONLINE/prog/uGUIMap.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 797 records of `rFieldMapData::Data` in 77 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 4,782 values compared in 77 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 77 | 797 | 1 | 4 | 207 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/ui/#_map/map/field#/field#_m#_#_#/ui/#_map/map/field#/*.fmd` | 63 | 321 |
| `nativePC/rom/ui/#_map/map/sfield#/sfield#_m#_#_#/ui/#_map/map/sfield#/*.fmd` | 10 | 53 |
| `nativePC/rom/scr/lm/landMarkField#/scr/lm/*.fmd` | 3 | 321 |
| `nativePC/rom/ui/gui_cmn/scr/st#/etc/*.fmd` | 1 | 102 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mType` | 0x8 | 797 | 12 | `0` | `18` | `7` (265), `11` (131), `17` (74) |
| `mMessId` | 0xc | 797 | 274 | `-1` | `965` | `-1` (91), `497` (6), `499` (6) |
| `mSpotMessId` | 0x10 | 797 | 1 | `0` | `0` | `0` (797) |
| `mID` | 0x14 | 797 | 38 | `0` | `522781` | `0` (264), `522154` (69), `511150` (61) |
| `mStageNo` | 0x18 | 797 | 7 | `-1` | `800` | `-1` (775), `406` (6), `200` (4) |
| `mDispWideMap` | 0x40 | 797 | 2 |  |  | `false` (677), `true` (120) |
| `mVersion` | 0x44 | 797 | 1 | `0` | `0` | `0` (797) |
| `mQuestId` | 0x48 | 797 | 11 | `0` | `20220` | `1` (431), `0` (106), `20170` (56) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/scr/lm/landMarkField01/scr/lm/landMarkField01.fmd`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `ui/02_map/map/*.arc`, `scr/lm/*.arc` and `ui/gui_cmn.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/scr/lm/landMarkField01/scr/lm/landMarkField01.fmd` | 8,499 | `scr/lm/landMarkField01/scr/lm` |
| `nativePC/rom/ui/02_map/map/field003/field003_m00_0100_0000/ui/02_map/map/field003/field003_m00_0100_0000.fmd` | 381 | `ui/02_map/map/field003/…` |
| `ui/gui_cmn.arc:scr\st0100\etc\st0100` | 2,560 packed, 4,194 unpacked | `nativePC/rom/ui` |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/scr/lm/landMarkField01/scr/lm/landMarkField01.fmd.json`](/client/02030004-v2/scr/lm/landMarkField01/scr/lm/landMarkField01.fmd.json).
