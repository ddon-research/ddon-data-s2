# `cActorLight`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cActorLight : MtObject` |
| Size | 96 bytes (0x60), a class |
| Header | `recompilation/src/DD_ONLINE/prog/sLightExt.h` |
| Reached from | [`rActorLight`](../../resource-classes/game-data-tables/rActorLight.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStageNo` | `s32` |  | The stage the light belongs to, a stage number of `stage_list.slt` *(inferred from the name)*. The file does not carry it: each 44-byte record on disk holds only the colour, balance, shadow attenuation, position and the start and end distances (38 records in the 1,684-byte file), so what sets the stage number is still open. |
| 0x10 | `mName` | `MtString` | 8 | The light's name *(inferred from the name)*. |
| 0x20 | `mColor` | `MtVector3` | 16 | The light's colour, RGB in x, y, z *(inferred from the name and type)*. |
| 0x30 | `mBalance` | `f32` |  | A blend weight of the light against the stage's own lighting *(inferred from the name)*. |
| 0x34 | `mShadowAtten` | `MtFloat2` | 8 | Two shadow attenuation values *(inferred from the name)*. |
| 0x40 | `mPos` | `MtVector3` | 16 | The light's position in the stage, world units *(inferred from the name)*. |
| 0x50 | `mStart` | `f32` |  | The distance at which the light starts to fade *(inferred: paired with `mEnd`)*. |
| 0x54 | `mEnd` | `f32` |  | The distance at which the light has faded out *(inferred: paired with `mStart`)*. |

## Values

The reconstruction's own `load` ran over 2 files of the resource classes that hold `cActorLight`; no value of `cActorLight` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rActorLight::loadData` (`recompilation/src/DD_ONLINE/prog/sLightExt.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rActorLight`](../../resource-classes/game-data-tables/rActorLight.md)

<!-- data-model:generated end -->

## Sample

A file of [`rActorLight`](../../resource-classes/game-data-tables/rActorLight.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_select/param/actorlight.ali.json`](/client/02030004-v2/character_edit_select/param/actorlight.ali.json).
