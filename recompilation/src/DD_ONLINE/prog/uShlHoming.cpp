// Reconstructed from the game's DWARF debug information.
#include <new>
#include <algorithm>
#include <system_error>
#include <ymath.h>
#include "uShlHoming.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpLockOn.h"
#include "cpObjCollision.h"
#include "cpShlShotCtrl.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "sLockOnManager.h"
#include "uDDOModel.h"
#include "uShlBase.h"
#include "uShlSpeed.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
u32 convTargetCategory(u32 myCategory);

inline void cShlParamHoming::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamHoming::DTI)->memFree(p_addr);
}

inline void cShlParamJob08CS12Npc::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamJob08CS12Npc::DTI)->memFree(p_addr);
}

MtObject* uShlHoming::MyDTI::newInstance() const {
    return new (16u) uShlHoming;
}

MtObject* cShlParamHoming::MyDTI::newInstance() const {
    return new (16u) cShlParamHoming;
}

uShlHoming::uShlHoming() {
    mHomingPos.z = 0.0f;
    mHomingPos.pad_ = 0.0f;
    mHomingPos.x = 0.0f;
    mHomingPos.y = 0.0f;
    mHomingEndFlag = 0;
    mHomingEndFrame = 0.0f;
    mHomingRadAdd = 0.0f;
    mHomingFrame = 0.0f;
    mHmgPhase = HP_BGN;
    mHomingRad = 0.0f;
    mHMHmgPhase = HP_NOW;
    mHomingMoveVec.z = 1.0f;
    mHomingMoveVec.y = 1.0f;
    mHomingMoveVec.x = 1.0f;
    mHomingRadSE = 0.0f;
    mExHomingRadAdd = 0.0f;
    mHomingMoveVec.pad_ = 0.0f;
    mHMSpeed = 0.0f;
}

uShlHoming::~uShlHoming() {
}

void uShlHoming::setup() {
    uShlSpeed::setup();
    if (getShlParam()->hmgRadFrame > 0.0f) {
        f32 frame = std::max(getShlParam()->hmgRadFrame, 1.0f);
        mHomingRadAdd = getShlParam()->hmgRad / frame;
    } else {
        mHomingRadAdd = getShlParam()->hmgRad;
    }
    if (!isEffectiveLockOnHoming()) {
        mTargetPos = mShlMoveDir;
        mTargetPos.setLength(1000000.0f);
        mTargetPos += mPos;
    }
    mHMSpeed = getShlParam()->hmInitSpd;
}

void uShlHoming::movePosSub(f32 speed) {
    homingPosMove(speed);
    if (mHmgPhase == HP_NOW) {
        if (mHomingEndFlag == 0) {
            mHomingRad = std::min(getShlParam()->hmgRad, mHomingRad + mHomingRadAdd * getShlSpeedDeltaTime());
        } else {
            mHomingRad = getShlParam()->hmgEndWaitHmgRad;
        }
        mHomingRad += mExHomingRadAdd;
    } else if (mHmgPhase == HP_END) {
        mHomingRad = getShlParam()->hmgEndHmgRad;
        mHomingRad += mExHomingRadAdd;
        if (!isEffectiveLockOnHoming()) {
            mHomingRad = 0.0f;
        }
    }
    if (mHomingRad > 0.0f) {
        f32 rad = homingPos(mShlMoveDir, mHomingPos, mHomingRad * getShlSpeedDeltaTime());
        mHomingRadSE += rad * 57.2957764f;
        if (mHomingRadSE >= getShlParam()->homingSeDeg) {
            mHomingRadSE -= getShlParam()->homingSeDeg;
            requestSE(getShlParam()->seNoHoming, this);
        }
    }
    if (!isEffectiveLockOnHoming()) {
        mHomingRadSE += fabsf(getShlParam()->gravityAccel);
        if (mHomingRadSE >= getShlParam()->homingSeDeg) {
            requestSE(getShlParam()->seNoHoming, this);
        }
    }
    switch (mHmgPhase) {
    case HP_BGN:
        if (getDistance() > getShlParam()->hmgBgnDist) {
            mHmgPhase = HP_NOW;
        }
        break;
    case HP_NOW:
        mHomingFrame += getShlSpeedDeltaTime();
        if (getShlParam()->hmgType == cShlParamHoming::HT_HOMING_MOVE || getShlParam()->hmgType == cShlParamHoming::HT_HOMING_MOVE_ROT) {
            if (mHMHmgPhase != HP_END) {
                break;
            }
        }
        if (mHomingEndFlag == 0) {
            MtVector3 homingVec = mHomingPos - mPos;
            f32 homingDist = homingVec.length();
            homingVec = homingVec.normalize();
            if (getShlParam()->hmgEndTargetDist > homingDist) {
                mHomingEndFlag = 1;
                if (getShlParam()->hmgEndWaitSpdMax > 0.0f) {
                    setSpeedMax(getShlParam()->hmgEndWaitSpdMax);
                }
            }
            f32 ang = nDDOMath::calcAngle(homingVec, mShlMoveDir);
            if (fabsf(ang) > getShlParam()->hmgEndRad || (getShlParam()->hmgEndFrame > 0.0f && mHomingFrame >= getShlParam()->hmgEndFrame) || !isEffectiveLockOnHoming()) {
                mHomingEndFlag = 1;
                if (getShlParam()->hmgEndWaitSpdMax > 0.0f) {
                    setSpeedMax(getShlParam()->hmgEndWaitSpdMax);
                }
            }
        }
        if (mHomingEndFlag == 1) {
            if (mHomingEndFrame >= getShlParam()->hmgEndWaitEndFrame || !isEffectiveLockOnHoming()) {
                mHmgPhase = HP_END;
                if (getShlParam()->hmgEndSpdMax > 0.0f) {
                    setSpeedMax(getShlParam()->hmgEndSpdMax);
                }
            } else {
                mHomingEndFrame += getShlSpeedDeltaTime();
            }
        }
        break;
    default:
        break;
    }
}

