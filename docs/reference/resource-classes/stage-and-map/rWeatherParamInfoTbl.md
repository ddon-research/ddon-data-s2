---
status: reconstructed
---

# rWeatherParamInfoTbl

How each weather looks on one [stage](../../glossary.md#stage): per weather its light parameters, the sound volume, the star intensity, light scales and colours, a fog curve ([rWeatherFogInfo](rWeatherFogInfo.md)), a weather sound and its clouds *([inferred](../../glossary.md#inferred) from the members of `cWeatherParamInfo`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.wtl` |
| Version | 12 (`u32` at 0x0, compared by `rTbl2<T>::loadRoot` with `getDataVersion()`) |
| [DTI](../../glossary.md#dti) id | `0x735d81fa` |
| [Base chain](../../glossary.md#base-chain) | `rWeatherParamInfoTbl : rTbl2<cWeatherParamInfo> : rTbl2Base : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rWeatherInfo.h`](/recompilation/src/DD_ONLINE/prog/rWeatherInfo.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 64 loose files; 64 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 64 of 64 files |
| Save | derived 64 of 64 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2](../../formats/rtbl2.md) table loads through `rTbl2<cWeatherParamInfo>::load` (0x1aba450, rendered) and `loadCore`, which call `rWeatherParamInfoTbl::loadData` (0x714970, a [recorded body](../../glossary.md#recorded-body)) once per record:

1. `mWeatherParam` by its own `load`.
2. `mWeatherID`, `mWeatherSoundVolume`, `mWeatherStarIntensity`, `mLightMainIntensityScale`, `mLightMainSatuationScale`, `mLightSubDayColor`, `mLightHemiDayColor`, `mLightHemiDayRevColor`.
3. Two resource references, each a 64-character class name and, when it is not empty, a 64-character path that the load creates at once with `sResource::create`: the fog curve into `mpFogParam`, then the sound into `mpSoundReq`.
4. `mClouds` through `nDDOIO::readMtArray`.

The game cannot write the table; the derived save inverts the load.

## Sample values

`nativePC/rom/stage/st0211/st0211/scr/sky/w_param_def.wtl` (648 bytes): 3 records of `cWeatherParamInfo` (240 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 | Record 1 | Record 2 |
| --- | --- | --- | --- |
| `mWeatherID` | 1 | 2 | 3 |
| `mWeatherSoundVolume` | 1 | 0.5 | 0 |
| `mWeatherStarIntensity` | 30 | 30 | 1 |
| `mLightMainIntensityScale` | 3 | 3.6 | 1.26 |
| `mLightMainSatuationScale` | 1 | 1 | 1 |
| `mLightSubDayColor` † | {X: 0.21, Y: 0.3036, Z: 0.39} | {X: 0.05, Y: 0.105, Z: 0.15} | {X: 0.0486, Y: 0.06114, Z: 0.0714} |
| `mLightHemiDayColor` † | {X: 0.15, Y: 0.306, Z: 0.45} | {X: 0.21, Y: 0.336, Z: 0.39} | {X: 0.042, Y: 0.0744, Z: 0.078} |
| `mLightHemiDayRevColor` † | {X: 0.105, Y: 0.1518, Z: 0.195} | {X: 0.042, Y: 0.0672, Z: 0.078} | {X: 0.028, Y: 0.0496, Z: 0.052} |

The first 8 of 9 members. † [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. 3 members the dump does not print and the extractor does not name are left out. ddon-extractor's JSON agrees on all 15 values compared.

## Data model

A weather parameter table says how each weather looks in a stage: one record per weather (1 to 3) with the sky and cloud parameters, the light's scales and colours, the weather's sound and volume, the star brightness, the fog ([rWeatherFogInfo](rWeatherFogInfo.md)) and the cloud models. 64 tables, 182 records. See [Weather](../../../explanation/features/weather.md).

<!-- data-model:generated begin -->
The classes `rWeatherParamInfoTbl` holds its data in: 5 types with 32 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rWeatherParamInfoTbl.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cWeatherParamInfo`](../../data-classes/stage-and-map/cWeatherParamInfo.md) | One weather's look: sky, light, sound and clouds. | `cWeatherObjectRes` | 12 |
| `rWeatherParamInfoTbl::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rWeatherParamInfoTbl`

No data members.

### Nested types

#### `rWeatherParamInfoTbl::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cWeatherCloudModel` | 8 | 48 | [`cWeatherCloudModel`](../../data-classes/stage-and-map/cWeatherCloudModel.md) |
| `cWeatherObjectRes` | 0 | 8 | [`cWeatherObjectRes`](../../data-classes/shared/cWeatherObjectRes.md) |
| `cWeatherParam` | 12 | 96 | [`cWeatherParam`](../../data-classes/stage-and-map/cWeatherParam.md) |
| `cWeatherParamInfo` | 12 | 240 | [`cWeatherParamInfo`](../../data-classes/stage-and-map/cWeatherParamInfo.md) |

### Other resources it names

- [`rModel`](../model-and-mesh/rModel.md)
- [`rSoundRequest`](../sound/rSoundRequest.md)
- [`rWeatherFogInfo`](rWeatherFogInfo.md)

### Readers

- `__asm__` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `aTitle::loadResTitleWeather` (`recompilation/src/DD_ONLINE/prog/aTitle.cpp`)
- `calcWeatherFogInfoTime` (`recompilation/src/DD_ONLINE/prog/rWeatherInfo.cpp`)
- `calcWeatherFogInfoTime` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `sWeatherManager::initWeatherCloud` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `sWeatherManager::initWeatherCloudSub` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `sWeatherManager::setWeatherParamInfoTbl` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `sWeatherManager::updateSkyParamNextWeather` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `sWeatherManager::updateWeatherParamBlend` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `sWeatherManager::updateWeatherParamHemiLightBlend` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rWeatherParamInfoTbl`, which the export leaves out
- `uSkyExt::updateWeather` (`recompilation/src/DD_ONLINE/prog/uSkyExt.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 182 records of `cWeatherParamInfo` in 64 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 910 values compared in 64 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 64 | 182 | 2 | 3 | 3 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/stage/st#/st#/scr/sky/*.wtl` | 58 | 164 |
| `nativePC/rom/stage/edit/character_edit_#/scr/sky/*.wtl` | 5 | 15 |
| `nativePC/rom/title/scr/sky/*.wtl` | 1 | 3 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mWeatherID` | 0x70 | 182 | 3 | `1` | `3` | `2` (64), `3` (64), `1` (54) |
| `mWeatherSoundVolume` | 0x74 | 182 | 3 | `0` | `1` | `0` (64), `0.5` (64), `1` (54) |
| `mWeatherStarIntensity` | 0x78 | 182 | 2 | `1` | `30` | `30` (118), `1` (64) |
| `mLightMainIntensityScale` | 0x7c | 182 | 4 | `1.26` | `3.6` | `1.26` (64), `3` (54), `3.6` (53) |
| `mLightMainSatuationScale` | 0x80 | 182 | 1 | `1` | `1` | `1` (182) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/stage/st0211/st0211/scr/sky/w_param_def.wtl`.

<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-weatherparaminfotbl.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rWeatherFogInfo](rWeatherFogInfo.md) | created in `loadData` (`shared/rWeatherInfo.cpp:1049`); 69 paths in 24 of 24 sampled files; 182 on the harness |
| loads | [rSoundRequest](../sound/rSoundRequest.md) | created in `loadData` (`shared/rWeatherInfo.cpp:1055`) |
| loads | [rModel](../model-and-mesh/rModel.md) | 72 paths in 24 of 24 files; 122 on the harness |
| loads | [rMaterial](../texture-and-material/rMaterial.md) | 72 paths in 24 of 24 files |
| loaded by | [rStageInfo](rStageInfo.md) | member `rStageInfo::mpWeatherParamInfoTbl` @0x188; 4 paths in 4 of 24 sampled files |
| named by | [rEditStageParam](rEditStageParam.md) | 5 paths in its one file |
| held by | [rArchive](../archive-and-container/rArchive.md) | `title.arc`, `stage/edit/*.arc` and the stage archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0211/st0211/scr/sky/w_param_def.wtl` | 648 | `stage/st0211/st0211/scr/sky` |
| `nativePC/rom/stage/st0433/st0433/scr/sky/w_param_def_noSunny_m_fin.wtl` | 446 | `stage/st0433/st0433/scr/sky` |
| `title.arc:scr\sky\w_param_def_mergoda` | 360 packed, 819 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [Weather and time](../../../explanation/features/weather.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/edit/character_edit_000/scr/sky/w_param_def.wtl.json`](/client/02030004-v2/stage/edit/character_edit_000/scr/sky/w_param_def.wtl.json).
