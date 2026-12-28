// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlPadCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpInput.h"
#include "cpLockOn.h"
#include "cpObjCollision.h"
#include "cpShlShotCtrl.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "sLockOnManager.h"
#include "sShlManager.h"
#include "sWorkRate.h"
#include "uCameraGame.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uShlBase.h"
#include "uShlHoming.h"
#include "uShlSpeed.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
u32 convTargetCategory(u32 myCategory);

inline void cShlParamJob08Cs12Homing::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamJob08Cs12Homing::DTI)->memFree(p_addr);
}

inline void cShlParamJob08Cs12Pad::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamJob08Cs12Pad::DTI)->memFree(p_addr);
}

MtObject* uShlPadCtrl::MyDTI::newInstance() const {
    return new (16u) uShlPadCtrl;
}

MtObject* cShlParamPadCtrl::MyDTI::newInstance() const {
    return new (16u) cShlParamPadCtrl;
}

MtObject* uShlJob08Cs12Pad::MyDTI::newInstance() const {
    return new (16u) uShlJob08Cs12Pad;
}

MtObject* cShlParamJob08Cs12Pad::MyDTI::newInstance() const {
    return new (16u) cShlParamJob08Cs12Pad;
}

MtObject* uShlJob08Cs12Homing::MyDTI::newInstance() const {
    return new (16u) uShlJob08Cs12Homing;
}

MtObject* cShlParamJob08Cs12Homing::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cShlParamJob08Cs12Homing::DTI)->memAlloc(sizeof(cShlParamJob08Cs12Homing), 16u, cShlParamJob08Cs12Homing::DTI.getID())) cShlParamJob08Cs12Homing;
}

uShlPadCtrl::~uShlPadCtrl() {
}

void uShlPadCtrl::setup() {
    this->uShlSpeed::setup();
}

void uShlPadCtrl::updateSub() {
    uShlSpeed::updateSub();
    
    if (mpOwner == nullptr) {
        return;
    }
    
    f32 length = (mpOwner->getWorldPos() - mPos).length();
    if (length > getShlParam()->ctrlDist) {
        requestKill();
    }
    
    if (mpOwner != nullptr && mpOwner->isMyPlayer()) {
        if (mIsCtrlEnd) {
            return;
        }
        uHuman* pHm = static_cast<uHuman*>(mpOwner);
        MtVector3 vec;
        vec.x = -pHm->getInputPtr()->mMoveInfo.lvLX;
        vec.y = pHm->getInputPtr()->mMoveInfo.lvLY;
        vec.z = 0.0f;
    
        if (fabs(vec.x) + fabs(vec.y) >= 0.5f) {
            uCameraGame* pCam = static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
            MtVector3 vecZ = pCam->getTargetPos() - pCam->getCameraPos();
            MtMatrix mat;
            if (!nDDOMath::calcRotateVectorZY(mat, vecZ, MtVector3::AxisY, MtVector3::AxisX, MtVector3::Zero)) {
                mat.identity();
            }
            vec = vec.transformNormal(mat);
            homingDir(mShlMoveDir, vec, (getShlParam()->padCtrlDeg * 0.0174532942f) * sWorkRate::getInstance()->calc(sWorkRate::WRB_GLOBAL));
        }
    }
}

void uShlJob08Cs12Pad::callbackAttack(cHitInfo* pHitInfo) {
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
    mIsCtrlEnd = true;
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

void uShlJob08Cs12Pad::updateSub() {
    uShlPadCtrl::updateSub();
    if (mpOwner && mpOwner->isHuman() && mpOwner->getActMgrPtr()->getActionNo() != 0x100b) {
        requestKill();
    }
    MtLineSegment sg;
    sCollision::TriangleInfo Triangle;
    sCollision::Param HitParam(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
    HitParam.setCollisionTarget(2, 0x10000, 1, true);
    sg.p0 = mOldPos;
    sg.p1 = mPos;
    if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &Triangle, HitParam)) {
        requestKill();
    }
    sg.p1 = mPos;
    sg.p0 = mPos;
    sg.p0.y += 100.0f;
    if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &Triangle, HitParam)) {
        requestKill();
    }
    if (!isMaster() && mpOwner) {
        MtVector3 net_pos = mpOwner->getTargetPos();
        MtVector3 vecZ = getWorldMatrix(-1).m[2].normalizeFast();
        MtVector3 vec = net_pos - mPos;
        if (!(vec.length() < 0.001f)) {
            vec = vec.normalizeFast();
            if (vecZ.innerProduct(vec) > -0.95f) {
                homingDir(mShlMoveDir, vec, (getShlParam()->padCtrlDeg + 1.0f) * 0.0174532942f * sWorkRate::getInstance()->calc(1));
            }
        }
    }
}

