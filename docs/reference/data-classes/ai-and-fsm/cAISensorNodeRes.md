# `cAISensorNodeRes`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAISensorNodeRes : cAIResource : MtObject` |
| Size | 80 bytes (0x50), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAISensor.h` |
| Held by | `rAISensor::mNodes` |
| Reached from | [`rAISensor`](../../resource-classes/ai-and-fsm/rAISensor.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mSphere` | `MtSphere` | 16 | The sensor's sphere: centre and radius, relative to the joint. *(inferred: the name)* |
| 0x20 | `mDir` | `MtVector3` | 16 | The direction the sensor faces. *(inferred: the name)* |
| 0x30 | `mEffectiveAngle` | `f32` |  | The cone angle around `mDir` inside which the sensor sees. *(inferred: the name)* |
| 0x34 | `mJntNo` | `s32` |  | The joint the sensor is attached to. *(inferred: the name)* |
| 0x38 | `mCategoryFlag` | `cGpCategoryFlag` | 4 | The categories of objects the sensor detects (`cGpCategoryFlag`). *(inferred: the name)* |
| 0x3c | `mGroupFlag` | `u32` |  | The groups it detects. *(inferred: the name)* |
| 0x40 | `mUserFlag` | `u32` |  | User flags. *(inferred: the name)* |
| 0x44 | `mStatusFlag` | `u32` |  | Status flags (ddon-extractor's `AISensorStatusFlagType`). *(inferred)* |

## Values

No `cAISensorNodeRes` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cAISensorNodeRes::MyDTI::newInstance` (`shared/rAISensor.cpp`)
- `nDDOIO::readMtArray` (`shared/rAISensor.cpp`)
- `rAISensor::calcMatrix` (`shared/rAISensor.cpp`)
- `rAISensor::getNode` (`shared/rAISensor.cpp`)
- `save` (`derived/rAISensor.save.cpp`)
- `~MtTypedArray` (`shared/rAISensor.cpp`)

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource: [`rAISensor`](../../resource-classes/ai-and-fsm/rAISensor.md)

<!-- data-model:generated end -->
