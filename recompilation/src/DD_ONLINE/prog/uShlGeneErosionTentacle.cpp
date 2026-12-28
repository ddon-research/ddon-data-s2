// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uShlGeneErosionTentacle.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cUnit.h"
#include "cpErosionEnemy.h"
#include "cpShlShotCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uShlGeneErosionTentacle::MyDTI::newInstance() const {
    return new (16u) uShlGeneErosionTentacle;
}

MtObject* cShlParamGeneErosionTentacle::MyDTI::newInstance() const {
    return new (16u) cShlParamGeneErosionTentacle;
}

MtObject* cShlParamGeneErosionTentacle::cShootCtrlParamGeneErosionTentacle::MyDTI::newInstance() const {
    return new (16u) cShlParamGeneErosionTentacle::cShootCtrlParamGeneErosionTentacle;
}

uShlGeneErosionTentacle::~uShlGeneErosionTentacle() {
}

void uShlGeneErosionTentacle::setup() {
    this->uShlBase::setup();
}

void uShlGeneErosionTentacle::initSub() {
    if (mpOwner == nullptr || !mpOwner->isEnemy()) {
        return;
    }
    uEnemy* pEnemy = static_cast<uEnemy*>(mpOwner);
    cpErosionSuperEnemy* pCom = pEnemy->getErosionEnemySuper();
    if (pCom == nullptr) {
        return;
    }
    for (u32 i = 0; i < 4 && i < getShlParam()->shlList.length(); i++) {
        const cShlParamGeneErosionTentacle::cShootCtrlParamGeneErosionTentacle* pParam = static_cast<const cShlParamGeneErosionTentacle::cShootCtrlParamGeneErosionTentacle*>(getShlParam()->shlList[i]);
        if (pParam != nullptr) {
            mFlgTentacleInit[i] = pCom->isTentacleActive(pParam->coretype);
            if (mFlgTentacleInit[i]) {
                setShlOrg(pParam->shlPawnNoticeNo, pParam->constJointNo);
            }
        }
    }
    if (pCom->isAllTentacleOff()) {
        requestKill();
        return;
    }
    if (getShlParam()->mFlgReqTentacleNoticeSe) {
        pCom->requestTentacleNoticeSe(0xffffffff);
    }
    mShlSetFrame = getShlParam()->mStartWaitTime;
}

void uShlGeneErosionTentacle::setShlOrg(u32 shlNo, s32 jointNo) {
    if (mpOwner == nullptr) {
        return;
    }
    cpShlShotCtrl::cShlShotReqInfo info;
    info.copyParam(mShotReqInfo);
    info.mIsInherit = true;
    info.mShotGroup = getShlParamGroup();
    info.mShotIndex = shlNo;
    info.mIsConst = true;
    info.mConstJoint = jointNo;
    info.mConstUId = mpOwner->getUnitParam();
    info.mPos = MtVector3::Zero;
    info.mDirection = MtVector3::Zero;
    getShlShotCtrlPtr()->requestShotShell(info, false);
}

void uShlGeneErosionTentacle::updateSub() {
    if (mpOwner == nullptr || !mpOwner->isEnemy()) {
        requestKill();
        return;
    }
    uEnemy* pEnemy = static_cast<uEnemy*>(mpOwner);
    cpErosionSuperEnemy* pCom = pEnemy->getErosionEnemySuper();
    if (pCom == nullptr) {
        requestKill();
        return;
    }
    if (mShlSetNum >= getShlParam()->shlList.length()) {
        requestKill();
        return;
    }
    if ((getShlParam()->shlOption & cShlParamBase::SO_BIT_PARENT_DELTA_TIME) != 0 && mpOwner != nullptr) {
        mShlSetFrame -= mpOwner->getDeltaTime();
    } else {
        mShlSetFrame -= getDeltaTime();
    }
    if (mShlSetFrame <= 0.0f) {
        bool found;
        do {
            found = false;
            const cShlParamGeneErosionTentacle::cShootCtrlParamGeneErosionTentacle* pParam = static_cast<const cShlParamGeneErosionTentacle::cShootCtrlParamGeneErosionTentacle*>(getShlParam()->shlList[mShlSetNum]);
            if (pCom->isTentacleActive(pParam->coretype) && mShlSetNum < sizeof(mFlgTentacleInit) / sizeof(mFlgTentacleInit[0]) && mFlgTentacleInit[mShlSetNum]) {
                setShlOrg(pParam->shlNo, pParam->constJointNo);
                found = true;
            }
            mShlSetNum++;
            if (mShlSetNum >= getShlParam()->shlList.length()) {
                requestKill();
                mIsKillReq = true;
                return;
            }
        } while (getShlParam()->mWaitTime <= 0.0f || !found);
        mShlSetFrame = getShlParam()->mWaitTime;
    }
}

