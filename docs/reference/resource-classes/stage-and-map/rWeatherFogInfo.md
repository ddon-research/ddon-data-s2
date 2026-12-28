---
status: reconstructed
---

# rWeatherFogInfo

A fog curve over the day: per entry a time, the fog's start and end distances, an exponential density and a colour *([inferred](../../glossary.md#inferred) from the members of `cWeatherFogInfo`)*. A weather parameter set ([rWeatherParamInfoTbl](rWeatherParamInfoTbl.md)) names one per weather.

## At a glance

| | |
| --- | --- |
| Extension | `.wtf` |
| Version | 3 (`u32` at 0x0, compared by `rTbl2<T>::loadRoot` with `getDataVersion()`) |
| [DTI](../../glossary.md#dti) id | `0x2fc59f45` |
| [Base chain](../../glossary.md#base-chain) | `rWeatherFogInfo : rTbl2<cWeatherFogInfo> : rTbl2Base : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rWeatherInfo.h`](/recompilation/src/DD_ONLINE/prog/rWeatherInfo.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 182 loose files; 182 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 182 of 182 files |
| Save | derived 182 of 182 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2](../../formats/rtbl2.md) table loads through `rTbl2<cWeatherFogInfo>::load` (0x1abad00, rendered) and `loadCore`, which call `rWeatherFogInfo::loadData` (0x7151e0, rendered) once per record: `mTime` (`u32`), `mStart`, `mEnd`, `mExponentDensity` (`f32`) and `mColor` (three floats). The game cannot write the table; the derived save inverts the load.

## Sample values

`nativePC/rom/stage/st0210/st0210/scr/sky/fog_def_m_f.wtf` (92 bytes): 3 records of `cWeatherFogInfo` (48 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mTime` | `mStart` | `mEnd` | `mExponentDensity` | `mChgMode` | `mColor` † |
| --- | --- | --- | --- | --- | --- |
| 14400000 | 1000 | 100000 | 16 | 0 | {X: 0.0045, Y: 0.00488, Z: 0.0055} |
| 43200000 | 1000 | 100000 | 16 | 0 | {X: 0.188254, Y: 0.347661, Z: 0.607746} |
| 73800000 | 1000 | 100000 | 16 | 0 | {X: 0.0045, Y: 0.00488, Z: 0.0055} |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 12 values compared.

## Data model

A weather's fog over the day: three settings per file, at 04:00, 12:00 and 20:30 of the game clock, each with the distance the fog starts and is full, its density curve and colour. 182 files, one per weather of a [stage](../../glossary.md#stage). See [Weather](../../../explanation/features/weather.md).

<!-- data-model:generated begin -->
The classes `rWeatherFogInfo` holds its data in: 3 types with 6 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rWeatherFogInfo.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cWeatherFogInfo`](../../data-classes/stage-and-map/cWeatherFogInfo.md) | The fog at one time of day: its start, end, density and colour. | `cWeatherObjectRes` | 6 |
| `rWeatherFogInfo::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rWeatherFogInfo`

No data members.

### Nested types

#### `rWeatherFogInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cWeatherFogInfo` | 6 | 48 | [`cWeatherFogInfo`](../../data-classes/stage-and-map/cWeatherFogInfo.md) |
| `cWeatherObjectRes` | 0 | 8 | [`cWeatherObjectRes`](../../data-classes/shared/cWeatherObjectRes.md) |

### Readers

- `cCommonSkyFogData::initFromData` (`recompilation/src/DD_ONLINE/prog/uSkyFog.cpp`)
- `calcWeatherFogInfoTime` (`recompilation/src/DD_ONLINE/prog/rWeatherInfo.cpp`)
- `calcWeatherFogInfoTime` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `rWeatherParamInfoTbl::loadData` (`recompilation/src/DD_ONLINE/prog/rWeatherInfo.cpp`)
- `sWeatherManager::updateWeatherFogParamBlend` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rWeatherFogInfo`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 546 records of `cWeatherFogInfo` in 182 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 2,184 values compared in 182 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 182 | 546 | 3 | 3 | 3 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/stage/st#/st#/scr/sky/*.wtf` | 164 | 492 |
| `nativePC/rom/stage/edit/character_edit_#/scr/sky/*.wtf` | 15 | 45 |
| `nativePC/rom/title/scr/sky/*.wtf` | 3 | 9 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mTime` | 0x8 | 546 | 3 | `14400000` | `73800000` | `14400000` (182), `43200000` (182), `73800000` (182) |
| `mStart` | 0xc | 546 | 4 | `0` | `1000` | `1000` (342), `0` (165), `100` (27) |
| `mEnd` | 0x10 | 546 | 12 | `8000` | `250000` | `70000` (186), `100000` (178), `60000` (108) |
| `mExponentDensity` | 0x14 | 546 | 3 | `14` | `16` | `14` (192), `15` (192), `16` (162) |
| `mChgMode` | 0x18 | 546 | 1 | `0` | `0` | `0` (546) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/stage/st0210/st0210/scr/sky/fog_def_m_f.wtf`.

<!-- data-model:statistics end -->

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

**See also:** how the game uses this class in [Weather and time](../../../explanation/features/weather.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0210/st0210/scr/sky/fog_def_m_f.wtf.json`](/client/02030004-v2/stage/st0210/st0210/scr/sky/fog_def_m_f.wtf.json).
