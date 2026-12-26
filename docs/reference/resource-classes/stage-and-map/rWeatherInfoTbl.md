---
status: reconstructed
---

# rWeatherInfoTbl

The game's list of weathers: per weather an id, a blend time, a water rate, attribute flags, and the effect and sound scripts it plays *([inferred](../../glossary.md#inferred) from the members of `cWeatherInfo`)*. One table, `weather/scr/sky/weathertbl.wta`.

## At a glance

| | |
| --- | --- |
| Extension | `.wta` |
| Version | 16 (`u32` at 0x0, compared by `rTbl2<T>::loadRoot` with `getDataVersion()`) |
| [DTI](../../glossary.md#dti) id | `0x7e7111a3` |
| [Base chain](../../glossary.md#base-chain) | `rWeatherInfoTbl : rTbl2<cWeatherInfo> : rTbl2Base : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rWeatherInfo.h`](/recompilation/src/DD_ONLINE/prog/rWeatherInfo.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | derived 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2](../../formats/rtbl2.md) table loads through `rTbl2<cWeatherInfo>::load` (0x1aba070, rendered) and `loadCore` (0x1aba180, rendered), which call `rWeatherInfoTbl::loadData` (0x713d40, an [approximate body](../../glossary.md#approximate-body)) once per record:

1. `mID` (`u16`), `mToFrame` and `mWaterLRate` (`f32`).
2. `mWeatherAttrFlag`: a `u32` count of 4-byte words, read in one block.
3. `mScriptsEfc` and `mScriptsSound`, each by its own `load`.

The game cannot write the table; the derived save is written by hand.

## Sample values

`nativePC/rom/weather/scr/sky/weathertbl.wta` (6,312 bytes): 4 records of `cWeatherInfo` (304 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mID` | `mToFrame` | `mWaterLRate` |
| --- | --- | --- |
| 0 | 200 | 1 |
| 1 | 200 | 1 |
| 2 | 200 | 0.5 |
| 3 | 200 | 0.25 |

3 members the dump does not print and the extractor does not name are left out.

## Data model

The weather info table defines the four weathers: each with its change time (200 frames), a water level rate and the effect and sound script commands it runs, which can be limited to some [stages](../../glossary.md#stage). See [Weather](../../../explanation/features/weather.md).

<!-- data-model:generated begin -->
The classes `rWeatherInfoTbl` holds its data in: 6 types with 12 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rWeatherInfoTbl.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cWeatherInfo`](../../data-classes/stage-and-map/cWeatherInfo.md) | One weather: its id, change time, water level and the effect and sound scripts it runs. | `cWeatherObjectRes` | 6 |
| `rWeatherInfoTbl::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rWeatherInfoTbl`

No data members.

### Nested types

#### `rWeatherInfoTbl::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cWeatherInfo` | 6 | 304 | [`cWeatherInfo`](../../data-classes/stage-and-map/cWeatherInfo.md) |
| `cWeatherObjectRes` | 0 | 8 | [`cWeatherObjectRes`](../../data-classes/shared/cWeatherObjectRes.md) |
| `cWeatherScriptCmd` | 4 | 80 | [`cWeatherScriptCmd`](../../data-classes/stage-and-map/cWeatherScriptCmd.md) |
| `cWeatherScriptCmds` | 1 | 136 | [`cWeatherScriptCmds`](../../data-classes/stage-and-map/cWeatherScriptCmds.md) |
| `nDDOUtility::cBitSet<32>` | 1 | 4 | [`nDDOUtility::cBitSet<32>`](../../data-classes/shared/nDDOUtility.cBitSet-32.md) |

### Readers

- `rTbl2<cWeatherInfo>::allocData` (`recompilation/src/DD_ONLINE/prog/rWeatherInfo.cpp`)
- `sFlag::resetSystemFlagStage` (`recompilation/src/DD_ONLINE/prog/sFlag.cpp`)
- `sWeatherManager::loadWeatherInfoTbl` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `sWeatherManager::releaseWeatherInfoTbl` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rWeatherInfoTbl`, which the export leaves out
- `uEffectExt::setWeatherOnFlag` (`recompilation/src/DD_ONLINE/prog/uEffectExt.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 4 records of `cWeatherInfo` in 1 file. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 4 | 4 | 4 | 4 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/weather/scr/sky/*.wta` | 1 | 4 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mID` | 0x8 | 4 | 4 | `0` | `3` | `0` (1), `1` (1), `2` (1) |
| `mToFrame` | 0xc | 4 | 1 | `200` | `200` | `200` (4) |
| `mWaterLRate` | 0x10 | 4 | 3 | `0.25` | `1` | `1` (2), `0.25` (1), `0.5` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/weather/scr/sky/weathertbl.wta`.

<!-- data-model:statistics end -->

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

**See also:** how the game uses this class in [Weather and time](../../../explanation/features/weather.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/weather/scr/sky/weathertbl.wta.json`](/client/02030004-v2/weather/scr/sky/weathertbl.wta.json).
