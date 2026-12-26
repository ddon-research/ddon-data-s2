// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlReflectWall.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cpLockOn.h"
#include "cpShlShotCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "sEffectExt.h"
#include "sLockOnManager.h"
#include "uDDOModel.h"
#include "uShlBase.h"
#include "uShlHoming.h"
#include "uShlSpeed.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cShlParamReflectWall::getDTI() const {
    return cShlParamReflectWall::DTI;
}

inline void cShlParamReflectWall::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamReflectWall::DTI)->memFree(p_addr);
}

MtDTI& cShlParamReflectWall::getShlDTI() const {
    return uShlReflectWall::DTI;
}

void cShlParamReflectWall::createProperty(MtPropertyList& s) {
    this->cShlParamHoming::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "isReflectWall", &isReflectWall, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "reflectCheckRadius", &reflectCheckRadius, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "reflectCnt", &reflectCnt, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shlNoReflectWall", &shlNoReflectWall, 0u, 0u);
}

void cShlParamReflectWall::createPropertyEffect(MtPropertyList& s) {
    this->cShlParamBase::createPropertyEffect(s);
    s << MtProperty(static_cast<MtObject*>(this), "epvNoReflectWall", &epvNoReflectWall, 0u, 0u);
}

void cShlParamReflectWall::copy(const cShlParamBase* pParamBase) {
    // workaround
    this->cShlParamSpeed::copy(pParamBase);
    const cShlParamReflectWall* pParam = static_cast<const cShlParamReflectWall*>(pParamBase);
    this->isSpecifyTargetPos = pParam->isSpecifyTargetPos;
    this->hmgRad = pParam->hmgRad;
    this->hmgRadFrame = pParam->hmgRadFrame;
    this->hmgBgnDist = pParam->hmgBgnDist;
    this->hmgEndTargetDist = pParam->hmgEndTargetDist;
    this->hmgEndRad = pParam->hmgEndRad;
    this->hmgEndFrame = pParam->hmgEndFrame;
    this->hmgEndWaitHmgRad = pParam->hmgEndWaitHmgRad;
    this->hmgEndWaitSpdMax = pParam->hmgEndWaitSpdMax;
    this->hmgEndWaitEndFrame = pParam->hmgEndWaitEndFrame;
    this->hmgEndHmgRad = pParam->hmgEndHmgRad;
    this->hmgEndSpdMax = pParam->hmgEndSpdMax;
    this->hmgType = pParam->hmgType;
    this->hmInitSpd = pParam->hmInitSpd;
    this->hmAccel = pParam->hmAccel;
    this->hmMaxSpped = pParam->hmMaxSpped;
    this->hmHmgRad = pParam->hmHmgRad;
    this->hmEndTargetDist = pParam->hmEndTargetDist;
    this->hmEndRad = pParam->hmEndRad;
    this->hmRotate = pParam->hmRotate;
    this->hmIsRotateRndFlip = pParam->hmIsRotateRndFlip;
    this->seNoHoming = pParam->seNoHoming;
    this->homingSeDeg = pParam->homingSeDeg;
    if (this->hmgEndFrame <= 0.0f) {
        this->hmgEndFrame = -1.0f;
    }
    this->isReflectWall = pParam->isReflectWall;
    this->reflectCheckRadius = pParam->reflectCheckRadius;
    this->reflectCnt = pParam->reflectCnt;
    this->shlNoReflectWall = pParam->shlNoReflectWall;
    this->epvNoReflectWall = pParam->epvNoReflectWall;
}

MtObject* cShlParamReflectWall::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cShlParamReflectWall::DTI)->memAlloc(sizeof(cShlParamReflectWall), 16u, cShlParamReflectWall::DTI.getID())) cShlParamReflectWall;
}

const MtDTI& uShlReflectWall::getDTI() const {
    return uShlReflectWall::DTI;
}

uShlReflectWall::~uShlReflectWall() {
}

void uShlReflectWall::updateSub() {
    if (getShlParam()->isReflectWall && mWallReflectCnt < getShlParam()->reflectCnt) {
        if ((mHitResultFlag & 2) != 0) {
            cpShlShotCtrl::cShlShotReqInfo info;
            info.mIsInherit = true;
            info.mShotGroup = getShlParamGroup();
            info.mShotIndex = getShlParam()->shlNoReflectWall;
            MtVector3 pos;
            MtVector3 dir;
            if ((mWallReflectCnt & 1) != 0) {
                dir = mShlMoveDir + mHitNormal * (mShlMoveDir * -1.0f).innerProduct(mHitNormal) * 2.0f;
            } else {
                cpLockOn::cLockOnTarget* pTrgt = sLockOnManager::getInstance()->searchLockOnTarget(this, cpLockOn::MODE_NEAREST, getShlParam()->reflectCheckRadius, -1.0f, 0, 0.0f, nullptr);
                if (pTrgt != nullptr) {
                    dir = (pTrgt->mPos - mHitPos).normalize();
                    if (dir.innerProduct(mHitNormal) < 0.0f) {
                        dir = mShlMoveDir + mHitNormal * (mShlMoveDir * -1.0f).innerProduct(mHitNormal) * 2.0f;
                    }
                } else {
                    dir = mShlMoveDir + mHitNormal * (mShlMoveDir * -1.0f).innerProduct(mHitNormal) * 2.0f;
                }
            }
            pos = mHitPos;
            MtVector3 adjVec = mHitNormal;
            adjVec.setLength(10.0f);
            pos += adjVec;
            sEffectExt::EfcParam param;
            param.setPos(mPos);
            param.setDir(dir, 6);
            setEffect(getShlParam()->epvNoReflectWall, param);
            info.mPos = pos;
            info.mDirection = dir;
            uShlBase* pShl = getShlShotCtrlPtr()->requestShotShell(info, true);
            mWallReflectCnt++;
            if (pShl != nullptr) {
                uShlReflectWall* pRefShl = static_cast<uShlReflectWall*>(pShl->cast(uShlReflectWall::DTI));
                if (pRefShl != nullptr) {
                    pRefShl->setWallReflectCnt(mWallReflectCnt);
                }
            }
        }
    }
    uShlSpeed::updateSub();
}

MtObject* uShlReflectWall::MyDTI::newInstance() const {
    return new (16u) uShlReflectWall;
}

inline uShlReflectWall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlReflectWall::MyDTI uShlReflectWall::DTI("uShlReflectWall", &::uShlHoming::DTI, 11232ul, 0u, 0u);

inline cShlParamReflectWall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamReflectWall::MyDTI cShlParamReflectWall::DTI("cShlParamReflectWall", &::cShlParamHoming::DTI, 608ul, 0u, 0u);

