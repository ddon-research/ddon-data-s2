---
status: reconstructed
---

# rSky

The parameters of a physically based sky: sun colour and scattering, atmosphere and aerosol heights, the planet's radius and the sun's path, the starry sky's colours and the moon, with a sun texture *(the framework's class; inferred from the member names, such as `mRayleighScatteringBase`, `mEarthRadius`, `mMoonAge`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sky` |
| Version | `DATA_VERSION` 6 (`u32` at 0x4, after the magic `SKY `) |
| [DTI](../../glossary.md#dti) id | `0x5ea7a3e9` |
| Base chain | `rSky : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/XFramework/rSky.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 64 loose files; 64 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 64 of 64 files |
| Save | 64 of 64 round-trip through its own save |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rSky::load` (0x11e0780, a [recorded body](../../glossary.md#body)) releases a previous sun texture, then reads through an `MtDataReader`:

1. `s32` magic, 0x20594b53 (`SKY `), and `u32` version, 6.
2. The sun and atmosphere: `mSunColor`, `mRayleighScatteringBase`, `mRamda`, `mStarryAmbientColor`, `mObliquity`, `mSpinDirection`, `mEclipticLongitude`, `mLatitude`, `mSunMultiplier`, `mEarthRadius`, `mAtmosphereHeight`, `mAtmosphereAverageDensityHeight`, `mAerosolHeight`, `mAerosolAverageDensityHeight`, `mSecondaryScattering`, `mSunBodySize`, `mSunRadius`, `mSunDistance`.
3. A string: the sun texture's path, which the load opens at once with `sResource::create(rTexture::DTI, path, 1)` into `mpSunTexture`.
4. The night: `mStarrySkyColor[4]`, `mStarrySkyColorT1` and `T2`, then the moon's age, fluctuation, size and radius, and the rest of the members in declaration order.

`rSky::save` (0x11e0ab0) writes the same, with the sun texture's path.

## Data model

<!-- data-model:generated begin -->
The classes `rSky` holds its data in, from the DWARF layout records: 1 type with 0 fields, 1 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rSky.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSky::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rSky`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mSunColor` | `MtVector3` | 16 |  |
| 0x80 | `mStarryAmbientColor` | `MtVector3` | 16 |  |
| 0x90 | `mRamda` | `MtVector3` | 16 |  |
| 0xa0 | `mRayleighScatteringBase` | `f32` |  |  |
| 0xa4 | `mObliquity` | `f32` |  |  |
| 0xa8 | `mSpinDirection` | `u32` |  |  |
| 0xac | `mEclipticLongitude` | `u32` |  |  |
| 0xb0 | `mLatitude` | `f32` |  |  |
| 0xb4 | `mSunMultiplier` | `f32` |  |  |
| 0xb8 | `mEarthRadius` | `f32` |  |  |
| 0xbc | `mAtmosphereHeight` | `f32` |  |  |
| 0xc0 | `mAtmosphereAverageDensityHeight` | `f32` |  |  |
| 0xc4 | `mAerosolHeight` | `f32` |  |  |
| 0xc8 | `mAerosolAverageDensityHeight` | `f32` |  |  |
| 0xcc | `mSecondaryScattering` | `f32` |  |  |
| 0xd0 | `mpSunTexture` | `rTexture*` |  |  |
| 0xd8 | `mSunBodySize` | `f32` |  |  |
| 0xdc | `mSunRadius` | `f32` |  |  |
| 0xe0 | `mSunDistance` | `f32` |  |  |
| 0xf0 | `mStarrySkyColor` | `MtVector3[4]` | 64 |  |
| 0x130 | `mStarrySkyColorT1` | `f32` |  |  |
| 0x134 | `mStarrySkyColorT2` | `f32` |  |  |
| 0x138 | `mMoonAge` | `f32` |  |  |
| 0x13c | `mMoonFluctuationAmplitude` | `f32` |  |  |
| 0x140 | `mMoonFluctuationPhase` | `f32` |  |  |
| 0x144 | `mMoonBodySize` | `f32` |  |  |
| 0x148 | `mMoonRadius` | `f32` |  |  |
| 0x14c | `mMoonDistance` | `f32` |  |  |
| 0x150 | `mMoonMultiplier` | `f32` |  |  |
| 0x158 | `mpMoonTexture` | `rTexture*` |  |  |
| 0x160 | `mMoonColor` | `MtVector3` | 16 |  |
| 0x170 | `mEarthShine` | `f32` |  |  |

### Nested types

#### `rSky::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Other resources it names

- [`rTexture`](../texture-and-material/rTexture.md)

### Readers

- `rWeatherStageInfo::load` (`shared/rWeatherInfo.cpp`)
- `uSky::setResource` (`rLayout/uSky.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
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
| held by | [rStageInfo](rStageInfo.md) | inner resource (60 on the harness) |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of `title.arc` and the `stage/*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/edit/character_edit_000/scr/sky/st_all_sky_F.sky` | 264 | `stage/edit/character_edit_000/scr/sky` |
| `nativePC/rom/stage/st0438/st0438/scr/sky/st_all_sky_F.sky` | 264 | `stage/st0438/st0438/scr/sky` |
| `title.arc:scr\sky\st_all_sky_F` | 192 packed, 264 unpacked | `nativePC/rom` |
