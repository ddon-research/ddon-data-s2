// Reconstructed from the game's DWARF debug information.
#include <new>
#include <float.h>
#include <string.h>
#include "uEffect.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cEffectUnitGenerator.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "cParticleGeneratorBillboard.h"
#include "cParticleGeneratorCustom.h"
#include "cParticleGeneratorFilter.h"
#include "cParticleGeneratorForce.h"
#include "cParticleGeneratorHit.h"
#include "cParticleGeneratorLensFlare.h"
#include "cParticleGeneratorLight.h"
#include "cParticleGeneratorLightShaft.h"
#include "cParticleGeneratorLine.h"
#include "cParticleGeneratorMassBillboard.h"
#include "cParticleGeneratorModel.h"
#include "cParticleGeneratorPoint.h"
#include "cParticleGeneratorPolygon.h"
#include "cParticleGeneratorPolygonStrip.h"
#include "cParticleGeneratorPolyline.h"
#include "cParticleGeneratorPrimModel.h"
#include "cParticleGeneratorTexline.h"
#include "cParticleGeneratorTrail.h"
#include "cParticleManager.h"
#include "cParticleNode.h"
#include "cUnit.h"
#include "../generated/shared/nSound.constants.h"
#include "rEffectList.h"
#include "rSoundRequest.h"
#include "sCamera.h"
#include "sCollision.h"
#include "sEffect.h"
#include "sMain.h"
#include "sSound.h"
#include "sUnit.h"
#include "uBaseEffect.h"
#include "uCamera.h"
#include "uCoord.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
void setMatFromAngle(MtMatrix* pMat, const MtVector3& Angle, u32 Order);
namespace nEffect { void calcLookAtWorldMat(MtMatrix* pWorldMat, const MtVector3& CamPos, const MtVector3& CamUp); }

inline uEffect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEffect::MyDTI uEffect::DTI("uEffect", &::uBaseEffect::DTI, 608ul, 0u, 0u);

__attribute__((weak)) MtObject* uEffect::MyDTI::newInstance() const {
    DDON_STUB("uEffect::MyDTI::newInstance")
    return nullptr;
}

__attribute__((weak)) void* uEffect::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uEffect::DTI)->memAlloc(sz, align, uEffect::DTI.mID);
}

uEffect::~uEffect() {
    this->uEffect::releaseGenerator();
}

void uEffect::move() {
    if (mCreateFlag == 0) {
        if (!updateParentEnable()) {
            finish();
            return;
        }
        if (mpEffectList == nullptr) {
            return;
        }
        if (!createGenerator()) {
            finish();
            return;
        }
    }
    if (mKillNo != 0 && sEffect::getInstance()->checkKillNo(mKillNo)) {
        finish();
    }
}

void uEffect::sync() {
    if ((mCreateFlag & 1u) == 0) {
        if (!updateParentEnable()) {
            finish();
            return;
        }
    }
    if ((mStatus & 0x80000u) != 0) {
        mChildUnitMoveNum = 0;
    } else {
        if (mpParentGenerator != nullptr) {
            if ((mpParentGenerator->mBeFlag - 1u) <= 1u) {
                if (mpParentGenerator->mParentGeneratorId == mParentGeneratorId) {
                    if ((mpParentGenerator->mGeneratorNum & 0xFFFFu) != 0) {
                        mpParentGenerator->mChildUnitMoveNum = (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpParentGenerator) + 524)) + 1ul;
                        return;
                    }
                }
            }
            kill();
            return;
        }
    }
}

__attribute__((weak)) void uEffect::moveAfter() {
    DDON_STUB("uEffect::moveAfter")
    /* stub */
}

static auto ddon_emit_0x01b659a0 __attribute__((used)) = &uEffect::setParticleScale;

static auto ddon_emit_0x01b659b0 __attribute__((used)) = &uEffect::getParticleScale;

void uEffect::moveJointAfter() {
    mJointMoveNum = 0;
    for (u32 ctr = 0; ctr < mJointNum; ++ctr) {
        cEffectJoint* pJoint = &mJoint[ctr];
        if (pJoint->isEnable()) {
            pJoint->setPrevWorldPos(pJoint->getWorldPos());
            if (checkJointContinue(ctr)) {
                ++mJointMoveNum;
            } else {
                pJoint->setDisable();
            }
        }
    }
}

void uEffect::moveChildUnit() {
    cEffectUnitGenerator* pUnitGenerator = mpParentGenerator->getEffectUnitGenerator();
    if (pUnitGenerator == nullptr) {
        return;
    }
    cParticle* pParticle = reinterpret_cast<cParticle*>(mpChildUnitBuff);
    cParticleMoveCommon* pParticleMoveCommon = reinterpret_cast<cParticleMoveCommon*>(pParticle + 1);
    mLoopCtr = 0;
    if (mStatus & STATUS_CHILD_UNIT_INIT) {
        pParticle->start(mSetNo, 0);
        pUnitGenerator->initChildUnitParticle(pParticle, pParticleMoveCommon, static_cast<f32>(mChildSetRate) * (1.0f / 256.0f), this);
        mStatus &= ~STATUS_CHILD_UNIT_INIT;
        mStatus |= STATUS_CHILD_UNIT_MOVE;
    }
    for (; mLoopCtr < mLoopNum; mLoopCtr++) {
        pUnitGenerator->moveChildUnitParticle(pParticle, pParticleMoveCommon);
    }
    if (pParticle->isKill() || (pUnitGenerator->getStatus() & cParticleManager::MAN_STATUS_VANISH)) {
        if (mStatus & STATUS_CHILD_UNIT_MOVE) {
            doFinish();
            mStatus &= ~STATUS_CHILD_UNIT_MOVE;
        }
    } else if (pUnitGenerator->getStatus() & cParticleManager::MAN_STATUS_CHILD_KEEP_HOLD_OFF) {
        doKeepHoldOff();
    }
    mPos = pParticle->interpolatePos(mTimeInterpolationRate);
    if (mAxisType != 6) {
        u32 flag = pParticle->getFlag();
        if (flag & cParticle::PTCL_FLAG_CALC_DIR) {
            MtVector3 dir = pParticleMoveCommon->mCurDir.normalize();
            if (!(flag & cParticle::PTCL_FLAG_CALC_WORLD_DIR)) {
                dir = dir.transformNormal(pUnitGenerator->getJoint()->getWorldMatrix());
            }
            setDir(dir);
        }
        mWmatBase.setRotateQuaternion(mQuat);
    }
    mWmatBase.m[3] = MtVector4(mPos, 1.0f);
    mWmat.m[0] = mWmatBase.m[0] * mScale.x;
    mWmat.m[1] = mWmatBase.m[1] * mScale.y;
    mWmat.m[2] = mWmatBase.m[2] * mScale.z;
    mWmat.m[3] = mWmatBase.m[3];
}

__attribute__((weak)) void uEffect::setSerialEffect(u32 LoopFrame) {
    DDON_STUB("uEffect::setSerialEffect")
    /* stub */
}

