// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uShlSpeed.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "../../XFramework/cUnit.h"
#include "cpObjCollision.h"
#include "cpShlShotCtrl.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nShlBase.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sCollision.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sShlManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sWorkRate.h"
#include "uDDOModel.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cShlParamSpeed::getDTI() const {
    return cShlParamSpeed::DTI;
}

inline void cShlParamSpeed::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamSpeed::DTI)->memFree(p_addr);
}

MtDTI& cShlParamSpeed::getShlDTI() const {
    return uShlSpeed::DTI;
}

void cShlParamSpeed::createProperty(MtPropertyList& s) {
    this->cShlParamBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "spd", &spd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "spdMax", &spdMax, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "spdAccel", &spdAccel, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "spdAccelDist", &spdAccelDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "gravity", &gravity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "gravityMax", &gravityMax, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "gravityAccel", &gravityAccel, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "gravityDist", &gravityDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "dieDist", &dieDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "dieFlag", &dieFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isTurnMoveVec", &isTurnMoveVec, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hitSlowRate", &hitSlowRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hitSlowFrame", &hitSlowFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hitAdjustPosRate", &hitAdjustPosRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hitAdjustCount", &hitAdjustCount, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isFuwaMove", &isFuwaMove, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "fuwaPeriod", &fuwaPeriod, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "fuwaScale", &fuwaScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "fuwaRandom", &fuwaRandom, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isAutoLockon", &isAutoLockon, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "lockonDist", &lockonDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "lockonDeg", &lockonDeg, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "lockonOption", &lockonOption, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hitShlNo", &hitShlNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "floorHitShlNo", &floorHitShlNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shlOptionSpeed", &shlOptionSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "dirAdjustDist", &dirAdjustDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isEnchantShotSE", &isEnchantShotSE, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "useGravityMin", &useGravityMin, 0u, 0u);
}