void uShlJob08Cs12Homing::updateSub() {
    uShlSpeed::updateSub();
    if (isMaster() && mTargetHitCnt >= getShlParam()->maxHit) {
        requestKill();
    }
    cpLockOn::cLockOnTarget* plock = static_cast<cpLockOn::cLockOnTarget*>(mLockOnTarget.get());
    if (plock == nullptr || !plock->isActive()) {
        requestKill();
    }
    if (mpOwner != nullptr && mpOwner->isHuman()) {
        if (mpOwner->getActMgrPtr()->getActionNo() != nHuman::ACT_JOB08_CUSTOM12) {
            requestKill();
        }
    }
    if (!isMaster()) {
        MtTypedArray<uShlBase> ar;
        sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB08_CS12, &ar, mpOwner);
        for (u32 i = 0; i < ar.length(); i++) {
            uShlBase* pShl = ar.at(i);
            if (this != pShl) {
                pShl->requestKill();
            }
        }
    }
}

void uShlJob08Cs12Homing::callbackAttack(cHitInfo* pHitInfo) {
    uShlSpeed::callbackAttack(pHitInfo);
    if (pHitInfo->mpDfdModel != nullptr) {
        if (pHitInfo->mpDfdModel->isShlBase()) {
            return;
        }
        if (pHitInfo->mpDfdModel->getUnitParam() == mTargetUId) {
            ++mTargetHitCnt;
        }
    }
    ++mHitCnt;
    if (isMaster()) {
        if (mTargetHitCnt != getShlParam()->maxHit) {
            u32 index = mHitCnt / 4;
            if (index > 4) {
                index = 4;
            }
            s32 shlNo = getShlParam()->objHitShlNo[index];
            createNextShl(shlNo, 0, false);
        } else {
            if (mpOwner != nullptr) {
                cpShlShotCtrl::cShlShotReqInfo info;
                info.copyParam(mShotReqInfo);
                info.mIsInherit = false;
                info.mShotGroup = getShlParamGroup();
                info.mShotIndex = getShlParam()->finishShlNo;
                info.mPos = mPos;
                info.mDirection = getMatMainDir();
                info.setShotSts(cpShlShotCtrl::SHL_NET_STS_POS);
                info.addShotSts(cpShlShotCtrl::SHL_NET_STS_NO_ACTION);
                mpOwner->getShlShotCtrlPtr()->requestShotShell(info, false);
            }
        }
    } else {
        u32 index = mHitCnt / 4;
        if (index > 4) {
            index = 4;
        }
        u32 maxIndex = getShlParam()->maxHit / 4 - 1;
        if (index > maxIndex) {
            index = maxIndex;
        }
        s32 shlNo = getShlParam()->objHitShlNo[index];
        createNextShl(shlNo, 0, false);
    }
}

void cShlParamPadCtrl::createProperty(MtPropertyList& s) {
    this->cShlParamSpeed::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "padCtrlDeg", &padCtrlDeg, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ctrlDist", &ctrlDist, 0u, 0u);
}

void cShlParamJob08Cs12Pad::createProperty(MtPropertyList& s) {
    cShlParamSpeed::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "padCtrlDeg", &padCtrlDeg, 0, 0);
    s << MtProperty(static_cast<MtObject*>(this), "ctrlDist", &ctrlDist, 0, 0);
    s << MtProperty(static_cast<MtObject*>(this), "objHitShlNo", &objHitShlNo, 0, 0);
}

