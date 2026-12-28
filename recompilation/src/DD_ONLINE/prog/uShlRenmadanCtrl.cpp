// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uShlRenmadanCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cEfcHandle.h"
#include "../../XFramework/cUnit.h"
#include "cpObjCollision.h"
#include "cpShlShotCtrl.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nShlStick.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sSetManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uDDOModel.h"
#include "uShlBase.h"
#include "uShlHoming.h"
#include "uShlSpeed.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cShlParamRenmadanMain::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamRenmadanMain::DTI)->memFree(p_addr);
}

MtObject* uShlRenmadanCtrl::MyDTI::newInstance() const {
    return new (16u) uShlRenmadanCtrl;
}

MtObject* cShlParamRenmadanCtrl::MyDTI::newInstance() const {
    return new (16u) cShlParamRenmadanCtrl;
}

MtObject* uShlRenmadanMain::MyDTI::newInstance() const {
    return new (16u) uShlRenmadanMain;
}

MtObject* cShlParamRenmadanMain::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cShlParamRenmadanMain::DTI)->memAlloc(sizeof(cShlParamRenmadanMain), 16u, cShlParamRenmadanMain::DTI.getID())) cShlParamRenmadanMain;
}

MtObject* cShlParamRenmadanCtrl::cRenmaSubCtrlParam::MyDTI::newInstance() const {
    return new (16u) cShlParamRenmadanCtrl::cRenmaSubCtrlParam;
}

void uShlRenmadanMain::updatePtr() {
    this->uShlBase::updatePtr();
    if (mpRenmaCtrl == nullptr) {
        return;
    }
    if (mpRenmaCtrl->isEnable()) {
        return;
    }
    mpRenmaCtrl = nullptr;
}

void uShlRenmadanMain::callbackAttack(cHitInfo* pHitInfo) {
    uShlSpeed::callbackAttack(pHitInfo);
    
    if (mStickObjCtrl.mIsCalcOnce || mpRenmaCtrl == nullptr) {
        return;
    }
    if (pHitInfo->mpDfdModel == nullptr || pHitInfo->mpDfdModel->isShlBase()) {
        return;
    }
    mStickObjCtrl.mIsCalcOnce = true;
    
    if (!mStickObjCtrl.findStickCapsule(pHitInfo->mpDfdModel, pHitInfo->mHitPos)) {
        return;
    }
    MtVector3 stickPos;
    MtVector3 normal;
    if (!mStickObjCtrl.calcHitPos(mStickObjCtrl.mCapsule, mPos, &stickPos, &normal, 0.0f)) {
        return;
    }
    
    mStickObjCtrl.mCapsule.p0 = mStickObjCtrl.mOffset0;
    mStickObjCtrl.mCapsule.p1 = mStickObjCtrl.mOffset1;
    
    MtMatrix mat = pHitInfo->mpDfdModel->getWorldMatrix(mStickObjCtrl.mJoint0);
    mat = mat.inverse();
    mStickObjCtrl.mOffset0 = stickPos.transformCoord(mat);
    
    mpRenmaCtrl->mSubTargetUID = mStickObjCtrl.mTargetUID;
    mpRenmaCtrl->mJointNo = mStickObjCtrl.mJoint0;
    mpRenmaCtrl->mOffset = mStickObjCtrl.mOffset0;
}

uShlRenmadanCtrl::~uShlRenmadanCtrl() {
}

void uShlRenmadanCtrl::updatePtr() {
    uShlBase::updatePtr();
    nDDOUtility::updateUnitPtr(&mpRenmaMain);
    nDDOUtility::updateUnitPtr(&mpRenmaTarget);
    for (u32 i = 0; i < mSubHomingFirstArray.length(); i++) {
        uShlHoming* pShl = mSubHomingFirstArray.at(i);
        nDDOUtility::updateUnitPtr(&pShl);
        if (pShl == nullptr) {
            mSubHomingFirstArray.erase(i);
            i--;
        }
    }
    for (u32 i = 0; i < mSubHomingSecondArray.length(); i++) {
        uShlHoming* pShl = mSubHomingSecondArray.at(i);
        nDDOUtility::updateUnitPtr(&pShl);
        if (pShl == nullptr) {
            mSubHomingSecondArray.erase(i);
            i--;
        }
    }
}

