# `cOmParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cOmParam : MtObject` |
| Size | 416 bytes (0x1a0), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rOmParam.h` |
| Held by | `cOmTreeControl::mpOmParam` |
| Reached from | [`rOmParam`](../../resource-classes/game-data-tables/rOmParam.md), [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mOmID` | `s32` |  | The object's id, the `Om` number a layout's [`cSetInfoOm`](../stage-and-map/cSetInfoOm.md) places: 1,943 ids. *(inferred: the shared name)* |
| 0xc | `mUnitDTIID` | `u32` |  | The unit class built, as a DTI id: `uOmModel` (3,524) or `uOmSwingModel` (362). *(names: ddon-extractor resolves the DTI)* |
| 0x10 | `mUseComponent` | `u32` |  | The components the object uses, a bit mask. *(inferred: the field name)* |
| 0x14 | `mOmSetType` | `u32` |  | How the layout sets it, `OM_LOT_SET_TYPE_NONE`, `_OM`, `_SM`, `_HM` (0 to 3); SM in 2,472. *(names: the enum through ddon-extractor)* |
| 0x18 | `mDetailBehavior` | `u32` |  | Behaviour bits of the object. *(inferred: the field name)* |
| 0x1c | `mReqSeFlag` | `u32` |  | Which sounds it requests, a bit mask. *(inferred: the field name)* |
| 0x20 | `mOmComment` | `MtString` | 8 | A designer's comment. *(inferred: the field name)* |
| 0x28 | `mColliOffFrame` | `u32` |  | The frames after which its collision turns off: 0, 30 to 110. *(inferred: the field name)* |
| 0x2c | `mJointNum` | `s32` |  | The joint count; -1 in every record. *(inferred: the field name)* |
| 0x30 | `mTargetJntNo` | `s32` |  | The joint to aim at (the same bit pattern in every record). *(inferred: the field name)* |
| 0x34 | `padding0` | `u32` |  | Padding. *(DWARF name)* |
| 0x40 | `mTargetOfs` | `MtVector3` | 16 | The aim point's offset; zero in every record. *(inferred: the field name)* |
| 0x50 | `mMapIcon` | `u32` |  | The icon shown on the map; 0 none. *(inferred: the field name)* |
| 0x54 | `mKillLength` | `f32` |  | The distance at which it is removed: 100 the most common. *(inferred: the field name)* |
| 0x58 | `mVersion` | `u32` |  | The record's version (1, 256, 512, 513, ...). *(inferred: the field name)* |
| 0x5c | `mbUseNightColor` | `bool` |  | Whether it takes a night colour: true in eight. *(inferred: the field name)* |
| 0x60 | `mNightColor` | `MtVector3` | 16 | The colour at night. *(inferred: the field name)* |
| 0x70 | `mRigidTime` | `f32` |  | Rigid-body time; 0 in every record. *(inferred: the field name)* |
| 0x74 | `mRigidForce` | `f32` |  | Rigid-body force; 0 in every record. *(inferred: the field name)* |
| 0x78 | `mRigidOfsY` | `f32` |  | The rigid body's height offset. *(inferred: the field name)* |
| 0x7c | `mRigidVelocity` | `f32` |  | The rigid body's speed: 400 the most common. *(inferred: the field name)* |
| 0x80 | `mThrowVelocity` | `f32` |  | The speed when thrown (`cpOmCarrying::ActThrow::init`): 50 in every record. |
| 0x84 | `mThrowVectorY` | `f32` |  | What is added to the upward part of a throw's direction (`cpOmCarrying::ActThrow::init`); 0 in every record. |
| 0x88 | `mRigidWorldOfsY` | `f32` |  | The rigid body's world height offset. *(inferred: the field name)* |
| 0x8c | `mRigid1Frame` | `f32` |  | A rigid-body per-frame value. *(inferred: the field name)* |
| 0x90 | `mBlinkType` | `u32` |  | `OM_BLINK_NONE` or `OM_BLINK_NORMAL` (122). *(names: the enum through ddon-extractor)* |
| 0x94 | `mArcTagID` | `u32` |  | The archive tag id (the same value in every record). *(inferred: the field name)* |
| 0x98 | `mOffSeLength` | `f32` |  | The distance at which its sound stops; 0 in every record. *(inferred: the field name)* |
| 0x9c | `padding1` | `u32` |  | Padding. *(DWARF name)* |
| 0xa0 | `mKeyOfs` | `MtVector3` | 16 | The offset of its interaction point. *(inferred: the field name)* |
| 0xb0 | `mbAtk` | `bool` |  | Whether it attacks: true in 58. *(inferred: the field name)* |
| 0xb4 | `mShotGroup` | `u32` |  | The shell group it fires. *(inferred: the field name)* |
| 0xb8 | `mWepType` | `s32` |  | The weapon type; 0 in every record. *(inferred: the field name)* |
| 0xbc | `mbNav` | `bool` |  | Whether the object switches the links of the navigation mesh inside its navigation box: true in 132 (`cpOmBase::setLinkNavExt`). |
| 0xc0 | `mNavOBBPos` | `MtVector3` | 16 | The navigation box's position relative to the object (`cpOmBase::setLinkNavExt`). |
| 0xd0 | `mNavOBBExtent` | `MtVector3` | 16 | The navigation box's extent (`cpOmBase::setLinkNavExt`); object 522640 takes the extent of its placement instead. |
| 0xe0 | `mrModel` | `cResPath<rModel>` | 8 | The model. *(DWARF type)* |
| 0xe8 | `mrObjCollision` | `cResPath<rObjCollision>` | 8 | The object collision. *(DWARF type)* |
| 0xf0 | `mrMotionList` | `cResPath<rMotionList>` | 8 | The motion list. *(DWARF type)* |
| 0xf8 | `mrSoundMotionSe` | `cResPath<rSoundMotionSe>` | 8 | The motion sounds. *(DWARF type)* |
| 0x100 | `mrSoundRequest` | `cResPath<rSoundRequest>` | 8 | The sound request. *(DWARF type)* |
| 0x108 | `mrEffectProvider` | `cResPath<rEffectProvider>` | 8 | The effect provider. *(DWARF type)* |
| 0x110 | `mrSwingModel` | `cResPath<rSwingModel>` | 8 | The swing model of a `uOmSwingModel`. *(DWARF type)* |
| 0x118 | `mrSoftBody` | `cResPath<rDeformWeightMap>` | 8 | The soft body, a deform weight map. *(DWARF type)* |
| 0x120 | `mrRigidBody` | `cResPath<rRigidBody>` | 8 | The rigid body. *(DWARF type)* |
| 0x128 | `mrBrModel` | `cResPath<rModel>` | 8 | The broken model. *(inferred: `Br` as broken)* |
| 0x130 | `mrBrRigidBody` | `cResPath<rRigidBody>` | 8 | The broken rigid body. *(inferred: `Br` as broken)* |
| 0x138 | `mrBrSoftBody` | `cResPath<rDeformWeightMap>` | 8 | The broken soft body. *(inferred: `Br` as broken)* |
| 0x140 | `mrCollision` | `cResPath<rCollision>[2][2]` | 32 | Four collisions, two by two. *(DWARF type)* |
| 0x160 | `mrCaught` | `cResPath<rCaughtInfoParam>` | 8 | The caught-info parameters (how it is grabbed). *(DWARF type)* |
| 0x168 | `mrZone` | `cResPath<rZone>` | 8 | Its zone. *(DWARF type)* |
| 0x170 | `mrOmZone` | `cResPath<rZone>` | 8 | Its object zone. *(DWARF type)* |
| 0x178 | `mrJointInfo` | `cResPath<rJointInfo>` | 8 | Its joint info. *(DWARF type)* |
| 0x180 | `mFxIndex` | `s32[4]` |  | Four effect indices; -1 none. *(inferred: the field name)* |
| 0x190 | `mSeIndex` | `s32[4]` |  | Four sound indices; -1 none. *(inferred: the field name)* |

