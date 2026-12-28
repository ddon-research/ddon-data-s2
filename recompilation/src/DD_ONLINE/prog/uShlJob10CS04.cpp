// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlJob10CS04.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cpObjCollision.h"
#include "cpShlShotCtrl.h"
#include "cpjob10.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uShlBase.h"
#include "uShlSpeed.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cShlParamJob10CS04::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamJob10CS04::DTI)->memFree(p_addr);
}

MtObject* uShlJob10CS04::MyDTI::newInstance() const {
    return new (16u) uShlJob10CS04;
}

MtObject* cShlParamJob10CS04::MyDTI::newInstance() const {
    return new (16u) cShlParamJob10CS04;
}

void uShlJob10CS04::setup() {
    this->uShlSpeed::setup();
}

void uShlJob10CS04::updateSub() {
    if (getShlParam()->mDieDistance > 0.0f) {
        if ((getWorldPos() - mDiePos).lengthSq() < nDDOMath::Sq(getShlParam()->mDieDistance)) {
            requestKill();
            return;
        }
    }
    uShlSpeed::updateSub();
}

void uShlJob10CS04::kill() {
    this->uShlSpeed::kill();
}

void uShlJob10CS04::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uShlSpeed::applyWorldOffset(offset, absolute_offset);
    mDiePos.x = offset.x + mDiePos.x;
    mDiePos.y = offset.y + mDiePos.y;
    mDiePos.z = offset.z + mDiePos.z;
}

void uShlJob10CS04::progKillReqOrg() {
    if (mFlgCreateDieShl && getShlParam()->mDieShlIdx >= 0) {
        cpShlShotCtrl::cShlShotReqInfo info;
        info.copyParam(mShotReqInfo);
        info.mIsInherit = true;
        info.mShotGroup = getShlParamGroup();
        info.mShotIndex = getShlParam()->mDieShlIdx;
        info.mPos = mPos;
        info.mDirection = -getMatMainDir();
    
        uShlBase* pShl = getShlShotCtrlPtr()->requestShotShell(info, true);
        if (pShl != nullptr && pShl->isKindOf(uShlJob10CS04::DTI)) {
            uShlJob10CS04* pJob10CS04 = static_cast<uShlJob10CS04*>(pShl->cast(uShlJob10CS04::DTI));
            if (pJob10CS04 != nullptr) {
                pJob10CS04->setDiePos(mInitPos);
            }
        }
    }
}

void uShlJob10CS04::callbackAttack(cHitInfo* pHitInfo) {
    uShlSpeed::callbackAttack(pHitInfo);
    if (mpOwner != nullptr && mpOwner->isHuman()) {
        uHuman* pHu = static_cast<uHuman*>(mpOwner);
        if (pHu->getJob() == nHuman::JOB_ID_10) {
            pHu->mpJob10->reqAttackChargeSpirit(pHitInfo);
        }
    }
    if (pHitInfo->mpDfdModel != nullptr && !pHitInfo->mpDfdModel->isShlBase() && !pHitInfo->mpDfdModel->isOmModel()) {
        mFlgCreateDieShl = true;
    }
}

void cShlParamJob10CS04::createProperty(MtPropertyList& s) {
    this->cShlParamSpeed::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mDieShlIdx", &mDieShlIdx, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDieDistance", &mDieDistance, 0u, 0u);
}

const MtDTI& cShlParamJob10CS04::getDTI() const {
    return cShlParamJob10CS04::DTI;
}

MtDTI& cShlParamJob10CS04::getShlDTI() const {
    return uShlJob10CS04::DTI;
}

void cShlParamJob10CS04::copy(const cShlParamBase* pParamBase) {
    this->cShlParamSpeed::copy(pParamBase);
    const cShlParamJob10CS04* pParam = static_cast<const cShlParamJob10CS04*>(pParamBase);
    mDieShlIdx = pParam->mDieShlIdx;
    mDieDistance = pParam->mDieDistance;
}

const MtDTI& uShlJob10CS04::getDTI() const {
    return uShlJob10CS04::DTI;
}

void uShlJob10CS04::setDiePos(const MtVector3& pos) {
    mDiePos = pos;
}

inline uShlJob10CS04::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlJob10CS04::MyDTI uShlJob10CS04::DTI("uShlJob10CS04", &::uShlSpeed::DTI, 11168ul, 0u, 0u);

inline cShlParamJob10CS04::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamJob10CS04::MyDTI cShlParamJob10CS04::DTI("cShlParamJob10CS04", &::cShlParamSpeed::DTI, 512ul, 0u, 0u);

