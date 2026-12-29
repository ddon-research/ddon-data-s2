# Effects

How the client draws its visual effects: the sparks of a hit, the flames of a spell, the dust of a footstep. An effect is a unit that reads an effect list, a file describing a tree of particle generators, and each generator spawns, moves and draws its particles in the effect pass. This page explains how the effect units draw; the files' contents are on the effect resource pages, which this page links rather than repeats. It belongs to the [Rendering](index.md) section.

!!! warning "Partial"
    The classes and members are [DWARF](../../../reference/glossary.md#dwarf)'s. About 40 of the generators' drawing functions have a body in the reconstruction; most of the loops that write the vertices are [stubs](../../../reference/glossary.md#stub). This page describes only two of them: the adhesion kind's `draw`, which draws nothing, and the polygon kind's, which picks one of two drawing loops by its draw type. How any other kind of generator draws is told from its name and members, and marked *[inferred](../../../reference/glossary.md#inferred)* where that is all there is.

## Units, managers and generators

An effect in the world is a `uEffect`, built on `uBaseEffect : uCoord`, a unit with a position. It holds the effect list it plays (`mpEffectList`, an [rEffectList](../../../reference/resource-classes/effect/rEffectList.md) from an `.efl` file), its timing (a base frame rate, a time scale, a loop count and frame, a life and a wait), how it follows its owner (an axis and a relation type, a parent joint), and how it is culled and thinned (a culling group, a particle volume, a filter volume). The effect system, `sEffect`, sets what every effect shares: the effects' frame rate, a wind and a force that push particles, the collision settings for particles that bounce, distances for six levels of detail (`mLODDist[6][2]`) and eight culling groups (`mCullingDist[8][2]`), and the control of the multi-filters the effects drive ([Post-processing and filters](post-processing.md#how-a-filter-draws)).

Inside a unit, the effect list's entries become particle managers. A `cParticleManager` links to its owner unit and to the next manager, holds the entry's parameters as the file gives them (`EFL_GENERATOR`, `EFL_PARTICLE_COMMON`, `EFL_LIFE_FRAME`, `EFL_MOVE_COMMON`), a joint to follow, and a buffer for its particles. A `cParticleGenerator` adds the particles themselves, kept in two lists, the moving particles and a stock of free ones, with their sizes and offsets in the buffer.

## The kinds of generator

The kind of a generator decides what each particle is when it draws. There are 26 kinds, each a class derived from `cParticleGenerator`:

- **Sprites**: billboards that always face the camera (`Billboard`, `BillboardStrip`, `SizeBillboard`, `LiteBillboard`, `MassBillboard` for very many) and points (`Point`).
- **Geometry**: polygons in the world (`Polygon`, `PolygonStrip`, `AxisPolygon`, `LitePolygon`, `ClothPolygon`, and `Adhesion`, a polygon stuck to a surface), lines and ribbons (`Line`, `Polyline`, `LitePolyline`, `Texline`, `Trail` for the streak a sword leaves), and models (`Model`, `PrimModel`).
- **Light and the screen**: lens flares (`LensFlare`), light shafts (`LightShaft`), a dynamic light that the effect carries (`Light`), and a screen filter (`Filter`).
- **Behaviour**: forces that push other particles (`Force`), hit checks (`Hit`), and a kind the game defines itself (`Custom`).

The light kind lets a flame light its surroundings for as long as it burns *(inferred from the name; an effect unit has a light priority, `mLightPriority`)*. A filter kind spawns a screen filter for the effect's life, such as a blur or a flash, through the filter parameter described in [Post-processing and filters](post-processing.md#how-a-filter-draws).

## Drawing

The effects draw in their own pass, `PASS_EFFECT`, after the transparent surfaces and before the screen filters ([Rendering](index.md#the-passes-of-a-frame)). A unit records its generators' particles into the frame's command buffer like any other draw (`mDrawBuffSize` sizes its share) *(inferred from the members)*. The [effect file](../../../reference/glossary.md#effect-file) holds the shaders by name: particle layouts for sprites, polylines and polygons (`IAPrimitiveSprite`, `IAPrimitivePolyline`, `IAPrimitivePolygon`), and techniques for primitives, light shafts and the GPU's particles (`TPrimitive`, `TLightShaft`, `TGPUParticle`).

Particles that need no game logic per particle can run on the GPU. `sGpuParticle` keeps contexts of GPU particles, the vertex and index buffers they draw from, a blend state, and a near and a far fade with an alpha clip and a distance at which it reduces their number (`mNearStart`, `mFarEnd`, `mReductionDist`); a particle manager can point to such a context (`mpContext`). In the frame, the GPU particles begin at the frame's start, move after the units (phase `360_MOVE_GPUPARTICLE`) and end with rendering (`560_END_GPUPARTICLE`) ([The order of a frame](../main-loop/frame.md#the-steps)).

## The effect files

The effects read several files, each with its class page:

- [rEffectList](../../../reference/resource-classes/effect/rEffectList.md) (`.efl`): the tree of generators, their parameters and the textures, models and materials they use.
- [rEffectAnim](../../../reference/resource-classes/effect/rEffectAnim.md), [rEffectStrip](../../../reference/resource-classes/effect/rEffectStrip.md) and [rEffect2D](../../../reference/resource-classes/effect/rEffect2D.md): the texture animations particles play, the geometry of ribbon strips, and screen-space effects drawn into render targets.
- [rEffectProvider](../../../reference/resource-classes/effect/rEffectProvider.md) and [rEmEffectTable](../../../reference/resource-classes/effect/rEmEffectTable.md): which effects a character or an enemy plays for which action.
- [rWeatherEffectParam](../../../reference/resource-classes/effect/rWeatherEffectParam.md) and [rVfxLightInfluence](../../../reference/resource-classes/effect/rVfxLightInfluence.md): how a [stage](../../../reference/glossary.md#stage)'s weather corrects the effects, and how much the scene's light influences them.

## What is still unknown

- How each kind of generator builds its vertices, and which of them draw on the GPU.
- How the effect pass sorts the generators of many units against each other.
