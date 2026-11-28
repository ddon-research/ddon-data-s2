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
| 0x8 | `mStageNo` | `s32` |  |  |
| 0x10 | `mName` | `MtString` | 8 |  |
| 0x20 | `mColor` | `MtVector3` | 16 |  |
| 0x30 | `mBalance` | `f32` |  |  |
| 0x34 | `mShadowAtten` | `MtFloat2` | 8 |  |
| 0x40 | `mPos` | `MtVector3` | 16 |  |
| 0x50 | `mStart` | `f32` |  |  |
| 0x54 | `mEnd` | `f32` |  |  |

## Where the code reads it

- `cActorLight::MyDTI::newInstance` (`shared/sLightExt.cpp`)
- `rActorLight::loadData` (`shared/sLightExt.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rActorLight`](../../resource-classes/game-data-tables/rActorLight.md)

<!-- data-model:generated end -->