void uShlHoming::homingPosMove(f32 spd) {
    switch (getShlParam()->hmgType) {
        case cShlParamHoming::HT_SAME_TARGET:
            mHomingPos = getTargetPos();
            break;
        case cShlParamHoming::HT_HOMING_MOVE:
        case cShlParamHoming::HT_HOMING_MOVE_ROT:
            if (mHMHmgPhase == HP_NOW) {
                MtVector3 hmgTargetVec = getTargetPos() - mHomingPos;
                f32 dist = hmgTargetVec.length();
                hmgTargetVec = hmgTargetVec.normalize();
                homingDir(mHomingMoveVec, hmgTargetVec, getShlParam()->hmHmgRad * getShlSpeedDeltaTime());
                MtVector3 vec = mHomingMoveVec;
                if (vec.lengthSq() > 1.1920929e-07f) {
                    vec.setLength(mHMSpeed);
                }
                mHMSpeed += getShlParam()->hmAccel * getShlSpeedDeltaTime();
                mHomingPos += vec * getShlSpeedDeltaTime();
                if (getShlParam()->hmgType == cShlParamHoming::HT_HOMING_MOVE_ROT) {
                    MtVector3 targetVec = getTargetPos() - mPos;
                    MtMatrix mat;
                    nDDOMath::calcRotateVectorZY(mat, targetVec, MtVector3::AxisY, MtVector3::AxisX, mPos);
                    mHomingPos = mHomingPos.transform(mat.inverseFast());
                    MtMatrix mRot;
                    f32 rot = getShlParam()->hmRotate;
                    if (getShlParam()->hmIsRotateRndFlip) {
                        if (MtRandom::instance.randomU32() & 1) {
                            rot = -rot;
                        }
                    }
                    mRot.setRotateZ(rot * 0.0174532942f);
                    mHomingPos = mHomingPos.transform(mRot);
                    mHomingPos = mHomingPos.transform(mat);
                }
                bool isEnd = false;
                if (getShlParam()->hmEndTargetDist > dist) {
                    isEnd = true;
                } else {
                    f32 ang = nDDOMath::calcAngle(hmgTargetVec, mHomingMoveVec);
                    if (fabsf(ang) > getShlParam()->hmEndRad) {
                        isEnd = true;
                    }
                }
                if (isEnd) {
                    mHMHmgPhase = HP_END;
                    mHomingPos = getTargetPos();
                }
            } else {
                mHomingPos = getTargetPos();
            }
            break;
        default:
            break;
        }
}

void uShlHoming::moveSpeedSub() {
}

void uShlHoming::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uShlSpeed::applyWorldOffset(offset, absolute_offset);
    mHomingPos.x = offset.x + mHomingPos.x;
    mHomingPos.y = offset.y + mHomingPos.y;
    mHomingPos.z = offset.z + mHomingPos.z;
}

void uShlHoming::kill() {
    this->uShlSpeed::kill();
}

