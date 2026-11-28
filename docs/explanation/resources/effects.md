# Visual effects

How a spark, a spell's glow or a cloud of dust reaches the screen: which file says that an effect is shown, which describes the effect itself, and which supply its textures, shapes and side effects such as a vibration or a sound. For readers who know the [resource lifecycle](lifecycle.md) and the [models, materials and textures](models-and-materials.md).

!!! note "Evidence"
    The classes and members are [DWARF](../../reference/glossary.md#dwarf)'s, and what each file holds and creates comes from the loads (`rEffectProvider::load`, `rEffectList::load` and its `setupResourceInfo`, `rEffect2D::load`, `rEffectAnim::load`, `rEffectStrip::load`, `rVibration::load`, `rGrassWind::load`, `rWeatherEffectParam::load`). The file counts are the [PC client](../../reference/glossary.md#pc-client)'s. What a setting inside an effect's parameter block does rests on its field name and is marked *[inferred](../../reference/glossary.md#inferred)* on the class pages.

## Three layers: when, what and with what

The effect files stack in three layers, and each layer names the one below it by path, so that loading the top of the stack loads everything under it.

The top layer says *when* an effect is shown. An [rEffectProvider](../../reference/resource-classes/effect/rEffectProvider.md) belongs to an enemy, an object, a [stage](../../reference/glossary.md#stage) or the player's model, and lists everything that body can show. Its effects come in numbered groups, and each group holds elements; an element is a bundle of up to eight effect lists and one 2D effect, together with where to put them (a joint and an offset), how they follow the body, their colour, opacity and scale, and the weathers and zones in which they appear. Two trigger lists then tie elements to the game: a motion trigger shows an element while a given motion is between two frames, and an event trigger shows it when the body's script sets an event work number. Other tables reach into the provider by group and element number as well: an enemy's [rEmEffectTable](../../reference/resource-classes/effect/rEmEffectTable.md) attaches elements to its bones, much as its [rEmSoundTable](../../reference/resource-classes/sound/rEmSoundTable.md) attaches sounds.

The middle layer says *what* the effect is. An [rEffectList](../../reference/resource-classes/effect/rEffectList.md), the most numerous [effect file](../../reference/glossary.md#effect-file) with 17,181 files, is one visual effect built from units. A unit pairs a generator, which decides how many particles to set, how often and in what shape of range, with a mover, which pushes them by forces and collisions, and with the particle's own drawing settings: its blend, lighting, colour, intensity and scale, many with key-frame curves over the particle's life. All of this sits in one parameter block that the load copies whole, so the game reads the units in place. A 2D effect, [rEffect2D](../../reference/resource-classes/effect/rEffect2D.md), is the same idea drawn in screen space into render targets, for effects over the picture rather than in the world.

The bottom layer supplies the *material* the units draw with. When an effect list loads, `setupResourceInfo` walks its units and creates what each names: textures, a texture animation ([rEffectAnim](../../reference/resource-classes/effect/rEffectAnim.md), sequences of patterns cut from a texture, 11,125 files), a model, a ribbon's geometry ([rEffectStrip](../../reference/resource-classes/effect/rEffectStrip.md)), and, through the generator, a controller vibration ([rVibration](../../reference/resource-classes/effect/rVibration.md)) and a sound request ([rSoundRequest](../../reference/resource-classes/sound/rSoundRequest.md)). A unit can also name other effect lists to play when a particle bounces or ends, and a grass wind ([rGrassWind](../../reference/resource-classes/effect/rGrassWind.md)) that bends the grass around the effect.

```mermaid
flowchart TD
  P[rEffectProvider] -->|element: up to 8| L[rEffectList]
  P -->|element: 1| D[rEffect2D]
  E[rEmEffectTable] -.->|group and element| P
  L --> T[rTexture]
  L --> A[rEffectAnim]
  L --> M[rModel]
  L --> S[rEffectStrip]
  L --> V[rVibration]
  L --> R[rSoundRequest]
  L --> G[rGrassWind]
  L -->|bounce, finish| L
  D --> A
  D --> M
```

The diagram answers which file creates which when it loads: a solid arrow is a resource the load creates from a path; the dashed arrow is a reference by number into a provider that is already loaded.

## Effects outside the provider

Not every effect waits for a provider. The timelines of cut scenes and stages create effect resources directly: over all [rScheduler](../../reference/resource-classes/event-and-camera/rScheduler.md) files the load creates 922 effect lists and 5,868 effect animations, played as tracks of the timeline ([Events, cutscenes and the scenario](../features/events.md)).

## Effects and the weather

Effects are tinted by the time of day and the weather. A stage's [rWeatherParamEfcInfo](../../reference/resource-classes/effect/rWeatherParamEfcInfo.md) names one [rWeatherEffectParam](../../reference/resource-classes/effect/rWeatherEffectParam.md) for each of the weathers 1, 2 and 3 (fine, cloudy and rainy, as [Weather and time](../features/weather.md) reads them). That file holds seven lists of keys; each key is a time of day, counted in milliseconds after midnight as the game's clock counts it, with the tint, intensity and shadow the effects take then, and the game blends between the keys around the current time *(the blend is inferred from the names)*. Over the 412 files the keys sit mostly on whole hours, the commonest at noon. An effect list chooses how it takes such a correction through its particles' `ColorCorrectType` *(inferred: the name)*. Apart from the weather, the one [rVfxLightInfluence](../../reference/resource-classes/effect/rVfxLightInfluence.md) table says how strongly the scene's light acts on effects, in 16 steps of light intensity.

## Where this connects

- [Effect classes](../../reference/resource-classes/effect/index.md): each file's fields and data model.
- [Sound](sound.md): the sound requests an effect plays.
- [Weather and time](../features/weather.md): the weathers and the clock the corrections follow.