void uEffect::draw(cDraw* pDraw) {
    if (mpEffectList != nullptr) {
        if (!getSleepMode()) {
            if ((mStatus & 0x80000u) == 0) {
                if (mpParentGenerator != nullptr) {
                    if ((mpParentGenerator->mBeFlag - 1u) <= 1u) {
                        if (mpParentGenerator->mParentGeneratorId == mParentGeneratorId) {
                            if (mpParentGenerator->mGeneratorNum != 0) {
                                if (((mpParentGenerator->mBeFlag & 7u) != 2) || ((mpParentGenerator->mUnitAttr & 18u) != 18)) {
                                    return;
                                }
                            }
                        }
                    }
                }
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
    if (!isCulling(pDraw)) {
        float* v1_0;
        if (pDraw->mContext.view <= 7u) {
            v1_0 = &mTransparencyParam.mTransparency[pDraw->mContext.view];
        } else {
            v1_0 = reinterpret_cast<float*>(&mTransparencyParam);
        }
        float t0 = *v1_0;
        float t1 = 256.0f;
        if (static_cast<int>(t0 * t1) != 0) {
            u8* v2_9;
            if (mDrawBuffSize == 0) {
                v2_9 = nullptr;
            } else {
                v2_9 = (sEffect::mpInstance)->sEffect::getTempBuff(pDraw->mJobThreadIndex, mDrawBuffSize);
            }
            s32 transparency = static_cast<int>(t0 * t1);
            for (cParticleManager* pManager = mpManager;;) {
                if (pManager == nullptr) {
                    break;
                } else {
                    if (pManager->isDraw(pDraw)) {
                        pManager->draw(pDraw, transparency, v2_9);
                    }
                }
                pManager = pManager->mpNext;
            }
        }
    }
}

void uEffect::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 1024u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mAngle", reinterpret_cast<MT_MFUNC>(&::uCoord::getAngle), reinterpret_cast<MT_MFUNC>(&::uCoord::setAngleZXY), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mScale", &mScale, 1024u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuat", &mQuat, 1024u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mOrder", reinterpret_cast<MT_MFUNC>(&::uCoord::getOrder), reinterpret_cast<MT_MFUNC>(&::uCoord::setOrder), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mParentNo", &mParentNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpParent", reinterpret_cast<MT_MFUNC>(&::uCoord::getParent), reinterpret_cast<MT_MFUNC>(&::uEffect::setEffectParent), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "SleepMode", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getSleepMode), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setSleepMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "SchedulerMode", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getSchedulerMode), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setSchedulerMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "EventMode", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getEventMode), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setEventMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "TimerControlMode", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getTimerControlMode), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setTimerControlMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "UGInvalidMode", reinterpret_cast<MT_MFUNC>(&::uEffect::getUGInvalidMode), reinterpret_cast<MT_MFUNC>(&::uEffect::setUGInvalidMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "ConstUpdateMode", reinterpret_cast<MT_MFUNC>(&::uEffect::getConstUpdateMode), reinterpret_cast<MT_MFUNC>(&::uEffect::setConstUpdateMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "SeStopMode", reinterpret_cast<MT_MFUNC>(&::uEffect::getSeStopMode), reinterpret_cast<MT_MFUNC>(&::uEffect::setSeStopMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "TextureOmitMode", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getTextureOmitMode), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setTextureOmitMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "VBInvalidMode", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getVBInvalidMode), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setVBInvalidMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "NoFogMode", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getNoFogMode), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setNoFogMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "ParentSymmetryMode", reinterpret_cast<MT_MFUNC>(&::uEffect::getParentSymmetryMode), reinterpret_cast<MT_MFUNC>(&::uEffect::setParentSymmetryMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "JointFixMode", reinterpret_cast<MT_MFUNC>(&::uEffect::getJointFixMode), reinterpret_cast<MT_MFUNC>(&::uEffect::setJointFixMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "RestartFlag", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getRestartFlag), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setRestartFlag), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "ChainResetFlag", reinterpret_cast<MT_MFUNC>(&::uEffect::getChainResetFlag), reinterpret_cast<MT_MFUNC>(&::uEffect::setChainResetFlag), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "JointUpdateFlag", reinterpret_cast<MT_MFUNC>(&::uEffect::getJointUpdateFlag), reinterpret_cast<MT_MFUNC>(&::uEffect::setJointUpdateFlag), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mDeltaTimeCoef", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getDeltaTimeCoef), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setDeltaTimeCoef), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mDeltaTimeRate", &mDeltaTimeRate, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTimeInterpolationRate", &mTimeInterpolationRate, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBaseFps", &mBaseFps, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mAxisType", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getAxisType), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setAxisType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mRelationType", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getRelationType), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setRelationType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mEndType", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getEndType), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setEndType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mTimer", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getTimer), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setTimer), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mParticleScale", reinterpret_cast<MT_MFUNC>(&::uEffect::getParticleScale), reinterpret_cast<MT_MFUNC>(&::uEffect::setParticleScale), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mParticle3DScale", reinterpret_cast<MT_MFUNC>(&::uEffect::getParticle3DScale), reinterpret_cast<MT_MFUNC>(&::uEffect::setParticle3DScale), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mLoopFrame", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getLoopFrame), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setLoopFrame), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mLifeFrame", reinterpret_cast<MT_MFUNC>(&::uEffect::getLifeFrame), reinterpret_cast<MT_MFUNC>(&::uEffect::setLifeFrame), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mWaitFrame", reinterpret_cast<MT_MFUNC>(&::uEffect::getWaitFrame), reinterpret_cast<MT_MFUNC>(&::uEffect::setWaitFrame), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mChildLoopFrame", reinterpret_cast<MT_MFUNC>(&::uEffect::getChildLoopFrame), reinterpret_cast<MT_MFUNC>(&::uEffect::setChildLoopFrame), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mChildLifeFrame", reinterpret_cast<MT_MFUNC>(&::uEffect::getChildLifeFrame), reinterpret_cast<MT_MFUNC>(&::uEffect::setChildLifeFrame), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mChildWaitFrame", reinterpret_cast<MT_MFUNC>(&::uEffect::getChildWaitFrame), reinterpret_cast<MT_MFUNC>(&::uEffect::setChildWaitFrame), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mOfs", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getOfs), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setOfs), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mDir", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getDir), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setDir), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mKillNo", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getKillNo), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setKillNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mExclusionTrait", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getExclusionTrait), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setExclusionTrait), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mParticleVolume", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getParticleVolume), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setParticleVolume), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mFilterVolume", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getFilterVolume), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setFilterVolume), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mLifeFrameVolume", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getLifeFrameVolume), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setLifeFrameVolume), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mCullingGroup", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getCullingGroup), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setCullingGroup), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mLightPriority", reinterpret_cast<MT_MFUNC>(&::uEffect::getLightPriority), reinterpret_cast<MT_MFUNC>(&::uEffect::setLightPriority), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mGravityCoef", &mGravityCoef, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mWaitFrameCoef", reinterpret_cast<MT_MFUNC>(&::uEffect::getWaitFrameCoef), reinterpret_cast<MT_MFUNC>(&::uEffect::setWaitFrameCoef), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mBoundaryType", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getBoundaryType), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setBoundaryType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mTransparency", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getTransparency), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setTransparency), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mDrawDepthBias", &mDrawDepthBias, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Group", reinterpret_cast<MT_MFUNC>(&::uEffect::getGroupFlagBit), reinterpret_cast<MT_MFUNC>(&::uEffect::setGroupFlagBit), 162u, reinterpret_cast<MT_MFUNC>(&::uEffect::getFlagBitNum), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setDummyU32));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Material", reinterpret_cast<MT_MFUNC>(&::uEffect::getMaterialFlagBit), reinterpret_cast<MT_MFUNC>(&::uEffect::setMaterialFlagBit), 162u, reinterpret_cast<MT_MFUNC>(&::uEffect::getFlagBitNum), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setDummyU32));
    s << MtProperty(static_cast<MtObject*>(this), "mGroupFlag", &mGroupFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaterialFlag", &mMaterialFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpEffectList", "resource", reinterpret_cast<MT_MFUNC>(&::uBaseEffect::getEffectList), reinterpret_cast<MT_MFUNC>(&::uEffect::setEffectList), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "Finish", static_cast<MT_MFUNC>(&::uEffect::doFinish), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Restart", static_cast<MT_MFUNC>(&::uEffect::doRestart), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Clear", static_cast<MT_MFUNC>(&::uEffect::doClear), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "KeepHoldOff", static_cast<MT_MFUNC>(&::uEffect::doKeepHoldOff), 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mGeneratorNum", reinterpret_cast<MT_MFUNC>(&::uEffect::getGeneratorNum), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setDummyU32), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mGeneratorMoveNum", reinterpret_cast<MT_MFUNC>(&::uEffect::getGeneratorMoveNum), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setDummyU32), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mJointNum", reinterpret_cast<MT_MFUNC>(&::uEffect::getJointNum), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setDummyU32), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mJointMoveNum", reinterpret_cast<MT_MFUNC>(&::uEffect::getJointMoveNum), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setDummyU32), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mGeneratorBuffSize", reinterpret_cast<MT_MFUNC>(&::uEffect::getGeneratorBuffSize), reinterpret_cast<MT_MFUNC>(&::uBaseEffect::setDummyU32), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

