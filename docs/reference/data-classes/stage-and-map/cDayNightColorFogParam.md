# `cDayNightColorFogParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDayNightColorFogParam : cWeatherObjectRes : MtObject` |
| Size | 112 bytes (0x70), a class |
| Header | `recompilation/src/DD_ONLINE/prog/uSkyFog.h` |
| Held by | `rStageCustomPartsEx::ColorFog::mBase`, `rStageCustomPartsEx::ColorFog::mNight` |
| Reached from | [`rStageCustomPartsEx`](../../resource-classes/stage-and-map/rStageCustomPartsEx.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mHeightStart` | `f32` |  | The height the height fog starts at *(inferred: the name)*. |
| 0xc | `mHeightEnd` | `f32` |  | The height it ends at *(inferred: the name)*. |
| 0x10 | `mHeightDensity` | `f32` |  | Its density *(inferred: the name)*. |
| 0x20 | `mHeightColor` | `MtVector3` | 16 | Its colour *(inferred: the name)*. |
| 0x30 | `mStart` | `f32` |  | The distance the distance fog starts at *(inferred: the name)*. |
| 0x34 | `mEnd` | `f32` |  | The distance it is full *(inferred: the name)*. |
| 0x38 | `mDensity` | `f32` |  | Its density *(inferred: the name)*. |
| 0x40 | `mColor` | `MtVector3` | 16 | Its colour *(inferred: the name)*. |
| 0x50 | `mDiffuseBlendFactor` | `f32` |  | How much the fog takes the light's colour *(inferred: the name)*. |
| 0x54 | `mIsEnable` | `bool` |  | The fog is on. |
| 0x58 | `mSupplementFrame` | `f32` |  | The frames a change to it takes *(inferred: the name)*. |
| 0x5c | `mId` | `s32` |  | The fog's id *(inferred: the name)*. |
| 0x60 | `mKind` | `u32` |  | A `DAY_NIGHT_FOG_KIND`: where the fog comes from. |

## Enums

### `cDayNightColorFogParam::DAY_NIGHT_FOG_KIND`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DNFK_NONE` | 0 | No source. |
| `DNFK_RESOURCE` | 1 | From a resource *(inferred: the name)*. |
| `DNFK_WEATHER` | 2 | From the weather *(inferred: the name)*. |
| `DNFK_PARTS` | 3 | From a stage part (`rStageCustomPartsEx`) *(inferred: the name)*. |
| `DNFK_NUM` | 4 | The count of kinds. |

## Values

The reconstruction's own `load` ran over 154 files of the resource classes that hold `cDayNightColorFogParam`; no value of `cDayNightColorFogParam` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `aStage::getColorFogPD` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `cZoneListenerLight::notified` (`recompilation/src/DD_ONLINE/prog/cZoneListenerLight.cpp`)
- `sWeatherManager::getCustomDayNightColorFog` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)

## Related

- Base: [`cWeatherObjectRes`](../shared/cWeatherObjectRes.md)
- The resource class: [`rStageCustomPartsEx`](../../resource-classes/stage-and-map/rStageCustomPartsEx.md)

<!-- data-model:generated end -->

## Sample

A file of [`rStageCustomPartsEx`](../../resource-classes/stage-and-map/rStageCustomPartsEx.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0500/st0500/scr/pd/pd000/etc/pd000_ver2.scpx.json`](/client/02030004-v2/stage/st0500/st0500/scr/pd/pd000/etc/pd000_ver2.scpx.json).
