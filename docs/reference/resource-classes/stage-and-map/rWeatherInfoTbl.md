---
status: reconstructed
---

# rWeatherInfoTbl

The game's list of weathers: per weather an id, a blend time, a water rate, attribute flags, and the effect and sound scripts it plays *(inferred from the members of `cWeatherInfo`)*. One table, `weather/scr/sky/weathertbl.wta`.

## At a glance

| | |
| --- | --- |
| Extension | `.wta` |
| Version | 16 (`u32` at 0x0, compared by `rTbl2<T>::loadRoot` with `getDataVersion()`) |
| DTI id | `0x7e7111a3` |
| Base chain | `rWeatherInfoTbl : rTbl2<cWeatherInfo> : rTbl2Base : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rWeatherInfo.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 1 archive entry |
| Load and save code | load: out of line; save: absent |
| Load | 1 of 1 file |
| Save | 1 of 1 round-trips through a derived save |
| Status | whole |

## Inner workings

The [rTbl2](../../formats/rtbl2.md) table loads through `rTbl2<cWeatherInfo>::load` (0x1aba070, rendered) and `loadCore` (0x1aba180, rendered), which call `rWeatherInfoTbl::loadData` (0x713d40, an approximate body) once per record:

1. `mID` (`u16`), `mToFrame` and `mWaterLRate` (`f32`).
2. `mWeatherAttrFlag`: a `u32` count of 4-byte words, read in one block.
3. `mScriptsEfc` and `mScriptsSound`, each by its own `load`.

The game cannot write the table; the derived save is written by hand.

## Sample values

`nativePC/rom/weather/scr/sky/weathertbl.wta` (6,312 bytes): 4 records of `cWeatherInfo` (304 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| `mID` | `mToFrame` | `mWaterLRate` |
| --- | --- | --- |
| 0 | 200 | 1 |
| 1 | 200 | 1 |
| 2 | 200 | 0.5 |
| 3 | 200 | 0.25 |

3 members the dump does not print and the extractor does not name are left out.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| names | [rSoundRequest](../sound/rSoundRequest.md) | 32 DTI ids in its file |
| names | [rEffectProvider](../effect/rEffectProvider.md) | 12 DTI ids in its file |
| held by | [rArchive](../archive-and-container/rArchive.md) | `weather.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/weather/scr/sky/weathertbl.wta` | 6,312 | `weather/scr/sky` |
| `weather.arc:scr\sky\weathertbl` | 504 packed, 6,312 unpacked | `nativePC/rom` |