bool uEffect::getUGInvalidMode() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 274)) & 2) >> 1);
}

static auto ddon_emit_0x01b65a70 __attribute__((used)) = &uEffect::setUGInvalidMode;

bool uEffect::getConstUpdateMode() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 274)) & 4) >> 2);
}

void uEffect::setConstUpdateMode(bool Mode) {
    if (Mode) {
        mStatus |= STATUS_CONST_UPDATE;
    } else {
        mStatus &= ~STATUS_CONST_UPDATE;
    }
    updateConstUpdateFlag();
}

bool uEffect::getSeStopMode() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 274)) & 64) >> 6);
}

static auto ddon_emit_0x01b65ab0 __attribute__((used)) = &uEffect::setSeStopMode;

static auto ddon_emit_0x01b65b70 __attribute__((used)) = &uEffect::setParentSymmetryMode;

bool uEffect::getJointFixMode() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 273)) & 64) >> 6);
}

static auto ddon_emit_0x01b65ba0 __attribute__((used)) = &uEffect::setJointFixMode;

bool uEffect::getChainResetFlag() const {
    return static_cast<bool>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 274)) & 1);
}

static auto ddon_emit_0x01b65bd0 __attribute__((used)) = &uEffect::setChainResetFlag;

bool uEffect::getJointUpdateFlag() const {
    return static_cast<bool>(static_cast<unsigned long>(*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 273)) >> 7);
}

static auto ddon_emit_0x01b65c00 __attribute__((used)) = &uEffect::setJointUpdateFlag;

static auto ddon_emit_0x01b65cd0 __attribute__((used)) = &uEffect::getParticle3DScale;

static auto ddon_emit_0x01b65d80 __attribute__((used)) = &uEffect::getLifeFrame;

static auto ddon_emit_0x01b65dd0 __attribute__((used)) = &uEffect::getWaitFrame;

static auto ddon_emit_0x01b65de0 __attribute__((used)) = &uEffect::setWaitFrame;

static auto ddon_emit_0x01b65df0 __attribute__((used)) = &uEffect::getChildLoopFrame;

static auto ddon_emit_0x01b65e00 __attribute__((used)) = &uEffect::setChildLoopFrame;

static auto ddon_emit_0x01b65e10 __attribute__((used)) = &uEffect::getChildLifeFrame;

static auto ddon_emit_0x01b65e20 __attribute__((used)) = &uEffect::setChildLifeFrame;

static auto ddon_emit_0x01b65e30 __attribute__((used)) = &uEffect::getChildWaitFrame;

static auto ddon_emit_0x01b65e40 __attribute__((used)) = &uEffect::setChildWaitFrame;

static auto ddon_emit_0x01b66030 __attribute__((used)) = &uEffect::getLightPriority;

static auto ddon_emit_0x01b66040 __attribute__((used)) = &uEffect::setLightPriority;

static auto ddon_emit_0x01b66050 __attribute__((used)) = &uEffect::getWaitFrameCoef;

static auto ddon_emit_0x01b66060 __attribute__((used)) = &uEffect::setWaitFrameCoef;

static auto ddon_emit_0x01b66110 __attribute__((used)) = &uEffect::setGroupFlagBit;

static auto ddon_emit_0x01b66140 __attribute__((used)) = &uEffect::getFlagBitNum;

bool uEffect::getMaterialFlagBit(u32 No) const {
    return ((static_cast<unsigned long>(mMaterialFlag) >> static_cast<unsigned long>(No & 31u)) & 1ul) != 0;
}

static auto ddon_emit_0x01b66180 __attribute__((used)) = &uEffect::setMaterialFlagBit;

static auto ddon_emit_0x01b661c0 __attribute__((used)) = &uEffect::getGeneratorNum;

static auto ddon_emit_0x01b661d0 __attribute__((used)) = &uEffect::getGeneratorMoveNum;

static auto ddon_emit_0x01b661e0 __attribute__((used)) = &uEffect::getJointNum;

static auto ddon_emit_0x01b661f0 __attribute__((used)) = &uEffect::getJointMoveNum;

static auto ddon_emit_0x01b66200 __attribute__((used)) = &uEffect::getGeneratorBuffSize;

MtUI* uEffect::createUI(MtProperty& prop) {
    return this->uBaseEffect::createUI(prop);
}

void uEffect::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    uBaseEffect::applyWorldOffset(offset, absolute_offset);
    if (mpChildUnitBuff != nullptr) {
        reinterpret_cast<cParticle*>(mpChildUnitBuff)->applyWorldOffset(offset);
    }
    for (u32 ctr = 0; ctr < mJointNum; ++ctr) {
        if (mJoint[ctr].isEnable()) {
            mJoint[ctr].applyWorldOffset(offset);
        }
    }
    for (cParticleManager* pManager = mpManager; pManager != nullptr; pManager = pManager->getNext()) {
        if ((pManager->getStatus() & cParticleManager::MAN_STATUS_MOVE) != 0) {
            pManager->applyWorldOffset(offset);
        }
    }
}

void uEffect::setParent(uCoord* pParent, s32 ParentNo) {
    setEffectParent(pParent);
    mParentNo = ParentNo;
}

bool uEffect::getBoundary(MtSphere* pdst) {
    pdst->pos.x = mPos.x;
    pdst->pos.y = mPos.y;
    pdst->pos.z = mPos.z;
    pdst->r = mBoundaryRadius;
    return true;
}

const MtMatrix& uEffect::getWorldMatrix(s32 ParentNo) const {
    if (ParentNo >= 0 && ParentNo < static_cast<s32>(mGeneratorNum)) {
        for (cParticleManager* pManager = mpManager; pManager != nullptr; pManager = pManager->getNext()) {
            if (pManager->getManagerNo() == static_cast<u32>(ParentNo)) {
                return pManager->getJoint()->getWorldMatrix();
            }
        }
    }
    return mWmat;
}

