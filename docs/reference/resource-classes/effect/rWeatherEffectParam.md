---
status: reconstructed
---

# rWeatherEffectParam

Effect correction parameters for one weather state of a [stage](../../glossary.md#stage), in 7 lists *([inferred](../../glossary.md#inferred) from the element type `cEffectCorrectParam`, the members `mpParamList[7]` and the files' folder `effect/wep`; what each list corrects is not in the evidence)*.

## At a glance

| | |
| --- | --- |
| Extension | `.wep` |
| Version | 3 (`u32` at 0x4, after the magic `wep\0`), a constant in the load |
| [DTI](../../glossary.md#dti) id | `0x6186627d` |
| [Base chain](../../glossary.md#base-chain) | `rWeatherEffectParam : cResource : MtObject` |
| Category | [Effect](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rWeatherEffectParam.h`](/recompilation/src/DD_ONLINE/prog/rWeatherEffectParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 412 loose files; 412 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 412 of 412 files |
| Save | own 412 of 412 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rWeatherEffectParam::load` (0x7135d0) reads through an `MtDataReader`: `u32` magic 0x706577 (`wep\0`), `u32` version 3, then `mpParamList[0]` to `[6]`, each through `nDDOIO::readMtArray` (a `u32` count and that many `cEffectCorrectParam` objects). Any mismatch fails the load.

`rWeatherEffectParam::save` (0x7136e0, a [recorded body](../../glossary.md#recorded-body)) writes the magic and version, then per list its length and each element by `cEffectCorrectParam::save`.

## Data model

A weather [effect file](../../glossary.md#effect-file) corrects the colour of effects over the day for one weather of a stage: seven lists of keys, each key a time of day (in milliseconds after midnight) and the tint, intensity and shadow it sets, between which the game blends. Over the 412 files the first list is always empty and the others hold 1 to 13 keys, often at the same hours; what each list corrects is not in the evidence.

<!-- data-model:generated begin -->
The classes `rWeatherEffectParam` holds its data in: 3 types with 11 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rWeatherEffectParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEffectCorrectParam`](../../data-classes/effect/cEffectCorrectParam.md) | One key of a colour correction over the day: its time of day and the colour, intensity and shadow it sets. | `MtObject` | 2 |
| `rWeatherEffectParam::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rWeatherEffectParam`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpParamList` | `MtTypedArray<cEffectCorrectParam>[7]` | 224 | Seven lists of time keys, read by `nDDOIO::readMtArray`; over the 412 files list 0 is always empty, the others hold 1 to 13 keys, mostly 6 or 7. What each list corrects is not in the evidence; `calcEffectColorParam` blends between the keys around the time of day. *(the blend is inferred from the names)* |

### Nested types

#### `rWeatherEffectParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEffectCorrectParam` | 2 | 48 | [`cEffectCorrectParam`](../../data-classes/effect/cEffectCorrectParam.md) |
| `stEffectColorParam` | 9 | 36 | [`stEffectColorParam`](../../data-classes/effect/stEffectColorParam.md) |

### Readers

- `defaultEffectColorParam` (`recompilation/src/DD_ONLINE/prog/rWeatherEffectParam.cpp`)
- `rWeatherParamEfcInfo::loadData` (`recompilation/src/DD_ONLINE/prog/rWeatherInfo.cpp`)
- `sWeatherManager::releaseWeatherEffectParam` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `sWeatherManager::setWeatherEffectParam` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 412 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded by | [rWeatherParamEfcInfo](rWeatherParamEfcInfo.md) | load-call in its `loadData`; 72 paths in 24 of 24 sampled files |
| held by | [rStageInfo](../stage-and-map/rStageInfo.md) | member `mpWep` at 0x1d0; 401 inner loads; 19 paths in 19 of 24 sampled `.sti` |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries such as `title.arc` and the stages' `.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/edit/character_edit_000/effect/wep/w_st0201_c.wep` | 1,716 | `stage/edit/character_edit_000/effect/wep` |
| `nativePC/rom/stage/st0571/st0571/effect/wep/w_pd007_f.wep` | 236 | `stage/st0571/st0571/effect/wep` |
| `title.arc:effect\wep\w_ui004_00_f` | 800 packed, 2,596 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [Weather and time](../../../explanation/features/weather.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/edit/character_edit_000/effect/wep/w_st0201_c.wep.json`](/client/02030004-v2/stage/edit/character_edit_000/effect/wep/w_st0201_c.wep.json).
