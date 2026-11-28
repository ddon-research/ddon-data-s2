---
status: reconstructed
---

# rStageInfo

The root description of one stage: its number, the resources it is built from (model scheduler, collisions, navigation mesh, way points, occluder, start positions, cameras, weather, lighting, zones, sounds, location), its spawn position and the grass and performance settings *(inferred from the members `mprModel`, `mprScrSbc[3]`, `mprNaviMesh`, `mpWeatherStageInfo` and the others it reads)*. One file per stage, `stage/st*/st*/scr/st*/etc/st*.sti`.

## At a glance

| | |
| --- | --- |
| Extension | `.sti` |
| Version | `DATA_VERSION` 81 (at 0x4, after the magic `sti\0`) |
| DTI id | `0x2e11e10e` |
| Base chain | `rStageInfo : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rStageInfo.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 293 loose files; 293 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 293 of 293 files |
| Save | 293 of 293 round-trip through its own save |
| Status | whole |

## Inner workings

`rStageInfo::load` (0x704590, an approximate body that the harness verifies) reads through an `MtDataReader`, every field by `nDDOIO::readData`:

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
