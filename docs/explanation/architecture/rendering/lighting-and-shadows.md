# Lighting and shadows

How the client lights a scene and darkens what lies in shadow. Lights are units like any other: a sun, a sky, lanterns and torches, each a `uLight` of some type. They are drawn into light buffers in the deferred lighting passes, and up to eight of them can also reach one object directly. Shadows are rendered as depth images from each light's point of view and compared with the scene; the sun's shadow is split into cascades, so that near ground gets a sharp shadow and far ground a coarse one. The weather manager moves the sun and fades its light and shadow with the time of day. This page explains each part. It belongs to the [Rendering](index.md) section; [Weather and time](../../features/weather.md) explains the clock and the weather that drive it.

!!! warning "Partial"
    The classes, members, enums and parameter names come from the [ELF](../../../reference/glossary.md#elf)'s debug information ([DWARF](../../../reference/glossary.md#dwarf)), so they are facts. Most functions of this subject have a [rendered body](../../../reference/glossary.md#rendered-body) (code the reconstruction recovered) in [`recompilation/src/`](/recompilation/src/); [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives the state of each by its name and address. Where this page cites [IDA](../../../reference/glossary.md#ida)'s decompilation, or marks a statement *[inferred](../../../reference/glossary.md#inferred)*, it has not been compared with that body; where they differ, a body marked `proven` is right. Still [stubs](../../../reference/glossary.md#stub), without a body: `uStableShadow::calcMatrices` and `setShadowCasterFrustum`. Shader names are read from the [PC client](../../../reference/glossary.md#pc-client)'s [effect file](../../../reference/glossary.md#effect-file) ([Shaders](shaders.md#on-the-pc-clients-files)).

## The light types

Every light is a `uLight`, a [unit](../game-logic.md#units-and-move-lines) with a colour (`mColor`), a type, a priority, a group mask, a mode and a bounding box and sphere for culling. Its type is one of `uLight::TYPE`, and each type is its own class:

| Type | Class | What it adds |
| --- | --- | --- |
| Infinite | `uInfiniteLight` | a direction (`mDir`): a light from infinitely far away, such as the sun or the moon |
| Point | `uPointLight` | a position and a range from `mStart` to `mEnd`, an optional parent to follow, and a projection angle for a projected texture |
| Spot | `uSpotLight` | a position, a direction or a target, a range, a cone and its spread, and a falloff |
| Ambient | `uAmbientLight` | an environment cube map and the strength of the light map and the environment map |
| Capsule | `uCapsuleLight` | a line from one point to another, lit along its length, such as a glowing blade *(the example is [inferred](../../../reference/glossary.md#inferred))* |
| Cuboid | `uCuboidLight` | a box with a width, a height and soft edges at both ends |

More classes build on these: a hemisphere light (`uHemiSphereLight`, a sky colour from above and a ground colour from below, `mRevColor`), cube-map lights that light from a captured image (`uCubeMapLight` and its point, capsule and cuboid forms, with spherical-harmonics factors), a back light (`uBackLight`), and blinking and lantern lights. A light's attributes (`uLight::ATTR`) say whether it fades out, adds spherical harmonics, subtracts light, is computed per pixel, is in view coordinates, is shown, and is limited to a range or a box; its mode (`uLight::MODE`) weights its diffuse and specular parts (`mBalance`).

A light reaches only what shares its group. The group is a bit mask, one bit per group (`uLight::GROUP`), and a model's settings carry a light group of their own ([Models](models.md#levels-of-detail)), so a [stage](../../../reference/glossary.md#stage) can light its characters and its scenery with different lights *(inferred from the names)*. The scene keeps the lights in its node lists (`sScene::Node`), and each light carries two parameter sets for the dynamic lighting and two for an approximate path, which it switches between by distance (`mLightParam[2]`, `mApproxLightParam[2]`, `mApproximateDisable`) *(inferred from the names)*.

## How light reaches a surface

There are two routes, and the render system chooses between them ([Rendering](index.md#the-passes-of-a-frame)). On the deferred route, the lights are drawn after the G-buffer: each light covers the pixels it can reach (`PASS_LIGHT_MASK`) and adds its diffuse and specular light into two light accumulation buffers (`PASS_LIGHTING`), and each opaque surface then reads its pixel's light when it draws with its material (`PASS_SOLID`). The effect file has a light-volume layout for this (`IA_DeferredLighting_LightVolume`) and functions that encode and decode the light buffer, the normal and the linear depth (`FDeferredLightingEncodeOutput`, `FDeferredLightingEncodeNormal`, `FDeferredLightingDecodeLinearDepth`). On the forward route, a draw computes its lights itself: the shaders have functions for up to eight dynamic lights per draw (`FDynamicLight0` to `FDynamicLight7`) and their deferred counterparts.

Ambient light comes from spherical harmonics, a compact description of the light arriving from every direction (`FSHDiffuse`, `getSHdiffuse`), from the hemisphere and cube-map lights, and from light maps baked into textures (`tLightMap`). Surfaces add reflections from environment maps (`tEnvMap`, `tGlobalEnvMap`), the environment-map manager places the probes they come from (`sEnvMapManager`), and a reflective shadow map can add one bounce of indirect light (`uReflectiveShadowMap`: it renders the light's view into two buffers, gathers samples from them at a reduced size and blurs and upsamples the result by depth and normal; `mIndirectLighting`, `mGatherSize`, `mUpsamplingType`).

## Shadows

A shadow map is a depth image rendered from the light: a pixel of the scene is in shadow when something nearer to the light was drawn at its place in the map. Every shadow is a `uShadow` unit tied to a light (`setTargetLight`), and its type says how it fits its map to the light (`uShadow::SHADOW_TYPE`):

| Type | Class | For |
| --- | --- | --- |
| `SHADOW_TYPE_SSM` | `uStableShadow`, `uSkyStableShadow` | the sun and the moon: a stable map in up to three cascades |
| `SHADOW_TYPE_LSM` | `uLightSpaceShadow` | an infinite light, with the map warped in light space so that near ground gets more of it, and up to three cascades |
| `SHADOW_TYPE_UNIFORM` | `uUniformShadow` | an infinite light with one plain map |
| `SHADOW_TYPE_SPOT` | `uSpotShadow` | a spot light: one perspective map along the cone |
| `SHADOW_TYPE_POINT` | `uPointShadow` | a point light: a cube of six views, packed into one texture through lookup tables (`tVirtualCubeShadowFaceSelection`, `tVirtualCubeShadowIndirection`) |

A shadow unit draws in three steps (IDA's decompilation of `uStableShadow::drawStable`): for each part of its map it computes the light's view and projection (`calcMatrices`) and draws the casters into the map (`drawCaster`), each caster drawn in a shadow-cast mode ([Rendering](index.md#the-modes-a-model-is-drawn-in)); then it draws the receivers (`drawReceiver`), the pass that compares the scene with the map and darkens it. The receiver's parameters (`uShadow::ShadowReceiveParam`) carry the light's position, direction and range, three projection matrices (`projectNear`, `projectMiddle`, `projectFar`), the distance and angle attenuations, the map's size, and the biases.

### Filtering the edges

A plain depth comparison gives hard, jagged edges, and the shadow can be filtered in two ways (`uShadow::SHADOW_MAP_TYPE`):

- **A depth map with percentage-closer filtering.** The map holds depths, and the receiver compares several neighbouring samples and averages the answers, over 2×2, 3×3 or 4×4 bilinear samples (`uShadow::PCF_FILTER`).
- **A variance shadow map.** The map holds the depth and the square of the depth, which can be blurred like a picture; the receiver estimates from them how much of the pixel is lit. The blur is a Gaussian of 5×5 to 11×11 or a box of 5×5 to 13×13 (`uShadow::VSM_BLUR_TYPE`), with an epsilon and a power that suppress the light that leaks through (`mVarianceEpsilon`, `mPmaxPower`). In IDA's decompilation of `uStableShadow::createShadowMap`, a variance map gets a two-channel 16-bit temporary target for the blur, and without cascades a full mip chain.

Every shadow has the usual biases against shadow acne, the speckles a surface casts on itself: a constant depth bias, one scaled by the slope and one scaled by the distance (`mShadowDepthBias`, `mShadowSlopeScaledDepthBias`, `mShadowDistanceScaledDepthBias`), and an alpha threshold for cut-out casters such as leaves (`mAlphaThreshold`).

### Cascades and split distances

The sun's shadow covers the whole view, and one map would be too coarse near the camera. A stable shadow therefore splits the view into two or three cascades (`uStableShadow::CASCADE_MODE`: `CASCADE_2WAY`, `CASCADE_3WAY`), each with its own part of the map, and the receiver chooses by distance. In IDA's decompilation, `createShadowMap` makes one texture as wide as the map size and as tall as the map size times the cascade count, and `drawStable` renders cascade *i* into the band from row *i* × size to (*i* + 1) × size. The split distances come from the members `mShadowDistribution` (how the splits spread over the view distance), or, when `mCascadeSplitCustomizeEnable` is set, from `mThreshold0` and `mThreshold1`, the two boundaries between the three cascades; `mSmoothCascade` blends across a boundary *(the roles are inferred from the names; `calcMatrices` is not read in detail here)*. "Stable" means the map does not shimmer as the camera moves; the casters' frustum is fitted per cascade (`setShadowCasterFrustum`) *(inferred from the name)*. The light-space shadow has the same cascade switches and thresholds, and a curve for how strongly it warps the map (`mLSMReductionCurve`).

### Managing many shadows

Spot and point lights can each have a shadow, and `sShadow` decides which of them get a map this frame. It keeps a pool of shadow maps per kind (`ResourceGroup`, spot and point, up to 16 maps each, with a size and a type), gives each shadow a priority from its distance and an occlusion query, the GPU's count of how many of its pixels are visible (`issueOcclusionQuery`, `mQueryVisibleThresholdPixelNumber`), and hands the maps to the highest priorities, fading a shadow out over a distance (`mFadeDistance`, `mVisibleDistance`, `mAttenuationDelta`). A shadow map can be cached across frames while nothing in it moves, keyed by a hash of its scene (`mShadowMapCacheSceneHash`, `invalidateShadowMapCache`). Shadow regions (`uShadowRegion` and its box, capsule, point and spot forms) and ambient shadows (`uAmbientShadow`, a projected texture with a fade) add soft darkening where no map is drawn.

## The time of day

The sky's lights follow the clock. The weather manager holds the sun, the sky light and the sun's shadow of the stage (`mpSkyInfiniteLightMain`, `mpSkyStableShadow`) and steps them every frame ([Weather and time](../../features/weather.md)). The sky's light classes carry a night version of their values: `uSkyInfiniteLight` a night colour, a night direction and day and night shadow strengths (`mLightColorNight`, `mDayShadowAttenEx`, `mNightShadowAttenEx`), and `uSkyHemiSphereLight` a night sky and ground colour. The day-and-night light classes (`uDayNightInfiniteLight`, `uDayNightHemiSphereLight`, `uDayNightPointLight`, `uDayNightSpotLight`) blend between a base and a night parameter set by a control object (`cLightParamCtrl`: a time control, a blink and a night colour).

The sun's shadow fades with the day. In IDA's decompilation, `uSkyStableShadow::move` reads the weather's day-and-night blend, computes a factor of (0.7 − blend) × 5 clamped to 0 to 1, hides the shadow when the factor reaches 0, and sets its view distance to the factor times its own distance (`mShadowViewDistanceEx`), but at least 10, through the weather manager; its biases, its direction and its back distance come from the weather manager (`calcShadowViewDistance`, `calcShadowDepthBias`, `getShadowDirection`), and so does its cascade count of one, two or three, with smoothing unless the weather turns it off (`getWeatherSkyStableShadowCascade`, `isWeatherSkyStableShadowCascadeSmoothOff`). So a stage's weather files decide how many cascades the sun's shadow has.

## The classes

| Class | Role | Its resource |
| --- | --- | --- |
| `uLight` and its types | a light | placed by the stage's layouts and schedulers |
| `sLightExt` | the game's light system: the actor light that follows the player, edit-room lighting and zone fades | [rActorLight](../../../reference/resource-classes/game-data-tables/rActorLight.md) |
| `cLightVolume` | the volume a light covers, for culling | |
| `uShadow` and its types | a shadow map for a light | |
| `sShadow` | the pool and priorities of spot and point shadows | |
| `uReflectiveShadowMap` | one bounce of indirect light | |
| `uSkyInfiniteLight`, `uSkyHemiSphereLight`, `uSkyStableShadow` | the sun, the sky and the sun's shadow | the stage's weather files ([Weather and time](../../features/weather.md#the-resources)) |

## What is still unknown

- How `calcMatrices` turns `mShadowDistribution` and the thresholds into the split distances. The values come from the stages' scheduler files (`.sdl`), not their weather files: in the PC client only four scheduler files set `mShadowDistribution`, to 0.25 for the first character-editor stage and 0.1 for the second and for two levels of the pd011 dungeon (stages 880 and 881), for example [`st_model_sdl.sdl.json`](/client/02030004-v2/stage/edit/character_edit_000/scr/sky/st_model_sdl.sdl.json); no other file of the client names it.
- How the deferred light buffer's two channels are divided between diffuse and specular for each `DEFERRED_LIGHTING_LIGHT_TYPE`.
- How a light chooses between its dynamic and its approximate parameter sets, in part. A light can be kept off the approximate set by a property, `mApproximateDisable` (IDA, PS4: `uLight::setApproximateDisable` is reached only through the light's property list), and the stages' and events' light scheduler files key it over time: in the PC client 13 event and 3 stage scheduler files name it, for example [`st0572ev010_light1.sdl.json`](/client/02030004-v2/event/st0572/st0572ev010/event/st0572/ev010/st0572ev010_light1.sdl.json). How the renderer uses the flag is not read here.
