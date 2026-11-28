---
status: reconstructed
---

# rStageCustomPartsEx

The extended form of [rStageCustomParts](rStageCustomParts.md), used by most customizable stages: the same parameter, part and filter lists, with extended part and filter records (`InfoEx`, `FilterEx`) *(the `_ver2` file names suggest a second version of the format; inferred)*.

## At a glance

| | |
| --- | --- |
| Extension | `.scpx` |
| Version | `DATA_VERSION` 5 (`u32` at 0x4, after the magic `scpx`) |
| [DTI](../../glossary.md#dti) id | `0x685cfabf` |
| Base chain | `rStageCustomPartsEx : rStageCustomParts : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rStageCustomPartsEx.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 154 loose files; 154 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 154 of 154 files |
| Save | 154 of 154 round-trip through its own save |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rStageCustomPartsEx::load` (0x6c1390, a [harness-verified body](../../glossary.md#body)) reads through an `MtDataReader` of 4,096 bytes:

1. `u32` magic, 0x78706373 (`scpx`), and `u32` version, 5.
2. `mParam` by `Param::load`, as in the base.
3. A `u32` count, then that many `InfoEx` records by `InfoEx::load`, stored in the base's `mpArrayInfo` and `mArrayInfoNum`.
4. A `u32` count, then that many `FilterEx` records by `FilterEx::load`.

`rStageCustomPartsEx::save` (0x6c1b20, a recorded body) writes the same.

## Sample values

`nativePC/rom/stage/st0500/st0500/scr/pd/pd000/etc/pd000_ver2.scpx` (7,429 bytes): 24 records in the extractor's `ArrayInfo` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `AddVersion` | 0 | 0 | 0 | 0 | 0 |
| `AreaNo` | 0 | 1 | 2 | 3 | 4 |
| `AreaParamList` | [] | [] | [] | [] | [] |
| `Color` | {A: 255, B: 54, G: 0, R: 255} | {A: 255, B: 96, G: 139, R: 255} | {A: 255, B: 96, G: 180, R: 255} | {A: 255, B: 136, G: 176, R: 255} | {A: 255, B: 32, G: 128, R: 60} |
| `Comment` | "行き止まり部屋" | "行き止まり部屋" | "行き止まり通路" | "行き止まり部屋" | "つなぎ通路1" |
| `EfcColorZone` | 0 | 0 | 0 | 0 | 0 |
| `EfcCtrlZone` | 0 | 0 | 0 | 0 | 0 |
| `EffSbc1` | "scr\pd\pd000\collision\pd000_00e_00" | "scr\pd\pd000\collision\pd000_01e_00" | "scr\pd\pd000\collision\pd000_02e_00" | "scr\pd\pd000\collision\pd000_03e_00" | "scr\pd\pd000\collision\pd000_04e_00" |

The first 8 of 31 members.

## Data model

<!-- data-model:generated begin -->
The classes `rStageCustomPartsEx` holds its data in, from the DWARF layout records: 23 types with 74 fields, 17 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rStageCustomPartsEx.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`rStageCustomParts::Filter`](rStageCustomParts.md) |  | `MtObject` | 1 |
| [`rStageCustomParts::Info`](rStageCustomParts.md) |  | `MtObject` | 24 |
| `rStageCustomPartsEx::AreaParam` |  | `MtObject` | 5 |
| `rStageCustomPartsEx::AreaParam::MyDTI` |  | `MtDTI` | 0 |
| `rStageCustomPartsEx::ColorFog` |  | `MtObject` | 3 |
| `rStageCustomPartsEx::ColorFog::MyDTI` |  | `MtDTI` | 0 |
| `rStageCustomPartsEx::FilterEx` |  | `rStageCustomParts::Filter` | 2 |
| `rStageCustomPartsEx::FilterEx::MyDTI` |  | `MtDTI` | 0 |
| `rStageCustomPartsEx::HemiSphLight` |  | `MtObject` | 5 |
| `rStageCustomPartsEx::HemiSphLight::MyDTI` |  | `MtDTI` | 0 |
| `rStageCustomPartsEx::InfiLight` |  | `MtObject` | 3 |
| `rStageCustomPartsEx::InfiLight::MyDTI` |  | `MtDTI` | 0 |
| `rStageCustomPartsEx::InfoEx` |  | `rStageCustomParts::Info` | 2 |
| `rStageCustomPartsEx::InfoEx::MyDTI` |  | `MtDTI` | 0 |
| `rStageCustomPartsEx::MyDTI` |  | `MtDTI` | 0 |
| `rStageCustomPartsEx::Pattern` |  | `MtObject` | 4 |
| `rStageCustomPartsEx::Pattern::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rStageCustomPartsEx`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x9c | `mChangeFrame` | `f32` |  |  |
| 0xa0 | `mpArrayPattern` | `rStageCustomPartsEx::Pattern*` |  |  |
| 0xa8 | `mArrayPatternNum` | `u32` |  |  |
| 0xb0 | `mpArrayColorFog` | `rStageCustomPartsEx::ColorFog*` |  |  |
| 0xb8 | `mArrayColorFogNum` | `u32` |  |  |
| 0xc0 | `mpArrayHemiSphLight` | `rStageCustomPartsEx::HemiSphLight*` |  |  |
| 0xc8 | `mArrayHemiSphLightNum` | `u32` |  |  |
| 0xd0 | `mpArrayInfiLight` | `rStageCustomPartsEx::InfiLight*` |  |  |
| 0xd8 | `mArrayInfiLightNum` | `u32` |  |  |

### Nested types

#### `rStageCustomPartsEx::AreaParam`

A class of 64 bytes (0x40); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mUseAllFilter` | `bool` |  |  |
| 0xc | `mFilterNo` | `s32` |  |  |
| 0x10 | `mPatternNo` | `s32` |  |  |
| 0x18 | `mAreaHitShapeList` | `MtTypedArray<AreaHitShape>` | 32 |  |
| 0x38 | `mComment` | `MtString` | 8 |  |

#### `rStageCustomPartsEx::AreaParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageCustomPartsEx::ColorFog`

A class of 256 bytes (0x100); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mBase` | `cDayNightColorFogParam` | 112 |  |
| 0x80 | `mNight` | `cDayNightColorFogParam` | 112 |  |
| 0xf0 | `mComment` | `MtString` | 8 |  |

#### `rStageCustomPartsEx::ColorFog::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageCustomPartsEx::FilterEx`

A class of 88 bytes (0x58); bases [`rStageCustomParts::Filter`](rStageCustomParts.md).

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x48 | `mAddVersion` | `u32` |  |  |
| 0x50 | `mComment` | `MtString` | 8 |  |

#### `rStageCustomPartsEx::FilterEx::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageCustomPartsEx::HemiSphLight`

A class of 96 bytes (0x60); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mLightColor` | `MtVector3` | 16 |  |
| 0x20 | `mRevColor` | `MtVector3` | 16 |  |
| 0x30 | `mNightColor` | `MtVector3` | 16 |  |
| 0x40 | `mNightRevColor` | `MtVector3` | 16 |  |
| 0x50 | `mComment` | `MtString` | 8 |  |

#### `rStageCustomPartsEx::HemiSphLight::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageCustomPartsEx::InfiLight`

A class of 64 bytes (0x40); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mLightColor` | `MtVector3` | 16 |  |
| 0x20 | `mNightColor` | `MtVector3` | 16 |  |
| 0x30 | `mComment` | `MtString` | 8 |  |

#### `rStageCustomPartsEx::InfiLight::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageCustomPartsEx::InfoEx`

A class of 872 bytes (0x368); bases [`rStageCustomParts::Info`](rStageCustomParts.md).

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x340 | `mAddVersion` | `u32` |  |  |
| 0x348 | `mAreaParamList` | `MtTypedArray<rStageCustomPartsEx::AreaParam>` | 32 |  |

#### `rStageCustomPartsEx::InfoEx::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageCustomPartsEx::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageCustomPartsEx::Pattern`

A class of 32 bytes (0x20); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mColorFogNo` | `s32` |  |  |
| 0xc | `mHemiSphLightNo` | `s32` |  |  |
| 0x10 | `mInfiLightNo` | `s32` |  |  |
| 0x18 | `mComment` | `MtString` | 8 |  |

#### `rStageCustomPartsEx::Pattern::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `AreaHitShape` | 9 | 80 | [`AreaHitShape`](../../data-classes/stage-and-map/AreaHitShape.md) |
| `cDayNightColorFogParam` | 13 | 112 | [`cDayNightColorFogParam`](../../data-classes/stage-and-map/cDayNightColorFogParam.md) |
| `cResPathBase` | 1 | 8 | [`cResPathBase`](../../data-classes/stage-and-map/cResPathBase.md) |
| `cResPathEx` | 0 | 8 | [`cResPathEx`](../../data-classes/stage-and-map/cResPathEx.md) |
| `cWeatherObjectRes` | 0 | 8 | [`cWeatherObjectRes`](../../data-classes/shared/cWeatherObjectRes.md) |
| `nZone::ShapeInfoBase` | 2 | 16 | [`nZone::ShapeInfoBase`](../../data-classes/stage-and-map/nZone.ShapeInfoBase.md) |
| `rStageCustomParts::Filter` | 1 | 72 | [`rStageCustomParts::Filter`](rStageCustomParts.md) |
| `rStageCustomParts::Info` | 24 | 832 | [`rStageCustomParts::Info`](rStageCustomParts.md) |

### Readers

- `AHShapeBox::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapeBoxRotate::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapeCone::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapeCylinder::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapePolygon::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapeSphere::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapeTriangle::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AreaHitShape::MyDTI::newInstance` (`shared/cAreaHit.cpp`)
- `aStage::getColorFogPD` (`shared/aStage.cpp`)
- `aStage::getHemiSphLightPD` (`shared/aStage.cpp`)
- `aStage::getInfiLightPD` (`shared/aStage.cpp`)
- `cAreaHit::copyShape` (`shared/cAreaHit.cpp`)
- `cDayNightColorFogParam::MyDTI::newInstance` (`shared/uSkyFog.cpp`)
- `cGroupParam::cLifeArea::load` (`shared/rLayoutGroupParam.cpp`)
- `cGroupParam::cLifeArea::save` (`shared/rLayoutGroupParam.cpp`)
- `cGroupParam::isKillAreaInside` (`shared/rLayoutGroupParam.cpp`)
- `cGroupParam::load` (`shared/rLayoutGroupParam.cpp`)
- `cScenario::copyData` (`shared/cScenario.cpp`)
- `cScenario::getAreaShape` (`shared/cScenario.cpp`)
- `cScenario::setAreaShape` (`shared/cScenario.cpp`)
- `cSoundLayoutInfo::getOriginalShape` (`shared/uSoundZoneBase.cpp`)
- `cWeatherObjectRes::MyDTI::newInstance` (`shared/nWeather.cpp`)
- `cZoneMultiStack::isContactShape` (`shared/cZoneListenerMulti.cpp`)
- `nDDOIO::readMtArray` (`shared/rStageCustomPartsEx.cpp`)
- `nSoundZone::getShapeFromZoneLayout` (`shared/nSoundZone.cpp`)
- and 62 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-stagecustompartsex.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| names | [rScheduler](../event-and-camera/rScheduler.md) | 1,274 paths in 24 of 24 sampled files |
| names | [rCollision](../collision-and-physics/rCollision.md) | 1,230 paths in 24 of 24 files |
| names | [rNavigationMesh](rNavigationMesh.md) | 616 paths in 24 of 24 files |
| names | [rEffectProvider](../effect/rEffectProvider.md) | 615 paths in 24 of 24 files |
| names | [rZone](rZone.md) | 562 DTI ids in 24 of 24 files |
| names | [rSoundAreaInfo](../sound/rSoundAreaInfo.md) | 194 DTI ids in 24 of 24 files |
| loaded by | [rStageCustom](rStageCustom.md) | 23 paths in 23 of 24 of its sampled files; inner resource (154 on the harness) |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `stage/*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0500/st0500/scr/pd/pd000/etc/pd000_ver2.scpx` | 7,429 | `stage/st0500/st0500/scr/pd/pd000/etc` |
| `nativePC/rom/stage/st0812/st0812/scr/pd/pd001/etc/pd001_ver2.scpx` | 17,282 | `stage/st0812/st0812/scr/pd/pd001/etc` |
| `stage/st0500/st0500.arc:scr\pd\pd000\etc\pd000_ver2` | 1,336 packed, 7,429 unpacked | `nativePC/rom/stage/st0500` |
