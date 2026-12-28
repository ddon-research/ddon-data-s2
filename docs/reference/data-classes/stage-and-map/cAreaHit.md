# `cAreaHit`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAreaHit : MtObject` |
| Size | 160 bytes (0xa0), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cAreaHit.h` |
| Held by | `cGroupParam::mAreaHitList` |
| Reached from | [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpOwner` | `MtObject*` |  | The object that owns the area hit *(inferred: the name)*. |
| 0x10 | `mOwnerId` | `u32` |  | The owner's id *(inferred: the name)*. |
| 0x14 | `mbEnable` | `bool` |  | The test is on *(inferred: the name)*. |
| 0x15 | `mbFix` | `bool` |  | The shape is fixed in the world rather than following the owner *(inferred: the name)*. |
| 0x16 | `mUID` | `u16` |  | A unique id among the area hits *(inferred: the name)*. |
| 0x18 | `mDetect` | `u32` |  | What the test detected, as bits *(inferred: the name)*. |
| 0x20 | `mpShape` | `AreaHitShape*` |  | The `AreaHitShape` tested, one of `cGroupParam::mAreaHitShapeList` *(inferred: the types)*. |
| 0x28 | `mAttr` | `u32` |  | The kinds of target tested, as bits *(inferred: the name)*. |
| 0x30 | `mWorld` | `MtVector3` | 16 | The shape's position in the world *(inferred: the name)*. |
| 0x40 | `mLocal` | `MtVector3` | 16 | The shape's position relative to the owner *(inferred: the name)*. |
| 0x50 | `mRotate` | `MtVector3` | 16 | The shape's rotation *(inferred: the name)*. |
| 0x60 | `mCkAngle` | `f32` |  | The angle test's angle, from the shape's `mCheckAngle` *(inferred: the names)*. |
| 0x64 | `mCkRange` | `f32` |  | The angle test's range, from `mCheckRange` *(inferred: the names)*. |
| 0x68 | `mCkToward` | `f32` |  | The toward test's value, from `mCheckToward` *(inferred: the names)*. |
| 0x70 | `mpSpTarget` | `uDDOModel*` |  | A model the shape is tied to *(inferred: the type `uDDOModel`)*. |
| 0x80 | `mRefPos` | `MtVector3` | 16 | The reference position of the test *(inferred: the name)*. |
| 0x90 | `mRefJointNo` | `u32` |  | The joint of `mpSpTarget` the shape follows *(inferred: the name)*. |
| 0x94 | `mOwnerJointNo` | `u32` |  | The owner's joint the shape follows *(inferred: the name)*. |

## Values

The reconstruction's own `load` ran over 2,054 files of the resource classes that hold `cAreaHit`; no value of `cAreaHit` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `AHShapeBox::calcIntersectionLine` (`recompilation/src/DD_ONLINE/prog/cAreaHitElement.cpp`)
- `cGroupParam::clearWork` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cGroupParam::final` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cGroupParam::getDetectedAreaHit` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cGroupParam::initAreaHit` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cQuestTask::cQuestProcess::checkSceHitIn` (`recompilation/src/DD_ONLINE/prog/cQuestProcess.cpp`)
- `cQuestTask::cQuestProcess::checkSceHitInWithoutMarker` (`recompilation/src/DD_ONLINE/prog/cQuestProcess.cpp`)
- `cQuestTask::cQuestProcess::checkSceHitOut` (`recompilation/src/DD_ONLINE/prog/cQuestProcess.cpp`)
- `cScenario::copyData` (`recompilation/src/DD_ONLINE/prog/cScenario.cpp`)
- `cScenario::createArea` (`recompilation/src/DD_ONLINE/prog/cScenario.cpp`)
- `cScenario::setAreaShape` (`recompilation/src/DD_ONLINE/prog/cScenario.cpp`)
- `cScenarioArg_AreaJump::callback` (`recompilation/src/DD_ONLINE/prog/cScenarioElement.cpp`)
- `cScenarioArg_BootFSM::actionMain` (`recompilation/src/DD_ONLINE/prog/cScenarioElement.cpp`)
- `sAreaHit::applyWorldOffset` (`recompilation/src/DD_ONLINE/prog/sAreaHit.cpp`)
- `sAreaHit::areaReset` (`recompilation/src/DD_ONLINE/prog/sAreaHit.cpp`)
- `sAreaHit::create` (`recompilation/src/DD_ONLINE/prog/sAreaHit.cpp`)
- `sAreaHit::move` (`recompilation/src/DD_ONLINE/prog/sAreaHit.cpp`)
- `sAreaHit::release` (`recompilation/src/DD_ONLINE/prog/sAreaHit.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl.json`](/client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl.json).
