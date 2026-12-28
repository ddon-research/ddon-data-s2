---
status: reconstructed
---

# rStageInfo

The root description of one [stage](../../glossary.md#stage): its number, the resources it is built from (model scheduler, collisions, navigation mesh, way points, occluder, start positions, cameras, weather, lighting, zones, sounds, location), its spawn position and the grass and performance settings *([inferred](../../glossary.md#inferred) from the members `mprModel`, `mprScrSbc[3]`, `mprNaviMesh`, `mpWeatherStageInfo` and the others it reads)*. One file per stage, `stage/st*/st*/scr/st*/etc/st*.sti`.

## At a glance

| | |
| --- | --- |
| Extension | `.sti` |
| Version | `DATA_VERSION` 81 (at 0x4, after the magic `sti\0`) |
| [DTI](../../glossary.md#dti) id | `0x2e11e10e` |
| [Base chain](../../glossary.md#base-chain) | `rStageInfo : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rStageInfo.h`](/recompilation/src/DD_ONLINE/prog/rStageInfo.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 293 loose files; 293 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 293 of 293 files |
| Save | own 293 of 293 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rStageInfo::load` (0x704590, an [approximate body](../../glossary.md#approximate-body) that the [harness](../../glossary.md#harness) verifies) reads through an `MtDataReader`, every field by `nDDOIO::readData`:

1. `u32` magic, 0x697473 (`sti\0`), and `u32` version, 81.
2. `mStageNo` (`s32`).
3. Resource references, each a class and a path: `mprModel`, `mprFilter`, three pairs of `mprScrSbc` and `mprEffSbc`, `mprNaviMesh`, `mprWayPoint`, `mprOCC`, `mprStartPos`, `mprCmrPrmLstFld`, `mprCmrPrmLstEvt`.
4. `mPos`, `mAng`, `mSceLoadFlag`, `mFlag`.
5. Weather and light: `mpWeatherStageInfo`, `mpWeatherParamInfoTbl`, `mpWeatherParamEfcInfo`, `mpWep`, `mpStageLightSchdl`, `mprEpv` with its three indices (always, day, night).
6. Zones: `mpZoneList[4]`, `mpZoneIndoorScr`, `mpZoneIndoorEfc`, the day and night change frames, `mSkyInfiniteLightGroupType`, `mpZoneUnitCtrl[3]`, `mpZoneStatus`, `mprSoundZone[3]`.
7. `mEqLength[4]`, `mprSoundInfo`, `mprEffectSchdl`, `mprLanternSchdl`, `mIsCraftStage`, `mprLocation`.
8. Grass and performance: `mGrassVisiblePercentMulValue`, `mGrassFadeBeginDistance`, `mGrassFadeEndDistance`, `mPerformanceFlag`, and `mAnotherMapName` (16 characters).

`rStageInfo::save` (0x7055f0, approximate, [harness-verified](../../glossary.md#harness-verified)) writes the same fields in the same order.

## Sample values

`nativePC/rom/stage/st0100/st0100/scr/st0100/etc/st0100.sti` (595 bytes): one record. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 |
| --- | --- |
| `Ang` | 0 |
| `AnotherMapName` | "" |
| `CameraParamListEvt` | {Path: "scr\st0100\etc\st0100_evt", Type: "rCameraParamList"} |
| `DayNightFogChgFrame` | 20 |
| `DayNightLightChgFrame` | 20 |
| `EffectProvider` | {Path: "effect\epv\st\st\st0100\p_st0100_00", Type: "rEffectProvider"} |
| `EpvIndexAlways` | 0 |
| `EpvIndexDay` | 1 |

The first 8 of 35 members.

## Data model

A stage info is the hub every stage loads first: one record per stage, keyed by the stage number of the stage list (`st0100.sti` is stage 100, which the stage list's `stage_list.gmd` names [Lestania](../../glossary.md#lestania)). Almost every member is a reference to another resource, and together they are the stage: the model scheduler and its scenery, up to three scenery and three effect collision meshes, the navigation mesh the AI walks, the start positions, the cameras, the sky and weather set-up, the effect, light and sound zones, the sound areas and the named locations. Beside the references it holds a handful of settings that apply to the whole stage, such as the stage flags (the same bits the map screen's `cStageMap` uses), how long a day-night change of light and fog takes, and how far grass is drawn. [How a stage is put together](../../../explanation/resources/stage-structure.md) follows these references; [The world](../../../explanation/features/world.md) and [Weather](../../../explanation/features/weather.md) describe the features they serve.

<!-- data-model:generated begin -->
The classes `rStageInfo` holds its data in: 1 type with 0 fields; of the types, its own code names 1 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rStageInfo.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rStageInfo::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rStageInfo`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mStageNo` | `s32` |  | The stage's number, the key of the stage list (`stage_list.slt`), whose message names it in `stage_list.gmd`: 100 is Lestania, 200 The White Dragon Temple. 285 distinct over the 293 files. |
| 0x78 | `mprModel` | `rScheduler*` |  | The model scheduler that places the stage's scenery models (`scr\rm\rm004\sdl\rm004_m01`); set in 125 of 293 files. |
| 0x80 | `mprFilter` | `rScheduler*` |  | The filter scheduler (`…_f00`); set in 97 files. |
| 0x88 | `mprScrSbc` | `rCollision* [3]` |  | Up to three scenery collision meshes (`rCollision`, `…\collision\rm004_00_h01`: the `_h` files); 122, 9 and 1 files set the three slots. |
| 0xa0 | `mprEffSbc` | `rCollision* [3]` |  | Up to three effect collision meshes (`…_e00`: the `_e` files), set beside the scenery ones. |
| 0xb8 | `mprNaviMesh` | `rNavigationMesh*` |  | The navigation mesh the AI paths over (`…\etc\rm004_01_nav`); 126 files. |
| 0xc0 | `mprWayPoint` | `rAIPathConsecutive*` |  | The AI's way points (`rAIPathConsecutive`). |
| 0xc8 | `mprOCC` | `rOccluderEx*` |  | The occluder areas (`rOccluderEx`); 17 files. |
| 0xd0 | `mprStartPos` | `rStartPos*` |  | The start positions players appear at (`rStartPos`, `scr\st0360\etc\st0360`); 289 files. |
| 0xd8 | `mprCmrPrmLstFld` | `rCameraParamList*` |  | The camera parameters in the field (`rCameraParamList`) *(inferred: `Fld`)*. |
| 0xe0 | `mprCmrPrmLstEvt` | `rCameraParamList*` |  | The camera parameters for events (`…_evt`); 49 files. |
| 0xf0 | `mPos` | `MtVector3` | 16 | A position in the stage, (0,0,0) in 280 files *(inferred: a default spawn point, from the name)*. |
| 0x100 | `mAng` | `f32` |  | The facing at `mPos`, in radians: 0 in 289 files, -π in 3. |
| 0x104 | `mFlag` | `u32` |  | The stage's flags, the same set as `cStageMap::mStageFlag`; ddon-extractor names the bits (a lead): 0x8 custom stage ×99, 0x400 wind off ×48, 0x800 dark, 0x10 large party. |
| 0x108 | `mDayNightLightChgFrame` | `f32` |  | The frames a day-night light change takes: 20 in 291 files, 60 in 2 *(inferred: the name)*. |
| 0x10c | `mDayNightFogChgFrame` | `f32` |  | The frames a day-night fog change takes: 20 in 291 files, 60 in 2 *(inferred: the name)*. |
| 0x110 | `mSceLoadFlag` | `u32` |  | A `LOAD_FLAG` mask of what the stage loads with its scenery: 1 doors, 2 FSM, 4 trees; 0 to 7. |
| 0x114 | `mGrassVisiblePercentMulValue` | `f32` |  | A factor on how much grass is drawn, 0 to 1 (1 in 213 files, 0.3 in 41) *(inferred: the name)*. |
| 0x118 | `mGrassFadeBeginDistance` | `f32` |  | The distance grass starts to fade, 3,000 (284 files) or 2,000 *(inferred: the name)*. |
| 0x11c | `mGrassFadeEndDistance` | `f32` |  | The distance grass is gone, 5,000 or 3,000 *(inferred: the name)*. |
| 0x120 | `mprSoundZone` | `rZone* [3]` |  | Up to three sound zones (`rZone`): `occ_`, `seg_` and `tri_` files under `sound\se\st\st*` (occlusion, segments, triggers) *(inferred: the prefixes and the sound classes that read them)*. |
| 0x138 | `mEqLength` | `f32[4]` |  | Four distances, 1,200, 2,000, 2,800 and 4,000 in 287 files *(inferred: the bands of a level of detail, from the values)*. |
| 0x148 | `mprSoundInfo` | `res_ptr<rSoundAreaInfo>` | 8 | The stage's sound area info (`rSoundAreaInfo`, `sound\etc\st0960\st0960`); 288 files. |
| 0x150 | `mIsCraftStage` | `bool` |  | The stage is the craft room; true in one file *(inferred: the name)*. |
| 0x151 | `mAnotherMapName` | `MT_CHAR[16]` |  | The map another stage's model is borrowed from (`rm012_m00`); empty in 288 files *(inferred: the name)*. |
| 0x162 | `mPerformanceFlag` | `u16` |  | Performance switches, all bits set but a few (65519, 65391, 65535) *(inferred: the name)*. |
| 0x168 | `mprEffectSchdl` | `res_ptr<rScheduler>` | 8 | The light effect scheduler (`effect\sdl\li\s_li_cm` in 289 files). |
| 0x170 | `mprLanternSchdl` | `res_ptr<rScheduler>` | 8 | The lantern scheduler (`effect\sdl\la\s_la_cm` in 290 files) *(inferred: the name)*. |
| 0x178 | `mprLocation` | `res_ptr<rLocationData>` | 8 | The stage's location data (`rLocationData`): named places that show their name on entry; 33 files. |
| 0x180 | `mpWeatherStageInfo` | `res_ptr<rWeatherStageInfo>` | 8 | The sky set-up (`rWeatherStageInfo`): `scr\sky\w_st_no_sky` in 233 files, `w_st_def` in 60. |
| 0x188 | `mpWeatherParamInfoTbl` | `res_ptr<rWeatherParamInfoTbl>` | 8 | The weather parameters per weather (`rWeatherParamInfoTbl`, `scr\sky\w_param_def_m`); 58 files. |
| 0x190 | `mpStageLightSchdl` | `res_ptr<rScheduler>` | 8 | The stage light scheduler (`…\sdl\rm004_l01`); 127 files. |
| 0x198 | `mpZoneList` | `res_ptr<rZone>[4]` | 32 | Up to four effect zones (`effect\zon\pd\c_pd003_00`); 328 slots set. |
| 0x1b8 | `mpZoneIndoorScr` | `res_ptr<rZone>` | 8 | The indoor zone of the scenery (`…\etc\rm113_indoor00`); 33 files. |
| 0x1c0 | `mpZoneIndoorEfc` | `res_ptr<rZone>` | 8 | The indoor zone of the effects (`effect\zon\rm\s_rm012_00`); 7 files. |
| 0x1c8 | `mpWeatherParamEfcInfo` | `res_ptr<rWeatherParamEfcInfo>` | 8 | The weather's effect parameters (`effect\wep\w_sky_def`); 61 files. |
| 0x1d0 | `mpWep` | `res_ptr<rWeatherEffectParam>` | 8 | The weather effect (`rWeatherEffectParam`, `effect\wep\w_pd003_f`); 218 files. |
| 0x1d8 | `mprEpv` | `res_ptr<rEffectProvider>` | 8 | The stage's effect provider (`effect\epv\st\st\st0100\p_st0100_00`); 150 files. |
| 0x1e0 | `mEpvIndexAlways` | `s32` |  | The effect provider's entry played always: 0, or -1 when there is none. |
| 0x1e4 | `mEpvIndexDay` | `s32` |  | The entry played by day: 1, or -1. |
| 0x1e8 | `mEpvIndexNight` | `s32` |  | The entry played by night: 2, or -1. |
| 0x1ec | `mSkyInfiniteLightGroupType` | `s32` |  | The sky's infinite-light group, 1 (227 files) or 2 (66) *(inferred: the name)*. |
| 0x1f0 | `mpZoneUnitCtrl` | `res_ptr<rZone>[3]` | 24 | Up to three zones that switch units (`rm011_om00`, `rm011_light00`, `rm011_scr00`: objects, lights, scenery) *(inferred: the file names)*. |
| 0x208 | `mpZoneStatus` | `res_ptr<rZone>` | 8 | A zone of status areas (`rm105_wet00`: where characters get wet) *(inferred: the file names)*; 15 files. |

### Nested types

#### `rStageInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Enums

#### `rStageInfo::LOAD_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `LOAD_FLAG_SCE_DOOR` | 1 | Load the scenery's doors *(inferred: the name)*. |
| `LOAD_FLAG_SCE_FSM` | 2 | Load the scenery's FSM scripts *(inferred: the name)*. |
| `LOAD_FLAG_TREE` | 4 | Load the trees *(inferred: the name)*. |

### Other resources it names

- [`rAIPathConsecutive`](../ai-and-fsm/rAIPathConsecutive.md)
- [`rCameraParamList`](../event-and-camera/rCameraParamList.md)
- [`rCollision`](../collision-and-physics/rCollision.md)
- [`rEffectProvider`](../effect/rEffectProvider.md)
- [`rLocationData`](rLocationData.md)
- [`rNavigationMesh`](rNavigationMesh.md)
- [`rOccluderEx`](rOccluderEx.md)
- [`rScheduler`](../event-and-camera/rScheduler.md)
- [`rSoundAreaInfo`](../sound/rSoundAreaInfo.md)
- [`rStartPos`](rStartPos.md)
- [`rWeatherEffectParam`](../effect/rWeatherEffectParam.md)
- [`rWeatherParamEfcInfo`](../effect/rWeatherParamEfcInfo.md)
- [`rWeatherParamInfoTbl`](rWeatherParamInfoTbl.md)
- [`rWeatherStageInfo`](rWeatherStageInfo.md)
- [`rZone`](rZone.md)

### Readers

- `aStage::initStageArchive` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `aStage::loadResStageEffect` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `aStage::loadResStageWeather` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `aStage::loadResUnitCtrl` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `aStage::loadStageResource` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `cpMotionSe::calcPartsArea` (`recompilation/src/DD_ONLINE/prog/cpMotionSe.cpp`)
- `sGUIExt::cMap::getMapFilePath` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 293 records in 293 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 293 | 293 | 1 | 1 | 1 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/stage/st#/st#/scr/st#/etc/*.sti` | 293 | 293 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `Ang` |  | 293 | 3 | `-3.141593` | `0.0` | `0.0` (289), `-3.141593` (3), `-2.296635` (1) |
| `AnotherMapName` |  | 293 | 5 |  |  | `""` (288), `"rm012_m00"` (2), `"rm106_m00"` (1) |
| `CameraParamListEvt.Path` |  | 49 | 48 |  |  | `"scr\st0120\etc\st0120_evt"` (2), `"scr\st0100\etc\st0100_evt"` (1), `"scr\st0101\etc\st0101_evt"` (1) |
| `CameraParamListEvt.Type` |  | 49 | 1 |  |  | `"rCameraParamList"` (49) |
| `DayNightFogChgFrame` |  | 293 | 2 | `20.0` | `60.0` | `20.0` (291), `60.0` (2) |
| `DayNightLightChgFrame` |  | 293 | 2 | `20.0` | `60.0` | `20.0` (291), `60.0` (2) |
| `EffectProvider.Path` |  | 150 | 148 |  |  | `"effect\epv\st\st\st0411\p_st0411_00"` (2), `"effect\epv\st\st\st0413\p_st0413_00"` (2), `"effect\epv\st\st\st0100\p_st0100_00"` (1) |
| `EffectProvider.Type` |  | 150 | 1 |  |  | `"rEffectProvider"` (150) |
| `EpvIndexAlways` |  | 293 | 2 | `-1` | `0` | `0` (177), `-1` (116) |
| `EpvIndexDay` |  | 293 | 2 | `-1` | `1` | `1` (177), `-1` (116) |
| `EpvIndexNight` |  | 293 | 2 | `-1` | `2` | `2` (177), `-1` (116) |
| `EqLength` |  | 293 | 2 |  |  | `[1200.0, 2000.0, 2800.0, 4000.0]` (287), `[0.0, 0.0, 0.0, 0.0]` (6) |
| `Flag` |  | 293 | 23 | `0` | `805306368` | `8` (99), `1024` (48), `1032` (29) |
| `GrassFadeBeginDistance` |  | 293 | 2 | `2000.0` | `3000.0` | `3000.0` (284), `2000.0` (9) |
| `GrassFadeEndDistance` |  | 293 | 2 | `3000.0` | `5000.0` | `5000.0` (284), `3000.0` (9) |
| `GrassVisiblePercentMulValue` |  | 293 | 6 | `0.0` | `1.0` | `1.0` (213), `0.3` (41), `0.5` (28) |
| `IsCraftStage` |  | 293 | 2 |  |  | `false` (292), `true` (1) |
| `LocationData.Path` |  | 33 | 33 |  |  | `"scr\st0100\etc\st0100"` (1), `"scr\st0110\etc\st0110"` (1), `"scr\st0113\etc\st0113"` (1) |
| `LocationData.Type` |  | 33 | 1 |  |  | `"rLocationData"` (33) |
| `PerformanceFlag` |  | 293 | 6 | `65313` | `65535` | `65519` (132), `65391` (98), `65535` (57) |
| `Pos.X` |  | 293 | 7 | `-7859.055` | `4491.3765` | `0.0` (287), `-7859.055` (1), `110.68843` (1) |
| `Pos.Y` |  | 293 | 6 | `-261.49` | `2100.1072` | `0.0` (284), `800.0` (5), `-261.49` (1) |
| `Pos.Z` |  | 293 | 9 | `-1840.8828` | `61730.023` | `0.0` (280), `-300.0` (5), `1370.1284` (2) |
| `SceLoadFlag` |  | 293 | 6 | `0` | `7` | `0` (131), `1` (76), `2` (44) |
| `SchedulerEffectSchdl.Path` |  | 293 | 3 |  |  | `"effect\sdl\li\s_li_cm"` (289), `"effect\sdl\li\s_li_st0101"` (3), `"effect\sdl\li\s_li_st0102"` (1) |
| `SchedulerEffectSchdl.Type` |  | 293 | 1 |  |  | `"rScheduler"` (293) |
| `SchedulerLanternSchdl.Path` |  | 290 | 1 |  |  | `"effect\sdl\la\s_la_cm"` (290) |
| `SchedulerLanternSchdl.Type` |  | 290 | 1 |  |  | `"rScheduler"` (290) |
| `SchedulerModel.Path` |  | 125 | 57 |  |  | `"scr\rm\rm000\sdl\rm000_m02"` (9), `"scr\rm\rm004\sdl\rm004_m01"` (9), `"scr\rm\rm000\sdl\rm000_m03"` (6) |
| `SchedulerModel.Type` |  | 125 | 1 |  |  | `"rScheduler"` (125) |
| `SkyInfiniteLightGroup` |  | 293 | 2 | `1` | `2` | `1` (227), `2` (66) |
| `SoundAreaInfo.Path` |  | 288 | 288 |  |  | `"sound\etc\st0100\st0100"` (1), `"sound\etc\st0101\st0101"` (1), `"sound\etc\st0110\st0110"` (1) |
| `SoundAreaInfo.Type` |  | 288 | 1 |  |  | `"rSoundAreaInfo"` (288) |
| `SoundZone` |  | 217 | 1 |  |  | `[null, null, null]` (217) |
| `StageFlagType` |  | 293 | 23 |  |  | `["STAGE_FLAG_CUSTOM"]` (99), `["STAGE_FLAG_WIND_OFF"]` (48), `["STAGE_FLAG_CUSTOM", "STAGE_FLAG_WIND_OFF"]` (29) |
| `StageName.En` |  | 289 | 247 |  |  | `"House"` (16), `"Ancient Place of Rituals"` (4), `"Gritten Fort"` (4) |
| `StageName.Jp` |  | 289 | 247 |  |  | `"House"` (16), `"Ancient Place of Rituals"` (4), `"Gritten Fort"` (4) |
| `StageNo` |  | 293 | 285 | `-1` | `9001` (クラン拠点ボードクエスト用検証部屋 *(JP)*) | `360` (House) (5), `370` (Singing Winds Inn) (3), `900` (2) |
| `StartPosStartPos.Path` |  | 289 | 283 |  |  | `"scr\st0360\etc\st0360"` (5), `"scr\st0370\etc\st0370"` (3), `"scr\st0100\etc\st0100"` (1) |
| `StartPosStartPos.Type` |  | 289 | 1 |  |  | `"rStartPos"` (289) |
| `WeatherParamEfcInfo.Path` |  | 61 | 16 |  |  | `"effect\wep\w_sky_def"` (19), `"effect\wep\w_sky_pd002"` (15), `"effect\wep\w_sky_rm105"` (4) |
| `WeatherParamEfcInfo.Type` |  | 61 | 1 |  |  | `"rWeatherParamEfcInfo"` (61) |
| `WeatherParamInfoTbl.Path` |  | 58 | 8 |  |  | `"scr\sky\w_param_def_m"` (25), `"scr\sky\w_param_def"` (11), `"scr\sky\w_param_def_noSunny_m_fin"` (6) |
| `WeatherParamInfoTbl.Type` |  | 58 | 1 |  |  | `"rWeatherParamInfoTbl"` (58) |
| `WeatherStageInfo.Path` |  | 293 | 2 |  |  | `"scr\sky\w_st_no_sky"` (233), `"scr\sky\w_st_def"` (60) |
| `WeatherStageInfo.Type` |  | 293 | 1 |  |  | `"rWeatherStageInfo"` (293) |
| `ZoneIndoorScr.Path` |  | 33 | 23 |  |  | `"scr\rm\rm113\etc\rm113_indoor00"` (4), `"scr\rm\rm121\etc\rm121_indoor00"` (3), `"scr\rm\rm012\etc\rm012_sky00"` (2) |
| `ZoneIndoorScr.Type` |  | 33 | 1 |  |  | `"rZone"` (33) |
| `ZoneList[].Path` |  | 328 | 113 |  |  | `"effect\zon\pd\c_pd003_00"` (33), `"effect\zon\pd\c_pd004_00"` (26), `"effect\zon\pd\c_pd001_01"` (19) |
| `ZoneList[].Type` |  | 328 | 1 |  |  | `"rZone"` (328) |
| `ZoneList[]` |  | 828 | 1 |  |  | `null` (828) |
| `ZoneUnitCtrl` |  | 242 | 1 |  |  | `[null, null, null]` (242) |
| `SchedulerFilter.Path` |  | 97 | 33 |  |  | `"scr\rm\rm000\sdl\rm000_f00"` (19), `"scr\rm\rm002\sdl\rm002_f00"` (13), `"scr\rm\rm001\sdl\rm001_f00"` (12) |
| `SchedulerFilter.Type` |  | 97 | 1 |  |  | `"rScheduler"` (97) |
| `CollisionEffSbc0.Path` |  | 122 | 51 |  |  | `"scr\rm\rm000\collision\rm000_02_e00"` (9), `"scr\rm\rm004\collision\rm004_00_e01"` (9), `"scr\rm\rm000\collision\rm000_03_e00"` (6) |
| `CollisionEffSbc0.Type` |  | 122 | 1 |  |  | `"rCollision"` (122) |
| `CollisionScrSbc0.Path` |  | 122 | 52 |  |  | `"scr\rm\rm000\collision\rm000_02_h00"` (9), `"scr\rm\rm004\collision\rm004_00_h01"` (9), `"scr\rm\rm000\collision\rm000_03_h00"` (6) |
| `CollisionScrSbc0.Type` |  | 122 | 1 |  |  | `"rCollision"` (122) |
| `CollisionScrSbc1.Path` |  | 9 | 6 |  |  | `"scr\rm\rm111\collision\rm111_01_h00"` (2), `"scr\rm\rm121\collision\rm121_00_h01"` (2), `"scr\sfd\sfd000\collision\sfd000_00_h01"` (2) |
| `CollisionScrSbc1.Type` |  | 9 | 1 |  |  | `"rCollision"` (9) |

And 22 fields more.

The names come from the game's message files (`stage_list.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `StageInfo` | 293 |
| `StageResourcePointer` | 3,521 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/stage/st0100/st0100/scr/st0100/etc/st0100.sti`.

<!-- data-model:statistics end -->

## References

rStageInfo has 40 resource neighbours, too many for one diagram; the category graph on [About how the resources connect](../../../explanation/resources/connectedness.md) shows the links between [the categories](../index.md#the-categories) instead.

The stage's resources, as members of `rStageInfo` (the edge table's [DWARF](../../glossary.md#dwarf) rows) and as paths in its files:

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rScheduler](../event-and-camera/rScheduler.md) | `mprModel` @0x78 and four more members; 77 paths in 24 of 24 files; 992 on the harness |
| loads | [rZone](rZone.md) | `mprSoundZone[3]` @0x120 and five more members; 64 paths in 24 of 24 files; 1,376 on the harness |
| loads | [rStartPos](rStartPos.md) | `mprStartPos` @0xd0; 27 paths in 24 of 24 files |
| loads | [rSoundAreaInfo](../sound/rSoundAreaInfo.md) | `mprSoundInfo` @0x148; 24 paths in 24 of 24 files |
| loads | [rWeatherStageInfo](rWeatherStageInfo.md) | `mpWeatherStageInfo` @0x180; 24 paths in 24 of 24 files |
| loads | [rCollision](../collision-and-physics/rCollision.md) | `mprScrSbc[3]` @0x88 and `mprEffSbc`; 23 paths in 10 of 24 files |
| loads | [rWeatherEffectParam](../effect/rWeatherEffectParam.md) | `mpWep` @0x1d0; 19 paths in 19 of 24 files |
| loads | [rStageCustom](rStageCustom.md) | 13 paths in 12 of 24 files |
| loads | [rEffectProvider](../effect/rEffectProvider.md) | `mprEpv` @0x1d8; 12 paths in 12 of 24 files |
| loads | [rNavigationMesh](rNavigationMesh.md) | `mprNaviMesh` @0xb8; 11 paths in 11 of 24 files |
| loads | [rLocationData](rLocationData.md) | `mprLocation` @0x178; 6 paths in 3 of 24 files |
| loads | [rWeatherParamInfoTbl](rWeatherParamInfoTbl.md) | `mpWeatherParamInfoTbl` @0x188; 4 paths in 4 of 24 files |
| loads | [rStageConnect](rStageConnect.md) | 4 paths in 4 of 24 files |
| loads | [rWeatherParamEfcInfo](../effect/rWeatherParamEfcInfo.md) | `mpWeatherParamEfcInfo` @0x1c8; 4 paths in 4 of 24 files |
| loads | [rCameraParamList](../event-and-camera/rCameraParamList.md) | `mprCmrPrmLstFld` @0xd8, `mprCmrPrmLstEvt`; 3 paths in 3 of 24 files |
| loads | [rStageJoint](rStageJoint.md) | 3 paths in 2 of 24 files |
| loads | [rOccluderEx](rOccluderEx.md) | `mprOCC` @0xc8 |
| loads | [rAIPathConsecutive](../ai-and-fsm/rAIPathConsecutive.md) | `mprWayPoint` @0xc0 |
| loads | [rStageInfo](rStageInfo.md) | 27 paths in 24 of 24 files (a stage names itself and its neighbours) |
| held by | [rArchive](../archive-and-container/rArchive.md) | one entry per `stage/st*.arc` |

Through those resources a stage on the harness also loads [rModel](../model-and-mesh/rModel.md), [rTexture](../texture-and-material/rTexture.md), [rMaterial](../texture-and-material/rMaterial.md), [rGrass](rGrass.md), [rSky](rSky.md), [rStarCatalog](rStarCatalog.md), [rOccluder](rOccluder.md), [rWeatherFogInfo](rWeatherFogInfo.md), the effect and the sound classes.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0100/st0100/scr/st0100/etc/st0100.sti` | 595 | `stage/st0100/st0100/scr/st0100/etc` |
| `nativePC/rom/stage/st0433/st0433/scr/st0433/etc/st0433.sti` | 1,035 | `stage/st0433/st0433/scr/st0433/etc` |
| `stage/st0100/st0100.arc:scr\st0100\etc\st0100` | 304 packed, 595 unpacked | `nativePC/rom/stage/st0100` |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100.sti.json`](/client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100.sti.json).
