# `cVfxLightInfluence`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cVfxLightInfluence : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/sEffectExt.h` |
| Reached from | [`rVfxLightInfluence`](../../resource-classes/effect/rVfxLightInfluence.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mLightIntensity` | `f32` |  |  |
| 0xc | `mCustom1` | `f32` |  |  |
| 0x10 | `mCustom2` | `f32` |  |  |
| 0x14 | `mCustom3` | `f32` |  |  |
| 0x18 | `mCustom4` | `f32` |  |  |
| 0x1c | `mCustom6` | `f32` |  |  |
| 0x20 | `mEnv1` | `f32` |  |  |
| 0x24 | `mEnv2` | `f32` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cVfxLightInfluence::MyDTI::newInstance` (`shared/sEffectExt.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/sEffectExt.cpp`)
- `getDataNum` (`shared/sEffectExt.cpp`)
- `load` (`shared/sEffectExt.cpp`)
- `loadCore` (`shared/sEffectExt.cpp`)
- `rVfxLightInfluence::loadData` (`shared/sEffectExt.cpp`)
- `save` (`derived/rVfxLightInfluence.save.cpp`)
- `~rTbl2` (`shared/sEffectExt.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rVfxLightInfluence`](../../resource-classes/effect/rVfxLightInfluence.md)

<!-- data-model:generated end -->
