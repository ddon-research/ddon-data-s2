// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpJobBase.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cBlowShrinkDmInfo.h"
#include "cComponentManager.h"
#include "cDelegate.h"
#include "cHitInfoAfter.h"
#include "cOcdInfo.h"
#include "../../XFramework/cResource.h"
#include "cShlNotifyInfo.h"
#include "cpActionManager.h"
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpKeyCommand.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpRootComponent.h"
#include "cpShlShotCtrl.h"
#include "nCharacterData.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAdjustParam.h"
#include "rCameraParamList.h"
#include "rEffectProvider.h"
#include "rJumpParamTbl.h"
#include "rMagicChantParam.h"
#include "../../XFramework/rMotionList.h"
#include "rMotionParam.h"
#include "rObjCollision.h"
#include "rShlParamList.h"
#include "../../XFramework/rSoundRequest.h"
#include "rStaminaDecTbl.h"
#include "sArchiveManager.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpJobBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJobBase::MyDTI cpJobBase::DTI("cpJobBase", &::cpComponent::DTI, 88ul, 0u, 0u);

u32 cpJobBase::replaceCollisionAttr(u32 attr, const cCollNode* pCollNode) {
    return attr;
}

MtObject* cpJobBase::MyDTI::newInstance() const {
    return new (16u) cpJobBase;
}

void cpJobBase::updatePtr() {
    this->cpComponent::updatePtr();
}

void cpJobBase::setOwner(MtObject* pOwner) {
    cpComponent::setOwner(pOwner);
    mpHuman = static_cast<uHuman*>(pOwner->cast(uHuman::DTI));
}

void cpJobBase::setup() {
    this->cpComponent::setup();
}

void cpJobBase::before() {
}

void cpJobBase::update() {
}

void cpJobBase::after() {
}

__attribute__((weak)) void cpJobBase::reset() {
    DDON_STUB("cpJobBase::reset")
    /* stub */
}

void cpJobBase::setupJobData() {
    if (!mActive) {
        return;
    }
    mpHuman->uDDOModel::before.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpJobBase::before, "");
    mpHuman->uDDOModel::update.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpJobBase::update, "");
    mpHuman->uDDOModel::after.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpJobBase::after, "");
}

void cpJobBase::setJobMotion(MT_CTSTR tag, MT_CTSTR id, u32 bank) {
    cResource* pRes = sArchiveManager::getInstance()->createRes(tag, id, 1u, false);
    if (pRes == nullptr) {
        return;
    }
    mpHuman->setMotionList(static_cast<rMotionList*>(pRes), (bank >> 8) & 15u);
    if (bank == 3584) {
        uHuman* t0 = mpHuman;
        if (t0->mpBaseAtMotionList2 != nullptr) {
            t0->mpBaseAtMotionList2->release();
            t0->mpBaseAtMotionList2 = nullptr;
        }
        t0->mpBaseAtMotionList2 = static_cast<rMotionList*>(pRes);
        pRes->addRef();
        pRes->release();
    } else {
        if (bank == 1024) {
            uHuman* t1 = mpHuman;
            if (t1->mpBaseAtMotionList != nullptr) {
                t1->mpBaseAtMotionList->release();
                t1->mpBaseAtMotionList = nullptr;
            }
            t1->mpBaseAtMotionList = static_cast<rMotionList*>(pRes);
            pRes->addRef();
            pRes->release();
        } else {
            pRes->release();
        }
    }
}

void cpJobBase::setJobMotionParam(MT_CTSTR tag, MT_CTSTR id, u32 bank) {
    cResource* pRes = sArchiveManager::getInstance()->createRes(tag, id, 1u, false);
    if (pRes == nullptr) {
        return;
    }
    mpHuman->setMotionParam(static_cast<rMotionParam*>(pRes), (bank >> 8) & 15u);
    if (bank == 1024) {
        uHuman* t0 = mpHuman;
        if (t0->mpBaseAtMotionParam != nullptr) {
            t0->mpBaseAtMotionParam->release();
            t0->mpBaseAtMotionParam = nullptr;
        }
        t0->mpBaseAtMotionParam = static_cast<rMotionParam*>(pRes);
        pRes->addRef();
        pRes->release();
    } else {
        pRes->release();
    }
}

void cpJobBase::setJobParam(MT_CTSTR tag, MT_CTSTR id) {
    cResource* pRes = sArchiveManager::getInstance()->createRes(tag, id, 1u, false);
    if (pRes == nullptr) {
        return;
    }
    mpHuman->setJobParam(static_cast<rAdjustParam*>(pRes));
    pRes->release();
}

void cpJobBase::setJumpParam(MT_CTSTR tag, MT_CTSTR id) {
    cResource* pRes = sArchiveManager::getInstance()->createRes(tag, id, 1u, false);
    if (pRes == nullptr) {
        return;
    }
    mpHuman->setJumpParamTbl(1u, static_cast<rJumpParamTbl*>(pRes));
    pRes->release();
}

