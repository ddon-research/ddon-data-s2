# `cOmParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cOmParam : MtObject` |
| Size | 416 bytes (0x1a0), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rOmParam.h` |
| Reached from | [`rOmParam`](../../resource-classes/game-data-tables/rOmParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mOmID` | `s32` |  |  |
| 0xc | `mUnitDTIID` | `u32` |  |  |
| 0x10 | `mUseComponent` | `u32` |  |  |
| 0x14 | `mOmSetType` | `u32` |  |  |
| 0x18 | `mDetailBehavior` | `u32` |  |  |
| 0x1c | `mReqSeFlag` | `u32` |  |  |
| 0x20 | `mOmComment` | `MtString` | 8 |  |
| 0x28 | `mColliOffFrame` | `u32` |  |  |
| 0x2c | `mJointNum` | `s32` |  |  |
| 0x30 | `mTargetJntNo` | `s32` |  |  |
| 0x34 | `padding0` | `u32` |  |  |
| 0x40 | `mTargetOfs` | `MtVector3` | 16 |  |
| 0x50 | `mMapIcon` | `u32` |  |  |
| 0x54 | `mKillLength` | `f32` |  |  |
| 0x58 | `mVersion` | `u32` |  |  |
| 0x5c | `mbUseNightColor` | `bool` |  |  |
| 0x60 | `mNightColor` | `MtVector3` | 16 |  |
| 0x70 | `mRigidTime` | `f32` |  |  |
| 0x74 | `mRigidForce` | `f32` |  |  |
| 0x78 | `mRigidOfsY` | `f32` |  |  |
| 0x7c | `mRigidVelocity` | `f32` |  |  |
| 0x80 | `mThrowVelocity` | `f32` |  |  |
| 0x84 | `mThrowVectorY` | `f32` |  |  |
| 0x88 | `mRigidWorldOfsY` | `f32` |  |  |
| 0x8c | `mRigid1Frame` | `f32` |  |  |
| 0x90 | `mBlinkType` | `u32` |  |  |
| 0x94 | `mArcTagID` | `u32` |  |  |
| 0x98 | `mOffSeLength` | `f32` |  |  |
| 0x9c | `padding1` | `u32` |  |  |
| 0xa0 | `mKeyOfs` | `MtVector3` | 16 |  |
| 0xb0 | `mbAtk` | `bool` |  |  |
| 0xb4 | `mShotGroup` | `u32` |  |  |
| 0xb8 | `mWepType` | `s32` |  |  |
| 0xbc | `mbNav` | `bool` |  |  |
| 0xc0 | `mNavOBBPos` | `MtVector3` | 16 |  |
| 0xd0 | `mNavOBBExtent` | `MtVector3` | 16 |  |
| 0xe0 | `mrModel` | `cResPath<rModel>` | 8 |  |
| 0xe8 | `mrObjCollision` | `cResPath<rObjCollision>` | 8 |  |
| 0xf0 | `mrMotionList` | `cResPath<rMotionList>` | 8 |  |
| 0xf8 | `mrSoundMotionSe` | `cResPath<rSoundMotionSe>` | 8 |  |
| 0x100 | `mrSoundRequest` | `cResPath<rSoundRequest>` | 8 |  |
| 0x108 | `mrEffectProvider` | `cResPath<rEffectProvider>` | 8 |  |
| 0x110 | `mrSwingModel` | `cResPath<rSwingModel>` | 8 |  |
| 0x118 | `mrSoftBody` | `cResPath<rDeformWeightMap>` | 8 |  |
| 0x120 | `mrRigidBody` | `cResPath<rRigidBody>` | 8 |  |
| 0x128 | `mrBrModel` | `cResPath<rModel>` | 8 |  |
| 0x130 | `mrBrRigidBody` | `cResPath<rRigidBody>` | 8 |  |
| 0x138 | `mrBrSoftBody` | `cResPath<rDeformWeightMap>` | 8 |  |
| 0x140 | `mrCollision` | `cResPath<rCollision>[2][2]` | 32 |  |
| 0x160 | `mrCaught` | `cResPath<rCaughtInfoParam>` | 8 |  |
| 0x168 | `mrZone` | `cResPath<rZone>` | 8 |  |
| 0x170 | `mrOmZone` | `cResPath<rZone>` | 8 |  |
| 0x178 | `mrJointInfo` | `cResPath<rJointInfo>` | 8 |  |
| 0x180 | `mFxIndex` | `s32[4]` |  |  |
| 0x190 | `mSeIndex` | `s32[4]` |  |  |

## Where the code reads it

- `cOmComponent::initMotionSe` (`shared/cOmComponent.cpp`)
- `cOmControl::getOmParam` (`shared/cOmControl.cpp`)
- `cOmControl::initLot` (`shared/cOmControl.cpp`)
- `cOmParam::MyDTI::newInstance` (`rOmParam/rOmParam.cpp`)
- `rOmParam::loadData` (`rOmParam/rOmParam.cpp`)
- `rOmParam::saveData` (`rOmParam/rOmParam.cpp`)
- `sOmManager::findOmParam` (`shared/sOmManager.cpp`)
- `sOmManager::getGatherGrp` (`shared/sOmManager.cpp`)
- `uOmModel::getOmParam` (`shared/uOmModel.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rOmParam`](../../resource-classes/game-data-tables/rOmParam.md)

<!-- data-model:generated end -->
