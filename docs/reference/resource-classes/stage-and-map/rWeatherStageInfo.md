---
status: reconstructed
---

# rWeatherStageInfo

A [stage](../../glossary.md#stage)'s sky: the sky resources, the model scheduler, the star model, texture and catalog, the star size, intensity and twinkle, and the environment map's colours *([inferred](../../glossary.md#inferred) from the members `mpSkyRes`, `mpStarModel`, `mpStarCatalog`, `mStarSize` and the others it reads)*.

## At a glance

| | |
| --- | --- |
| Extension | `.wsi` |
| Version | `DATA_VERSION` 7 (`u32` at 0x4, after `MAGIC_NUM = 0x5f495357`, `WSI_`) |
| [DTI](../../glossary.md#dti) id | `0x14a7b5c9` |
| [Base chain](../../glossary.md#base-chain) | `rWeatherStageInfo : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rWeatherInfo.h`](/recompilation/src/DD_ONLINE/prog/rWeatherInfo.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 299 loose files; 299 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 299 of 299 files |
| Save | own 299 of 299 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rWeatherStageInfo::load` (0x715d10, a [recorded body](../../glossary.md#recorded-body)) reads through an `MtDataReader`:

1. `u32` magic and `u32` version, compared with `MAGIC_NUM` and `DATA_VERSION` (7).
2. Six resource references, each a 64-character class name and, when it is not empty, a 64-character path that the load creates at once with `sResource::create`: `mpSkyRes` and `mpRefSkyRes` ([rSky](rSky.md)), `mpModelScheduler` ([rScheduler](../event-and-camera/rScheduler.md)), `mpStarModel` ([rModel](../model-and-mesh/rModel.md)), `mpStarTex` ([rTexture](../texture-and-material/rTexture.md)), `mpStarCatalog` ([rStarCatalog](rStarCatalog.md)).
3. `mStarSize`, `mStarrySkyIntensity`, `mStarTwinkleAmplitude` (`f32`).
4. `mEnvMapBaseColor[2]` (three floats each) and `mEnvMapBlendColorScale[2]`.

`rWeatherStageInfo::save` (0x7160f0, a recorded body) writes the same; an absent reference is written as an empty name.

## Sample values

`nativePC/rom/stage/edit/character_edit_000/scr/sky/w_st_def.wsi` (215 bytes): one record. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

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

## Data model

A stage's sky set-up: the sky ([rSky](rSky.md)) and a second one for reflections, the star model, texture and catalogue, and how the stars and the environment map look. Most stages use one of two files, `scr\sky\w_st_no_sky` (233 stages) or `w_st_def` (60). See [Weather](../../../explanation/features/weather.md).

<!-- data-model:generated begin -->
The classes `rWeatherStageInfo` holds its data in: 1 type with 0 fields; of the types, its own code names 1 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rWeatherStageInfo.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rWeatherStageInfo::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rWeatherStageInfo`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpSkyRes` | `res_ptr<rSky>` | 8 | The sky (`rSky`): sun, moon, stars and the atmosphere's scattering. |
| 0x78 | `mpRefSkyRes` | `res_ptr<rSky>` | 8 | A second sky used for reflections *(inferred: `Ref`)*. |
| 0x80 | `mpModelScheduler` | `res_ptr<rScheduler>` | 8 | The sky model scheduler *(inferred: the name)*. |
| 0x88 | `mpStarModel` | `res_ptr<rModel>` | 8 | The model the stars are drawn on. |
| 0x90 | `mpStarTex` | `res_ptr<rTexture>` | 8 | The stars' texture. |
| 0x98 | `mpStarCatalog` | `res_ptr<rStarCatalog>` | 8 | The star positions (`rStarCatalog`). |
| 0xa0 | `mStarSize` | `f32` |  | The size a star is drawn at *(inferred: the name)*. |
| 0xa4 | `mStarrySkyIntensity` | `f32` |  | The brightness of the starry sky *(inferred: the name)*. |
| 0xa8 | `mStarTwinkleAmplitude` | `f32` |  | How strongly the stars twinkle *(inferred: the name)*. |
| 0xb0 | `mEnvMapBaseColor` | `MtVector3[2]` | 32 | Two base colours of the environment map *(inferred: day and night, from the pair)*. |
| 0xd0 | `mEnvMapBlendColorScale` | `f32[2]` |  | Two scales for blending them *(inferred: the name)*. |

### Nested types

#### `rWeatherStageInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Enums

#### `rWeatherStageInfo::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `MAGIC_NUM` | 1598640983 | The file's magic, 0x5F494557 (`WEI_`). |
| `DATA_VERSION` | 7 | The format version the load requires, 7. |

### Other resources it names

- [`rModel`](../model-and-mesh/rModel.md)
- [`rScheduler`](../event-and-camera/rScheduler.md)
- [`rSky`](rSky.md)
- [`rStarCatalog`](rStarCatalog.md)
- [`rTexture`](../texture-and-material/rTexture.md)

### Readers

- `aTitle::loadResTitleWeather` (`recompilation/src/DD_ONLINE/prog/aTitle.cpp`)
- `sWeatherManager::loadResStageWeatherSkyStar` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `sWeatherManager::releaseWeatherStageInfo` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `sWeatherManager::setWeatherStageInfo` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `sWeatherManager::setupWeatherStageUnit` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `sWeatherManager::updateSkyParamEnvMap` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 299 records in 299 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 299 | 299 | 1 | 1 | 1 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/stage/st#/st#/scr/sky/*.wsi` | 293 | 293 |
| `nativePC/rom/stage/edit/character_edit_#/scr/sky/*.wsi` | 5 | 5 |
| `nativePC/rom/title/scr/sky/*.wsi` | 1 | 1 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `EnvMapBaseColor[].X` |  | 598 | 2 | `0.3` | `1.0` | `0.3` (299), `1.0` (299) |
| `EnvMapBaseColor[].Y` |  | 598 | 2 | `0.3` | `1.0` | `0.3` (299), `1.0` (299) |
| `EnvMapBaseColor[].Z` |  | 598 | 2 | `0.3` | `1.0` | `0.3` (299), `1.0` (299) |
| `EnvMapBlendColorScale` |  | 299 | 1 |  |  | `[0.8, 0.05]` (299) |
| `ModelScheduler.Path` |  | 64 | 2 |  |  | `"scr\sky\st_model_sdl"` (62), `"scr\sky\st_model_ce_sdl"` (2) |
| `ModelScheduler.Type` |  | 64 | 1 |  |  | `"rScheduler"` (64) |
| `RefSkyRes.Path` |  | 64 | 1 |  |  | `"scr\sky\st_all_sky_F"` (64) |
| `RefSkyRes.Type` |  | 64 | 1 |  |  | `"rSky"` (64) |
| `SkyRes.Path` |  | 64 | 1 |  |  | `"scr\sky\st_all_sky_F"` (64) |
| `SkyRes.Type` |  | 64 | 1 |  |  | `"rSky"` (64) |
| `StarCatalog.Path` |  | 64 | 1 |  |  | `"scr\sky\ddstar"` (64) |
| `StarCatalog.Type` |  | 64 | 1 |  |  | `"rStarCatalog"` (64) |
| `StarModel.Path` |  | 64 | 1 |  |  | `"scr\sky\star_all"` (64) |
| `StarModel.Type` |  | 64 | 1 |  |  | `"rModel"` (64) |
| `StarSize` |  | 299 | 2 | `4.0` | `4.5` | `4.0` (235), `4.5` (64) |
| `StarTex.Path` |  | 299 | 1 |  |  | `"scr\sky\hoshi2_BM"` (299) |
| `StarTex.Type` |  | 299 | 1 |  |  | `"rTexture"` (299) |
| `StarTwinkleAmplitude` |  | 299 | 2 | `0.3` | `0.4` | `0.4` (235), `0.3` (64) |
| `StarrySkyIntensity` |  | 299 | 1 | `3.0` | `3.0` | `3.0` (299) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `StageResourcePointer` | 619 |
| `WeatherStageInfo` | 299 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/stage/edit/character_edit_000/scr/sky/w_st_def.wsi`.

<!-- data-model:statistics end -->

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

**See also:** how the game uses this class in [Weather and time](../../../explanation/features/weather.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/edit/character_edit_000/scr/sky/w_st_def.wsi.json`](/client/02030004-v2/stage/edit/character_edit_000/scr/sky/w_st_def.wsi.json).
