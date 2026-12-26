---
status: reconstructed
---

# rSky

The parameters of a physically based sky: sun colour and scattering, atmosphere and aerosol heights, the planet's radius and the sun's path, the starry sky's colours and the moon, with a sun texture *(the framework's class; [inferred](../../glossary.md#inferred) from the member names, such as `mRayleighScatteringBase`, `mEarthRadius`, `mMoonAge`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sky` |
| Version | `DATA_VERSION` 6 (`u32` at 0x4, after the magic `SKY `) |
| [DTI](../../glossary.md#dti) id | `0x5ea7a3e9` |
| [Base chain](../../glossary.md#base-chain) | `rSky : cResource : MtObject` |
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

`rSky::load` (0x11e0780, a [recorded body](../../glossary.md#recorded-body)) releases a previous sun texture, then reads through an `MtDataReader`:

1. `s32` magic, 0x20594b53 (`SKY `), and `u32` version, 6.
2. The sun and atmosphere: `mSunColor`, `mRayleighScatteringBase`, `mRamda`, `mStarryAmbientColor`, `mObliquity`, `mSpinDirection`, `mEclipticLongitude`, `mLatitude`, `mSunMultiplier`, `mEarthRadius`, `mAtmosphereHeight`, `mAtmosphereAverageDensityHeight`, `mAerosolHeight`, `mAerosolAverageDensityHeight`, `mSecondaryScattering`, `mSunBodySize`, `mSunRadius`, `mSunDistance`.
3. A string: the sun texture's path, which the load opens at once with `sResource::create(rTexture::DTI, path, 1)` into `mpSunTexture`.
4. The night: `mStarrySkyColor[4]`, `mStarrySkyColorT1` and `T2`, then the moon's age, fluctuation, size and radius, and the rest of the members in declaration order.

`rSky::save` (0x11e0ab0) writes the same, with the sun texture's path.

## Data model

The sky resource is a physical model of the sky: the sun, the moon and the stars, with the atmosphere's Rayleigh and Mie scattering, the world's tilt and latitude and the moon's phase. The names show this much; no file of it is decoded here. [rWeatherStageInfo](rWeatherStageInfo.md) names it, and [Weather](../../../explanation/features/weather.md) describes the feature.

<!-- data-model:generated begin -->
The classes `rSky` holds its data in: 1 type with 0 fields; of the types, its own code names 1 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rSky.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSky::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rSky`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mSunColor` | `MtVector3` | 16 | The sun's colour. |
| 0x80 | `mStarryAmbientColor` | `MtVector3` | 16 | The ambient colour under the stars. |
| 0x90 | `mRamda` | `MtVector3` | 16 | The wavelengths of red, green and blue for the scattering (the source's spelling of lambda). |
| 0xa0 | `mRayleighScatteringBase` | `f32` |  | The base of the Rayleigh scattering, the sky's blue. |
| 0xa4 | `mObliquity` | `f32` |  | The tilt of the world's axis, for the sun's path. |
| 0xa8 | `mSpinDirection` | `u32` |  | Which way the sky turns *(inferred: the name)*. |
| 0xac | `mEclipticLongitude` | `u32` |  | The sun's ecliptic longitude *(inferred: the season, from the name)*. |
| 0xb0 | `mLatitude` | `f32` |  | The latitude the sky is seen from. |
| 0xb4 | `mSunMultiplier` | `f32` |  | A factor on the sun's light. |
| 0xb8 | `mEarthRadius` | `f32` |  | The planet's radius, for the atmosphere model. |
| 0xbc | `mAtmosphereHeight` | `f32` |  | The atmosphere's height. |
| 0xc0 | `mAtmosphereAverageDensityHeight` | `f32` |  | The height of the air's average density (the scale height). |
| 0xc4 | `mAerosolHeight` | `f32` |  | The height of the aerosol layer. |
| 0xc8 | `mAerosolAverageDensityHeight` | `f32` |  | The aerosols' scale height. |
| 0xcc | `mSecondaryScattering` | `f32` |  | The share of scattering after the first bounce. |
| 0xd0 | `mpSunTexture` | `rTexture*` |  | The sun's texture. |
| 0xd8 | `mSunBodySize` | `f32` |  | The sun's drawn size. |
| 0xdc | `mSunRadius` | `f32` |  | The sun's radius. |
| 0xe0 | `mSunDistance` | `f32` |  | The sun's distance. |
| 0xf0 | `mStarrySkyColor` | `MtVector3[4]` | 64 | Four colours of the starry sky. |
| 0x130 | `mStarrySkyColorT1` | `f32` |  | The first blend point between them *(inferred: the name)*. |
| 0x134 | `mStarrySkyColorT2` | `f32` |  | The second blend point *(inferred: the name)*. |
| 0x138 | `mMoonAge` | `f32` |  | The moon's age, its phase. |
| 0x13c | `mMoonFluctuationAmplitude` | `f32` |  | How far the moon's path wanders *(inferred: the name)*. |
| 0x140 | `mMoonFluctuationPhase` | `f32` |  | The phase of that wandering *(inferred: the name)*. |
| 0x144 | `mMoonBodySize` | `f32` |  | The moon's drawn size. |
| 0x148 | `mMoonRadius` | `f32` |  | The moon's radius. |
| 0x14c | `mMoonDistance` | `f32` |  | The moon's distance. |
| 0x150 | `mMoonMultiplier` | `f32` |  | A factor on the moon's light. |
| 0x158 | `mpMoonTexture` | `rTexture*` |  | The moon's texture. |
| 0x160 | `mMoonColor` | `MtVector3` | 16 | The moon's colour. |
| 0x170 | `mEarthShine` | `f32` |  | Earthshine, the light on the moon's dark part. |

### Nested types

#### `rSky::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Other resources it names

- [`rTexture`](../texture-and-material/rTexture.md)

### Readers

- `rWeatherStageInfo::load` (`recompilation/src/DD_ONLINE/prog/rWeatherInfo.cpp`)
- `uSky::setResource` (`recompilation/src/XFramework/uSky.cpp`)
- `uSkyExt::drawMoon` (`recompilation/src/DD_ONLINE/prog/uSkyExt.cpp`)
- `uSkyExt::move` (`recompilation/src/DD_ONLINE/prog/uSkyExt.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 64 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-sky.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rTexture](../texture-and-material/rTexture.md) | `rSky::load` creates it; member `mpSunTexture`; 48 paths in 24 of 24 sampled files |
| held by | [rWeatherStageInfo](rWeatherStageInfo.md) | member `mpSkyRes`, a `res_ptr<rSky>`, created in `rWeatherStageInfo::load` (0x715d10) |
| held by | [rStageInfo](rStageInfo.md) | inner resource (60 on the [harness](../../glossary.md#harness)) |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of `title.arc` and the `stage/*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/edit/character_edit_000/scr/sky/st_all_sky_F.sky` | 264 | `stage/edit/character_edit_000/scr/sky` |
| `nativePC/rom/stage/st0438/st0438/scr/sky/st_all_sky_F.sky` | 264 | `stage/st0438/st0438/scr/sky` |
| `title.arc:scr\sky\st_all_sky_F` | 192 packed, 264 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [Weather and time](../../../explanation/features/weather.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/edit/character_edit_000/scr/sky/st_all_sky_F.sky.json`](/client/02030004-v2/stage/edit/character_edit_000/scr/sky/st_all_sky_F.sky.json).
