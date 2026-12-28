# `cWeatherFogInfo`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cWeatherFogInfo : cWeatherObjectRes : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rWeatherInfo.h` |
| Reached from | [`rWeatherFogInfo`](../../resource-classes/stage-and-map/rWeatherFogInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mTime` | `u32` |  | The time of day the setting holds at, in milliseconds of the game clock: 14,400,000 (04:00), 43,200,000 (12:00) and 73,800,000 (20:30), three per file *(the values over 182 files; the unit inferred from them)*. |
| 0xc | `mStart` | `f32` |  | The distance the fog starts at: 0, 100, 500 or 1,000. |
| 0x10 | `mEnd` | `f32` |  | The distance it is full: 8,000 to 250,000 (70,000 and 100,000 most often). |
| 0x14 | `mExponentDensity` | `f32` |  | The exponent of the fog curve: 14, 15 or 16 *(inferred: the name)*. |
| 0x18 | `mChgMode` | `u32` |  | *Not in the file:* `rWeatherFogInfo::loadData` does not read it; 0 in every record. How the change to the next setting runs *(inferred: the name)*. |
| 0x20 | `mColor` | `MtVector3` | 16 | The fog's colour. |

## Enums

### `cWeatherFogInfo::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 3 | The version the load requires, 3. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cWeatherFogInfo` records: 546 records in 182 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mTime` | 0x8 | 546 | 3 | `14400000` | `73800000` | `14400000` (182), `43200000` (182), `73800000` (182) |
| `mStart` | 0xc | 546 | 4 | `0` | `1000` | `1000` (342), `0` (165), `100` (27) |
| `mEnd` | 0x10 | 546 | 12 | `8000` | `250000` | `70000` (186), `100000` (178), `60000` (108) |
| `mExponentDensity` | 0x14 | 546 | 3 | `14` | `16` | `14` (192), `15` (192), `16` (162) |
| `mChgMode` | 0x18 | 546 | 1 | `0` | `0` | `0` (546) |

## Where the code reads it

- `cCommonSkyFogData::initFromData` (`recompilation/src/DD_ONLINE/prog/uSkyFog.cpp`)
- `calcWeatherFogInfoTime` (`recompilation/src/DD_ONLINE/prog/rWeatherInfo.cpp`)
- `calcWeatherFogInfoTime` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `rWeatherFogInfo::loadData` (`recompilation/src/DD_ONLINE/prog/rWeatherInfo.cpp`)
- `sWeatherManager::updateWeatherFogParamBlend` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rWeatherFogInfo`, which the export leaves out

## Related

- Base: [`cWeatherObjectRes`](../shared/cWeatherObjectRes.md)
- The resource class: [`rWeatherFogInfo`](../../resource-classes/stage-and-map/rWeatherFogInfo.md)

<!-- data-model:generated end -->

## Sample

A file of [`rWeatherFogInfo`](../../resource-classes/stage-and-map/rWeatherFogInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0210/st0210/scr/sky/fog_def_m_f.wtf.json`](/client/02030004-v2/stage/st0210/st0210/scr/sky/fog_def_m_f.wtf.json).