void cShlParamHoming::createProperty(MtPropertyList& s) {
    this->cShlParamSpeed::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "isSpecifyTargetPos", &isSpecifyTargetPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hmgRad", &hmgRad, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hmgRadFrame", &hmgRadFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hmgBgnDist", &hmgBgnDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hmgEndTargetDist", &hmgEndTargetDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hmgEndRad", &hmgEndRad, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hmgEndFrame", &hmgEndFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hmgEndWaitHmgRad", &hmgEndWaitHmgRad, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hmgEndWaitSpdMax", &hmgEndWaitSpdMax, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hmgEndWaitEndFrame", &hmgEndWaitEndFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hmgEndHmgRad", &hmgEndHmgRad, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hmgEndSpdMax", &hmgEndSpdMax, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hmgType", reinterpret_cast<s32*>(&hmgType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hmInitSpd", &hmInitSpd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hmAccel", &hmAccel, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hmMaxSpped", &hmMaxSpped, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hmHmgRad", &hmHmgRad, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hmEndTargetDist", &hmEndTargetDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hmEndRad", &hmEndRad, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hmRotate", &hmRotate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hmIsRotateRndFlip", &hmIsRotateRndFlip, 0u, 0u);
}

void cShlParamHoming::createPropertySE(MtPropertyList& s) {
    this->cShlParamSpeed::createPropertySE(s);
    s << MtProperty(static_cast<MtObject*>(this), "seNoHoming", &seNoHoming, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "homingSeDeg", &homingSeDeg, 0u, 0u);
}

MtObject* uShlJob08CS12Npc::MyDTI::newInstance() const {
    return new (16u) uShlJob08CS12Npc;
}

MtObject* cShlParamJob08CS12Npc::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cShlParamJob08CS12Npc::DTI)->memAlloc(sizeof(cShlParamJob08CS12Npc), 16u, cShlParamJob08CS12Npc::DTI.getID())) cShlParamJob08CS12Npc;
}

void uShlJob08CS12Npc::updateSub() {
    this->uShlSpeed::updateSub();
    if (mpOwner == nullptr) {
        return;
    }
    if (!mpOwner->mIsHuman) {
        return;
    }
    if (mpOwner->getActMgrPtr()->getActionNo() != 4107) {
        requestKill();
    }
}

void uShlJob08CS12Npc::callbackAttack(cHitInfo* pHitInfo) {
    uShlSpeed::callbackAttack(pHitInfo);
    if (pHitInfo->mpDfdModel != nullptr && pHitInfo->mpDfdModel->mIsShlBase) {
        return;
    }
    if (mpOwner == nullptr || !mpOwner->isMaster()) {
        return;
    }
    cpShlShotCtrl::cShlShotReqInfo info;
    info.copyParam(mShotReqInfo);
    info.mIsInherit = false;
    info.mShotGroup = getShlParamGroup();
    info.mShotIndex = getShlParam()->objHitShlNo;
    info.mPos = mPos;
    info.mDirection = getMatMainDir();
    info.setShotSts(cpShlShotCtrl::SHL_NET_FILTER_LOCKON);
    info.addShotSts(cpShlShotCtrl::SHL_NET_STS_NO_ACTION);
    cpLockOn::cLockOnTarget* pLock = sLockOnManager::getInstance()->searchLockOnTarget(
        this,
        cpLockOn::MODE_NEAREST,
        1000.0f,
        -1.0f,
        ::convTargetCategory(mpOwner->getGpCategory()),
        0.0f,
        pHitInfo->mpDfdModel);
    if (pLock != nullptr) {
        info.mTargetUId = pHitInfo->mpDfdModel->getUnitParam();
        info.mLockOnIndex = pLock->mObjectID;
    }
    mpOwner->getShlShotCtrlPtr()->requestShotShell(info, false);
    requestKill();
}

void cShlParamJob08CS12Npc::createProperty(MtPropertyList& s) {
    this->cShlParamHoming::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "objHitShlNo", &objHitShlNo, 0u, 0u);
}

const MtDTI& cShlParamHoming::getDTI() const {
    return cShlParamHoming::DTI;
}

MtDTI& cShlParamHoming::getShlDTI() const {
    return uShlHoming::DTI;
}