void cShlParamSpeed::createPropertyEffect(MtPropertyList& s) {
    this->cShlParamBase::createPropertyEffect(s);
    s << MtProperty(static_cast<MtObject*>(this), "epvNoScrHit", &epvNoScrHit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "scrHitEfType", reinterpret_cast<s32*>(&scrHitEfType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "epvNoHitSlow", &epvNoHitSlow, 0u, 0u);
}

void cShlParamSpeed::createPropertySE(MtPropertyList& s) {
    this->cShlParamBase::createPropertySE(s);
    s << MtProperty(static_cast<MtObject*>(this), "seHitScrResType", reinterpret_cast<s32*>(&seHitScrResType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seNoScrHit", &seNoScrHit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seNoHitSlow", &seNoHitSlow, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seNoHitSlowStop", &seNoHitSlowStop, 0u, 0u);
}

void cShlParamSpeed::copy(const cShlParamBase* pParamBase) {
    const cShlParamSpeed* pParam = static_cast<const cShlParamSpeed*>(pParamBase);
    cShlParamBase::copy(pParamBase);
    spd = pParam->spd;
    spdMax = pParam->spdMax;
    spdAccel = pParam->spdAccel;
    spdAccelDist = pParam->spdAccelDist;
    gravity = pParam->gravity;
    gravityMax = pParam->gravityMax;
    gravityAccel = pParam->gravityAccel;
    gravityDist = pParam->gravityDist;
    dieDist = pParam->dieDist;
    dieFlag = pParam->dieFlag;
    isTurnMoveVec = pParam->isTurnMoveVec;
    hitSlowRate = pParam->hitSlowRate;
    hitSlowFrame = pParam->hitSlowFrame;
    hitAdjustPosRate = pParam->hitAdjustPosRate;
    hitAdjustCount = pParam->hitAdjustCount;
    isFuwaMove = pParam->isFuwaMove;
    fuwaPeriod = pParam->fuwaPeriod;
    fuwaScale = pParam->fuwaScale;
    fuwaRandom = pParam->fuwaRandom;
    isAutoLockon = pParam->isAutoLockon;
    lockonDist = pParam->lockonDist;
    lockonDeg = pParam->lockonDeg;
    lockonOption = pParam->lockonOption;
    dirAdjustDist = pParam->dirAdjustDist;
    hitShlNo = pParam->hitShlNo;
    floorHitShlNo = pParam->floorHitShlNo;
    isEnchantShotSE = pParam->isEnchantShotSE;
    shlOptionSpeed = pParam->shlOptionSpeed;
    epvNoScrHit = pParam->epvNoScrHit;
    scrHitEfType = pParam->scrHitEfType;
    epvNoHitSlow = pParam->epvNoHitSlow;
    seHitScrResType = pParam->seHitScrResType;
    seNoScrHit = pParam->seNoScrHit;
    seNoHitSlow = pParam->seNoHitSlow;
    seNoHitSlowStop = pParam->seNoHitSlowStop;
    useGravityMin = pParam->useGravityMin;
    if (isTurnMoveVec) {
        shlOptionSpeed |= 8u;
    }
    if (isEnchantShotSE) {
        shlOptionSpeed |= 0x10u;
    }
}

MtObject* cShlParamSpeed::MyDTI::newInstance() const {
    return new (16u) cShlParamSpeed;
}

const MtDTI& uShlSpeed::getDTI() const {
    return uShlSpeed::DTI;
}

uShlSpeed::uShlSpeed() : mSpeedZ(0.0f), mSpeedAccel(0.0f), mSpeedMax(0.0f), mGravity(0.0f), mDistance(0.0f), mDieDistRate(1.0f), mHitSlowFrame(-1.0f), mExtendSpeedMax(0.0f), mSpeedDeltaTime(1.0f), mpHitSlowEfcHandle(nullptr), mHitSlowEfctWait(0.0f) {
    mFuwaMove.mPos.x = 0.0f;
    mFuwaMove.mPos.y = 0.0f;
    mFuwaMove.mPos.z = 0.0f;
    mFuwaMove.mDisplace.x = 0.0f;
    mFuwaMove.mDisplace.y = 0.0f;
    mFuwaMove.mDisplace.z = 0.0f;
    mFuwaMove.mTimer.x = 0.0f;
    mFuwaMove.mTimer.y = 0.0f;
    mFuwaMove.mTimer.z = 0.0f;
    mFuwaMove.mPeriod.x = 0.0f;
    mFuwaMove.mPeriod.y = 0.0f;
    mFuwaMove.mPeriod.z = 0.0f;
    mFuwaMove.mScale.x = 0.0f;
    mFuwaMove.mScale.y = 0.0f;
    mFuwaMove.mScale.z = 0.0f;
    mFuwaMove.mInitPeriod.x = 0.0f;
    mFuwaMove.mInitPeriod.y = 0.0f;
    mFuwaMove.mInitPeriod.z = 0.0f;
    mFuwaMove.mInitScale.x = 0.0f;
    mFuwaMove.mInitScale.y = 0.0f;
    mFuwaMove.mInitScale.z = 0.0f;
    mFuwaMove.mInitRandom.x = 0.0f;
    mFuwaMove.mInitRandom.y = 0.0f;
    mFuwaMove.mInitRandom.z = 0.0f;
    mHitAdjustCount = 0;
    mIsThroughWater = true;
    mIsEndThroughEffect = false;
}

uShlSpeed::~uShlSpeed() {
    DDON_STUB("uShlSpeed::~uShlSpeed")
    /* stub */
}

__attribute__((weak)) void uShlSpeed::setup() {
    DDON_STUB("uShlSpeed::setup")
    /* stub */
}

void uShlSpeed::initSub() {
    if (getLockOnTarget() != nullptr && getShlParam()->dirAdjustDist > 0.0f) {
        MtVector3 targetVec = getLockOnTarget()->mPos - mPos;
        const f32 dist = targetVec.lengthSq();
        const f32 adjDist = getShlParam()->dirAdjustDist * getShlParam()->dirAdjustDist;
        if (dist < adjDist) {
            targetVec = targetVec.normalize();
            if (targetVec.innerProduct(mShlMoveDir) > 0.0f) {
                const f32 rate = dist / adjDist;
                targetVec = MtVector3::lerp(mShlMoveDir, targetVec, rate);
                if (targetVec.lengthSq() > 1.1920929e-07f) {
                    mShlMoveDir = targetVec.normalize();
                }
            }
        }
    }
}

__attribute__((weak)) void uShlSpeed::updateSub() {
    DDON_STUB("uShlSpeed::updateSub")
    /* stub */
}

void uShlSpeed::kill() {
    this->uShlBase::kill();
}

void uShlSpeed::updateEfcHandle() {
    this->uShlBase::updateEfcHandle();
}

void uShlSpeed::callbackAttack(cHitInfo* pHitInfo) {
    uShlBase::callbackAttack(pHitInfo);
    if ((getShlParam()->shlOptionSpeed & 0x801) == 0x801) {
        mPos = mHitPos;
        if (getShlParam()->hitShlNo >= 0) {
            createNextShl(getShlParam()->hitShlNo, 0, false);
        }
    }
}

__attribute__((weak)) bool uShlSpeed::isDie() {
    DDON_STUB("uShlSpeed::isDie")
    return {};
}

void uShlSpeed::movePos() {
    const f32 spd = mSpeedZ * mSpeedDeltaTime;
    movePosSub(spd);
    MtVector3 vec;
    vec = mShlMoveDir;
    const f32 len = vec.length();
    if (len > 1.1920929e-07f && spd > 1.1920929e-07f) {
        vec.setLength(spd);
    } else {
        vec = MtVector3::Zero;
        mDistance += sWorkRate::getInstance()->getGameDeltaTime();
    }
    if (!((getShlParam()->shlOptionSpeed & 0x40) && isEffectiveLockOn())) {
        bool isSkip = false;
        if (getShlParam()->shlOptionSpeed & 0x200) {
            if (mHitSlowFrame > 0.0f) {
                isSkip = true;
            }
        }
        if (mDistance < getShlParam()->gravityDist) {
            isSkip = true;
        }
        if (!isSkip) {
            const f32 gravity = mGravity * mSpeedDeltaTime;
            vec.y += gravity;
            mGravity += getShlParam()->gravityAccel * sWorkRate::getInstance()->calc(2);
            if (getShlParam()->useGravityMin) {
                if (mGravity > getShlParam()->gravityMax) {
                    mGravity = getShlParam()->gravityMax;
                }
            } else {
                if (mGravity < getShlParam()->gravityMax) {
                    mGravity = getShlParam()->gravityMax;
                }
            }
        }
    }
    mPos += vec;
    mDistance = (mPos - mInitPos).length();
    if (getShlParam()->isFuwaMove) {
        mFuwaMove.update(getShlSpeedDeltaTime());
        mPos += mFuwaMove.mDisplace;
    }
    if (mDistance >= getShlParam()->spdAccelDist) {
        mSpeedZ = calcSpeed(mSpeedZ, mSpeedAccel, mSpeedMax, sWorkRate::getInstance()->calc(2));
    }
    if (mHitSlowFrame > 0.0f) {
        mSpeedZ *= getShlParam()->hitSlowRate * getShlSpeedDeltaTime();
        mHitSlowFrame -= getShlSpeedDeltaTime();
    }
    moveSpeedSub();
}

u32 uShlSpeed::getCollisionIndex() const {
    f32 extendTime0 = 0.0f;
    f32 extendTime1 = 0.0f;
    if (getShlParam()->criticalBit & 1) {
        extendTime0 = mExtendCriDist;
    }
    if (getShlParam()->criticalBit & 2) {
        extendTime1 = mExtendCriDist;
    }
    if (mDistance < getShlParam()->colTimer_0 + extendTime0) {
        return 0;
    }
    if (mDistance < getShlParam()->colTimer_1 + extendTime1) {
        return 1;
    }
    return 2;
}

void uShlSpeed::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uShlBase::applyWorldOffset(offset, absolute_offset);
    mFuwaMove.mPos.x = offset.x + mFuwaMove.mPos.x;
    mFuwaMove.mPos.y = offset.y + mFuwaMove.mPos.y;
    mFuwaMove.mPos.z = offset.z + mFuwaMove.mPos.z;
}

__attribute__((weak)) void uShlSpeed::checkScr() {
    DDON_STUB("uShlSpeed::checkScr")
    /* stub */
}

f32 uShlSpeed::getShlSpeedDeltaTime() {
    return mSpeedDeltaTime;
}

__attribute__((weak)) uShlBase* uShlSpeed::createNextShlWithNormal(u32 index, u32 shotSts, bool isNow, const MtVector3& normal) {
    DDON_STUB("uShlSpeed::createNextShlWithNormal")
    return nullptr;
}

void uShlSpeed::setScrHitEfct(const MtVector3& pos, f32 scale) {
    if (mprEpv != nullptr && getShlParam()->epvNoScrHit >= 0) {
        if ((mHitResultFlag & HIT_RESULT_WATER) != 0) {
            return;
        }
        sEffectExt::EfcParam param;
        param.setPos(pos);
        param.setScale(scale);
        switch (getShlParam()->scrHitEfType) {
            case cShlParamBase::HIT_MARK_TYPE_INV_MOVE:
                param.setDir(MtVector3::AxisY, 6u);
                break;
            case cShlParamBase::HIT_MARK_TYPE_AXIS_Y:
                param.setDir(MtVector3::AxisY, 6u);
                break;
            case cShlParamBase::HIT_MARK_TYPE_HIT_NORMAL:
                param.setDir(mHitNormal, 6u);
                break;
            case cShlParamBase::HIT_MARK_TYPE_LAND_NORMAL_MOVE: {
                MtMatrix mat;
                if (nDDOMath::calcRotateVectorYZ(mat, mHitNormal, mShlMoveDir, MtVector3::AxisZ, MtVector3::Zero)) {
                    MtVector3 vec = mat.eulerAngleZXY();
                    vec.x *= 57.2957763671875f;
                    vec.y *= 57.2957763671875f;
                    vec.z *= 57.2957763671875f;
                    param.setAngle(vec);
                }
                break;
            }
        }
        param.setMaterialFlag(mMaterialFlag);
        setEffect(getShlParam()->epvNoScrHit, param);
    }
}

bool uShlSpeed::callbackRegistInterPolateGeom(MtVector3& oldPos, const MtVector3& currentPos, f32 radius, const cHitGeom* pGeom) {
    if (mCreateSeqNo == getShlParamBase()->seq_0) {
        return false;
    } else {
        oldPos.x = mInterPos.x;
        oldPos.y = mInterPos.y;
        oldPos.z = mInterPos.z;
        oldPos.pad_ = 0.0f;
        return true;
    }
}

MtObject* uShlSpeed::MyDTI::newInstance() const {
    return new (16u) uShlSpeed;
}

inline uShlSpeed::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlSpeed::MyDTI uShlSpeed::DTI("uShlSpeed", &::uShlBase::DTI, 11152ul, 0u, 0u);

inline cShlParamSpeed::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamSpeed::MyDTI cShlParamSpeed::DTI("cShlParamSpeed", &::cShlParamBase::DTI, 496ul, 0u, 0u);

