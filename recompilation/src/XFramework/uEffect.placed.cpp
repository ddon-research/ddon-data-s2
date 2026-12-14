// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uEffect.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "rEffectList.h"
#include "sCollision.h"
#include "sEffect.h"
#include "uBaseEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

uEffect::uEffect() {
    // Approximate from the ELF
    mStatus = 0x100001;
    mParticle3DScale.x = MtVector3::One.x;
    mParticle3DScale.y = MtVector3::One.y;
    mParticle3DScale.z = MtVector3::One.z;
    mParticle3DScale.pad_ = 0.0f;
    mParticleScale = 1.0f;
    mLifeTimer = 0;
    mLifeFrame = 0;
    mWaitFrame = 0;
    mLightPriority = 127;
    mChildUnitLevel = 0;
    mGravityCoef = 1.0f;
    mWaitFrameCoef = 1.0f;
    mDrawBuffSize = 0;
    mSetNo = -1;
    mMaterialFlag = 0xFFFFFFFF;
    mGroupFlag = 0xFFFFFFFF;
    mpParentGenerator = nullptr;
    mParentGeneratorId = 0;
    mGeneratorNum = 0;
    mGeneratorMoveNum = 0;
    mJointNum = 0;
    mJointMoveNum = 0;
    mChildUnitMoveNum = 0;
    mChildLoopFrame = 1;
    mChildLifeFrame = 0;
    mChildWaitFrame = 0;
    mGeneratorBuffSize = 0;
    mpChildUnitBuff = nullptr;
    mJoint = nullptr;
    mpManager = nullptr;
    mChildSetRate = 0;
    mUnitNo = (sEffect::mpInstance)->sEffect::getUnitNo();
    mBoundaryRadius = 50.0f;
    mSerialEffectType = 0;
    mDrawDepthBias = 0;
    mLoopCtr = 0;
    mRandCtr = 0;
}