void cShlParamHoming::copy(const cShlParamBase* pParamBase) {
    this->cShlParamSpeed::copy(pParamBase);
    const cShlParamHoming* pParam = static_cast<const cShlParamHoming*>(pParamBase);
    isSpecifyTargetPos = pParam->isSpecifyTargetPos;
    hmgRad = pParam->hmgRad;
    hmgRadFrame = pParam->hmgRadFrame;
    hmgBgnDist = pParam->hmgBgnDist;
    hmgEndTargetDist = pParam->hmgEndTargetDist;
    hmgEndRad = pParam->hmgEndRad;
    hmgEndFrame = pParam->hmgEndFrame;
    hmgEndWaitHmgRad = pParam->hmgEndWaitHmgRad;
    hmgEndWaitSpdMax = pParam->hmgEndWaitSpdMax;
    hmgEndWaitEndFrame = pParam->hmgEndWaitEndFrame;
    hmgEndHmgRad = pParam->hmgEndHmgRad;
    hmgEndSpdMax = pParam->hmgEndSpdMax;
    hmgType = pParam->hmgType;
    hmInitSpd = pParam->hmInitSpd;
    hmAccel = pParam->hmAccel;
    hmMaxSpped = pParam->hmMaxSpped;
    hmHmgRad = pParam->hmHmgRad;
    hmEndTargetDist = pParam->hmEndTargetDist;
    hmEndRad = pParam->hmEndRad;
    hmRotate = pParam->hmRotate;
    hmIsRotateRndFlip = pParam->hmIsRotateRndFlip;
    seNoHoming = pParam->seNoHoming;
    homingSeDeg = pParam->homingSeDeg;
    if (0.0f >= hmgEndFrame) {
        hmgEndFrame = -1.0f;
    }
}

const MtDTI& uShlHoming::getDTI() const {
    return uShlHoming::DTI;
}

const MtDTI& uShlJob08CS12Npc::getDTI() const {
    return uShlJob08CS12Npc::DTI;
}

const MtDTI& cShlParamJob08CS12Npc::getDTI() const {
    return cShlParamJob08CS12Npc::DTI;
}

MtDTI& cShlParamJob08CS12Npc::getShlDTI() const {
    return uShlJob08CS12Npc::DTI;
}

void cShlParamJob08CS12Npc::copy(const cShlParamBase* pParamBase) {
    this->cShlParamSpeed::copy(pParamBase);
    const cShlParamJob08CS12Npc* pParam = static_cast<const cShlParamJob08CS12Npc*>(pParamBase);
    isSpecifyTargetPos = pParam->isSpecifyTargetPos;
    hmgRad = pParam->hmgRad;
    hmgRadFrame = pParam->hmgRadFrame;
    hmgBgnDist = pParam->hmgBgnDist;
    hmgEndTargetDist = pParam->hmgEndTargetDist;
    hmgEndRad = pParam->hmgEndRad;
    hmgEndFrame = pParam->hmgEndFrame;
    hmgEndWaitHmgRad = pParam->hmgEndWaitHmgRad;
    hmgEndWaitSpdMax = pParam->hmgEndWaitSpdMax;
    hmgEndWaitEndFrame = pParam->hmgEndWaitEndFrame;
    hmgEndHmgRad = pParam->hmgEndHmgRad;
    hmgEndSpdMax = pParam->hmgEndSpdMax;
    hmgType = pParam->hmgType;
    hmInitSpd = pParam->hmInitSpd;
    hmAccel = pParam->hmAccel;
    hmMaxSpped = pParam->hmMaxSpped;
    hmHmgRad = pParam->hmHmgRad;
    hmEndTargetDist = pParam->hmEndTargetDist;
    hmEndRad = pParam->hmEndRad;
    hmRotate = pParam->hmRotate;
    hmIsRotateRndFlip = pParam->hmIsRotateRndFlip;
    seNoHoming = pParam->seNoHoming;
    homingSeDeg = pParam->homingSeDeg;
    if (hmgEndFrame <= 0.0f) {
        hmgEndFrame = -1.0f;
    }
    objHitShlNo = pParam->objHitShlNo;
}

inline uShlHoming::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlHoming::MyDTI uShlHoming::DTI("uShlHoming", &::uShlSpeed::DTI, 11232ul, 0u, 0u);

inline cShlParamHoming::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamHoming::MyDTI cShlParamHoming::DTI("cShlParamHoming", &::cShlParamSpeed::DTI, 592ul, 0u, 0u);

inline uShlJob08CS12Npc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlJob08CS12Npc::MyDTI uShlJob08CS12Npc::DTI("uShlJob08CS12Npc", &::uShlHoming::DTI, 11232ul, 0u, 0u);

inline cShlParamJob08CS12Npc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamJob08CS12Npc::MyDTI cShlParamJob08CS12Npc::DTI("cShlParamJob08CS12Npc", &::cShlParamHoming::DTI, 592ul, 0u, 0u);