void cpJobBase::setCollision(MT_CTSTR tag, MT_CTSTR id, u32 bank) {
    cResource* pRes = sArchiveManager::getInstance()->createRes(tag, id, 1u, false);
    if (pRes == nullptr) {
        return;
    }
    mpHuman->getObjCollisionPtr()->setResource(static_cast<rObjCollision*>(pRes), bank);
    pRes->release();
}

void cpJobBase::setShlParam(MT_CTSTR tag, MT_CTSTR id) {
    cResource* pRes = sArchiveManager::getInstance()->createRes(tag, id, 1u, false);
    if (pRes == nullptr) {
        return;
    }
    mpHuman->setShlParamList(static_cast<rShlParamList*>(pRes));
    if (mpHuman->getShlShotCtrlPtr() != nullptr) {
        mpHuman->getShlShotCtrlPtr()->setShlParamList(static_cast<rShlParamList*>(pRes));
    }
    pRes->release();
}

void cpJobBase::setEpvData(MT_CTSTR tag, MT_CTSTR id) {
    cResource* pRes = sArchiveManager::getInstance()->createRes(tag, id, 1u, false);
    if (pRes == nullptr) {
        return;
    }
    mpHuman->mpEffectProvider->setResource(static_cast<rEffectProvider*>(pRes), cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
    pRes->release();
}

void cpJobBase::setJobSe(MT_CTSTR tag, MT_CTSTR id) {
    cResource* pRes = sArchiveManager::getInstance()->createRes(tag, id, 1u, false);
    if (pRes == nullptr) {
        return;
    }
    cpMotionSe* pCpMotSe = static_cast<cpMotionSe*>(mpHuman->mComponentMgr.getRootComponent()->find(cpMotionSe::DTI, true, true));
    if (pCpMotSe == nullptr) {
        return;
    }
    pCpMotSe->setRequest(static_cast<rSoundRequest*>(pRes), 3u);
    pRes->release();
}

void cpJobBase::setStaminaParam(MT_CTSTR tag, MT_CTSTR id) {
    cResource* pRes = sArchiveManager::getInstance()->createRes(tag, id, 1u, false);
    if (pRes == nullptr) {
        return;
    }
    mpHuman->setStaminaDecTbl(1u, static_cast<rStaminaDecTbl*>(pRes));
    pRes->release();
}

void cpJobBase::setCameraParam(MT_CTSTR tag, MT_CTSTR id) {
    uHuman* t0 = mpHuman;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->uDDOModel::mIsPlayer) {
        return;
    }
    cResource* pRes = sArchiveManager::getInstance()->createRes(tag, id, 1u, false);
    if (pRes == nullptr) {
        return;
    }
    static_cast<sCameraExt*>(sCamera::getInstance())->setParamListJob(static_cast<rCameraParamList*>(pRes));
    pRes->release();
}

void cpJobBase::setMagicChantParam(MT_CTSTR tag, MT_CTSTR id) {
    if (mpHuman->uDDOModel::mIsHumanEnemy) {
        return;
    }
    cResource* pRes = sArchiveManager::getInstance()->createRes(tag, id, 1u, false);
    if (pRes == nullptr) {
        return;
    }
    mpHuman->setMagicChantParam(static_cast<rMagicChantParam*>(pRes));
    pRes->release();
}

void cpJobBase::callbackGuardEffect(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr || pHitInfo->mpAtkModel == nullptr || pHitInfo->mpDfdModel == nullptr) {
        return;
    }
    if (pHitInfo->mpGuardInfo->mGuardDefenceResultType != 1u) {
        return;
    }
    
    sEffectExt::EfcParam param;
    MtVector3 guardPos = pHitInfo->mHitPos;
    const uModel::Joint* pJnt = pHitInfo->mpDfdModel->mJointTable[12] != 255 ? &pHitInfo->mpDfdModel->mJoint[pHitInfo->mpDfdModel->mJointTable[12]] : nullptr;
    if (pJnt != nullptr) {
        guardPos.y = pJnt->mWmat.m[3].y;
    }
    param.setPos(guardPos);
    typedef float t0 __attribute__((vector_size(16)));
    const MtVector4& row = pHitInfo->mpDfdModel->getWorldMatrix(-1).m[2];
    f32 rate = 1.0f / __builtin_sqrtf(row.x * row.x + row.y * row.y + row.z * row.z + row.w * row.w);
    t0 dir = *reinterpret_cast<const t0*>(&row) * (t0){rate, rate, rate, rate};
    param.setDir(MtVector3(dir[0], dir[1], dir[2]), 6u);
    if (!pHitInfo->mpGuardInfo->mIsJustGuardSuccess) {
        param.setAngle(pHitInfo->mpDfdModel->getAngle());
        static_cast<sEffectExt*>(sEffect::getInstance())->setCommonEffect(4, 0, param, pHitInfo->mpDfdModel, 0u);
    }
}

const MtDTI& cpJobBase::getDTI() const {
    return cpJobBase::DTI;
}