void uEffect::setEffectParent(uCoord* pParent) {
    if (pParent != nullptr) {
        mpParent = pParent;
        mParentModelFlag = pParent->isKindOf(uModel::DTI);
    } else {
        mpParent = nullptr;
        mParentModelFlag = 0;
    }
    updateConstUpdateFlag();
    mParentDisableFlag = 0;
}

void uEffect::setEffectList(rEffectList* pEffectList) {
    releaseGenerator();
    mStatus &= ~STATUS_CLEAR_RESOURCE_SET;
    uBaseEffect::setEffectList(pEffectList);
    applyUnitParam();
    if ((mStatus & STATUS_SCHEDULER) == 0) {
        createGenerator();
    }
}

void uEffect::doFinish() {
    if ((mSerialEffectType & 15u) == 1) {
        setSerialEffect(1u);
    }
    for (cParticleManager* pManager = mpManager;;) {
        if (pManager == nullptr) {
            break;
        } else {
            pManager->finish(true);
            pManager = pManager->mpNext;
        }
    }
}

void uEffect::doRestart() {
    for (u32 ctr = 0; ctr < mJointNum; ++ctr) {
        mJoint[ctr].restart();
    }
    mJointMoveNum = mJointNum;
    for (cParticleManager* pManager = mpManager; pManager != nullptr; pManager = pManager->getNext()) {
        pManager->restart();
    }
    mGeneratorMoveNum = mGeneratorNum;
    applyUnitParam();
    restart();
}

void uEffect::doClear() {
    releaseGenerator();
    this->uBaseEffect::doClear();
    mSetNo = -1;
    mGroupFlag = 0xFFFFFFFF;
    mMaterialFlag = 0xFFFFFFFF;
    mChildUnitLevel = 0;
}

void uEffect::doKeepHoldOff() {
    if ((mSerialEffectType & 15u) == 2) {
        setSerialEffect(1u);
    }
    for (cParticleManager* pManager = mpManager;;) {
        if (pManager == nullptr) {
            break;
        } else {
            pManager->mKeepHoldFlag = 0;
            pManager->mStatus = pManager->mStatus | 0x40000000u;
            pManager = pManager->mpNext;
        }
    }
}

void uEffect::setResourceParam(rEffectList* pEffectList, u32 GroupFlag, u32 MaterialFlag) {
    mGroupFlag = GroupFlag;
    mMaterialFlag = MaterialFlag;
    mpParentGenerator = nullptr;
    mSetNo = -1;
    mChildUnitLevel = 0;
    setEffectList(pEffectList);
}

void uEffect::setResourceParam(rEffectList* pEffectList, u32 GroupFlag, u32 MaterialFlag, uEffect* pParentGenerator, s32 SetNo, f32 SetRate) {
    mGroupFlag = GroupFlag;
    mMaterialFlag = MaterialFlag;
    mpParentGenerator = pParentGenerator;
    mSetNo = SetNo;
    mChildSetRate = static_cast<long>(256.0f * SetRate);
    mChildUnitLevel = 0;
    setEffectList(pEffectList);
}

void uEffect::setParam(rEffectList* pEffectList, u32 GroupFlag, u32 MaterialFlag, const MtQuaternion& Quat, uCoord* pParent, s32 ParentNo, const MtVector3& Ofs, u32 Order) {
    setQuatParentOfs(Quat, pParent, ParentNo, Ofs, Order);
    mGroupFlag = GroupFlag;
    mMaterialFlag = MaterialFlag;
    mpParentGenerator = nullptr;
    mSetNo = -1;
    mChildUnitLevel = 0;
    setEffectList(pEffectList);
    mAxisType = 6;
}

void uEffect::setParam(rEffectList* pEffectList, u32 GroupFlag, u32 MaterialFlag, const MtQuaternion& Quat, const MtVector3& Pos, u32 Order) {
    setQuatPos(Quat, Pos, Order);
    mGroupFlag = GroupFlag;
    mMaterialFlag = MaterialFlag;
    mpParentGenerator = nullptr;
    mSetNo = -1;
    mChildUnitLevel = 0;
    setEffectList(pEffectList);
    mAxisType = 6;
}

void uEffect::setParam(rEffectList* pEffectList, u32 GroupFlag, u32 MaterialFlag, const MtMatrix& Wmat, const MtVector3& Ofs, u32 Order) {
    setWmatOfs(Wmat, Ofs, Order);
    mGroupFlag = GroupFlag;
    mMaterialFlag = MaterialFlag;
    mpParentGenerator = nullptr;
    mSetNo = -1;
    mChildUnitLevel = 0;
    setEffectList(pEffectList);
    mAxisType = 6;
}

void uEffect::setParam(rEffectList* pEffectList, u32 GroupFlag, u32 MaterialFlag, const MtVector3& Dir, uCoord* pParent, s32 ParentNo, const MtVector3& Ofs, u32 Order, u32 AxisType) {
    setDirParentOfs(Dir, pParent, ParentNo, Ofs, Order, AxisType);
    mGroupFlag = GroupFlag;
    mMaterialFlag = MaterialFlag;
    mpParentGenerator = nullptr;
    mSetNo = -1;
    mChildUnitLevel = 0;
    setEffectList(pEffectList);
}

void uEffect::setParam(rEffectList* pEffectList, u32 GroupFlag, u32 MaterialFlag, const MtVector3& Dir, const MtVector3& Pos, u32 Order, u32 AxisType) {
    setDirPos(Dir, Pos, Order, AxisType);
    mGroupFlag = GroupFlag;
    mMaterialFlag = MaterialFlag;
    mpParentGenerator = nullptr;
    mSetNo = -1;
    mChildUnitLevel = 0;
    setEffectList(pEffectList);
}

void uEffect::setChildUnitLevel(uEffect* pEffect) {
    mChildUnitLevel = ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEffect) + 484)) + 0x100000000000000ul) >> 56;
}

u32 uEffect::getParticleHitList(MtVector4* pHitList, u32 HitListNum, u32 SkipNum) const {
    if (pHitList == nullptr || HitListNum == 0) {
        return 0;
    }
    f32 inpRate = mTimeInterpolationRate;
    u32 hitListCtr = 0;
    for (cParticleManager* pManager = mpManager; pManager != nullptr; pManager = pManager->getNext()) {
        if ((pManager->getStatus() & cParticleManager::MAN_STATUS_MOVE) != 0 && pManager->getParticleType() == rEffectList::PARTICLE_TYPE_HIT) {
            u32 intCtr = 0;
            cParticleGenerator* pGenerator = static_cast<cParticleGenerator*>(pManager);
            for (cHitParticle* pHit = static_cast<cHitParticle*>(pGenerator->getMoveTopParticle()); pHit != nullptr && hitListCtr < HitListNum; pHit = static_cast<cHitParticle*>(pHit->getNext())) {
                if (intCtr == 0) {
                    pHitList[hitListCtr] = MtVector4(pHit->interpolatePos(inpRate), pHit->interpolateHitRadius(inpRate));
                    ++hitListCtr;
                    intCtr = SkipNum;
                } else {
                    --intCtr;
                }
            }
        }
    }
    u32 getNum = hitListCtr;
    for (; hitListCtr < HitListNum; ++hitListCtr) {
        pHitList[hitListCtr] = MtVector4(mPos, 0.0f);
    }
    return getNum;
}

