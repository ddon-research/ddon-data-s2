# Post-processing and filters

How the client finishes a picture after the scene is drawn. A filter is a unit that draws over the whole screen in the filter pass: it reads the rendered image, and often the depth, and writes a changed image back, so that one after another they add bloom, depth of field, motion blur, colour grading and the like. Fogs work the same way on the scene's depth. This page lists the filters and the fogs, what each computes as far as its members show, and where its settings come from. It belongs to the [Rendering](index.md) section.

!!! warning "Partial"
    The classes, members and enums are [DWARF](../../../reference/glossary.md#dwarf)'s. `uDOFFilter::draw` only picks its pass (`drawGSDOF` or `drawNormalDOF`); of the passes that compute the image, those two are [stubs](../../../reference/glossary.md#stub), and so are the `draw` functions of ten filters, `uBlurFilter` and `uHazeFilter` among them. The other passes' bodies were not read for this page. So what a filter computes is told from its members and its shader functions' names, and marked *[inferred](../../../reference/glossary.md#inferred)* where the names are all there is. The shader names are read from the [PC client](../../../reference/glossary.md#pc-client)'s [effect file](../../../reference/glossary.md#effect-file) ([Shaders](shaders.md#on-the-pc-clients-files)).

## How a filter draws

Every filter derives from `uFilter : cUnit`, which adds three members: the pass it draws in (`mPass`), its priority within that pass, and its screen layer. The passes a filter can choose are those of `uFilter::PASS`: the solid, transparent, distortion, filter and screen passes of the frame ([Rendering](index.md#the-passes-of-a-frame)), so a fog can draw before the transparent surfaces and a colour grade after everything. How a filter's result is combined with the picture is its blend type (`uFilter::BS_TYPE`: none, alpha blend, additive, subtractive, plain add or subtract, maximum, minimum, and the inverted forms). The render system can switch each of the 20 kinds of filter and the two kinds of fog off for a frame (`sRender::mIsDrawFilterArray[20]`, `mIsDrawFogArray[2]`, `setDrawFilter`, `setDrawFog`).

Where the settings come from depends on the filter. A filter is a unit with properties, the fields it lists for the serializer, so the [stage](../../../reference/glossary.md#stage)'s layouts and schedulers can place it and change its values over time *(inferred: the scheduler files animate unit properties, as the light schedulers do in [Weather and time](../../features/weather.md))*. An effect can also spawn a filter for a moment, such as a blur at a hit: a particle generator of the filter kind (`cParticleGeneratorFilter`) carries a filter parameter (`nEffect::FilterParam`: a view, a priority, a remaining frame count, a transparency), and the multi-filters (`uMultiFilter`, with `uMultiBloomFilter`, `uMultiBlurFilter`, `uMultiColorCorrectFilter` and `uMultiGodRaysFilter`) let several such requests share one filter ([Effects](effects.md)).

## The filters

The table follows the order of `sRender::DRAW_FILTER`, the 20 kinds the render system can switch off. Each row gives the class and what it computes.

| Filter | Class | What it computes |
| --- | --- | --- |
| Ambient occlusion | none in DWARF | the switch exists, but no unit class of this build is named for ambient occlusion; the shaders darken creases from occlusion maps baked into textures (`FOcclusionMap`, `FOcclusionAmbientMap`) |
| Bloom | `uBloomFilter` | the glow around bright areas: the pixels above a threshold (`mBloomThreshold`) are blurred in four steps (`mpRTBloom[4]`, `mpRTGlareTemp[4]`) with a colour and a dispersion, and added back; optionally only between two depths or within a cone of view (`mStartZ`, `mEndZ`, `mCullingAngleStart`) |
| Blur | `uBlurFilter` | a blur of a type and a count, with a colour, an optional mask texture and up to four spheres that limit it |
| Bokeh | `uBokehFilter : uDOFFilter` | depth of field with the shape of a lens's aperture: up to 25 taps in a pattern (`mTapPattern[25]`), separate near and far layers, and reductions for speed |
| Chromatic aberration | `uChromaticAberrationFilter` | the colour fringes of a lens: a distortion that grows away from a focus, with tone curves per colour channel |
| Colour correction | `uColorCorrectFilter` | colour grading by a chain of up to 16 correctors, each a hue, contrast, chroma, brightness, scale, input or output level, sepia, negative, greyscale, channel replacement, add or subtract (`Corrector::TYPE`), with tone curves per channel, a gamma, and a volume texture for a look-up grade (`mpVolumeColorCorrect`) |
| Cross-fade | `uCrossFadeFilter` | a blend from a cached picture to the current one, for scene changes (`mBlend`, `mCached`) |
| Depth of field | `uDOFFilter` | the blur of what is out of focus, from a focal distance, an aperture and a focal length (`mFocal`, `mAperture`, `mFocalLength`), with near and far blur limits and a circle-of-confusion scale and bias; in a detailed or a simple form, with point or linear sampling, and a variant drawn with a geometry shader (`mbGSDOF`, the effect file's `TGSDOFFilter`) |
| Edge anti-aliasing | `uEdgeAntiAliasingFilter` | the smoothing of jagged edges found from the depth or the colour (`mEdgeDetectionType`, `mAntiAliasingType`) |
| Fish-eye | `uFishEyeFilter` | a lens distortion by a curvature |
| God rays | `uGodRaysFilter`, `uSkyGodRaysFilter`, `uTimeCtrlGodRaysFilter` | shafts of light from a bright source across the screen; the sky's version follows the sun and fades inside a zone (`mInsideRate`, `mZoneTimer`) |
| Haze | `uHazeFilter` | the shimmer of heat: a moving volume noise that distorts the picture between two depths and heights |
| Image plane | `uImagePlaneFilter` | a texture drawn over the screen with a position, a scale, an angle and a blend |
| Motion blur | `uMotionBlurFilter` | the blur of moving things from a velocity map: per-pixel velocities, tiles of the largest velocity and their neighbours (`mpTileMax`, `mpNeighborMax`), 4 or 8 samples, a median and a reconstruction filter, at full to half resolution, and a camera blur; the effect file's `FFilterMotionBlurTileMax`, `FFilterMotionBlurNeighborMax` and `FFilterMotionBlurReconstruct` match these steps |
| Outline | `uOutlineFilter` | lines along the edges of objects, found by up to four detectors from depth or object ids, with a thickness, colours, a fade by distance and a composite mode; the outlines the game draws around a target *(the use is inferred)* |
| Radial blur | `uRadialBlurFilter` | a blur that streaks outward from a centre, with a mask and an occlusion factor |
| Tangent blur | `uTangentBlurFilter` | a blur along the screen's tangent direction scaled by velocity |
| TV noise | `uTVNoiseFilter` | an old television's look: noise, scan lines, a moving blank band and synchronization jitter |
| Tone-map control | `uToneMapControl` | the mapping of the HDR image to the screen's range, by a linear, exposure, extended exposure or Reinhard curve (`TONEMAP_TYPE`); the scene's average brightness is measured in a chain of shrinking logarithmic images (`mpLogScene64`, `mpLogScene16`, `mpLogScene4`) and the eye adapts to it over a delay, with a middle grey, a minimum and a maximum, and separate sensitivities for bright and dark (`mMidGray`, `mBtSensitivity`, `mDkSensitivity`, `mDelayTime`) |
| Volume noise | `uVolumeNoiseFilter`, `uNoiseFogFilter` | a moving three-dimensional noise, as drifting mist |

Two more filter classes have no switch of their own: `uLightScatteringFilter`, the scattering of sunlight in the air computed in screen space (Mie and Rayleigh scattering, a sun colour and direction), and `uColorFogFilter`, a fog drawn as a filter.

## The fogs

The render system knows two kinds of fog, `DRAW_FOG_COLORFOG` and `DRAW_FOG_LIGHTSCATTERINGFOG`, and each is a unit derived from `uFog`. A `uFog` has a render type, the shader functions it uses for the distance and the height, a height fog (a start, an end, a density and a colour, with a height map and a slope bias), and an optional model or implicit surface that bounds it, rendered as front and back depths so the fog fills only that volume (`mpFogFrontDepth`, `mpFogBackDepth`).

- **Colour fog** (`uColorFog`) fades to a colour with distance, from a start to an end, linearly, exponentially or by a table (`mpFogTable`) with colour curves; the effect file's `FDistanceFogLinear`, `FDistanceFogExp`, `FDistanceFogExp2` and `FDistanceFogTable` are these choices. `uDayNightColorFog` blends a day and a night setting (`cDayNightColorFogParam`, with the height fog's values), and `uSkyColorFog` follows the sky.
- **Light-scattering fog** (`uLightScatteringFog`) computes the colour of the air from Mie and Rayleigh scattering of the sun, the physical model of haze and blue sky *(inferred from the members)*.

The stage's weather sets the fog through its fog files, which give the distances, the density and the colour for each time of day ([rWeatherFogInfo](../../../reference/resource-classes/stage-and-map/rWeatherFogInfo.md), [Weather and time](../../features/weather.md)).

## What is still unknown

- Whether any unit uses the ambient occlusion switch: no class in DWARF is named for it, and the PS4 client has no symbol named for one either (IDA: no `SSAO`, `AmbientOcclusion` or `AOFilter`); the one name with ambient occlusion in it is a weather value for grass (`sWeatherManager::mGrassDayAmbientOcclusion`).
- Where each stage's filters are placed and how their values are animated, in part. The stages' scheduler files (`.sdl`) name filters among the units they animate and key their values over time: in the PC client, 98 distinct scheduler files name one, most often a depth-of-field filter (`DOFFilter`), then `ImagePlaneFilter`, `ColorCorrectFilter`, `BloomFilter` and `MotionBlurFilter`, for example [`st_model_sdl.sdl.json`](/client/02030004-v2/stage/edit/character_edit_000/scr/sky/st_model_sdl.sdl.json) with its colour-correction, depth-of-field and god-ray filters. Which layout or scheduler entry creates each filter unit is still open.
- The order the filters take within the filter pass, from their priorities: whether a lower priority draws first, and whether the stages' files change them. Each filter's starting values are now read from its constructor (IDA, PS4): every filter starts in the filter pass (`PASS_FILTER`) on screen layer 0, with the priority 1 (the base `uFilter`, chromatic aberration, image plane, tone map control), 2 (motion blur), 16 (bokeh), 1,024 (god rays), 4,129 (blur) or 26,000 (colour correction).