void cShlParamGeneErosionTentacle::createProperty(MtPropertyList& s) {
    this->cShlParamBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mWaitTime", &mWaitTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStartWaitTime", &mStartWaitTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shlList", static_cast<MtObject*>(&shlList), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFlgReqTentacleNoticeSe", &mFlgReqTentacleNoticeSe, 0u, 0u);
}

cShlParamGeneErosionTentacle::~cShlParamGeneErosionTentacle() {
    for (u32 i = 0; i < shlList.mLength; i++) {
        delete shlList.mpArray[i];
    }
    if (shlList.mpArray != nullptr) {
        ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(shlList.mpArray));
    }
    shlList.mpArray = nullptr;
    shlList.mBufsiz = 0;
    shlList.mLength = 0;
}

const MtDTI& cShlParamGeneErosionTentacle::getDTI() const {
    return cShlParamGeneErosionTentacle::DTI;
}

MtDTI& cShlParamGeneErosionTentacle::getShlDTI() const {
    return uShlGeneErosionTentacle::DTI;
}

void cShlParamGeneErosionTentacle::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    if (shlList.mLength != 0) {
        u32 v0_0 = shlList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (shlList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete shlList.mpArray[i0_3];
                v1_0 = shlList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (shlList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(shlList.mpArray));
    }
    shlList.mpArray = nullptr;
    shlList.mBufsiz = 0;
    shlList.mLength = 0;
    addShlList(static_cast<const cShlParamGeneErosionTentacle*>(pParamBase));
    const cShlParamGeneErosionTentacle* pParam = static_cast<const cShlParamGeneErosionTentacle*>(pParamBase);
    mWaitTime = pParam->mWaitTime;
    mStartWaitTime = pParam->mStartWaitTime;
    mFlgReqTentacleNoticeSe = *reinterpret_cast<const bool*>(reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(pParamBase) + 392));
}

void cShlParamGeneErosionTentacle::addShlList(const cShlParamGeneErosionTentacle* pParam) {
    for (u32 i = 0; i < pParam->shlList.length(); i++) {
        cShootCtrlParamGeneErosionTentacle* pDest = new (16) cShootCtrlParamGeneErosionTentacle;
        cShootCtrlParamGeneErosionTentacle* pSrc = static_cast<cShootCtrlParamGeneErosionTentacle*>(pParam->shlList[i]);
        *pDest = *pSrc;
        shlList.add(pDest);
    }
}

const MtDTI& uShlGeneErosionTentacle::getDTI() const {
    return uShlGeneErosionTentacle::DTI;
}

void cShlParamGeneErosionTentacle::cShootCtrlParamGeneErosionTentacle::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "shlNo", &shlNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shlPawnNoticeNo", &shlPawnNoticeNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "コアポイントタイプ", &coretype, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "constJointNo", &constJointNo, 0u, 0u);
}

const MtDTI& cShlParamGeneErosionTentacle::cShootCtrlParamGeneErosionTentacle::getDTI() const {
    return cShlParamGeneErosionTentacle::cShootCtrlParamGeneErosionTentacle::DTI;
}

inline uShlGeneErosionTentacle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlGeneErosionTentacle::MyDTI uShlGeneErosionTentacle::DTI("uShlGeneErosionTentacle", &::uShlBase::DTI, 10944ul, 0u, 0u);

inline cShlParamGeneErosionTentacle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamGeneErosionTentacle::MyDTI cShlParamGeneErosionTentacle::DTI("cShlParamGeneErosionTentacle", &::cShlParamBase::DTI, 400ul, 0u, 0u);

inline cShlParamGeneErosionTentacle::cShootCtrlParamGeneErosionTentacle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamGeneErosionTentacle::cShootCtrlParamGeneErosionTentacle::MyDTI cShlParamGeneErosionTentacle::cShootCtrlParamGeneErosionTentacle::DTI("cShlParamGeneErosionTentacle::cShootCtrlParamGeneErosionTentacle", &::MtObject::DTI, 24ul, 0u, 0u);