void uEffect::setParticleAdhesionDivideMax(u32 Max) {
    if (mpManager != nullptr) {
        cParticleManager* pManager = mpManager;
        const MtDTI* v1_0;
        for (;;) {
            if (pManager->mParticleType == 18) {
                const MtDTI& t0 = pManager->getDTI();
                MT_CTSTR v1_1 = cParticleGeneratorAdhesion::DTI.mName;
                v1_0 = &t0;
                for (;;) {
                    if (v1_1 != v1_0->mName) {
                        if (v1_0->mpParent != nullptr) {
                            v1_0 = v1_0->mpParent;
                        } else {
                            break;
                        }
                    } else {
                        cParticleGeneratorAdhesion* pGenerator = static_cast<cParticleGeneratorAdhesion*>(pManager);
                        pGenerator->mAdhesionDivideMax = Max;
                        break;
                    }
                }
            }
            if (pManager->mpNext != nullptr) {
                pManager = pManager->mpNext;
            } else {
                break;
            }
        }
    }
}

bool uEffect::updateDrawBuffSize(u32 DrawBuffSize) {
    if (mDrawBuffSize < DrawBuffSize) {
        mDrawBuffSize = DrawBuffSize;
        if ((sEffect::mpInstance)->mTempBuffSize < DrawBuffSize) {
            mStatus = mStatus | 0x10000000u;
            return false;
        }
    } else {
        if ((sEffect::mpInstance)->mTempBuffSize < mDrawBuffSize) {
            mStatus = mStatus | 0x10000000u;
            return false;
        }
    }
    return true;
}

void uEffect::correctColorIntensity(cParticleGenerator* pGenerator, MtColor* pColor, u32 ColorNum, u32* pIntensity) {
}

f32 uEffect::correctModelEnvMapPower(cParticleGenerator* pGenerator, const MtVector3& Pos, f32 OrgEnvMapPower) {
    return OrgEnvMapPower;
}

MtVector4 uEffect::correctFilterColor(cParticleGenerator* pGenerator, const MtVector3& Pos, const MtVector4& OrgColor) {
    return OrgColor;
}

MtVector3 uEffect::correctLightColor(cParticleGenerator* pGenerator, const MtVector3& Pos, const MtVector3& OrgColor) {
    return OrgColor;
}

MtVector3 uEffect::calcDir(const MtVector3& Rot, u32 Order, u32 AxisType) {
    MtMatrix mat;
    ::setMatFromAngle(&mat, Rot, Order);
    MtVector3 axis;
    switch (AxisType) {
    case 0:
        axis = MtVector3::AxisX;
        break;
    case 1:
        axis = MtVector3(-1.0f, 0.0f, 0.0f);
        break;
    case 2:
        axis = MtVector3::AxisY;
        break;
    case 3:
        axis = MtVector3(0.0f, -1.0f, 0.0f);
        break;
    case 4:
    case 6:
        axis = MtVector3::AxisZ;
        break;
    case 5:
        axis = MtVector3(0.0f, 0.0f, -1.0f);
        break;
    default:
        axis = MtVector3::Zero;
        break;
    }
    return axis.transformNormal(mat);
}

bool uEffect::isCreateChildUnit() const {
    return mChildUnitLevel < (sEffect::mpInstance)->mChildUnitLevel;
}

MT_CTSTR uEffect::getEffectListPath() const {
    return (mpEffectList == nullptr) ? "No Resource!" : (&mpEffectList->mPath[0]);
}

void uEffect::restart() {
    this->uBaseEffect::restart();
    mStatus = mStatus | 0x100000u;
    mLifeTimer = mLifeFrame;
}

bool uEffect::createGenerator() {
    restart();
    if (mpEffectList == nullptr || mpEffectList->getListNum() == 0) {
        mStatus |= STATUS_IMPROPER_RESOURCE;
        return false;
    }
    if (!createParticleManager()) {
        releaseGenerator();
        return false;
    }
    if (!allocGeneratorBuff()) {
        releaseGenerator();
        return false;
    }
    if (!initJoint()) {
        releaseGenerator();
        return false;
    }
    if (!initParticleManager()) {
        releaseGenerator();
        return false;
    }
    updateConstUpdateFlag();
    mCreateFlag = 1;
    return true;
}

__attribute__((weak)) bool uEffect::createParticleManager() {
    DDON_STUB("uEffect::createParticleManager")
    return {};
}

bool uEffect::allocGeneratorBuff() {
    if (isUnitGenerator()) {
        const u32 buffSize = sizeof(cEffectJoint);
        mJoint = static_cast<cEffectJoint*>(MtMemoryAllocator::getAllocator(uEffect::DTI)->memAlloc(buffSize, 16));
        if (mJoint == nullptr) {
            mJointNum = 0;
            mJointMoveNum = 0;
            mGeneratorBuffSize = 0;
            addStatus(STATUS_MALLOC_ERROR);
            return false;
        }
        memset(mJoint, 0, buffSize);
        mGeneratorBuffSize = buffSize;
        mJointNum = 1;
        mJointMoveNum = 1;
        mJoint->constructParam(this);
        mpManager->setJointNo(0);
        mpManager->setJoint(mJoint);
    } else {
        const u32 jointIndexNum = mpEffectList->getJointNum();
        const u32 jointIndexSize = jointIndexNum * sizeof(s32);
        s32* jointNo = reinterpret_cast<s32*>(sEffect::getInstance()->getTempBuff(sMain::getInstance()->getJobThreadIndex(), jointIndexSize));
        if (jointNo == nullptr) {
            addStatus(STATUS_IMPROPER_RESOURCE);
            return false;
        }
        u32 childUnitBuffSize = 0;
        if (mpParentGenerator != nullptr) {
            childUnitBuffSize = sizeof(cParticle) + cParticleGenerator::getParticleMoveSize(mpEffectList->mUnitMoveType);
        }
        for (u32 jointCtr = 0; jointCtr < jointIndexNum; jointCtr++) {
            jointNo[jointCtr] = -1;
        }
        u32 particleBuffSize = 0;
        u32 jointNum = 0;
        for (cParticleManager* pManager = mpManager; pManager != nullptr; pManager = pManager->getNext()) {
            const u32 index = pManager->getJointIndex();
            if (jointNo[index] == -1) {
                jointNo[index] = jointNum;
                jointNum++;
            }
            pManager->setJointNo(jointNo[index]);
            particleBuffSize += pManager->getParticleBuffSize();
        }
        const u32 jointBuffSize = sizeof(cEffectJoint) * jointNum;
        const u32 buffSize = jointBuffSize + particleBuffSize + childUnitBuffSize;
        u8* pBuff = static_cast<u8*>(MtMemoryAllocator::getAllocator(uEffect::DTI)->memAlloc(buffSize, 16));
        if (pBuff == nullptr) {
            mJointNum = 0;
            mJointMoveNum = 0;
            mGeneratorBuffSize = 0;
            addStatus(STATUS_MALLOC_ERROR);
            return false;
        }
        memset(pBuff, 0, buffSize);
        mGeneratorBuffSize = buffSize;
        mJoint = reinterpret_cast<cEffectJoint*>(pBuff);
        mJointNum = jointNum;
        mJointMoveNum = jointNum;
        for (u32 jointCtr = 0; jointCtr < jointIndexNum; jointCtr++) {
            const s32 no = jointNo[jointCtr];
            if (no != -1) {
                mJoint[no].constructParam(this, jointCtr, no);
            }
        }
        u8* pParticleBuff = pBuff + jointBuffSize;
        for (cParticleManager* pManager = mpManager; pManager != nullptr; pManager = pManager->getNext()) {
            pManager->setJoint(&mJoint[pManager->getJointNo()]);
            const u32 size = pManager->getParticleBuffSize();
            if (size != 0) {
                pManager->setParticleBuff(pParticleBuff);
                pParticleBuff += size;
            }
        }
        if (childUnitBuffSize != 0) {
            mpChildUnitBuff = pBuff + (jointBuffSize + particleBuffSize);
        } else {
            mpChildUnitBuff = nullptr;
        }
    }
    return true;
}

