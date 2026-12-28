---
status: reconstructed
---

# rStageCustomPartsEx

The extended form of [rStageCustomParts](rStageCustomParts.md), used by most customizable [stages](../../glossary.md#stage): the same parameter, part and filter lists, with extended part and filter records (`InfoEx`, `FilterEx`) *(the `_ver2` file names suggest a second version of the format; [inferred](../../glossary.md#inferred))*.

## At a glance

| | |
| --- | --- |
| Extension | `.scpx` |
| Version | `DATA_VERSION` 5 (`u32` at 0x4, after the magic `scpx`) |
| [DTI](../../glossary.md#dti) id | `0x685cfabf` |
| [Base chain](../../glossary.md#base-chain) | `rStageCustomPartsEx : rStageCustomParts : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rStageCustomPartsEx.h`](/recompilation/src/DD_ONLINE/prog/rStageCustomPartsEx.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 154 loose files; 154 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 154 of 154 files |
| Save | own 154 of 154 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rStageCustomPartsEx::load` (0x6c1390, a [harness-verified body](../../glossary.md#harness-verified)) reads through an `MtDataReader` of 4,096 bytes:

1. `u32` magic, 0x78706373 (`scpx`), and `u32` version, 5.
2. `mParam` by `Param::load`, as in the base.
3. A `u32` count, then that many `InfoEx` records by `InfoEx::load`, stored in the base's `mpArrayInfo` and `mArrayInfoNum`.
4. A `u32` count, then that many `FilterEx` records by `FilterEx::load`.

`rStageCustomPartsEx::save` (0x6c1b20, a recorded body) writes the same.

## Sample values

`nativePC/rom/stage/st0500/st0500/scr/pd/pd000/etc/pd000_ver2.scpx` (7,429 bytes): 24 records in the extractor's `ArrayInfo` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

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

The extended parts file of a customizable stage, used by 154 stages. It keeps the base's parts and filters and adds lighting: each part is divided into areas bounded by zone shapes, and each area picks a lighting pattern, which combines one colour fog, one hemisphere light and one infinite light, each with a day and a night value. So walking from one area of a part into the next can change the fog and light *(inferred: the names and `mChangeFrame`)*.

<!-- data-model:generated begin -->
The classes `rStageCustomPartsEx` holds its data in: 23 types with 74 fields; of the types, its own code names 17 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rStageCustomPartsEx.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`rStageCustomParts::Filter`](rStageCustomParts.md) | The base's filter record, which `FilterEx` extends. | `MtObject` | 1 |
| [`rStageCustomParts::Info`](rStageCustomParts.md) | The base's part record, which `InfoEx` extends. | `MtObject` | 24 |
| `rStageCustomPartsEx::AreaParam` | An area of a part: the shapes that bound it, the filter it uses and its lighting pattern. | `MtObject` | 5 |
| `rStageCustomPartsEx::AreaParam::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rStageCustomPartsEx::ColorFog` | A colour fog, for day and night. | `MtObject` | 3 |
| `rStageCustomPartsEx::ColorFog::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rStageCustomPartsEx::FilterEx` | A filter, with a version and a comment. | `rStageCustomParts::Filter` | 2 |
| `rStageCustomPartsEx::FilterEx::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rStageCustomPartsEx::HemiSphLight` | A hemisphere light (sky and ground colours), for day and night. | `MtObject` | 5 |
| `rStageCustomPartsEx::HemiSphLight::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rStageCustomPartsEx::InfiLight` | An infinite (directional) light's colour, for day and night. | `MtObject` | 3 |
| `rStageCustomPartsEx::InfiLight::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rStageCustomPartsEx::InfoEx` | A part, with its areas, each with its own filter and lighting pattern. | `rStageCustomParts::Info` | 2 |
| `rStageCustomPartsEx::InfoEx::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rStageCustomPartsEx::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rStageCustomPartsEx::Pattern` | A lighting pattern: which fog, hemisphere light and infinite light it combines. | `MtObject` | 4 |
| `rStageCustomPartsEx::Pattern::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rStageCustomPartsEx`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x9c | `mChangeFrame` | `f32` |  | The frames a change of pattern takes *(inferred: the name)*. |
| 0xa0 | `mpArrayPattern` | `rStageCustomPartsEx::Pattern*` |  | The lighting patterns. |
| 0xa8 | `mArrayPatternNum` | `u32` |  | Their count. |
| 0xb0 | `mpArrayColorFog` | `rStageCustomPartsEx::ColorFog*` |  | The colour fogs. |
| 0xb8 | `mArrayColorFogNum` | `u32` |  | Their count. |
| 0xc0 | `mpArrayHemiSphLight` | `rStageCustomPartsEx::HemiSphLight*` |  | The hemisphere lights. |
| 0xc8 | `mArrayHemiSphLightNum` | `u32` |  | Their count. |
| 0xd0 | `mpArrayInfiLight` | `rStageCustomPartsEx::InfiLight*` |  | The infinite lights. |
| 0xd8 | `mArrayInfiLightNum` | `u32` |  | Their count. |

### Nested types

#### `rStageCustomPartsEx::AreaParam`

A class of 64 bytes (0x40); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mUseAllFilter` | `bool` |  | The area uses every filter *(inferred: the name)*. |
| 0xc | `mFilterNo` | `s32` |  | The filter it uses, an index into the filters. |
| 0x10 | `mPatternNo` | `s32` |  | Its lighting pattern, an index into `mpArrayPattern`. |
| 0x18 | `mAreaHitShapeList` | `MtTypedArray<AreaHitShape>` | 32 | The shapes that bound the area. |
| 0x38 | `mComment` | `MtString` | 8 | The designer's comment. |

#### `rStageCustomPartsEx::AreaParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageCustomPartsEx::ColorFog`

A class of 256 bytes (0x100); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mBase` | `cDayNightColorFogParam` | 112 | The fog by day. |
| 0x80 | `mNight` | `cDayNightColorFogParam` | 112 | The fog by night. |
| 0xf0 | `mComment` | `MtString` | 8 | The designer's comment. |

#### `rStageCustomPartsEx::ColorFog::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageCustomPartsEx::FilterEx`

A class of 88 bytes (0x58); bases [`rStageCustomParts::Filter`](rStageCustomParts.md).

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x48 | `mAddVersion` | `u32` |  | The version of the extension's fields *(inferred: the name)*. |
| 0x50 | `mComment` | `MtString` | 8 | The designer's comment. |

#### `rStageCustomPartsEx::FilterEx::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageCustomPartsEx::HemiSphLight`

A class of 96 bytes (0x60); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mLightColor` | `MtVector3` | 16 | The light's colour by day. |
| 0x20 | `mRevColor` | `MtVector3` | 16 | The hemisphere's opposite (ground) colour by day *(inferred: `Rev`)*. |
| 0x30 | `mNightColor` | `MtVector3` | 16 | The colour by night. |
| 0x40 | `mNightRevColor` | `MtVector3` | 16 | The opposite colour by night. |
| 0x50 | `mComment` | `MtString` | 8 | The designer's comment. |

#### `rStageCustomPartsEx::HemiSphLight::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageCustomPartsEx::InfiLight`

A class of 64 bytes (0x40); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mLightColor` | `MtVector3` | 16 | The light's colour by day. |
| 0x20 | `mNightColor` | `MtVector3` | 16 | The colour by night. |
| 0x30 | `mComment` | `MtString` | 8 | The designer's comment. |

#### `rStageCustomPartsEx::InfiLight::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageCustomPartsEx::InfoEx`

A class of 872 bytes (0x368); bases [`rStageCustomParts::Info`](rStageCustomParts.md).

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x340 | `mAddVersion` | `u32` |  | The version of the extension's fields *(inferred: the name)*. |
| 0x348 | `mAreaParamList` | `MtTypedArray<rStageCustomPartsEx::AreaParam>` | 32 | The part's areas. |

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
| 0x8 | `mColorFogNo` | `s32` |  | The colour fog, an index into `mpArrayColorFog`. |
| 0xc | `mHemiSphLightNo` | `s32` |  | The hemisphere light, an index into `mpArrayHemiSphLight`. |
| 0x10 | `mInfiLightNo` | `s32` |  | The infinite light, an index into `mpArrayInfiLight`. |
| 0x18 | `mComment` | `MtString` | 8 | The designer's comment. |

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

- `AHShapeBox::operator=` (`recompilation/src/DD_ONLINE/prog/cAreaHitElement.cpp`)
- `AHShapeBoxRotate::operator=` (`recompilation/src/DD_ONLINE/prog/cAreaHitElement.cpp`)
- `AHShapeCone::operator=` (`recompilation/src/DD_ONLINE/prog/cAreaHitElement.cpp`)
- `AHShapeCylinder::operator=` (`recompilation/src/DD_ONLINE/prog/cAreaHitElement.cpp`)
- `AHShapePolygon::operator=` (`recompilation/src/DD_ONLINE/prog/cAreaHitElement.cpp`)
- `AHShapeSphere::operator=` (`recompilation/src/DD_ONLINE/prog/cAreaHitElement.cpp`)
- `AHShapeTriangle::operator=` (`recompilation/src/DD_ONLINE/prog/cAreaHitElement.cpp`)
- `aStage::getColorFogPD` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `aStage::getHemiSphLightPD` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `aStage::getInfiLightPD` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `cAreaHit::applyWorldOffset` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `cAreaHit::copyShape` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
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
- `cScenario::getAreaShape` (`recompilation/src/DD_ONLINE/prog/cScenario.cpp`)
- `cScenario::setAreaShape` (`recompilation/src/DD_ONLINE/prog/cScenario.cpp`)
- and 86 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 154 records in 154 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 154 | 154 | 1 | 1 | 1 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/stage/st#/st#/scr/pd/pd#/etc/*.scpx` | 154 | 154 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `ArrayColorFog` |  | 44 | 1 |  |  | `[]` (44) |
| `ArrayFilter[].Filter` |  | 275 | 16 |  |  | `"scr\pd\pd001\sdl\pd001_f01"` (33), `"scr\pd\pd001\sdl\pd001_f02"` (33), `"scr\pd\pd003\sdl\pd003_f01"` (33) |
| `ArrayHemiSphLight` |  | 44 | 1 |  |  | `[]` (44) |
| `ArrayInfiLight` |  | 44 | 1 |  |  | `[]` (44) |
| `ArrayInfo[].AddVersion` |  | 4,100 | 4 | `0` | `3` | `0` (3,171), `1` (570), `2` (293) |
| `ArrayInfo[].AreaNo` |  | 4,100 | 41 | `0` | `40` | `0` (154), `1` (154), `10` (154) |
| `ArrayInfo[].AreaParamList` |  | 3,171 | 1 |  |  | `[]` (3,171) |
| `ArrayInfo[].Color.A` |  | 4,100 | 3 | `88` | `255` | `255` (4,077), `139` (15), `88` (8) |
| `ArrayInfo[].Color.B` |  | 4,100 | 37 | `0` | `255` | `255` (1,585), `0` (716), `100` (417) |
| `ArrayInfo[].Color.G` |  | 4,100 | 41 | `0` | `255` | `255` (2,267), `0` (580), `112` (125) |
| `ArrayInfo[].Color.R` |  | 4,100 | 34 | `0` | `255` | `255` (1,747), `0` (1,142), `50` (356) |
| `ArrayInfo[].Comment` |  | 4,100 | 177 |  |  | `"空白20ｍ"` (125), `"空白50ｍ"` (125), `"出口2"` (69) |
| `ArrayInfo[].EfcColorZone` |  | 4,100 | 70 | `0` | `1968648532705784041` | `0` (2,649), `1968648529134982676` (66), `1968648528903854923` (33) |
| `ArrayInfo[].EfcCtrlZone` |  | 4,100 | 1 | `0` | `0` | `0` (4,100) |
| `ArrayInfo[].EffSbc1` |  | 4,100 | 172 |  |  | `""` (329), `"scr\pd\pd001\collision\pd001_20_e00"` (66), `"scr\pd\pd001\collision\pd001_35_e00"` (66) |
| `ArrayInfo[].EffSbc2` |  | 4,100 | 1 |  |  | `""` (4,100) |
| `ArrayInfo[].EffSbc3` |  | 4,100 | 1 |  |  | `""` (4,100) |
| `ArrayInfo[].Epv` |  | 4,100 | 176 |  |  | `""` (315), `"effect\epv\st\pd\pd001\p_pd001_m00"` (33), `"effect\epv\st\pd\pd001\p_pd001_m01"` (33) |
| `ArrayInfo[].EpvIndexAlways` |  | 4,100 | 1 | `0` | `0` | `0` (4,100) |
| `ArrayInfo[].EpvIndexDay` |  | 4,100 | 1 | `1` | `1` | `1` (4,100) |
| `ArrayInfo[].EpvIndexNight` |  | 4,100 | 1 | `2` | `2` | `2` (4,100) |
| `ArrayInfo[].IndoorZoneEfc` |  | 4,100 | 1 | `0` | `0` | `0` (4,100) |
| `ArrayInfo[].IndoorZoneScr` |  | 4,100 | 1 | `0` | `0` | `0` (4,100) |
| `ArrayInfo[].Light` |  | 4,100 | 176 |  |  | `""` (319), `"scr\pd\pd001\sdl\pd001_l00"` (33), `"scr\pd\pd001\sdl\pd001_l01"` (33) |
| `ArrayInfo[].LightAndFogZone` |  | 4,100 | 1 | `0` | `0` | `0` (4,100) |
| `ArrayInfo[].Model` |  | 4,100 | 175 |  |  | `""` (308), `"scr\pd\pd001\sdl\pd001_m20"` (66), `"scr\pd\pd001\sdl\pd001_m35"` (66) |
| `ArrayInfo[].NaviMesh` |  | 4,100 | 175 |  |  | `""` (308), `"scr\pd\pd001\etc\pd001_20_nav"` (66), `"scr\pd\pd001\etc\pd001_35_nav"` (66) |
| `ArrayInfo[].Occluder` |  | 4,100 | 1 |  |  | `""` (4,100) |
| `ArrayInfo[].OffsetZ` |  | 4,100 | 2 | `-4.0` | `0.0` | `0.0` (4,082), `-4.0` (18) |
| `ArrayInfo[].ScrSbc1` |  | 4,100 | 175 |  |  | `""` (308), `"scr\pd\pd001\collision\pd001_20_h00"` (66), `"scr\pd\pd001\collision\pd001_35_h00"` (66) |
| `ArrayInfo[].ScrSbc2` |  | 4,100 | 2 |  |  | `""` (4,089), `"scr\pd\pd011\collision\pd011_00_h01"` (11) |
| `ArrayInfo[].ScrSbc3` |  | 4,100 | 1 |  |  | `""` (4,100) |
| `ArrayInfo[].Size` |  | 4,100 | 91 | `20` | `315` | `50` (264), `80` (219), `110` (207) |
| `ArrayInfo[].SoundAreaInfo` |  | 4,100 | 176 | `0` | `2469030175650154581` | `0` (362), `2469030174436243525` (66), `2469030175116885387` (66) |
| `ArrayInfo[].Type` |  | 4,100 | 6 | `1` | `64` | `2` (1,528), `1` (1,157), `4` (1,039) |
| `ArrayInfo[].ZoneStatus` |  | 4,100 | 36 | `0` | `1968648532632092875` | `0` (3,379), `1968648528954332653` (33), `1968648529423555071` (33) |
| `ArrayInfo[].ZoneUnitCtrl` |  | 4,100 | 172 |  |  | `[0, 0, 0]` (329), `[1968648530918773782, 1968648528761319938, 1968648532008854811]` (66), `[1968648532654281176, 1968648530517571532, 1968648531582034133]` (66) |
| `ArrayInfo[].AreaName.En` |  | 2,473 | 17 |  |  | `"Betland Plains"` (154), `"Breya Coast"` (154), `"Deenan Woods"` (154) |
| `ArrayInfo[].AreaName.Jp` |  | 2,473 | 17 |  |  | `"Betland Plains"` (154), `"Breya Coast"` (154), `"Deenan Woods"` (154) |
| `ArrayPattern` |  | 44 | 1 |  |  | `[]` (44) |
| `Param.Delta` |  | 154 | 1 | `-100.0` | `-100.0` | `-100.0` (154) |
| `Param.OffsetY` |  | 154 | 4 | `-900.0` | `1800.0` | `0.0` (117), `-400.0` (18), `1800.0` (11) |
| `ArrayColorFog[].Base.Color.X` |  | 227 | 10 | `0.015` | `0.16` | `0.015` (33), `0.032647` (33), `0.07` (33) |
| `ArrayColorFog[].Base.Color.Y` |  | 227 | 11 | `0.014` | `0.192` | `0.03447` (33), `0.045` (33), `0.10894` (33) |
| `ArrayColorFog[].Base.Color.Z` |  | 227 | 11 | `0.015` | `0.24` | `0.015` (33), `0.045` (33), `0.11441` (33) |
| `ArrayColorFog[].Base.Density` |  | 227 | 3 | `0.3` | `0.5` | `0.4` (132), `0.5` (62), `0.3` (33) |
| `ArrayColorFog[].Base.DiffuseBlendFactor` |  | 227 | 1 | `1.0` | `1.0` | `1.0` (227) |
| `ArrayColorFog[].Base.End` |  | 227 | 4 | `3500.0` | `15000.0` | `6000.0` (92), `4000.0` (66), `3500.0` (47) |
| `ArrayColorFog[].Base.HeightColor.X` |  | 227 | 2 | `0.0` | `1.0` | `1.0` (205), `0.0` (22) |
| `ArrayColorFog[].Base.HeightColor.Y` |  | 227 | 2 | `0.005` | `1.0` | `1.0` (205), `0.005` (22) |
| `ArrayColorFog[].Base.HeightColor.Z` |  | 227 | 2 | `0.01` | `1.0` | `1.0` (205), `0.01` (22) |
| `ArrayColorFog[].Base.HeightDensity` |  | 227 | 1 | `1.0` | `1.0` | `1.0` (227) |
| `ArrayColorFog[].Base.HeightEnd` |  | 227 | 2 | `-12000.0` | `0.0` | `0.0` (205), `-12000.0` (22) |
| `ArrayColorFog[].Base.HeightStart` |  | 227 | 2 | `-3000.0` | `100.0` | `100.0` (205), `-3000.0` (22) |
| `ArrayColorFog[].Base.Start` |  | 227 | 4 | `500.0` | `3000.0` | `1000.0` (99), `500.0` (80), `600.0` (26) |
| `ArrayColorFog[].Night.Color.X` |  | 227 | 11 | `0.015` | `0.080503` | `0.015` (33), `0.032647` (33), `0.056` (33) |
| `ArrayColorFog[].Night.Color.Y` |  | 227 | 11 | `0.014` | `0.096` | `0.03447` (33), `0.045` (33), `0.068908` (33) |
| `ArrayColorFog[].Night.Color.Z` |  | 227 | 11 | `0.015` | `0.121177` | `0.015` (33), `0.045` (33), `0.104` (33) |
| `ArrayColorFog[].Night.Density` |  | 227 | 3 | `0.3` | `0.5` | `0.4` (99), `0.5` (95), `0.3` (33) |
| `ArrayColorFog[].Night.DiffuseBlendFactor` |  | 227 | 1 | `1.0` | `1.0` | `1.0` (227) |

And 76 fields more.

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `AreaHitShape` | 2,179 |
| `StageCustomPartsEx` | 154 |
| `StageCustomPartsExAreaParam` | 1,354 |
| `StageCustomPartsExColorFog` | 227 |
| `StageCustomPartsExColorFogDayNightColorFogParam` | 454 |
| `StageCustomPartsExHemiSphLight` | 421 |
| `StageCustomPartsExInfiLight` | 169 |
| `StageCustomPartsExInfoEx` | 4,100 |
| `StageCustomPartsExPattern` | 432 |
| `StageCustomPartsFilter` | 275 |
| `StageCustomPartsParam` | 154 |
| `ZoneShapeInfoAABB` | 110 |
| `ZoneShapeInfoArea` | 484 |
| `ZoneShapeInfoCylinder` | 1,585 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/stage/st0500/st0500/scr/pd/pd000/etc/pd000_ver2.scpx`.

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

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0500/st0500/scr/pd/pd000/etc/pd000_ver2.scpx.json`](/client/02030004-v2/stage/st0500/st0500/scr/pd/pd000/etc/pd000_ver2.scpx.json).
