---
status: reconstructed
---

# rWeatherParamInfoTbl

How each weather looks on one stage: per weather its light parameters, the sound volume, the star intensity, light scales and colours, a fog curve ([rWeatherFogInfo](rWeatherFogInfo.md)), a weather sound and its clouds *(inferred from the members of `cWeatherParamInfo`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.wtl` |
| Version | 12 (`u32` at 0x0, compared by `rTbl2<T>::loadRoot` with `getDataVersion()`) |
| DTI id | `0x735d81fa` |
| Base chain | `rWeatherParamInfoTbl : rTbl2<cWeatherParamInfo> : rTbl2Base : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rWeatherInfo.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 64 loose files; 64 archive entries |
| Load and save code | load: out of line; save: absent |
| Load | 64 of 64 files |
| Save | 64 of 64 round-trip through a derived save |
| Status | whole |

## Inner workings

The [rTbl2](../../formats/rtbl2.md) table loads through `rTbl2<cWeatherParamInfo>::load` (0x1aba450, rendered) and `loadCore`, which call `rWeatherParamInfoTbl::loadData` (0x714970, a recorded body) once per record:

1. `mWeatherParam` by its own `load`.
2. `mWeatherID`, `mWeatherSoundVolume`, `mWeatherStarIntensity`, `mLightMainIntensityScale`, `mLightMainSatuationScale`, `mLightSubDayColor`, `mLightHemiDayColor`, `mLightHemiDayRevColor`.
3. Two resource references, each a 64-character class name and, when it is not empty, a 64-character path that the load creates at once with `sResource::create`: the fog curve into `mpFogParam`, then the sound into `mpSoundReq`.
4. `mClouds` through `nDDOIO::readMtArray`.

The game cannot write the table; the derived save inverts the load.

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
