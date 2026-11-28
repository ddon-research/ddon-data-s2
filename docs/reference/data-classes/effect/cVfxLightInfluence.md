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
| 0x8 | `mLightIntensity` | `f32` |  | The light intensity of the step, 0 to 5 over the 16 records. *(inferred: the name)* |
| 0xc | `mCustom1` | `f32` |  | A first custom value, 0.07 to 0.99. *(inferred: the name; what it scales is not in the evidence)* |
| 0x10 | `mCustom2` | `f32` |  | A second, 0.1 to 0.98. *(inferred: the name)* |
| 0x14 | `mCustom3` | `f32` |  | A third, 0 to 1. *(inferred: the name)* |
| 0x18 | `mCustom4` | `f32` |  | A fourth, 0.04 to 0.5. *(inferred: the name)* |
| 0x1c | `mCustom6` | `f32` |  | A sixth (the class has no fifth), 0.05 to 0.85. *(inferred: the name)* |
| 0x20 | `mEnv1` | `f32` |  | A first environment value, 0.1 to 0.9. *(inferred: the name)* |
| 0x24 | `mEnv2` | `f32` |  | A second, 0.005 to 0.4. *(inferred: the name)* |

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
