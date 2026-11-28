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
| Base chain | `rGUIMapSetting : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rGUIMapSetting.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 232 loose files; 232 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 232 of 232 files |
| Save | 232 of 232 round-trip through its own save |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rGUIMapSetting::load` (0x67cb30, a [recorded body](../../glossary.md#body)) reads through `nDDOIO::readData`:

1. `u32` magic, `DATA_MAGIC`.
2. `u32` version, 6 (the constant at 0x67cb91).
3. `mCenter` (two floats), `mFloorBaseId`, `mFloorBaseSizeId`, `mTextureNumX`, `mTextureNumY`, `mRect`, `mFoundationScale`, `mOffsetPosX`, `mOffsetPosY` and `mUseIdTex`.
4. `mArray` through `nDDOIO::readMtArray`: a count, then `cData` entries, each read by `cData::load` ([vtable slot](../../glossary.md#vtable-slot) 6, the entry, counted from 0, of the class's virtual function table that a call through a base-class pointer reaches): a shape (`mpShape`, an `AreaHitShape`, of `mShapeType`), `mFloorId` and `mVisible`.

`rGUIMapSetting::save` (0x67cd50, a harness-verified body) writes the same, with version 6, and each entry through `cData::save`.

## Sample values

`nativePC/rom/ui/02_map/map/field000/field000_m00/ui/02_map/map/field000/field000_m00.gmp` (206 bytes): 1 record in the extractor's `Array` list. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 |
| --- | --- |
| `FloorId` | 0 |
| `Shape` | {AngleFlag: false, CheckAngle: 0, CheckRange: 0, CheckToward: 0, …} |
| `ShapeName` | "AreaHitShape" |
| `ShapeType` | 1 |

## Data model

<!-- data-model:generated begin -->
The classes `rGUIMapSetting` holds its data in, from the DWARF layout records: 7 types with 25 fields, 6 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rGUIMapSetting.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`AreaHitShape`](../../data-classes/stage-and-map/AreaHitShape.md) |  | `MtObject` | 9 |
| [`nZone::ShapeInfoArea`](../../data-classes/stage-and-map/nZone.ShapeInfoArea.md) |  | `nZone::ShapeInfoBase` | 6 |
| [`nZone::ShapeInfoOBB`](../../data-classes/stage-and-map/nZone.ShapeInfoOBB.md) |  | `nZone::ShapeInfoBase` | 4 |
| `rGUIMapSetting::MyDTI` |  | `MtDTI` | 0 |
| `rGUIMapSetting::cData` |  | `MtObject` | 4 |
| `rGUIMapSetting::cData::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rGUIMapSetting`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mArray` | `MtTypedArray<rGUIMapSetting::cData>` | 32 |  |
| 0x90 | `mCenter` | `MtFloat2` | 8 |  |
| 0x98 | `mRect` | `MtRect` | 16 |  |
| 0xa8 | `mFloorBaseId` | `s32` |  |  |
| 0xac | `mFloorBaseSizeId` | `u32` |  |  |
| 0xb0 | `mTextureNumX` | `u32` |  |  |
| 0xb4 | `mTextureNumY` | `u32` |  |  |
| 0xb8 | `mFoundationScale` | `f32` |  |  |
| 0xbc | `mOffsetPosX` | `f32` |  |  |
| 0xc0 | `mOffsetPosY` | `f32` |  |  |
| 0xc4 | `mUseIdTex` | `bool` |  |  |

### Nested types

#### `rGUIMapSetting::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rGUIMapSetting::cData`

A class of 32 bytes (0x20); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpShape` | `AreaHitShape*` |  |  |
| 0x10 | `mShapeType` | `s32` |  |  |
| 0x14 | `mFloorId` | `u32` |  |  |
| 0x18 | `mVisible` | `bool` |  |  |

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

- `AHShapeBox::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapeBoxRotate::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapeCone::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapeCylinder::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapePolygon::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapeSphere::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapeTriangle::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AreaHitShape::MyDTI::newInstance` (`shared/cAreaHit.cpp`)
- `cAreaHit::copyShape` (`shared/cAreaHit.cpp`)
- `cGUIFloorManager::add` (`shared/cGUIFloorManager.cpp`)
- `cGUIFloorManager::cParam::setResource` (`shared/cGUIFloorManager.cpp`)
- `cGroupParam::cLifeArea::load` (`shared/rLayoutGroupParam.cpp`)
- `cGroupParam::cLifeArea::save` (`shared/rLayoutGroupParam.cpp`)
- `cGroupParam::isKillAreaInside` (`shared/rLayoutGroupParam.cpp`)
- `cGroupParam::load` (`shared/rLayoutGroupParam.cpp`)
- `cScenario::copyData` (`shared/cScenario.cpp`)
- `cScenario::getAreaShape` (`shared/cScenario.cpp`)
- `cScenario::setAreaShape` (`shared/cScenario.cpp`)
- `cSoundLayoutInfo::getOriginalShape` (`shared/uSoundZoneBase.cpp`)
- `cZoneMultiStack::isContactShape` (`shared/cZoneListenerMulti.cpp`)
- `nDDOIO::readMtArray` (`rGUIMapSetting/rGUIMapSetting.cpp`)
- `nDDOIO::readMtArray` (`shared/rStageCustomPartsEx.cpp`)
- `nSoundZone::getShapeFromZoneLayout` (`shared/nSoundZone.cpp`)
- `nZone::ShapeInfoAABB::copy` (`shared/nZone.cpp`)
- `nZone::ShapeInfoAABB::movePosition` (`shared/nZone.cpp`)
- and 41 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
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
