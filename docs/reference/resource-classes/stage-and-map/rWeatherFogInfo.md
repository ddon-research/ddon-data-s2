---
status: reconstructed
---

# rWeatherFogInfo

A fog curve over the day: per entry a time, the fog's start and end distances, an exponential density and a colour *(inferred from the members of `cWeatherFogInfo`)*. A weather parameter set ([rWeatherParamInfoTbl](rWeatherParamInfoTbl.md)) names one per weather.

## At a glance

| | |
| --- | --- |
| Extension | `.wtf` |
| Version | 3 (`u32` at 0x0, compared by `rTbl2<T>::loadRoot` with `getDataVersion()`) |
| DTI id | `0x2fc59f45` |
| Base chain | `rWeatherFogInfo : rTbl2<cWeatherFogInfo> : rTbl2Base : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rWeatherInfo.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 182 loose files; 182 archive entries |
| Load and save code | load: out of line; save: absent |
| Load | 182 of 182 files |
| Save | 182 of 182 round-trip through a derived save |
| Status | whole |

## Inner workings

The [rTbl2](../../formats/rtbl2.md) table loads through `rTbl2<cWeatherFogInfo>::load` (0x1abad00, rendered) and `loadCore`, which call `rWeatherFogInfo::loadData` (0x7151e0, rendered) once per record: `mTime` (`u32`), `mStart`, `mEnd`, `mExponentDensity` (`f32`) and `mColor` (three floats). The game cannot write the table; the derived save inverts the load.

## Sample values

`nativePC/rom/stage/st0210/st0210/scr/sky/fog_def_m_f.wtf` (92 bytes): 3 records of `cWeatherFogInfo` (48 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| `mTime` | `mStart` | `mEnd` | `mExponentDensity` | `mChgMode` | `mColor` † |
| --- | --- | --- | --- | --- | --- |
| 14400000 | 1000 | 100000 | 16 | 0 | {X: 0.0045, Y: 0.00488, Z: 0.0055} |
| 43200000 | 1000 | 100000 | 16 | 0 | {X: 0.188254, Y: 0.347661, Z: 0.607746} |
| 73800000 | 1000 | 100000 | 16 | 0 | {X: 0.0045, Y: 0.00488, Z: 0.0055} |

† ddon-extractor's value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 12 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded by | [rWeatherParamInfoTbl](rWeatherParamInfoTbl.md) | `rWeatherParamInfoTbl::loadData` creates it into `mpFogParam`; 69 paths in 24 of 24 sampled files |
| held by | [rArchive](../archive-and-container/rArchive.md) | `title.arc`, `stage/edit/*.arc` and the stage archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0210/st0210/scr/sky/fog_def_m_f.wtf` | 92 | `stage/st0210/st0210/scr/sky` |
| `nativePC/rom/stage/st0433/st0433/scr/sky/fog_def_m_c_fin.wtf` | 92 | `stage/st0433/st0433/scr/sky` |
| `title.arc:scr\sky\fog_def_s_f` | 72 packed, 92 unpacked | `nativePC/rom` |
