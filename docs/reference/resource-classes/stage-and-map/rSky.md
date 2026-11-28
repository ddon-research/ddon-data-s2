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
| DTI id | `0x5ea7a3e9` |
| Base chain | `rSky : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/XFramework/rSky.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 64 loose files; 64 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 64 of 64 files |
| Save | 64 of 64 round-trip through its own save |
| Status | whole |

## Inner workings

`rSky::load` (0x11e0780, a recorded body) releases a previous sun texture, then reads through an `MtDataReader`:

1. `s32` magic, 0x20594b53 (`SKY `), and `u32` version, 6.
2. The sun and atmosphere: `mSunColor`, `mRayleighScatteringBase`, `mRamda`, `mStarryAmbientColor`, `mObliquity`, `mSpinDirection`, `mEclipticLongitude`, `mLatitude`, `mSunMultiplier`, `mEarthRadius`, `mAtmosphereHeight`, `mAtmosphereAverageDensityHeight`, `mAerosolHeight`, `mAerosolAverageDensityHeight`, `mSecondaryScattering`, `mSunBodySize`, `mSunRadius`, `mSunDistance`.
3. A string: the sun texture's path, which the load opens at once with `sResource::create(rTexture::DTI, path, 1)` into `mpSunTexture`.
4. The night: `mStarrySkyColor[4]`, `mStarrySkyColorT1` and `T2`, then the moon's age, fluctuation, size and radius, and the rest of the members in declaration order.

`rSky::save` (0x11e0ab0) writes the same, with the sun texture's path.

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