## Values

The reconstruction's own `load` ran over 48 files of the resource classes that hold `cOmParam`; no value of `cOmParam` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cFurniture::Info::createUnit` (`recompilation/src/DD_ONLINE/prog/cFurniture.cpp`)
- `cLayoutSetOm::createUnitOm` (`recompilation/src/DD_ONLINE/prog/cLayoutSetOm.cpp`)
- `cLayoutSetOm::setLayoutUnitClient` (`recompilation/src/DD_ONLINE/prog/cLayoutSetOm.cpp`)
- `cLayoutSetOm::setLayoutUnitSever` (`recompilation/src/DD_ONLINE/prog/cLayoutSetOm.cpp`)
- `cOmComponent::initMotionSe` (`recompilation/src/DD_ONLINE/prog/cOmComponent.cpp`)
- `cOmComponent::initObjCollision` (`recompilation/src/DD_ONLINE/prog/cOmComponent.cpp`)
- `cOmComponent::setEffect` (`recompilation/src/DD_ONLINE/prog/cOmComponent.cpp`)
- `cOmControl::getOmParam` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cOmControl::initLot` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cOmControl::initZone` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cOmControl::isNoZonePL` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cOmControl::moveCtrlEmKill` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cOmControl::moveCtrlNext` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cOmControl::moveMapIcon` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cOmControl::moveSbc` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cOmControl::~cOmControl` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cOmTreeControl::initSbc` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cQuestUnitGroup::createOm` (`recompilation/src/DD_ONLINE/prog/cQuestUnitManager.cpp`)
- `cpOmBadStatus::setup` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- `cpOmBase::setLinkNavExt` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- `cpOmBowlOfLife::move` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- `cpOmBreakTarget::setup` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- `cpOmCarrying::ActDrop::init` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- `cpOmCarrying::ActThrow::init` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- `cpOmDoor::setTouchCol` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- and 26 more

## Related

- Base: `MtObject`
- The resource classes: [`rOmParam`](../../resource-classes/game-data-tables/rOmParam.md), [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md)

<!-- data-model:generated end -->

## Sample

A file of [`rOmParam`](../../resource-classes/game-data-tables/rOmParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/base/obj/om/pmparam.omp.json`](/client/02030004-v2/base/obj/om/pmparam.omp.json).