void cShlParamJob08Cs12Homing::createProperty(MtPropertyList& s) {
    this->cShlParamHoming::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "maxHit", &maxHit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "objHitShlNo", &objHitShlNo[0], 32u, 5u);
    s << MtProperty(static_cast<MtObject*>(this), "finishShlNo", &finishShlNo, 0u, 0u);
}

const MtDTI& uShlPadCtrl::getDTI() const {
    return uShlPadCtrl::DTI;
}

const MtDTI& uShlJob08Cs12Pad::getDTI() const {
    return uShlJob08Cs12Pad::DTI;
}

const MtDTI& uShlJob08Cs12Homing::getDTI() const {
    return uShlJob08Cs12Homing::DTI;
}

const MtDTI& cShlParamPadCtrl::getDTI() const {
    return cShlParamPadCtrl::DTI;
}

MtDTI& cShlParamPadCtrl::getShlDTI() const {
    return uShlPadCtrl::DTI;
}

void cShlParamPadCtrl::copy(const cShlParamBase* pParamBase) {
    this->cShlParamSpeed::copy(pParamBase);
    const cShlParamPadCtrl* pParam = static_cast<const cShlParamPadCtrl*>(pParamBase);
    padCtrlDeg = pParam->padCtrlDeg;
    ctrlDist = pParam->ctrlDist;
}

const MtDTI& cShlParamJob08Cs12Pad::getDTI() const {
    return cShlParamJob08Cs12Pad::DTI;
}

MtDTI& cShlParamJob08Cs12Pad::getShlDTI() const {
    return uShlJob08Cs12Pad::DTI;
}

void cShlParamJob08Cs12Pad::copy(const cShlParamBase* pParamBase) {
    this->cShlParamSpeed::copy(pParamBase);
    const cShlParamJob08Cs12Pad* pParam = static_cast<const cShlParamJob08Cs12Pad*>(pParamBase);
    padCtrlDeg = pParam->padCtrlDeg;
    ctrlDist = pParam->ctrlDist;
    objHitShlNo = pParam->objHitShlNo;
}

const MtDTI& cShlParamJob08Cs12Homing::getDTI() const {
    return cShlParamJob08Cs12Homing::DTI;
}

MtDTI& cShlParamJob08Cs12Homing::getShlDTI() const {
    return uShlJob08Cs12Homing::DTI;
}

void cShlParamJob08Cs12Homing::copy(const cShlParamBase* pParamBase) {
    const cShlParamJob08Cs12Homing* pParam = static_cast<const cShlParamJob08Cs12Homing*>(pParamBase);
    cShlParamSpeed::copy(pParamBase);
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
    maxHit = pParam->maxHit;
    for (u32 i = 0; i < 5; i++) {
        objHitShlNo[i] = pParam->objHitShlNo[i];
    }
    finishShlNo = pParam->finishShlNo;
}

inline uShlPadCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlPadCtrl::MyDTI uShlPadCtrl::DTI("uShlPadCtrl", &::uShlSpeed::DTI, 11152ul, 0u, 0u);

inline cShlParamPadCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamPadCtrl::MyDTI cShlParamPadCtrl::DTI("cShlParamPadCtrl", &::cShlParamSpeed::DTI, 512ul, 0u, 0u);

inline uShlJob08Cs12Pad::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlJob08Cs12Pad::MyDTI uShlJob08Cs12Pad::DTI("uShlJob08Cs12Pad", &::uShlPadCtrl::DTI, 11152ul, 0u, 0u);

inline cShlParamJob08Cs12Pad::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamJob08Cs12Pad::MyDTI cShlParamJob08Cs12Pad::DTI("cShlParamJob08Cs12Pad", &::cShlParamPadCtrl::DTI, 512ul, 0u, 0u);

inline uShlJob08Cs12Homing::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlJob08Cs12Homing::MyDTI uShlJob08Cs12Homing::DTI("uShlJob08Cs12Homing", &::uShlHoming::DTI, 11248ul, 0u, 0u);

inline cShlParamJob08Cs12Homing::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamJob08Cs12Homing::MyDTI cShlParamJob08Cs12Homing::DTI("cShlParamJob08Cs12Homing", &::cShlParamHoming::DTI, 624ul, 0u, 0u);