bool uEffect::initJoint() {
    for (u32 ctr = 0; ctr < mJointNum; ++ctr) {
        cEffectJoint* pJoint = &mJoint[ctr];
        if (!pJoint->allocMemory()) {
            mStatus |= STATUS_MALLOC_ERROR;
            return false;
        }
        addGeneratorBuffSize(pJoint->getAllocBuffSize());
        initJointParam(pJoint);
    }
    return true;
}

__attribute__((weak)) void uEffect::releaseGenerator() {
    if (mpManager != nullptr) {
        cParticleManager* pManager = mpManager;
        while (pManager != nullptr) {
            cParticleManager* pNext = pManager->getNext();
            delete pManager;
            pManager = pNext;
        }
        mpManager = nullptr;
    }
    if (mJoint != nullptr) {
        u32 ctr = 0;
        while (ctr < mJointNum) {
            mJoint[ctr].freeMemory();
            ctr++;
        }
        MtMemoryAllocator::getAllocator(uEffect::DTI)->memFree(mJoint);
        mpChildUnitBuff = nullptr;
        mJoint = nullptr;
    }
    mGeneratorNum = 0;
    mGeneratorMoveNum = 0;
    mJointNum = 0;
    mJointMoveNum = 0;
    mDrawBuffSize = 0;
    mCreateFlag = 0;
    mKillNo = 0;
}

bool uEffect::updateParentEnable() {
    if (mpParent != nullptr) {
        if ((mpParent->mBeFlag - 1u) > 1u) {
            mpParent = nullptr;
            if (mpRelationParent != nullptr) {
                if ((mpRelationParent->mBeFlag - 1u) > 1u) {
                    mpRelationParent = nullptr;
                }
            }
            if (mpParentGenerator != nullptr) {
                if ((mpParentGenerator->mBeFlag - 1u) > 1u) {
                    mpParentGenerator = nullptr;
                }
            }
            return false;
        }
    }
    if (mpRelationParent != nullptr) {
        if ((mpRelationParent->mBeFlag - 1u) > 1u) {
            mpRelationParent = nullptr;
            if (mpParentGenerator != nullptr) {
                if ((mpParentGenerator->mBeFlag - 1u) > 1u) {
                    mpParentGenerator = nullptr;
                }
            }
            return false;
        }
    }
    if (mpParentGenerator != nullptr) {
        if ((mpParentGenerator->mBeFlag - 1u) > 1u) {
            mpParentGenerator = nullptr;
            return false;
        }
    }
    return true;
}

bool uEffect::checkEffectList(u32 ListNo) {
    if ((mpEffectList->getResourceInfo(ListNo)->getTrait() & (sEffect::getInstance()->getExclusionTrait() | mExclusionTrait)) == 0) {
        rEffectList::EFL_GENERATOR* pGeneratorParam = mpEffectList->getGeneratorParam(mpEffectList->getEFLIndex(ListNo));
        if (pGeneratorParam != nullptr) {
            if ((mGroupFlag & pGeneratorParam->GroupFlag) != 0 && (mMaterialFlag & pGeneratorParam->MaterialFlag) != 0) {
                return true;
            }
        }
    }
    return false;
}

void uEffect::setupUnitGenerator() {
    mJoint->mUpdateConstWorldOfs.x = MtVector3::Zero.x;
    mJoint->mUpdateConstWorldOfs.y = MtVector3::Zero.y;
    mJoint->mUpdateConstWorldOfs.z = MtVector3::Zero.z;
    mJoint->mUpdateConstWorldOfs.pad_ = 0.0f;
    mpManager->setup();
}

void uEffect::setupUnit() {
    if (mJointNum != 0) {
        cEffectJoint* v0_0 = mJoint;
        for (unsigned int i0_1 = 0;;) {
            v0_0[i0_1].mUpdateConstWorldOfs.x = MtVector3::Zero.x;
            v0_0[i0_1].mUpdateConstWorldOfs.y = MtVector3::Zero.y;
            v0_0[i0_1].mUpdateConstWorldOfs.z = MtVector3::Zero.z;
            v0_0[i0_1].mUpdateConstWorldOfs.pad_ = 0.0f;
            if ((i0_1 + 1u) < mJointNum) {
                i0_1 += 1u;
            } else {
                break;
            }
        }
    }
    for (cParticleManager* pManager = mpManager;;) {
        if (pManager == nullptr) {
            break;
        } else {
            pManager->setup();
            pManager = pManager->mpNext;
        }
    }
}

