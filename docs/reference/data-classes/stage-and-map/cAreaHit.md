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
| 0x8 | `mpOwner` | `MtObject*` |  |  |
| 0x10 | `mOwnerId` | `u32` |  |  |
| 0x14 | `mbEnable` | `bool` |  |  |
| 0x15 | `mbFix` | `bool` |  |  |
| 0x16 | `mUID` | `u16` |  |  |
| 0x18 | `mDetect` | `u32` |  |  |
| 0x20 | `mpShape` | `AreaHitShape*` |  |  |
| 0x28 | `mAttr` | `u32` |  |  |
| 0x30 | `mWorld` | `MtVector3` | 16 |  |
| 0x40 | `mLocal` | `MtVector3` | 16 |  |
| 0x50 | `mRotate` | `MtVector3` | 16 |  |
| 0x60 | `mCkAngle` | `f32` |  |  |
| 0x64 | `mCkRange` | `f32` |  |  |
| 0x68 | `mCkToward` | `f32` |  |  |
| 0x70 | `mpSpTarget` | `uDDOModel*` |  |  |
| 0x80 | `mRefPos` | `MtVector3` | 16 |  |
| 0x90 | `mRefJointNo` | `u32` |  |  |
| 0x94 | `mOwnerJointNo` | `u32` |  |  |

## Where the code reads it

- `AHShapeBox::calcIntersectionLine` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `cAreaHit::MyDTI::newInstance` (`shared/cAreaHit.cpp`)
- `cGroupParam::clearWork` (`shared/rLayoutGroupParam.cpp`)
- `cGroupParam::final` (`shared/rLayoutGroupParam.cpp`)
- `cScenario::copyData` (`shared/cScenario.cpp`)
- `cScenario::createArea` (`shared/cScenario.cpp`)
- `sAreaHit::applyWorldOffset` (`shared/sAreaHit.cpp`)
- `sAreaHit::create` (`shared/sAreaHit.cpp`)
- `sAreaHit::release` (`shared/sAreaHit.cpp`)
- `~MtTypedArray` (`shared/rLayoutGroupParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->
