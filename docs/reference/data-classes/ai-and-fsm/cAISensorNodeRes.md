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
| 0x3c | `mGroupFlag` | `u32` |  | The sensor groups the node belongs to: it searches only while one of them is switched on, and always at 0 (`cpAISensor::searchSensor`). |
| 0x40 | `mUserFlag` | `u32` |  | User flags. *(inferred: the name)* |
| 0x44 | `mStatusFlag` | `u32` |  | Status flags (ddon-extractor's `AISensorStatusFlagType`). *(inferred)* |

## Values

The reconstruction's own `load` ran over 373 files of the resource classes that hold `cAISensorNodeRes`; no value of `cAISensorNodeRes` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cpAISensor::searchSensor` (`recompilation/src/DD_ONLINE/prog/cpAISensor.cpp`)
- `cpAISensor::setSensorRes` (`recompilation/src/DD_ONLINE/prog/cpAISensor.cpp`)
- `rAISensor::calcMatrix` (`recompilation/src/DD_ONLINE/prog/rAISensor.cpp`)
- `rAISensor::getNode` (`recompilation/src/DD_ONLINE/prog/rAISensor.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rAISensor`, which the export leaves out

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource class: [`rAISensor`](../../resource-classes/ai-and-fsm/rAISensor.md)

<!-- data-model:generated end -->

## Sample

A file of [`rAISensor`](../../resource-classes/ai-and-fsm/rAISensor.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em0101.sn2.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em0101.sn2.json).