void uEffect::updateJointWorldMatrix(cEffectJoint* pJoint) {
    f32 symmetryCoef;
    if (isParentModel() && getParentSymmetryMode() && pJoint->isParentSymmetry()) {
        pJoint->setSymmetryEnable(true);
        symmetryCoef = -1.0f;
    } else {
        pJoint->setSymmetryEnable(false);
        symmetryCoef = 1.0f;
    }
    
    MtMatrix lmat;
    MtVector3 ofs;
    if (pJoint->isMatrixExtended()) {
        pJoint->updateLocalMatrixExtended(lmat, ofs, mTimeInterpolationRate);
    } else {
        pJoint->updateLocalMatrix(lmat, ofs);
    }
    MtVector3 scale = pJoint->getScale();
    MtVector3 parentScale;
    MtMatrix wmat;
    u32 relationType = pJoint->getRelationType();
    if (relationType == 3) {
        wmat.m[0] = lmat.m[0];
        wmat.m[1] = lmat.m[1];
        wmat.m[2] = lmat.m[2];
        wmat.m[3] = MtVector4(ofs, 1.0f);
    } else {
        MtMatrix parentWmat = getGeneratorParentWorldMatrix(pJoint->getParentNo(), pJoint->isParentSymmetry());
        if (pJoint->getRelationScaleType() == rEffectList::RELATION_SCALE_TYPE_FULL) {
            parentScale.x = parentWmat.m[0].length();
            if (parentScale.x >= 1.1920929e-07f) {
                parentWmat.m[0] *= 1.0f / parentScale.x;
            }
            parentScale.y = parentWmat.m[1].length();
            if (parentScale.y >= 1.1920929e-07f) {
                parentWmat.m[1] *= 1.0f / parentScale.y;
            }
            parentScale.z = parentWmat.m[2].length();
            if (parentScale.z >= 1.1920929e-07f) {
                parentWmat.m[2] *= 1.0f / parentScale.z;
            }
            pJoint->setScale(parentScale * pJoint->getScale());
        }
        if (pJoint->getOfsScaleFlag()) {
            ofs *= pJoint->getScale();
        }
        ofs.x *= symmetryCoef;
        lmat.m[3] = MtVector4(ofs, 1.0f);
        wmat.setMulMatrix(lmat, parentWmat);
        if (relationType == 2) {
            wmat.m[0] = lmat.m[0];
            wmat.m[1] = lmat.m[1];
            wmat.m[2] = lmat.m[2];
        } else {
            wmat.m[0] = wmat.m[0].normalize();
            wmat.m[1] = wmat.m[1].normalize();
            wmat.m[2] = wmat.m[2].normalize();
        }
    }
    pJoint->setWorldMatrix(wmat);
    
    if (pJoint->getSubWmatFlag()) {
        pJoint->updateLocalSubMatrix(lmat, ofs);
        relationType = pJoint->getSubRelationType();
        if (relationType == 3) {
            wmat.m[0] = lmat.m[0];
            wmat.m[1] = lmat.m[1];
            wmat.m[2] = lmat.m[2];
            wmat.m[3] = MtVector4(ofs, 1.0f);
        } else {
            MtMatrix parentWmat = getGeneratorSubParentWorldMatrix(pJoint->getSubParentNo(), pJoint->isParentSymmetry());
            switch (pJoint->getSubRelationScaleType()) {
            case rEffectList::RELATION_SCALE_TYPE_FULL:
                parentScale.x = parentWmat.m[0].length();
                if (parentScale.x >= 1.1920929e-07f) {
                    parentWmat.m[0] *= 1.0f / parentScale.x;
                }
                parentScale.y = parentWmat.m[1].length();
                if (parentScale.y >= 1.1920929e-07f) {
                    parentWmat.m[1] *= 1.0f / parentScale.y;
                }
                parentScale.z = parentWmat.m[2].length();
                if (parentScale.z >= 1.1920929e-07f) {
                    parentWmat.m[2] *= 1.0f / parentScale.z;
                }
                scale *= parentScale;
                break;
            case rEffectList::RELATION_SCALE_TYPE_NONE:
                parentWmat.m[0] = parentWmat.m[0].normalize();
                parentWmat.m[1] = parentWmat.m[1].normalize();
                parentWmat.m[2] = parentWmat.m[2].normalize();
                break;
            }
            ofs *= scale;
            ofs.x *= symmetryCoef;
            lmat.m[3] = MtVector4(ofs, 1.0f);
            wmat.setMulMatrix(lmat, parentWmat);
            if (relationType == 2) {
                wmat.m[0] = lmat.m[0];
                wmat.m[1] = lmat.m[1];
                wmat.m[2] = lmat.m[2];
            } else {
                wmat.m[0] = wmat.m[0].normalize();
                wmat.m[1] = wmat.m[1].normalize();
                wmat.m[2] = wmat.m[2].normalize();
            }
        }
    }
    pJoint->setSubWorldMatrix(wmat);
    if (pJoint->isBillboard()) {
        applyBillboardMatrix(pJoint);
    }
}

void uEffect::applyBillboardMatrix(cEffectJoint* pJoint) {
    uCamera* pCamera = nullptr;
    for (u32 ctr = 0; ctr < 8; ctr++) {
        if (mDrawView & (1 << ctr)) {
            pCamera = sCamera::getInstance()->getCamera(static_cast<sCamera::VIEWPORT_NO>(ctr));
            if (pCamera) {
                break;
            }
        }
    }
    if (!pCamera) {
        return;
    }
    if (pJoint->mBillboardLookAt) {
        MtMatrix wmat = pJoint->getWorldMatrix();
        MtVector3 camPos = pCamera->getWorldPosFast();
        MtVector3 camUp = pCamera->mCameraUp;
        ::nEffect::calcLookAtWorldMat(&wmat, camPos, camUp);
        pJoint->setWorldMatrix(wmat);
        if (pJoint->getSubWmatFlag()) {
            wmat = pJoint->getSubWorldMatrix();
            ::nEffect::calcLookAtWorldMat(&wmat, camPos, camUp);
        }
        pJoint->setSubWorldMatrix(wmat);
    } else {
        MtMatrix viewInvMat = pCamera->getViewMat().inverse();
        MtMatrix wmat = pJoint->getWorldMatrix();
        MtVector4 pos = wmat.m[3];
        wmat *= viewInvMat;
        wmat.m[3] = pos;
        pJoint->setWorldMatrix(wmat);
        if (pJoint->getSubWmatFlag()) {
            wmat = pJoint->getSubWorldMatrix();
            pos = wmat.m[3];
            wmat *= viewInvMat;
            wmat.m[3] = pos;
        }
        pJoint->setSubWorldMatrix(wmat);
    }
}

const MtMatrix& uEffect::getGeneratorParentWorldMatrix(s32 ParentNo, bool ParentSymmetry) const {
    if (mpParent == nullptr || ParentNo < 0) {
        return mWmatBase;
    }
    if (isParentModel() && (mStatus & STATUS_PARENT_SYMMETRY) != 0 && ParentSymmetry) {
        uModel* pModel = static_cast<uModel*>(mpParent);
        uModel::Joint* pJoint = pModel->getJointFromNo(static_cast<u8>(ParentNo));
        if (pJoint != nullptr && pJoint->getSymmetryIndex() != 255) {
            return pModel->getJointFromIndex(pJoint->getSymmetryIndex())->getWorldMat();
        }
    }
    return mpParent->getWorldMatrix(ParentNo);
}

const MtMatrix& uEffect::getGeneratorSubParentWorldMatrix(s32 ParentNo, bool ParentSymmetry) const {
    if (mpParent == nullptr || ParentNo < 0) {
        return mWmatBase;
    }
    if (isParentModel() && (mStatus & STATUS_PARENT_SYMMETRY) != 0 && ParentSymmetry) {
        uModel* pModel = static_cast<uModel*>(mpParent);
        uModel::Joint* pJoint = pModel->getJointFromNo(static_cast<u8>(ParentNo));
        if (pJoint != nullptr && pJoint->getSymmetryIndex() != 255) {
            return pModel->getJointFromIndex(pJoint->getSymmetryIndex())->getWorldMat();
        }
    }
    return mpParent->getWorldMatrix(ParentNo);
}

void uEffect::setupGenerator(cParticleGenerator* pGenerator) {
}

void uEffect::setupNode(cParticleNode* pNode) {
}

void uEffect::applyGeneratorWorldMatrix(cParticleGenerator* pGenerator) {
}

void uEffect::applyNodeWorldMatrix(cParticleNode* pNode) {
}

u32 uEffect::updateParticlePosForce(u32 ForceType, f32 ForceRate, const MtVector3& ForceVec, MtVector3& Pos) {
    if (ForceType == 1) {
        const f32 t0 = ForceVec.y;
        const f32 t1 = ForceVec.z;
        Pos.x = Pos.x + (ForceVec.x * ForceRate);
        Pos.y = Pos.y + (t0 * ForceRate);
        Pos.z = Pos.z + (t1 * ForceRate);
        Pos.pad_ = 0.0f;
        return 0;
    } else {
        return 0;
    }
}

u32 uEffect::checkCollisionLine(sCollision::TriangleInfo* pTriangleInfo, u32* pPtclFlag, const MtLineSegment& LineSegment, rEffectList::EFL_PARAM_COLL* pCollParam) {
    if (LineSegment.isDegeneracy(FLT_EPSILON)) {
        return 0;
    }
    return sCollision::getInstance()->findIntersection(LineSegment, false, pTriangleInfo, sEffect::getInstance()->getCollisionParam());
}

