---
status: reconstructed
---

# rStarCatalog

The star field of the sky: a list of stars, each with a right ascension, a declination, a temperature and an intensity *([inferred](../../glossary.md#inferred) from the members of `rStarCatalog::StarData`)*. Every copy in the client is the same 145,772-byte `ddstar.stc`.

## At a glance

| | |
| --- | --- |
| Extension | `.stc` |
| Version | 0 (`u32` at 0x4, after the magic `STAR`) |
| [DTI](../../glossary.md#dti) id | `0x3e356f93` |
| [Base chain](../../glossary.md#base-chain) | `rStarCatalog : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/XFramework/rSky.h`](/recompilation/src/XFramework/rSky.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 64 loose files; 64 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 64 of 64 files |
| Save | own 64 of 64 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rStarCatalog::load` (0x11e0fd0, a [recorded body](../../glossary.md#recorded-body)) reads a 12-byte `Header` in one block: `mMagic` (0x52415453, `STAR`), `mVersion` (0) and `mStarNum`. It then allocates `mStarNum` records of 16 bytes and reads them in one block into `mpStarCatalog`. Each `StarData` holds four `f32`: `mRightAscension`, `mDeclination`, `mTemperature`, `mIntensity`.

`rStarCatalog::save` (0x11e10d0, a [proven body](../../glossary.md#body)) writes the header and the records the same way.

## Data model

The star catalogue holds the night sky's stars: each a right ascension, a declination, a colour temperature and a brightness. The names show this much; no reader of the fields is in the export.

<!-- data-model:generated begin -->
The classes `rStarCatalog` holds its data in: 2 types with 4 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rStarCatalog.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rStarCatalog::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rStarCatalog::StarData` | One star: where it is on the celestial sphere, its colour temperature and brightness. |  | 4 |

### Fields of `rStarCatalog`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mStarNum` | `u32` |  | How many stars. |
| 0x78 | `mpStarCatalog` | `rStarCatalog::StarData*` |  | The stars. |

### Nested types

#### `rStarCatalog::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStarCatalog::StarData`

A struct of 16 bytes (0x10); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mRightAscension` | `f32` |  | The star's right ascension. |
| 0x4 | `mDeclination` | `f32` |  | Its declination. |
| 0x8 | `mTemperature` | `f32` |  | Its colour temperature, in kelvin *(inferred: the name)*. |
| 0xc | `mIntensity` | `f32` |  | Its brightness. |

### Readers

- `rWeatherStageInfo::load` (`recompilation/src/DD_ONLINE/prog/rWeatherInfo.cpp`)
- `sWeatherManager::loadResStageWeatherSkyStar` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `uSky::getStarCatalog` (`recompilation/src/XFramework/uSky.cpp`)
- `uSky::setStarCatalog` (`recompilation/src/XFramework/uSky.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 64 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded by | [rWeatherStageInfo](rWeatherStageInfo.md) | member `rWeatherStageInfo::mpStarCatalog` @0x98, loaded in `rWeatherStageInfo::load`; 3 paths in 3 of 24 sampled files |
| held by | [rArchive](../archive-and-container/rArchive.md) | `title.arc`, `stage/edit/*.arc` and the [stage](../../glossary.md#stage) archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0212/st0212/scr/sky/ddstar.stc` | 145,772 | `stage/st0212/st0212/scr/sky` |
| `nativePC/rom/stage/edit/character_edit_000/scr/sky/ddstar.stc` | 145,772 | `stage/edit/character_edit_000/scr/sky` |
| `title.arc:scr\sky\ddstar` | 95,688 packed, 145,772 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [Weather and time](../../../explanation/features/weather.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/edit/character_edit_000/scr/sky/ddstar.stc.json`](/client/02030004-v2/stage/edit/character_edit_000/scr/sky/ddstar.stc.json).
