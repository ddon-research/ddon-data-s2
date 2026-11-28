---
status: reconstructed
---

# rStageInfo

The root description of one stage: its number, the resources it is built from (model scheduler, collisions, navigation mesh, way points, occluder, start positions, cameras, weather, lighting, zones, sounds, location), its spawn position and the grass and performance settings *([inferred](../../glossary.md#inferred) from the members `mprModel`, `mprScrSbc[3]`, `mprNaviMesh`, `mpWeatherStageInfo` and the others it reads)*. One file per stage, `stage/st*/st*/scr/st*/etc/st*.sti`.

## At a glance

| | |
| --- | --- |
| Extension | `.sti` |
| Version | `DATA_VERSION` 81 (at 0x4, after the magic `sti\0`) |
| [DTI](../../glossary.md#dti) id | `0x2e11e10e` |
| Base chain | `rStageInfo : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rStageInfo.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 293 loose files; 293 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 293 of 293 files |
| Save | 293 of 293 round-trip through its own save |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rStageInfo::load` (0x704590, an [approximate body](../../glossary.md#body) that the harness verifies) reads through an `MtDataReader`, every field by `nDDOIO::readData`:

1. `u32` magic, 0x697473 (`sti\0`), and `u32` version, 81.
2. `mStageNo` (`s32`).
3. Resource references, each a class and a path: `mprModel`, `mprFilter`, three pairs of `mprScrSbc` and `mprEffSbc`, `mprNaviMesh`, `mprWayPoint`, `mprOCC`, `mprStartPos`, `mprCmrPrmLstFld`, `mprCmrPrmLstEvt`.
4. `mPos`, `mAng`, `mSceLoadFlag`, `mFlag`.
5. Weather and light: `mpWeatherStageInfo`, `mpWeatherParamInfoTbl`, `mpWeatherParamEfcInfo`, `mpWep`, `mpStageLightSchdl`, `mprEpv` with its three indices (always, day, night).
6. Zones: `mpZoneList[4]`, `mpZoneIndoorScr`, `mpZoneIndoorEfc`, the day and night change frames, `mSkyInfiniteLightGroupType`, `mpZoneUnitCtrl[3]`, `mpZoneStatus`, `mprSoundZone[3]`.
7. `mEqLength[4]`, `mprSoundInfo`, `mprEffectSchdl`, `mprLanternSchdl`, `mIsCraftStage`, `mprLocation`.
8. Grass and performance: `mGrassVisiblePercentMulValue`, `mGrassFadeBeginDistance`, `mGrassFadeEndDistance`, `mPerformanceFlag`, and `mAnotherMapName` (16 characters).

`rStageInfo::save` (0x7055f0, approximate, harness-verified) writes the same fields in the same order.

## Sample values

`nativePC/rom/stage/st0100/st0100/scr/st0100/etc/st0100.sti` (595 bytes): one record. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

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

<!-- data-model:generated begin -->
The classes `rStageInfo` holds its data in, from the DWARF layout records: 1 type with 0 fields, 1 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rStageInfo.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rStageInfo::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rStageInfo`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mStageNo` | `s32` |  |  |
| 0x78 | `mprModel` | `rScheduler*` |  |  |
| 0x80 | `mprFilter` | `rScheduler*` |  |  |
| 0x88 | `mprScrSbc` | `rCollision* [3]` |  |  |
| 0xa0 | `mprEffSbc` | `rCollision* [3]` |  |  |
| 0xb8 | `mprNaviMesh` | `rNavigationMesh*` |  |  |
| 0xc0 | `mprWayPoint` | `rAIPathConsecutive*` |  |  |
| 0xc8 | `mprOCC` | `rOccluderEx*` |  |  |
| 0xd0 | `mprStartPos` | `rStartPos*` |  |  |
| 0xd8 | `mprCmrPrmLstFld` | `rCameraParamList*` |  |  |
| 0xe0 | `mprCmrPrmLstEvt` | `rCameraParamList*` |  |  |
| 0xf0 | `mPos` | `MtVector3` | 16 |  |
| 0x100 | `mAng` | `f32` |  |  |
| 0x104 | `mFlag` | `u32` |  |  |
| 0x108 | `mDayNightLightChgFrame` | `f32` |  |  |
| 0x10c | `mDayNightFogChgFrame` | `f32` |  |  |
| 0x110 | `mSceLoadFlag` | `u32` |  |  |
| 0x114 | `mGrassVisiblePercentMulValue` | `f32` |  |  |
| 0x118 | `mGrassFadeBeginDistance` | `f32` |  |  |
| 0x11c | `mGrassFadeEndDistance` | `f32` |  |  |
| 0x120 | `mprSoundZone` | `rZone* [3]` |  |  |
| 0x138 | `mEqLength` | `f32[4]` |  |  |
| 0x148 | `mprSoundInfo` | `res_ptr<rSoundAreaInfo>` | 8 |  |
| 0x150 | `mIsCraftStage` | `bool` |  |  |
| 0x151 | `mAnotherMapName` | `MT_CHAR[16]` |  |  |
| 0x162 | `mPerformanceFlag` | `u16` |  |  |
| 0x168 | `mprEffectSchdl` | `res_ptr<rScheduler>` | 8 |  |
| 0x170 | `mprLanternSchdl` | `res_ptr<rScheduler>` | 8 |  |
| 0x178 | `mprLocation` | `res_ptr<rLocationData>` | 8 |  |
| 0x180 | `mpWeatherStageInfo` | `res_ptr<rWeatherStageInfo>` | 8 |  |
| 0x188 | `mpWeatherParamInfoTbl` | `res_ptr<rWeatherParamInfoTbl>` | 8 |  |
| 0x190 | `mpStageLightSchdl` | `res_ptr<rScheduler>` | 8 |  |
| 0x198 | `mpZoneList` | `res_ptr<rZone>[4]` | 32 |  |
| 0x1b8 | `mpZoneIndoorScr` | `res_ptr<rZone>` | 8 |  |
| 0x1c0 | `mpZoneIndoorEfc` | `res_ptr<rZone>` | 8 |  |
| 0x1c8 | `mpWeatherParamEfcInfo` | `res_ptr<rWeatherParamEfcInfo>` | 8 |  |
| 0x1d0 | `mpWep` | `res_ptr<rWeatherEffectParam>` | 8 |  |
| 0x1d8 | `mprEpv` | `res_ptr<rEffectProvider>` | 8 |  |
| 0x1e0 | `mEpvIndexAlways` | `s32` |  |  |
| 0x1e4 | `mEpvIndexDay` | `s32` |  |  |
| 0x1e8 | `mEpvIndexNight` | `s32` |  |  |
| 0x1ec | `mSkyInfiniteLightGroupType` | `s32` |  |  |
| 0x1f0 | `mpZoneUnitCtrl` | `res_ptr<rZone>[3]` | 24 |  |
| 0x208 | `mpZoneStatus` | `res_ptr<rZone>` | 8 |  |

### Nested types

#### `rStageInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Enums

#### `rStageInfo::LOAD_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `LOAD_FLAG_SCE_DOOR` | 1 |  |
| `LOAD_FLAG_SCE_FSM` | 2 |  |
| `LOAD_FLAG_TREE` | 4 |  |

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

- `aStage::loadResUnitCtrl` (`shared/aStage.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

rStageInfo has 40 resource neighbours, too many for one diagram; the category graph on [About how the resources connect](../../../explanation/resources/connectedness.md) shows the links between [the categories](../index.md#the-categories) instead.

The stage's resources, as members of `rStageInfo` (the edge table's DWARF rows) and as paths in its files:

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