u32 uEffect::checkCollsionSphere(sCollision::TriangleInfo* pTriangleInfo, u32* pPtclFlag, MtVector3& Pos, const MtVector3& OldPos, f32 Radius, rEffectList::EFL_PARAM_COLL* pCollParam) {
    return sCollision::getInstance()->castConvex(Pos, OldPos, MtSphere(MtVector3::Zero, Radius), pTriangleInfo, sEffect::getInstance()->getCollisionParam());
}

u32 uEffect::setCollBounceReaction(rEffectList::EFL_PARAM_COLL* pCollParam, sCollision::TriangleInfo* pInfo, u32 Attribute) {
    return 0;
}

u32 uEffect::setCollFinishReaction(rEffectList::EFL_PARAM_COLL* pCollParam, sCollision::TriangleInfo* pInfo, u32 Attribute) {
    return 0;
}

u32 uEffect::getCollBounceMaterialFlag(sCollision::TriangleInfo* pTriangleInfo) const {
    return mMaterialFlag;
}

u32 uEffect::getCollFinishMaterialFlag(sCollision::TriangleInfo* pTriangleInfo) const {
    return mMaterialFlag;
}

void uEffect::requestSoundSe(cParticleManager* pManager) {
    rSoundRequest* pSoundRequest = pManager->getSoundRequest();
    if (pSoundRequest != nullptr) {
        if ((pManager->mSeOptionFlag & rEffectList::SE_OPTION_FLAG_FOLLOW_OFF) != 0) {
            MtVector3 t1;
            sSound::getInstance()->requestSe(
                pSoundRequest,
                pManager->mSeReqNo,
                reinterpret_cast<uintptr>(pManager),
                (t1.x = pManager->mpJoint->mWmat.m[3].x,
                 t1.y = pManager->mpJoint->mWmat.m[3].y,
                 t1.z = pManager->mpJoint->mWmat.m[3].z,
                 t1.pad_ = pManager->mpJoint->mWmat.m[3].w,
                 t1),
                nullptr,
                nullptr);
        } else {
            sSound::getInstance()->requestSe(
                pSoundRequest,
                pManager->mSeReqNo,
                reinterpret_cast<uintptr>(pManager),
                this,
                pManager->getJointNo(),
                nullptr,
                nullptr);
        }
    }
}

void uEffect::stopSoundSe(cParticleManager* pManager) {
    rSoundRequest* pSoundRequest = pManager->getSoundRequest();
    if (pSoundRequest != nullptr) {
        if ((mStatus & 0x400000u) != 0) {
            sSound::getInstance()->stopSe(pSoundRequest, pManager->mSeReqNo,
                                         reinterpret_cast<uintptr>(pManager), false);
        } else if ((pManager->mSeOptionFlag & rEffectList::SE_OPTION_FLAG_SYNCHRO_KEY_OFF) != 0 ||
                   sSound::getInstance()->getSeIsLoop(pSoundRequest, pManager->mSeReqNo)) {
            sSound::getInstance()->keyOffSe(pSoundRequest, pManager->mSeReqNo,
                                           reinterpret_cast<uintptr>(pManager), false);
        }
    }
}

const MtDTI& uEffect::getDTI() const {
    return uEffect::DTI;
}

u32 uEffect::getSynchroFilterDrawView() const {
    return mDrawView;
}

u32 uEffect::getSynchroLightDrawView() const {
    return mDrawView;
}

u32 uEffect::getParticleCustomPosSize(rEffectList::EFL_PARTICLE_CUSTOM* pCustomParam) const {
    return 0;
}

u32 uEffect::getParticleCustomDrawBuffSize(rEffectList::EFL_PARTICLE_CUSTOM* pCustomParam) const {
    return 0;
}

bool uEffect::moveParticleCustom(cParticleGenerator* pGenerator, cParticle* pParticle) {
    return false;
}

bool uEffect::moveParticleMoveCustom(cParticleGenerator* pGenerator, cParticle* pParticle, cParticleMoveCustom* pParticleMove, bool ConstUpdateMode) {
    return true;
}

uEffect* uEffect::openEffect() {
    return new (16u) uEffect;
}

bool uEffect::isEffectSt() {
    return false;
}

inline void uEffect::applyUnitParam() {
    setJointUpdateFlag(true);
    mSerialEffectType = 0;
    if (mpEffectList != nullptr) {
        rEffectList::EFL_UNIT* pUnitParam = mpEffectList->getUnitParam();
        if (pUnitParam != nullptr) {
            if ((pUnitParam->UnitOptionFlag & 8) != 0) {
                setJointFixMode(true);
            }
            rEffectList::EFL_PARAM_SUB_EFFECT* pSerialEffectParam = pUnitParam->getSerialEffectParam();
            if (pSerialEffectParam != nullptr && mpEffectList->getSerialEffect() != nullptr) {
                mSerialEffectType = pSerialEffectParam->SerialEffectType;
                mSerialEffectWaitTimer = pSerialEffectParam->SerialEffectWaitFrame;
            }
        }
    }
}

inline bool uEffect::checkJointContinue(u32 JointNo) {
    for (cParticleManager* pManager = mpManager; pManager != nullptr; pManager = pManager->getNext()) {
        if ((pManager->getStatus() & cParticleManager::MAN_STATUS_ACTIVE) != 0 && pManager->getJointNo() == JointNo) {
            return true;
        }
    }
    return false;
}

inline cEffectUnitGenerator* uEffect::getEffectUnitGenerator() {
    // unproven
    return isUnitGenerator() ? static_cast<cEffectUnitGenerator*>(mpManager) : nullptr;
}

inline void uEffect::initJointParam(cEffectJoint* pJoint) {
    pJoint->initRandCtr();
    pJoint->initParam();
    updateJointWorldMatrix(pJoint);
    pJoint->setPrevWorldPos(pJoint->getWorldPos());
    pJoint->setUpdateConstWorldOfs(MtVector3::Zero);
    pJoint->mRandCtr = pJoint->mStartRandCtr;
}

inline bool uEffect::initParticleManager() {
    mDrawBuffSize = 0;
    for (cParticleManager* pManager = mpManager; pManager != nullptr; pManager = pManager->getNext()) {
        initParticleManagerParam(pManager);
        if (!pManager->allocMemory()) {
            mStatus |= STATUS_MALLOC_ERROR;
            return false;
        }
        addGeneratorBuffSize(pManager->getAllocBuffSize());
        mDrawMode |= pManager->getDrawMode();
    }
    return true;
}

inline void uEffect::initParticleManagerParam(cParticleManager* pManager) {
    // unproven
    pManager->initRandCtr();
    pManager->initParam();
    pManager->resetParam();
}

inline void uEffect::updateConstUpdateFlag() {
    if (mJointNum == 0) {
        return;
    }
    if ((mStatus & STATUS_CONST_UPDATE) != 0) {
        for (u32 ctr = 0; ctr < mJointNum; ++ctr) {
            mJoint[ctr].setConstUpdateFlag(1);
        }
    } else {
        for (u32 ctr = 0; ctr < mJointNum; ++ctr) {
            cEffectJoint* pJoint = &mJoint[ctr];
            if (pJoint->isConst() || (pJoint->getJointParam()->MoveConstUpdateFlag != 0 && (mpParent != nullptr || mpParentGenerator != nullptr))) {
                pJoint->setConstUpdateFlag(1);
            } else {
                pJoint->setConstUpdateFlag(0);
            }
        }
    }
}

