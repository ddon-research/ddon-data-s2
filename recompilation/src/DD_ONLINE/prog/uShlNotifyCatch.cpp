// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlNotifyCatch.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cShlNotifyInfo.h"
#include "../../XFramework/cUnit.h"
#include "cpObjCollision.h"
#include "cpShlShotCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uShlBase.h"
#include "uShlSpeed.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cShlParamNotifyCatch::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamNotifyCatch::DTI)->memFree(p_addr);
}

MtObject* uShlNotifyCatch::MyDTI::newInstance() const {
    return new (16u) uShlNotifyCatch;
}

void uShlNotifyCatch::setup() {
    this->uShlSpeed::setup();
}

void uShlNotifyCatch::update() {
    if (!mIsKillRequest) {
        uShlBase::update();
        if (!isNotifyAttrFlagOn(1)) {
            return;
        }
        if (checkStateClutch()) {
            return;
        }
    }
    requestKill();
}

void uShlNotifyCatch::callbackCatch(cHitInfo* pHitInfo) {
    uDDOModel::callbackCatch(pHitInfo);
    
    if (isNotifyAttrFlagOn(cShlParamNotifyCatch::NOTIFY_ATTR_HIT_EFFECT_SE)) {
        if (!mIsHitSeCall) {
            mHitPos = pHitInfo->mHitPos;
            requestHitSE();
            mIsHitSeCall = true;
        }
    }
    
    if (isNotifyAttrFlagOn(cShlParamNotifyCatch::NOTIFY_ATTR_CREATE_SHL_FOR_LARGE_ENEMY)) {
        uDDOModel* pDefender = pHitInfo->mpDfdModel;
        if (pDefender != nullptr && pDefender->mIsEnemy) {
            uEnemy* pEnemy = static_cast<uEnemy*>(pDefender);
            if (pEnemy->isBigEnemy() || pEnemy->isHangedEnemy()) {
                cpShlShotCtrl::cShlShotReqInfo info;
                info.copyParam(getShlParam()->mShlReqInfo);
                info.mPos = pHitInfo->mHitPos;
                info.addShotSts(cpShlShotCtrl::SHL_NET_STS_POS);
                info.addShotSts(cpShlShotCtrl::SHL_NET_STS_DIR);
                info.addShotSts(cpShlShotCtrl::SHL_NET_STS_NO_ACTION);
                mpOwner->getShlShotCtrlPtr()->requestShotShell(info, false);
                mIsKillRequest = true;
                return;
            }
        }
    }
    
    if (isOwnerCatch()) {
        cShlNotifyInfo Info;
        Info.createParam(pHitInfo);
        if (getOwner() != nullptr && getOwner()->isEnable()) {
            getOwner()->callbackCatch_Shl(&Info);
        }
    }
    
    if (isNotifyAttrFlagOn(cShlParamNotifyCatch::NOTIFY_ATTR_FORCE_ANCHOR)) {
        mIsKillRequest = true;
    }
}

bool uShlNotifyCatch::isOwnerCatch() const {
    return static_cast<const cShlParamNotifyCatch*>(getShlParamBase())->isOwnerCatch();
}

MtObject* cShlParamNotifyCatch::MyDTI::newInstance() const {
    return new (16u) cShlParamNotifyCatch;
}

void cShlParamNotifyCatch::createProperty(MtPropertyList& s) {
    this->cShlParamSpeed::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mNotifyAttrFlag", &mNotifyAttrFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShlReqInfo.mShotGroup", &mShlReqInfo.mShotGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShlReqInfo.mShotIndex", &mShlReqInfo.mShotIndex, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShlReqInfo.mShotTimer", &mShlReqInfo.mShotTimer, 0u, 0u);
}

const MtDTI& uShlNotifyCatch::getDTI() const {
    return uShlNotifyCatch::DTI;
}

const MtDTI& cShlParamNotifyCatch::getDTI() const {
    return cShlParamNotifyCatch::DTI;
}

MtDTI& cShlParamNotifyCatch::getShlDTI() const {
    return uShlNotifyCatch::DTI;
}

void cShlParamNotifyCatch::copy(const cShlParamBase* pParamBase) {
    cShlParamSpeed::copy(pParamBase);
    const cShlParamNotifyCatch* pParam = static_cast<const cShlParamNotifyCatch*>(pParamBase);
    mIsOwnerCatch = pParam->mIsOwnerCatch;
    mNotifyAttrFlag = pParam->mNotifyAttrFlag;
    mShlReqInfo.copyParam(pParam->mShlReqInfo);
}

inline uShlNotifyCatch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlNotifyCatch::MyDTI uShlNotifyCatch::DTI("uShlNotifyCatch", &::uShlSpeed::DTI, 11152ul, 0u, 0u);

inline cShlParamNotifyCatch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamNotifyCatch::MyDTI cShlParamNotifyCatch::DTI("cShlParamNotifyCatch", &::cShlParamSpeed::DTI, 720ul, 0u, 0u);

