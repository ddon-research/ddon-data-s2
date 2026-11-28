---
status: reconstructed
---

# rWeatherStageInfo

A stage's sky: the sky resources, the model scheduler, the star model, texture and catalog, the star size, intensity and twinkle, and the environment map's colours *(inferred from the members `mpSkyRes`, `mpStarModel`, `mpStarCatalog`, `mStarSize` and the others it reads)*.

## At a glance

| | |
| --- | --- |
| Extension | `.wsi` |
| Version | `DATA_VERSION` 7 (`u32` at 0x4, after `MAGIC_NUM = 0x5f495357`, `WSI_`) |
| DTI id | `0x14a7b5c9` |
| Base chain | `rWeatherStageInfo : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rWeatherInfo.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 299 loose files; 299 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 299 of 299 files |
| Save | 299 of 299 round-trip through its own save |
| Status | whole |

## Inner workings

`rWeatherStageInfo::load` (0x715d10, a recorded body) reads through an `MtDataReader`:

1. `u32` magic and `u32` version, compared with `MAGIC_NUM` and `DATA_VERSION` (7).
2. Six resource references, each a 64-character class name and, when it is not empty, a 64-character path that the load creates at once with `sResource::create`: `mpSkyRes` and `mpRefSkyRes` ([rSky](rSky.md)), `mpModelScheduler` ([rScheduler](../event-and-camera/rScheduler.md)), `mpStarModel` ([rModel](../model-and-mesh/rModel.md)), `mpStarTex` ([rTexture](../texture-and-material/rTexture.md)), `mpStarCatalog` ([rStarCatalog](rStarCatalog.md)).
3. `mStarSize`, `mStarrySkyIntensity`, `mStarTwinkleAmplitude` (`f32`).
4. `mEnvMapBaseColor[2]` (three floats each) and `mEnvMapBlendColorScale[2]`.

`rWeatherStageInfo::save` (0x7160f0, a recorded body) writes the same; an absent reference is written as an empty name.

## Sample values

`nativePC/rom/stage/edit/character_edit_000/scr/sky/w_st_def.wsi` (215 bytes): one record. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 |
| --- | --- |
| `EnvMapBaseColor` | [2 entries] |
| `EnvMapBlendColorScale` | [0.8, 0.05] |
| `ModelScheduler` | {Path: "scr\sky\st_model_sdl", Type: "rScheduler"} |
| `RefSkyRes` | {Path: "scr\sky\st_all_sky_F", Type: "rSky"} |
| `SkyRes` | {Path: "scr\sky\st_all_sky_F", Type: "rSky"} |
| `StarCatalog` | {Path: "scr\sky\ddstar", Type: "rStarCatalog"} |
| `StarModel` | {Path: "scr\sky\star_all", Type: "rModel"} |
| `StarSize` | 4.5 |

The first 8 of 11 members.

## References

```mermaid
--8<-- "diagrams/classes-weatherstageinfo.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rSky](rSky.md) | members `mpSkyRes` @0x70 and `mpRefSkyRes`, created in `load` (`shared/rWeatherInfo.cpp:1211`); 6 paths in 3 of 24 sampled files |
| loads | [rScheduler](../event-and-camera/rScheduler.md) | member `mpModelScheduler` @0x80 (`:1223`); 3 paths in 3 of 24 files |
| loads | [rModel](../model-and-mesh/rModel.md) | member `mpStarModel` @0x88 (`:1229`); 3 paths in 3 of 24 files |
| loads | [rTexture](../texture-and-material/rTexture.md) | member `mpStarTex` @0x90 (`:1235`); 24 paths in 24 of 24 files; 427 on the harness |
| loads | [rStarCatalog](rStarCatalog.md) | member `mpStarCatalog` @0x98 (`:1241`); 3 paths in 3 of 24 files |
| loads | [rMaterial](../texture-and-material/rMaterial.md) | 3 paths in 3 of 24 files, through the star model |
| loaded by | [rStageInfo](rStageInfo.md) | member `rStageInfo::mpWeatherStageInfo` @0x180; 24 paths in 24 of 24 sampled files |
| named by | [rEditStageParam](rEditStageParam.md) | 5 paths in its one file |
| held by | [rArchive](../archive-and-container/rArchive.md) | `title.arc`, `stage/edit/*.arc` and the stage archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/edit/character_edit_000/scr/sky/w_st_def.wsi` | 215 | `stage/edit/character_edit_000/scr/sky` |
| `nativePC/rom/stage/st0430/st0430/scr/sky/w_st_no_sky.wsi` | 84 | `stage/st0430/st0430/scr/sky` |
| `title.arc:scr\sky\w_st_def` | 136 packed, 215 unpacked | `nativePC/rom` |