void uShlRenmadanCtrl::updateEfcHandle() {
    this->uShlBase::updateEfcHandle();
    if (mpTargetEfcHandle == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpTargetEfcHandle)) {
        return;
    }
    mpTargetEfcHandle->mpOwner = nullptr;
    mpTargetEfcHandle = nullptr;
}

void uShlRenmadanCtrl::setup() {
    this->uShlBase::setup();
    if (static_cast<int>(*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(getShlParamBase()) + 352)) > -1) {
        uShlBase* v0_9 = setShl(*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(getShlParamBase()) + 352), MtVector3::Zero, 0.0f, 0.0f, mTargetUId, mLockOnIndex);
        if (v0_9 != nullptr) {
            const MtDTI& t0 = v0_9->getDTI();
            MT_CTSTR v0_1 = uShlRenmadanMain::DTI.mName;
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_1 != v0_0->mName) {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    uShlRenmadanMain* pRenma = static_cast<uShlRenmadanMain*>(v0_9);
                    pRenma->mpRenmaCtrl = this;
                    mpRenmaMain = static_cast<uShlRenmadanMain*>(v0_9);
                    return;
                }
            }
        }
    }
}

uShlBase* uShlRenmadanCtrl::setShl(u32 shlNo, const MtVector3& offset, f32 degX, f32 degY, u32 tagUid, s32 lockIndex) {
    cpShlShotCtrl::cShlShotReqInfo info;
    info.copyParam(mShotReqInfo);
    info.mIsInherit = true;
    info.mShotGroup = getShlParamGroup();
    info.mShotIndex = shlNo;
    MtMatrix mat;
    mat.setRotateXFast(nDDOMath::clampRadian(degX * 0.017453294f));
    mat.mulRotateYFast(nDDOMath::clampRadian(degY * 0.017453294f));
    mat = mat * mWmat;
    MtVector3 pos(offset.transform(mat));
    info.mPos = pos;
    info.mDirection = mat.m[2];
    info.mTargetUId = tagUid;
    info.mLockOnIndex = lockIndex;
    return getShlShotCtrlPtr()->requestShotShell(info, true);
}

void uShlRenmadanCtrl::kill() {
    this->uShlBase::kill();
    if (mpTargetEfcHandle == nullptr) {
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpTargetEfcHandle, 4u);
    mpTargetEfcHandle = nullptr;
}

__attribute__((weak)) void uShlRenmadanCtrl::updateSub() {
    DDON_STUB("uShlRenmadanCtrl::updateSub")
    /* stub */
}

void cShlParamRenmadanCtrl::createProperty(MtPropertyList& s) {
    this->cShlParamBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "renmaMainShotNo", &renmaMainShotNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "renmaHitHomingNo", &renmaHitHomingNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "renmaNoHitShlNo", &renmaNoHitShlNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "renmaSubWaitTime", &renmaSubWaitTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "renmaSubList", static_cast<MtObject*>(&renmaSubList), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "renmaSubInterval", &renmaSubInterval, 0u, 0u);
}

const MtDTI& uShlRenmadanMain::getDTI() const {
    return uShlRenmadanMain::DTI;
}

cShlParamRenmadanCtrl::~cShlParamRenmadanCtrl() {
    for (u32 i = 0; i < renmaSubList.mLength; i++) {
        delete renmaSubList.mpArray[i];
    }
    if (renmaSubList.mpArray != nullptr) {
        ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(renmaSubList.mpArray));
    }
    renmaSubList.mpArray = nullptr;
    renmaSubList.mBufsiz = 0;
    renmaSubList.mLength = 0;
}

const MtDTI& cShlParamRenmadanCtrl::getDTI() const {
    return cShlParamRenmadanCtrl::DTI;
}

