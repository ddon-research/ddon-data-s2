---
status: reconstructed
---

# rGUIMapSetting

How the map screen lays out one map: its centre and rectangle, the floor base, how many textures tile it, scale and offsets, and a list of shapes per floor that mark regions *([inferred](../../glossary.md#inferred) from the member names; one file per map, in `ui/02_map/map`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.gmp` |
| Version | 6 (`u32` at 0x4, after `DATA_MAGIC`); the header's `DATA_VERSION` is 4, but the load compares with 6, and the files hold 6 |
| [DTI](../../glossary.md#dti) id | `0x2dcfba48` |
| [Base chain](../../glossary.md#base-chain) | `rGUIMapSetting : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rGUIMapSetting.h`](/recompilation/src/DD_ONLINE/prog/rGUIMapSetting.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 232 loose files; 232 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 232 of 232 files |
| Save | own 232 of 232 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rGUIMapSetting::load` (0x67cb30, a [recorded body](../../glossary.md#recorded-body)) reads through `nDDOIO::readData`:

1. `u32` magic, `DATA_MAGIC`.
2. `u32` version, 6 (the constant at 0x67cb91).
3. `mCenter` (two floats), `mFloorBaseId`, `mFloorBaseSizeId`, `mTextureNumX`, `mTextureNumY`, `mRect`, `mFoundationScale`, `mOffsetPosX`, `mOffsetPosY` and `mUseIdTex`.
4. `mArray` through `nDDOIO::readMtArray`: a count, then `cData` entries, each read by `cData::load` ([vtable slot](../../glossary.md#vtable-slot) 6, the entry, counted from 0, of the class's virtual function table that a call through a base-class pointer reaches): a shape (`mpShape`, an `AreaHitShape`, of `mShapeType`), `mFloorId` and `mVisible`.

`rGUIMapSetting::save` (0x67cd50, a [harness-verified](../../glossary.md#harness-verified) body) writes the same, with version 6, and each entry through `cData::save`.

## Sample values

`nativePC/rom/ui/02_map/map/field000/field000_m00/ui/02_map/map/field000/field000_m00.gmp` (206 bytes): 1 record in the extractor's `Array` list. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 |
| --- | --- |
| `FloorId` | 0 |
| `Shape` | {AngleFlag: false, CheckAngle: 0, CheckRange: 0, CheckToward: 0, …} |
| `ShapeName` | "AreaHitShape" |
| `ShapeType` | 1 |

## Data model

A map setting tells the map screen how to draw one map: where its centre is, how its textures tile and scale onto the world, and which floor to show where. The floors are the part with depth: each is an `AreaHitShape`, in every one of the 232 files an oriented box named `floor 0` to `floor 6`, and the screen shows the floor whose box the player stands in. The shapes are the same zone shapes [rLayoutGroupParamList](rLayoutGroupParamList.md) uses; [Zones and navigation](../../../explanation/resources/stage-zones-and-navigation.md) explains them.

<!-- data-model:generated begin -->
The classes `rGUIMapSetting` holds its data in: 7 types with 25 fields; of the types, its own code names 7 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rGUIMapSetting.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`AreaHitShape`](../../data-classes/stage-and-map/AreaHitShape.md) | The shape of a floor's region; in every file an OBB (type 9), named `floor 0` to `floor 6`. | `MtObject` | 9 |
| [`nZone::ShapeInfoArea`](../../data-classes/stage-and-map/nZone.ShapeInfoArea.md) | The box kind; not used by the 232 files. | `nZone::ShapeInfoBase` | 6 |
| [`nZone::ShapeInfoBase`](../../data-classes/stage-and-map/nZone.ShapeInfoBase.md) |  | `MtObject` | 2 |
| [`nZone::ShapeInfoOBB`](../../data-classes/stage-and-map/nZone.ShapeInfoOBB.md) | The oriented box of a floor region. | `nZone::ShapeInfoBase` | 4 |
| `rGUIMapSetting::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rGUIMapSetting::cData` | A floor of the map: the shape that selects it and whether it is shown. | `MtObject` | 4 |
| `rGUIMapSetting::cData::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rGUIMapSetting`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mArray` | `MtTypedArray<rGUIMapSetting::cData>` | 32 | The floor regions, 564 over 232 files. |
| 0x90 | `mCenter` | `MtFloat2` | 8 | The map's centre *(inferred: the name)*. |
| 0x98 | `mRect` | `MtRect` | 16 | The map's rectangle *(inferred: the name)*. |
| 0xa8 | `mFloorBaseId` | `s32` |  | The base floor *(inferred: the name)*. |
| 0xac | `mFloorBaseSizeId` | `u32` |  | The base floor's size class *(inferred: the name)*. |
| 0xb0 | `mTextureNumX` | `u32` |  | How many map textures tile it across *(inferred: the name)*. |
| 0xb4 | `mTextureNumY` | `u32` |  | How many tile it down *(inferred: the name)*. |
| 0xb8 | `mFoundationScale` | `f32` |  | The scale from world to map *(inferred: the name)*. |
| 0xbc | `mOffsetPosX` | `f32` |  | The map's X offset *(inferred: the name)*. |
| 0xc0 | `mOffsetPosY` | `f32` |  | The map's Y offset *(inferred: the name)*. |
| 0xc4 | `mUseIdTex` | `bool` |  | The map uses an id texture *(inferred: the name)*. |

### Nested types

#### `rGUIMapSetting::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rGUIMapSetting::cData`

A class of 32 bytes (0x20); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpShape` | `AreaHitShape*` |  | The floor's region, an `AreaHitShape` that `cData::load` reads with its type. |
| 0x10 | `mShapeType` | `s32` |  | The shape's type, 9 in every file *(the value from ddon-extractor's decoding)*. |
| 0x14 | `mFloorId` | `u32` |  | The floor the region selects, 0 to 6 (0 in 327). |
| 0x18 | `mVisible` | `bool` |  | The floor is shown *(inferred: the name)*. |

#### `rGUIMapSetting::cData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `AreaHitShape` | 9 | 80 | [`AreaHitShape`](../../data-classes/stage-and-map/AreaHitShape.md) |
| `nZone::ShapeInfoArea` | 6 | 112 | [`nZone::ShapeInfoArea`](../../data-classes/stage-and-map/nZone.ShapeInfoArea.md) |
| `nZone::ShapeInfoBase` | 2 | 16 | [`nZone::ShapeInfoBase`](../../data-classes/stage-and-map/nZone.ShapeInfoBase.md) |
| `nZone::ShapeInfoOBB` | 4 | 112 | [`nZone::ShapeInfoOBB`](../../data-classes/stage-and-map/nZone.ShapeInfoOBB.md) |

### Readers

- `AHShapeBox::operator=` (`recompilation/src/DD_ONLINE/prog/cAreaHitElement.cpp`)
- `AHShapeBoxRotate::operator=` (`recompilation/src/DD_ONLINE/prog/cAreaHitElement.cpp`)
- `AHShapeCone::operator=` (`recompilation/src/DD_ONLINE/prog/cAreaHitElement.cpp`)
- `AHShapeCylinder::operator=` (`recompilation/src/DD_ONLINE/prog/cAreaHitElement.cpp`)
- `AHShapePolygon::operator=` (`recompilation/src/DD_ONLINE/prog/cAreaHitElement.cpp`)
- `AHShapeSphere::operator=` (`recompilation/src/DD_ONLINE/prog/cAreaHitElement.cpp`)
- `AHShapeTriangle::operator=` (`recompilation/src/DD_ONLINE/prog/cAreaHitElement.cpp`)
- `cAreaHit::applyWorldOffset` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `cAreaHit::copyShape` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `cGUIFloorManager::add` (`recompilation/src/DD_ONLINE/prog/cGUIFloorManager.cpp`)
- `cGUIFloorManager::cParam::setResource` (`recompilation/src/DD_ONLINE/prog/cGUIFloorManager.cpp`)
- `cGUIFloorManager::getCenter` (`recompilation/src/DD_ONLINE/prog/cGUIFloorManager.cpp`)
- `cGUIFloorManager::getFloorBaseId` (`recompilation/src/DD_ONLINE/prog/cGUIFloorManager.cpp`)
- `cGUIFloorManager::getFloorIdFromPos` (`recompilation/src/DD_ONLINE/prog/cGUIFloorManager.cpp`)
- `cGroupParam::cLifeArea::copy` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cGroupParam::cLifeArea::load` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cGroupParam::cLifeArea::save` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cGroupParam::distNearLifeAreaCenter` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cGroupParam::initAreaHit` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cGroupParam::isKillAreaInside` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cGroupParam::isLifeAreaInside` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cGroupParam::isLoadAreaInside` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cGroupParam::load` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cGroupParam::setAreaOffset` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cScenario::copyData` (`recompilation/src/DD_ONLINE/prog/cScenario.cpp`)
- and 60 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 564 records in 232 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 232 | 564 | 0 | 1 | 39 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/ui/#_map/map/pd#/pd#_m#/ui/#_map/map/pd#/*.gmp` | 175 | 265 |
| `nativePC/rom/ui/#_map/map/rm#/rm#_m#/ui/#_map/map/rm#/*.gmp` | 40 | 266 |
| `nativePC/rom/ui/#_map/map/lb#/lb#_m#/ui/#_map/map/lb#/*.gmp` | 8 | 21 |
| `nativePC/rom/ui/#_map/map/field#/field#_m#/ui/#_map/map/field#/*.gmp` | 5 | 9 |
| `nativePC/rom/ui/#_map/map/sfield#/sfield#_m#/ui/#_map/map/sfield#/*.gmp` | 3 | 3 |
| `nativePC/rom/ui/#_map/map/pd#/pd_m_blank/ui/#_map/map/pd#/*.gmp` | 1 | 0 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `FloorId` |  | 564 | 7 | `0` | `6` | `0` (327), `1` (172), `2` (46) |
| `Shape.AngleFlag` |  | 564 | 1 |  |  | `false` (564) |
| `Shape.CheckAngle` |  | 564 | 1 | `0.0` | `0.0` | `0.0` (564) |
| `Shape.CheckRange` |  | 564 | 1 | `0.0` | `0.0` | `0.0` (564) |
| `Shape.CheckToward` |  | 564 | 1 | `0.0` | `0.0` | `0.0` (564) |
| `Shape.Name` |  | 564 | 7 |  |  | `"floor 0"` (327), `"floor 1"` (172), `"floor 2"` (46) |
| `Shape.ShapeType` |  | 564 | 1 | `9` | `9` | `9` (564) |
| `Shape.TowardFlag` |  | 564 | 1 |  |  | `false` (564) |
| `Shape.Zone.Decay` |  | 564 | 1 | `1.0` | `1.0` | `1.0` (564) |
| `Shape.Zone.DecayY` |  | 564 | 1 | `1.0` | `1.0` | `1.0` (564) |
| `Shape.Zone.DecayZ` |  | 564 | 1 | `1.0` | `1.0` | `1.0` (564) |
| `Shape.Zone.IsEnableExtendedDecay` |  | 564 | 1 |  |  | `false` (564) |
| `Shape.Zone.IsNativeData` |  | 564 | 1 |  |  | `false` (564) |
| `Shape.Zone.Obb.Coord.M1.W` |  | 564 | 1 | `0.0` | `0.0` | `0.0` (564) |
| `Shape.Zone.Obb.Coord.M1.X` |  | 564 | 55 | `-1.0` | `1.0` | `1.0` (453), `-1.0` (39), `0.946832` (6) |
| `Shape.Zone.Obb.Coord.M1.Y` |  | 564 | 4 | `-0.076029` | `0.003618` | `0.0` (561), `-0.068518` (1), `-0.076029` (1) |
| `Shape.Zone.Obb.Coord.M1.Z` |  | 564 | 53 | `-0.944689` | `1.0` | `0.0` (357), `-0.0` (137), `-0.321728` (6) |
| `Shape.Zone.Obb.Coord.M2.W` |  | 564 | 1 | `0.0` | `0.0` | `0.0` (564) |
| `Shape.Zone.Obb.Coord.M2.X` |  | 564 | 7 | `0.0` | `0.100662` | `0.0` (459), `-0.0` (99), `0.100662` (2) |
| `Shape.Zone.Obb.Coord.M2.Y` |  | 564 | 6 | `0.990105` | `1.0` | `1.0` (558), `0.992187` (2), `0.990105` (1) |
| `Shape.Zone.Obb.Coord.M2.Z` |  | 564 | 4 | `-0.02639` | `0.117273` | `0.0` (560), `0.073697` (2), `-0.02639` (1) |
| `Shape.Zone.Obb.Coord.M3.W` |  | 564 | 1 | `0.0` | `0.0` | `0.0` (564) |
| `Shape.Zone.Obb.Coord.M3.X` |  | 564 | 52 | `-1.0` | `0.944689` | `0.0` (494), `0.321728` (6), `0.302415` (4) |
| `Shape.Zone.Obb.Coord.M3.Y` |  | 564 | 5 | `-0.140328` | `0.057681` | `0.0` (494), `-0.0` (66), `-0.124757` (2) |
| `Shape.Zone.Obb.Coord.M3.Z` |  | 564 | 53 | `-1.0` | `1.0` | `1.0` (455), `-1.0` (39), `0.946832` (6) |
| `Shape.Zone.Obb.Coord.M4.W` |  | 564 | 1 | `1.0` | `1.0` | `1.0` (564) |
| `Shape.Zone.Obb.Coord.M4.X` |  | 564 | 513 | `-24073.828` | `22619.941` | `0.0` (13), `-14427.308` (4), `324.89786` (4) |
| `Shape.Zone.Obb.Coord.M4.Y` |  | 564 | 538 | `-11100.695` | `16007.902` | `50.0` (6), `-10.501587` (2), `-2027.9426` (2) |
| `Shape.Zone.Obb.Coord.M4.Z` |  | 564 | 536 | `-34136.43` | `81129.83` | `0.0` (6), `-11551.914` (2), `-1216.6663` (2) |
| `Shape.Zone.Obb.Extent.X` |  | 564 | 513 | `50.0` | `366707.25` | `50.0` (6), `3492.843` (5), `1181.9999` (4) |
| `Shape.Zone.Obb.Extent.Y` |  | 564 | 535 | `50.0` | `263341.25` | `50.0` (6), `1111.5781` (2), `12307.605` (2) |
| `Shape.Zone.Obb.Extent.Z` |  | 564 | 525 | `50.0` | `449449.66` | `50.0` (6), `2816.9634` (4), `2276.8728` (3) |
| `Shape.Zone.Padding` |  | 564 | 1 | `0.0` | `0.0` | `0.0` (564) |
| `ShapeName` |  | 564 | 1 |  |  | `"AreaHitShape"` (564) |
| `ShapeType` |  | 564 | 1 | `1` | `1` | `1` (564) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `GUIMapAreaHitShape` | 564 |
| `GUIMapSettingData` | 564 |
| `GUIMapZoneShapeInfoOBB` | 564 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/ui/02_map/map/field000/field000_m00/ui/02_map/map/field000/field000_m00.gmp`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | one entry per `ui/02_map/map/*/*.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/02_map/map/field000/field000_m00/ui/02_map/map/field000/field000_m00.gmp` | 206 | `ui/02_map/map/field000/field000_m00/…` |
| `nativePC/rom/ui/02_map/map/pd007/pd007_m15/ui/02_map/map/pd007/pd007_m15.gmp` | 911 | `ui/02_map/map/pd007/pd007_m15/…` |
| `ui/02_map/map/field000/field000_m00.arc:ui\02_map\map\field000\field000_m00` | 88 packed, 206 unpacked | `nativePC/rom/ui/02_map/map/field000` |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/02_map/map/field000/field000_m00/ui/02_map/map/field000/field000_m00.gmp.json`](/client/02030004-v2/ui/02_map/map/field000/field000_m00/ui/02_map/map/field000/field000_m00.gmp.json).
