---
status: reconstructed
---

# rWeatherParamEfcInfo

A [stage](../../glossary.md#stage)'s weather effects: per weather id, the weather effect parameters to load *(from the record field `mWeatherID` and the load, which creates an [rWeatherEffectParam](../effect/rWeatherEffectParam.md) per record)*.

## At a glance

| | |
| --- | --- |
| Extension | `.wte` |
| Version | 1 (`u32` at 0x0, the [rTbl2](../../glossary.md#rtbl2) version) |
| [DTI](../../glossary.md#dti) id | `0x418ee289` |
| [Base chain](../../glossary.md#base-chain) | `rWeatherParamEfcInfo : rTbl2Base : cResource : MtObject` |
| Category | [Effect](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rWeatherInfo.h`](/recompilation/src/DD_ONLINE/prog/rWeatherInfo.h) (declared beside the weather classes) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 65 loose files; 65 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent (only `cResource::save`) |
| Load | 65 of 65 files |
| Save | derived 65 of 65 (an inverted derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cWeatherParamEfcInfo` records, read by `rTbl2<cWeatherParamEfcInfo>::load` (0x1abaa40) and `loadCore` (0x1abab50). `rWeatherParamEfcInfo::loadData` (0x714e60, a [recorded body](../../glossary.md#recorded-body)) reads per record:

1. `mWeatherID`.
2. A 64-byte class name. When it is not empty, the class is looked up with `MtDTI::from(name, cResource::DTI)`, a 64-byte path follows, and `mpEfcParam` becomes the resource created from both through `sResource::create`: in every sampled file an [rWeatherEffectParam](rWeatherEffectParam.md).

Every sampled file holds 3 records (`u32` at 0x4 in 64 of 64).

## Sample values

`nativePC/rom/stage/edit/character_edit_000/effect/wep/w_st0201.wte` (146 bytes): 3 records of `cWeatherParamEfcInfo` (24 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mWeatherID` |
| --- |
| 1 |
| 2 |
| 3 |

1 member the dump does not print and the extractor does not name is left out.

## Data model

A stage's weather [effect file](../../glossary.md#effect-file) picks, for each weather, the colour corrections effects use: three records per file, for the weathers 1, 2 and 3 (fine, cloudy and rainy, as [Weather and time](../../../explanation/features/weather.md) reads them), each naming an [rWeatherEffectParam](rWeatherEffectParam.md). 65 files.

<!-- data-model:generated begin -->
The classes `rWeatherParamEfcInfo` holds its data in: 3 types with 2 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rWeatherParamEfcInfo.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cWeatherParamEfcInfo`](../../data-classes/effect/cWeatherParamEfcInfo.md) | One weather's effect corrections: the weather id and its [rWeatherEffectParam](rWeatherEffectParam.md); 3 per file, for weathers 1, 2 and 3. | `cWeatherObjectRes` | 2 |
| `rWeatherParamEfcInfo::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rWeatherParamEfcInfo`

No data members.

### Nested types

#### `rWeatherParamEfcInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cWeatherObjectRes` | 0 | 8 | [`cWeatherObjectRes`](../../data-classes/shared/cWeatherObjectRes.md) |
| `cWeatherParamEfcInfo` | 2 | 24 | [`cWeatherParamEfcInfo`](../../data-classes/effect/cWeatherParamEfcInfo.md) |

### Other resources it names

- [`rWeatherEffectParam`](rWeatherEffectParam.md)

### Readers

- `__asm__` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `aTitle::loadResTitleWeather` (`recompilation/src/DD_ONLINE/prog/aTitle.cpp`)
- `rTbl2<cWeatherParamEfcInfo>::allocData` (`recompilation/src/DD_ONLINE/prog/rWeatherInfo.cpp`)
- `sWeatherManager::setWeatherParamEfcInfo` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rWeatherParamEfcInfo`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 195 records of `cWeatherParamEfcInfo` in 65 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 65 | 195 | 3 | 3 | 3 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/stage/st#/st#/effect/wep/*.wte` | 61 | 183 |
| `nativePC/rom/stage/edit/character_edit_#/effect/wep/*.wte` | 3 | 9 |
| `nativePC/rom/title/effect/wep/*.wte` | 1 | 3 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mWeatherID` | 0x8 | 195 | 3 | `1` | `3` | `1` (65), `2` (65), `3` (65) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/stage/edit/character_edit_000/effect/wep/w_st0201.wte`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rWeatherEffectParam](rWeatherEffectParam.md) | load-call in `loadData` (a class named in the file); 72 paths in 24 of 24 sampled files; 194 inner loads |
| held by | [rStageInfo](../stage-and-map/rStageInfo.md) | member `mpWeatherParamEfcInfo` at 0x1c8; 61 inner loads; 4 paths in 4 of 24 sampled `.sti` |
| named by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 3 DTI ids |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries such as `title.arc` and the stages' `.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/edit/character_edit_000/effect/wep/w_st0201.wte` | 146 | `stage/edit/character_edit_000/effect/wep` |
| `nativePC/rom/stage/st0400/st0400/effect/wep/w_sky_rm105.wte` | 143 | `stage/st0400/st0400/effect/wep` |
| `title.arc:effect\wep\w_ui004_00` | 72 packed, 109 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [Weather and time](../../../explanation/features/weather.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/edit/character_edit_000/effect/wep/w_st0201.wte.json`](/client/02030004-v2/stage/edit/character_edit_000/effect/wep/w_st0201.wte.json).