MtDTI& cShlParamRenmadanCtrl::getShlDTI() const {
    return uShlRenmadanCtrl::DTI;
}

void cShlParamRenmadanCtrl::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    const cShlParamRenmadanCtrl* pParam = static_cast<const cShlParamRenmadanCtrl*>(pParamBase);
    renmaMainShotNo = pParam->renmaMainShotNo;
    renmaHitHomingNo = pParam->renmaHitHomingNo;
    renmaNoHitShlNo = pParam->renmaNoHitShlNo;
    renmaSubWaitTime = pParam->renmaSubWaitTime;
    renmaSubInterval = pParam->renmaSubInterval;
    if (renmaSubList.mLength != 0) {
        u32 v0_0 = renmaSubList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (renmaSubList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete renmaSubList.mpArray[i0_3];
                v1_0 = renmaSubList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (renmaSubList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(renmaSubList.mpArray));
    }
    renmaSubList.mpArray = nullptr;
    renmaSubList.mBufsiz = 0;
    renmaSubList.mLength = 0;
    addShlList(pParam);
}

void cShlParamRenmadanCtrl::addShlList(const cShlParamRenmadanCtrl* pParam) {
    for (u32 i = 0; i < pParam->renmaSubList.length(); i++) {
        cRenmaSubCtrlParam* pDest = new (16) cRenmaSubCtrlParam;
        cRenmaSubCtrlParam* pSrc = static_cast<cRenmaSubCtrlParam*>(pParam->renmaSubList[i]);
        *pDest = *pSrc;
        renmaSubList.add(pDest);
    }
}

const MtDTI& uShlRenmadanCtrl::getDTI() const {
    return uShlRenmadanCtrl::DTI;
}

void cShlParamRenmadanCtrl::cRenmaSubCtrlParam::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "waitFrame", &waitFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shlNo", &shlNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "offset", &offset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "degX", &degX, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "degY", &degY, 0u, 0u);
}

const MtDTI& cShlParamRenmadanCtrl::cRenmaSubCtrlParam::getDTI() const {
    return cShlParamRenmadanCtrl::cRenmaSubCtrlParam::DTI;
}

void cShlParamRenmadanCtrl::cRenmaSubCtrlParam::createPropertyTool(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "発射待ち時間", &waitFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "No", &shlNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "発射オフセット", &offset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "発射角度X", &degX, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "発射角度Y", &degY, 0u, 0u);
}

const MtDTI& cShlParamRenmadanMain::getDTI() const {
    return cShlParamRenmadanMain::DTI;
}

MtDTI& cShlParamRenmadanMain::getShlDTI() const {
    return uShlRenmadanMain::DTI;
}

inline uShlRenmadanCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlRenmadanCtrl::MyDTI uShlRenmadanCtrl::DTI("uShlRenmadanCtrl", &::uShlBase::DTI, 11072ul, 0u, 0u);

inline cShlParamRenmadanCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamRenmadanCtrl::MyDTI cShlParamRenmadanCtrl::DTI("cShlParamRenmadanCtrl", &::cShlParamBase::DTI, 416ul, 0u, 0u);

inline uShlRenmadanMain::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlRenmadanMain::MyDTI uShlRenmadanMain::DTI("uShlRenmadanMain", &::uShlHoming::DTI, 11248ul, 0u, 0u);

inline cShlParamRenmadanMain::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamRenmadanMain::MyDTI cShlParamRenmadanMain::DTI("cShlParamRenmadanMain", &::cShlParamHoming::DTI, 592ul, 0u, 0u);

inline cShlParamRenmadanCtrl::cRenmaSubCtrlParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamRenmadanCtrl::cRenmaSubCtrlParam::MyDTI cShlParamRenmadanCtrl::cRenmaSubCtrlParam::DTI("cShlParamRenmadanCtrl::cRenmaSubCtrlParam", &::MtObject::DTI, 48ul, 0u, 0u);

template MtTypedArray<uShlHoming>::~MtTypedArray();

