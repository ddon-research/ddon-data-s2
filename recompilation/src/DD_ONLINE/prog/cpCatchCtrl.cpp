// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpCatchCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cCharParamEnemy.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cDelegate.h"
#include "cHitNode.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionSelect.h"
#include "cpComponent.h"
#include "cpHpDamageCtrl.h"
#include "cpInput.h"
#include "cpInvincibleCtrl.h"
#include "cpObjCollision.h"
#include "cpOmComponent.h"
#include "cpScrCollision.h"
#include "cpStateManager.h"
#include "../../generated/shared/nCatch.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAttackParam.h"
#include "rCatchInfoParam.h"
#include "rCaughtInfoParam.h"
#include "rCharParamEnemy.h"
#include "rHumanEnemyParam.h"
#include "sContextManager.h"
#include "../../XFramework/sMain.h"
#include "sSetManager.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "uHumanEnemy.h"
#include "../../XFramework/uModel.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

// Type aliases from DWARF
using CATCH_PARAM = stCatchParam;
using CAUGHT_PARAM = stCaughtParam;

static const f32 beardownTimerTbl[3][3] = {
    {0x1p+3f, 0x1.4p+3f, 0x1.4p+2f},
    {0x1.8p+3f, 0x1.ep+3f, 0x1.2p+3f},
    {0x1.8p+1f, 0x1p+2f, 0x1p+1f},
};

static const CAUGHT_PARAM caughtParamTbl[8] = {
    {4294967295, 4294967295, 4294967295, 4294967295, 4294967295},
    {101, 101, 102, 25, 25},
    {12288, 12288, 12289, 12292, 12293},
    {12294, 8217, 12295, 12298, 12299},
    {12294, 12294, 12295, 12298, 12299},
    {12294, 12294, 12300, 12303, 12304},
    {12288, 12288, 12289, 12292, 12293},
    {82, 82, 83, 86, 87},
};

static const CATCH_PARAM catchParamTbl[10] = {
    {4294967295, 4294967295, 4294967295, 4294967295, 4294967295},
    {77, 80, 79, 80, 79},
    {4159, 4161, 4163, 4164, 4164},
    {4202, 4204, 4206, 4207, 4207},
    {89, 92, 91, 92, 92},
    {4122, 4124, 4125, 4125, 4125},
    {4159, 4161, 8251, 4164, 4164},
    {4114, 4115, 4117, 4117, 4117},
    {4254, 4161, 4163, 4164, 4164},
    {4159, 4161, 16400, 4164, 4164},
};

inline cCatchInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCatchInfo::MyDTI cCatchInfo::DTI("cCatchInfo", &::MtObject::DTI, 32ul, 0u, 0u);

inline cCaughtInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCaughtInfo::MyDTI cCaughtInfo::DTI("cCaughtInfo", &::MtObject::DTI, 32ul, 0u, 0u);

inline cpCatchCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpCatchCtrl::MyDTI cpCatchCtrl::DTI("cpCatchCtrl", &::cpComponent::DTI, 240ul, 0u, 0u);

MtObject* cCatchInfo::MyDTI::newInstance() const {
    return new (16u) cCatchInfo;
}

cCatchInfo::~cCatchInfo() {
}

MtObject* cCaughtInfo::MyDTI::newInstance() const {
    return new (16u) cCaughtInfo;
}

cCaughtInfo::~cCaughtInfo() {
}

MtObject* cpCatchCtrl::MyDTI::newInstance() const {
    return new (16u) cpCatchCtrl;
}

void* cpCatchCtrl::operator new(size_t sz, u32 align) {
    return cpCatchCtrl::getAllocator()->memAlloc(sz, align, cpCatchCtrl::DTI.getID());
}

cpCatchCtrl::cpCatchCtrl() {
    mCatchType = 0;
    mpCatchInfoParam = nullptr;
    mCatchActionReq = 0xffffffff;
    mpCaughtInfoParam = nullptr;
    mCaughtActionReq = 0xffffffff;
    mBeardownEffectiveTimer = 0.0f;
    mpModel = nullptr;
}

cpCatchCtrl::~cpCatchCtrl() {
    // Approximate from the ELF
    if (mpCatchInfoParam != nullptr) {
        mpCatchInfoParam->release();
        mpCatchInfoParam = nullptr;
    }
    if (mpCaughtInfoParam == nullptr) {
        return;
    }
    mpCaughtInfoParam->release();
    mpCaughtInfoParam = nullptr;
}

void cpCatchCtrl::setResource(rCatchInfoParam* pRes) {
    if (mpCatchInfoParam != nullptr) {
        mpCatchInfoParam->release();
        mpCatchInfoParam = nullptr;
    }
    mpCatchInfoParam = pRes;
    if (pRes == nullptr) {
        return;
    }
    pRes->addRef();
}

void cpCatchCtrl::setResource(rCaughtInfoParam* pRes) {
    if (mpCaughtInfoParam != nullptr) {
        mpCaughtInfoParam->release();
        mpCaughtInfoParam = nullptr;
    }
    mpCaughtInfoParam = pRes;
    if (pRes == nullptr) {
        return;
    }
    pRes->addRef();
}

void cpCatchCtrl::setup() {
    this->cpComponent::setup();
    mpModel = static_cast<uDDOModel*>(getOwner());
    if (mpModel != nullptr) {
        if (static_cast<uDDOModel*>(getOwner())->getActionSelectPtr() != nullptr) {
            static_cast<uDDOModel*>(getOwner())->getActionSelectPtr()->callbackGetCatchAction.cDelegateCore<unsigned int, unsigned int (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpCatchCtrl::callbackGetCatchAction, "");
        }
    }
    mCatchType = 0;
    mCatchActionReq = 0xFFFFFFFF;
    mCaughtActionReq = 0xFFFFFFFF;
    mBeardownEffectiveTimer = 0.0f;
}

u32 cpCatchCtrl::callbackGetCatchAction() {
    u32 ActNo = static_cast<u32>(-1);
    if (mpModel->getActMgrPtr() == nullptr || !mActive) {
        return ActNo;
    }
    cpHpDamageCtrl* pHpDmgCtrl = mpModel->getHpDamageCtrlPtr();
    if (pHpDmgCtrl != nullptr) {
        if (pHpDmgCtrl->isRequestDie() || mpModel->isDead()) {
            mCatchActionReq = static_cast<u32>(-1);
            mCaughtActionReq = static_cast<u32>(-1);
            return ActNo;
        }
    }
    if (mpModel->getStateActionPtr() != nullptr && mpModel->getStateActionPtr()->getStateNo() == 261) {
        return ActNo;
    }
    if (mCatchActionReq != static_cast<u32>(-1) && mCaughtActionReq != static_cast<u32>(-1)) {
        cContextInterface& pCtx = mpModel->mContextInterface;
        if ((pCtx.getCatchType() & 0x7f) != nCatch::CATCH_TYPE_NOTHING) {
            mCatchActionReq = static_cast<u32>(-1);
        } else {
            mCaughtActionReq = static_cast<u32>(-1);
        }
    }
    ActNo = mCatchActionReq;
    if (mCaughtActionReq != static_cast<u32>(-1)) {
        ActNo = mCaughtActionReq;
    }
    mCatchActionReq = static_cast<u32>(-1);
    mCaughtActionReq = static_cast<u32>(-1);
    return ActNo;
}

void cpCatchCtrl::setupContextCatchCtrl(bool recvFlag) {
    uDDOModel* t0 = mpModel;
    u8 catchType = cContextInterface::getCatchType(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
    mCatchType = catchType & 127;
    u8 t1 = cContextInterface::getCatchType(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
    if (static_cast<signed char>(catchType) > -1) {
        mCatchInfo.mCatchType = t1 & 127;
        mCatchInfo.mCatchUid = cContextInterface::getCatchTargetUID(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
        mCatchInfo.mJointNo = cContextInterface::getCatchJointNo(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
        MtVector3 frame72(cContextInterface::getCatchHitPos(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter));
        mCatchInfo.mHitPos.x = frame72.x;
        mCatchInfo.mHitPos.y = frame72.y;
        mCatchInfo.mHitPos.z = frame72.z;
        mCatchInfo.mHitPos.pad_ = 0.0f;
    } else {
        mCaughtInfo.mCatchType = t1 & 127;
        mCaughtInfo.mCatchUid = cContextInterface::getCatchTargetUID(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
        mCaughtInfo.mJointNo = cContextInterface::getCatchJointNo(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
    }
}

void cpCatchCtrl::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

void cpCatchCtrl::callbackCatchHit(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    const cHitNode* pAtkNode = pHitInfo->mpAtkNode;
    if (pAtkNode == nullptr) {
        return;
    }
    const cAttackParam* pAtkParam = pAtkNode->getAttackParam();
    if (pAtkParam == nullptr || pAtkParam->mAttackID != 0) {
        return;
    }
    uDDOModel* pAtk = pHitInfo->mpAtkModel;
    if (pAtk != nullptr && pAtk->isShlBase()) {
        uShlBase* pShl = static_cast<uShlBase*>(pAtk);
        if (pShl->isOwnerCatch()) {
            pAtk = pShl->getOwner();
        }
    }
    if (mpModel->getObjCollisionPtr() != nullptr) {
        if (mpModel->getObjCollisionPtr()->mHitGroup == 0) {
            catchHitGroupPlayer(pHitInfo, pAtk, pAtkParam);
        } else {
            catchHitGroupOther(pHitInfo, pAtk, pAtkParam);
        }
    }
}

bool cpCatchCtrl::catchHitGroupPlayer(cHitInfo* pHitInfo, uDDOModel* pAtk, const cAttackParam* pAtkParam) {
    if (pHitInfo == nullptr || pAtk == nullptr) {
        return false;
    }
    if (!pAtk->isEnable()) {
        return false;
    }
    if (pAtkParam == nullptr) {
        return false;
    }
    if (!mpModel->isMaster()) {
        return false;
    }
    if (pAtk->getTarget() != mpModel) {
        return false;
    }
    if ((pAtkParam->mCatchFlag2 & 0x2) != 0) {
        if (!mpModel->isObjStatus(512)) {
            return false;
        }
    }
    if ((pAtkParam->mCatchFlag2 & 0x4) != 0) {
        if (mpModel->isObjStatus(2)) {
            return false;
        }
    }
    cCatchInfoParam* prCip = nullptr;
    if (pAtk->getCatchCtrlPtr() != nullptr) {
        prCip = pAtk->getCatchCtrlPtr()->getCatchInfoParam(pAtkParam->mCatchType);
    }
    if (prCip == nullptr) {
        return false;
    }
    if (mCaughtInfo.mCatchType != 0) {
        return false;
    }
    if (!isCatch(static_cast<u8>(prCip->mCatchType))) {
        return false;
    }
    cContextInterface& pCtx = pAtk->mContextInterface;
    if (pAtk->getCatchCtrlPtr() != nullptr) {
        if (pAtk->getCatchCtrlPtr()->mCatchInfo.mCatchType != 0) {
            return false;
        }
        if (pAtk->getCatchCtrlPtr()->mCaughtInfo.mCatchType != 0) {
            return false;
        }
    }
    pAtk->setTarget(mpModel);
    pCtx.setIsCatchHit();
    pCtx.setCatchType(static_cast<u8>(prCip->mCatchType));
    pCtx.setCatchTargetUID(mpModel->getUnitParam());
    pCtx.setCatchJointNo(static_cast<u8>(prCip->mConstJointNo));
    pCtx.setCatchHitPos(pHitInfo->mHitPos);
    if (checkClutched(static_cast<u8>(prCip->mCatchType), *pAtk, pHitInfo->mHitPos)) {
        setClutched(static_cast<u8>(prCip->mCatchType), pAtk->getUnitParam(), static_cast<u8>(prCip->mConstJointNo));
    }
    return true;
}

bool cpCatchCtrl::catchHitGroupOther(cHitInfo* pHitInfo, uDDOModel* pAtk, const cAttackParam* pAtkParam) {
    if (!pHitInfo || !pAtk || !pAtkParam || !pAtk->isEnable()) {
        return false;
    }
    if (!pAtk->isMaster()) {
        return false;
    }
    if ((pAtkParam->mCatchFlag2 & 0x2) != 0) {
        if (!mpModel->isObjStatus(512)) {
            return false;
        }
    }
    if ((pAtkParam->mCatchFlag2 & 0x4) != 0) {
        if (mpModel->isObjStatus(2)) {
            return false;
        }
    }
    if (pAtk->getCatchCtrlPtr() == nullptr) {
        return false;
    }
    cCatchInfoParam* prCip = pAtk->getCatchCtrlPtr()->getCatchInfoParam(pAtkParam->mCatchType);
    if (prCip == nullptr) {
        return false;
    }
    if (mCaughtInfo.mCatchType != 0) {
        return false;
    }
    if (!isCatch(static_cast<u8>(prCip->mCatchType))) {
        return false;
    }
    cContextInterface& pCtx = pAtk->mContextInterface;
    if (pAtk->getCatchCtrlPtr() != nullptr) {
        if (pAtk->getCatchCtrlPtr()->mCatchInfo.mCatchType != 0) {
            return false;
        }
        if (pAtk->getCatchCtrlPtr()->mCaughtInfo.mCatchType != 0) {
            return false;
        }
    }
    pAtk->setTarget(mpModel);
    pCtx.setIsCatchHit();
    pCtx.setCatchType(static_cast<u8>(prCip->mCatchType));
    pCtx.setCatchTargetUID(mpModel->getUnitParam());
    pCtx.setCatchJointNo(static_cast<u8>(prCip->mConstJointNo));
    pCtx.setCatchHitPos(pHitInfo->mHitPos);
    return true;
}

bool cpCatchCtrl::isCatch(u8 catchType) {
    if (catchType != 10) {
        if (mpModel != nullptr && mpModel->isEnable() && (mpModel->isEnemy() || mpModel->isHumanEnemy())) {
            u64 ost = mpModel->getObjStatus();
            if ((ost & 1ul) == 0 || (ost & 0x1000200ul) == 0) {
                return false;
            }
        }
    }
    if (mpModel != nullptr && mpModel->isEnable() && mpModel->isEnemy()) {
        if (static_cast<uEnemy*>(mpModel)->isHangedEnemy()) {
            return false;
        }
    }
    if (mpModel != nullptr && mpModel->isEnable()) {
        if (mpModel->isDead()) {
            return false;
        }
    }
    if (mpModel != nullptr && mpModel->getInvincibleCtrlPtr() != nullptr) {
        if (mpModel->getInvincibleCtrlPtr()->isInvTypeActive(nObjCollision::INV_TYPE_NO_DAMAGE)) {
            return false;
        }
    }
    if (mpModel != nullptr && mpModel->isEnable()) {
        if (mpModel->isAbnormalConditionActive(4109u) || mpModel->isAbnormalConditionActive(4107u) || mpModel->isAbnormalConditionActive(4106u) || mpModel->isAbnormalConditionActive(4126u)) {
            return false;
        }
    }
    return getCaughtInfoParam(catchType) != nullptr;
}

bool cpCatchCtrl::checkClutched(u8 catchType, uDDOModel& Catcher, MtVector3& hitPos) {
    bool result = false;
    do {
    if (mpModel != nullptr && mpModel->isEnable()) {
        if (!mpModel->isMaster()) {
            break;
        }
        cpHpDamageCtrl* pHpDmgCtrl = mpModel->getHpDamageCtrlPtr();
        if (pHpDmgCtrl != nullptr) {
            if (pHpDmgCtrl->isRequestDie() || mpModel->isDead()) {
                break;
            }
        }
        if (mpModel->isOmModel()) {
            cpActionManager* pc_act = mpModel->getActMgrPtr();
            if (pc_act != nullptr && pc_act->getActionNo() != 1) {
                break;
            }
        }
        cpCatchCtrl* pCatchCtrl = Catcher.getCatchCtrlPtr();
        if (pCatchCtrl != nullptr) {
            cCatchInfoParam* prCip = pCatchCtrl->getCatchInfoParam(catchType);
            if (prCip != nullptr && prCip->mIsCheckSlaveDist) {
                MtVector3 dist = hitPos - mpModel->getWorldPos();
                if (dist.length() > prCip->mCheckSlaveDist) {
                    break;
                }
            }
        }
    }
    if (mCaughtInfo.getCatchType() == nCatch::CATCH_TYPE_NOTHING) {
        bool isExist = mCaughtInfo.getCatchUid() != Catcher.getUnitParam();
        result = isExist;
    }
    } while (false);
    return result;
}

void cpCatchCtrl::setClutched(u8 catchType, u32 uniqId, u8 jointNo) {
    mCaughtInfo.setCatchType(catchType & 0x7f);
    mCaughtInfo.setCatchUid(uniqId);
    mCaughtInfo.setCatchJointNo(jointNo);
    if (mpModel != nullptr && mpModel->isEnable()) {
        if (mCatchInfo.mCatchType != 0) {
            forceCancel();
            cContextInterface& pCtx = mpModel->mContextInterface;
            pCtx.setCatchType(catchType | 0x80);
            pCtx.setCatchTargetUID(uniqId);
            pCtx.setCatchJointNo(jointNo);
        }
        mCatchType = catchType & 0x7f;
        if (mpModel->isMaster()) {
            mCaughtActionReq = 0xFFFFFFFF;
            if (!mpModel->mIsCharacter) {
                cContextInterface& pCtx = mpModel->mContextInterface;
                pCtx.setIsCaughtResult();
                pCtx.setCatchType(catchType | 0x80);
                pCtx.setCatchTargetUID(uniqId);
                pCtx.setCatchJointNo(jointNo);
                return;
            }
            if (mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_DMG_CONST, nullptr, false)) {
                if (mpCaughtInfoParam != nullptr && mCatchType < nCatch::CATCH_TYPE_NUM) {
                    cCaughtInfoParam* pCaip = getCaughtInfoParam(mCatchType);
                    if (pCaip != nullptr) {
                        if (pCaip->mCaughtActionTblNo < 8) {
                            mCaughtActionReq = caughtParamTbl[pCaip->mCaughtActionTblNo].getActNoStart();
                        } else {
                            mCaughtActionReq = 0xFFFFFFFF;
                        }
                    }
                }
                cContextInterface& pCtx = mpModel->mContextInterface;
                pCtx.setCatchType(catchType | 0x80);
                pCtx.setCatchTargetUID(uniqId);
                pCtx.setCatchJointNo(jointNo);
            }
        }
    }
}

f32 cpCatchCtrl::getCatchLoopTimer() {
    if (this->mCatchType != 0u) {
        const cCatchInfoParam* pParam = this->getCatchInfoParam(this->mCatchType);
        if (pParam != nullptr) {
            return pParam->mLoopTimer;
        }
    }
    return 0.0f;
}

nCatch::BEARDOWN_EFFECTIVE cpCatchCtrl::getBeardownEffective() {
    if (mpModel != nullptr) {
        if (mpModel->isEnable()) {
            if (mpModel->mIsEnemy) {
                if (static_cast<uEnemy*>(mpModel)->getCharaParamEnemy() != nullptr) {
                    if (static_cast<uEnemy*>(mpModel)->getCharaParamEnemy()->getCharParamEnemy() != nullptr) {
                        return static_cast<nCatch::BEARDOWN_EFFECTIVE>(static_cast<uEnemy*>(mpModel)->getCharaParamEnemy()->getCharParamEnemy()->mBeardownEffective);
                    }
                }
            }
        }
    }
    return nCatch::BEARDOWN_EFFECTIVE_NOTHING;
}

__attribute__((weak)) void cpCatchCtrl::setBeardownEffectiveTimer() {
    DDON_STUB("cpCatchCtrl::setBeardownEffectiveTimer")
    /* stub */
}

void cpCatchCtrl::updateBeardownEffectiveTimer() {
    if (mCaughtInfo.mCatchType != 1) {
        return;
    }
    mBeardownEffectiveTimer = mBeardownEffectiveTimer - sMain::getInstance()->mDeltaTime;
    if (0.0f > mBeardownEffectiveTimer) {
        mBeardownEffectiveTimer = 0.0f;
    }
}

void cpCatchCtrl::setLeverGachaPoint() {
    if (mpModel->mGuardComponent.mpInput != nullptr) {
        uBaseModel* t0 = sSetManager::getInstance()->getLayoutUnit(mCaughtInfo.getCatchUid());
        if (t0 != nullptr) {
            if (t0->isEnable()) {
                cpCatchCtrl* v0_10 = static_cast<uDDOModel*>(t0)->getCatchCtrlPtr();
                if (v0_10 != nullptr) {
                    if (v0_10->mpCatchInfoParam != nullptr) {
                        u8 v0_11 = mCaughtInfo.mCatchType;
                        u32 v0_12 = v0_10->mpCatchInfoParam->getDataNum();
                        if (v0_12 != 0) {
                            for (unsigned int i0_3 = 0;;) {
                                cCatchInfoParam* t2 = v0_10->mpCatchInfoParam->getData(i0_3);
                                if (t2 != nullptr) {
                                    if (t2->mCatchType == v0_11) {
                                        mpModel->getInputPtr()->initLeverGacha(t2->mLeverGachaPoint);
                                        return;
                                    }
                                }
                                if ((i0_3 + 1u) < v0_12) {
                                    i0_3 += 1u;
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void cpCatchCtrl::updateLeverGacha() {
    if (this->mpModel->getInputPtr() == nullptr) {
        return;
    }
    uDDOModel* pModel = static_cast<uDDOModel*>(static_cast<sSetManager*>(sSetManager::getInstance())->getLayoutUnit(this->mCaughtInfo.getCatchUid()));
    if (pModel != nullptr && pModel->isEnable() && pModel->isObjStatus(0x8000000ul)) {
        this->mpModel->getInputPtr()->checkLeverGacha();
    }
}

void cpCatchCtrl::forceCancel() {
    if (mCatchInfo.mCatchType == 0) {
        return;
    }
    mpModel->setTarget(static_cast<uDDOModel*>(nullptr));
    mCatchType = 0;
    mCatchInfo.mCatchType = 0;
    mCatchInfo.mReleaseType = 0;
    mCatchInfo.mCatchUid = 0;
    mCatchInfo.mJointNo = 0xFF;
    mCatchInfo.mHitPos.x = MtVector3::Zero.x;
    mCatchInfo.mHitPos.y = MtVector3::Zero.y;
    mCatchInfo.mHitPos.z = MtVector3::Zero.z;
    mCatchInfo.mHitPos.pad_ = 0.0f;
    uDDOModel* t0 = mpModel;
    cContextInterface::setCatchType(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, static_cast<u8>(0));
    cContextInterface::setCatchTargetUID(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, mCatchInfo.getCatchUid());
    cContextInterface::setCatchJointNo(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, mCatchInfo.mJointNo);
}

bool cpCatchCtrl::checkCaught() {
    uDDOModel* pCatch = static_cast<uDDOModel*>(sSetManager::getInstance()->getLayoutUnit(mCaughtInfo.getCatchUid()));
    if (pCatch != nullptr) {
        if (pCatch->isEnable()) {
            if (pCatch->getStateActionPtr() != nullptr) {
                s32 state = pCatch->getStateActionPtr()->getStateNo();
                if (state != 262) {
                    if (state == 264) {
                        if (pCatch->getCatchCtrlPtr() != nullptr) {
                            return pCatch->getCatchCtrlPtr()->mCatchInfo.getCatchUid() == mpModel->mUnitParam;
                        }
                    }
                } else {
                    if (pCatch->getCatchCtrlPtr() != nullptr) {
                        return pCatch->getCatchCtrlPtr()->mCatchInfo.getCatchUid() == mpModel->mUnitParam;
                    }
                }
                return false;
            }
        }
    }
    return false;
}

void cpCatchCtrl::setCaught() {
    if (mpModel->isMaster() && mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_DMG_CONST, nullptr, false)) {
        callbackSetCaught();
        cCaughtInfoParam* pCaip = getCaughtInfoParam(mCaughtInfo.getCatchType());
        if (pCaip != nullptr) {
            if (pCaip->mCaughtActionTblNo < 8 && mpModel->isCharacter()) {
                mCaughtActionReq = caughtParamTbl[pCaip->mCaughtActionTblNo].getActNoSuccess();
            } else {
                mCaughtActionReq = static_cast<u32>(-1);
            }
        }
        cContextInterface& pCtx = mpModel->getContextInterface();
        pCtx.setCatchType(mCaughtInfo.getCatchType() | 0x80);
        pCtx.setCatchTargetUID(mCaughtInfo.getCatchUid());
        pCtx.setCatchJointNo(mCaughtInfo.getCatchJointNo());
    }
}

bool cpCatchCtrl::checkCatch(u8 catchType, u32 uniqId) {
    return mCaughtInfo.mCatchUid == uniqId;
}

void cpCatchCtrl::setCatch(u8 catchType, u32 uniqId) {
    if (mpModel != nullptr && mpModel->isEnable()) {
        cpHpDamageCtrl* pHpDmgCtrl = mpModel->getHpDamageCtrlPtr();
        if (pHpDmgCtrl != nullptr) {
            if (pHpDmgCtrl->isRequestDie() || mpModel->isDead()) {
                return;
            }
        }
    }
    mCatchType = catchType;
    cCatchInfoParam* prCip = getCatchInfoParam(catchType);
    u8 jointNo = prCip != nullptr ? prCip->mConstJointNo : 0xff;
    mCatchInfo.setCatchType(catchType);
    mCatchInfo.setCatchUid(uniqId);
    mCatchInfo.setCatchJointNo(jointNo);
    if (mpModel != nullptr && mpModel->isEnable() && mpModel->isMaster() && prCip != nullptr) {
        mCatchActionReq = -1;
        if (prCip->mCatchActionTblNo < sizeof(catchParamTbl) / sizeof(catchParamTbl[0])) {
            mCatchActionReq = catchParamTbl[prCip->mCatchActionTblNo].getActNoSuccess();
        } else {
            mCaughtActionReq = -1;
        }
        cContextInterface& pCtx = mpModel->getContextInterface();
        pCtx.setCatchType(catchType);
        pCtx.setCatchTargetUID(uniqId);
        pCtx.setCatchJointNo(jointNo);
    }
}

void cpCatchCtrl::setFailed() {
    mCatchType = 0;
    mCatchInfo.mCatchType = 0;
    mCatchInfo.mReleaseType = 0;
    mCatchInfo.mCatchUid = 0;
    mCatchInfo.mJointNo = 0xFF;
    mCatchInfo.mHitPos.x = MtVector3::Zero.x;
    mCatchInfo.mHitPos.y = MtVector3::Zero.y;
    mCatchInfo.mHitPos.z = MtVector3::Zero.z;
    mCatchInfo.mHitPos.pad_ = 0.0f;
    uDDOModel* t0 = mpModel;
    cContextInterface::setIsCatchHit(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
    cContextInterface::setCatchType(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, mCatchInfo.mCatchType);
    cContextInterface::setCatchTargetUID(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, mCatchInfo.getCatchUid());
    cContextInterface::setCatchJointNo(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, mCatchInfo.mJointNo);
}

u32 cpCatchCtrl::getActNoRelease() {
    u32 v3_10;
    if (mpCatchInfoParam == nullptr) {
        v3_10 = 0xFFFFFFFF;
    } else {
        u8 v0_11 = mCatchInfo.mCatchType;
        u32 v0_10 = mpCatchInfoParam->getDataNum();
        if (v0_10 == 0) {
            v3_10 = 0xFFFFFFFF;
        } else {
            for (unsigned int i0_3 = 0;;) {
                cCatchInfoParam* t0 = mpCatchInfoParam->getData(i0_3);
                if (t0 != nullptr) {
                    if (t0->mCatchType == v0_11) {
                        if (t0->mCatchActionTblNo > 9u) {
                            v3_10 = 0xFFFFFFFF;
                        } else {
                            v3_10 = catchParamTbl[t0->mCatchActionTblNo].stCatchParam::getActNoRelease();
                        }
                        return v3_10;
                    }
                }
                if ((i0_3 + 1u) < v0_10) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
            v3_10 = 0xFFFFFFFF;
        }
    }
    return v3_10;
}

bool cpCatchCtrl::checkCancel() {
    if (mpModel != nullptr && mpModel->isEnable() && !mpModel->isMaster()) {
        return false;
    }
    bool result = true;
    nCatch::RELEASE_TYPE type = nCatch::RELEASE_TYPE_CANCEL;
    uDDOModel* pCaught = nullptr;
    if (mpModel != nullptr && mpModel->isEnable()) {
        pCaught = mpModel->getTarget();
    }
    if (pCaught != nullptr && pCaught->isEnable() && pCaught->getStateActionPtr() != nullptr) {
        s32 state = pCaught->getStateActionPtr()->getStateNo();
        if (state == 263 || state == 265) {
            result = false;
        } else if (pCaught->isDead()) {
            type = nCatch::RELEASE_TYPE_TGT_DEAD;
        }
    }
    if (result) {
        mCatchInfo.setReleaseType(type);
    }
    return result;
}

void cpCatchCtrl::setCancel() {
    if (mpModel != nullptr && mpModel->isEnable() && mpModel->isMaster()) {
        mCatchActionReq = 0xffffffff;
        u8 releaseType = mCatchInfo.getReleaseType();
        cCatchInfoParam* prCip = getCatchInfoParam(mCatchInfo.mCatchType);
        if (prCip != nullptr) {
            if (prCip->mCatchActionTblNo < sizeof(catchParamTbl) / sizeof(catchParamTbl[0])) {
                if (releaseType == 2) {
                    mCatchActionReq = catchParamTbl[prCip->mCatchActionTblNo].getActNoTgtDead();
                } else {
                    mCatchActionReq = catchParamTbl[prCip->mCatchActionTblNo].getActNoCancel();
                }
            } else {
                mCatchActionReq = 0xffffffff;
            }
        }
        mpModel->setTarget(nullptr);
        mCatchType = 0;
        mCatchInfo.reset();
        cContextInterface& pCtx = mpModel->mContextInterface;
        pCtx.setIsCatchHit();
        pCtx.setCatchType(mCatchInfo.mCatchType);
        pCtx.setCatchTargetUID(mCatchInfo.getCatchUid());
        pCtx.setCatchJointNo(mCatchInfo.mJointNo);
    }
}

__attribute__((weak)) bool cpCatchCtrl::checkEscape() {
    DDON_STUB("cpCatchCtrl::checkEscape")
    return {};
}

void cpCatchCtrl::setEscape() {
    bool isSendCatchInfo = false;
    u8 escapeType = mCaughtInfo.getEscapeType();
    u8 catchType = mCaughtInfo.mCatchType;
    if (escapeType != nCatch::ESCAPE_TYPE_NOTHING) {
        if (escapeType == nCatch::ESCAPE_TYPE_ERASE) {
            releaseConstrain();
        }
        mCaughtInfo.reset();
        isSendCatchInfo = true;
    }
    if (isSendCatchInfo) {
        cContextInterface& pCtx = mpModel->getContextInterface();
        pCtx.setIsCaughtResult();
        pCtx.setCatchType(mCaughtInfo.mCatchType);
        pCtx.setCatchTargetUID(mCaughtInfo.getCatchUid());
        pCtx.setCatchJointNo(mCaughtInfo.mJointNo);
    }
    mCaughtActionReq = 0xFFFFFFFF;
    cCaughtInfoParam* prCip = getCaughtInfoParam(catchType);
    if (prCip != nullptr) {
        if (prCip->mCaughtActionTblNo < 8) {
            if (escapeType == nCatch::ESCAPE_TYPE_ESCAPE) {
                mCaughtActionReq = caughtParamTbl[prCip->mCaughtActionTblNo].getActNoEscape();
            } else {
                mCaughtActionReq = caughtParamTbl[prCip->mCaughtActionTblNo].getActNoCancel();
            }
        } else {
            mCaughtActionReq = 0xFFFFFFFF;
        }
    }
    if (mpModel->isEnemy() || mpModel->isHumanEnemy()) {
        bool isSleep = mpModel->isAbnormalConditionActive(nObjCondition::OCD_BAD_SLEEP);
        bool isFaint = mpModel->isAbnormalConditionActive(nObjCondition::OCD_BAD_FAINT);
        if (isSleep || isFaint) {
            u32 ActNo = 0xFFFFFFFF;
            if (mpModel->isEnemy()) {
                switch (static_cast<uEnemy*>(mpModel)->getDownDir()) {
                case nEnemy::DOWN_DIR_UTSUBUSE:
                    ActNo = 8234;
                    break;
                case nEnemy::DOWN_DIR_AOMUKE:
                    ActNo = 8235;
                    break;
                case nEnemy::DOWN_DIR_LEFT:
                    ActNo = 8237;
                    break;
                case nEnemy::DOWN_DIR_RIGHT:
                    ActNo = 8236;
                    break;
                default:
                    ActNo = 8235;
                    break;
                }
            }
            if (mpModel->isHumanEnemy()) {
                ActNo = nHuman::ACT_DOWN;
            }
            mCaughtActionReq = ActNo;
        }
    }
    mCatchType = nCatch::CATCH_TYPE_NOTHING;
}

void cpCatchCtrl::releaseConstrain() {
    MtVector3 myPos = mpModel->getWorldPos();
    bool existConstPos = false;
    if (mpModel->getParent() != nullptr) {
        if (mpModel->getParent()->isKindOf(uDDOModel::DTI)) {
            uDDOModel* pMod = static_cast<uDDOModel*>(mpModel->getParent());
            if (pMod != nullptr) {
                cpScrCollision* pScrCol = pMod->getScrCollisionPtr();
                if (pScrCol != nullptr && pScrCol->isActive()) {
                    MtVector3 offset = (pScrCol->mCap.p0 + pScrCol->mCap.p1) * 0.5f;
                    mpModel->mOldPos = offset.transform(pMod->getWorldMatrix(-1));
                    existConstPos = true;
                } else {
                    uModel::Joint* pJnt = pMod->getJointFromNo(0);
                    if (pJnt != nullptr) {
                        mpModel->mOldPos = pJnt->getWorldPos();
                        existConstPos = true;
                    }
                }
            }
        }
    }
    if (!existConstPos) {
        cContextInterface& ctx = mpModel->getContextInterface();
        MtVector3 safePos = ctx.getLastSafePos();
        if (safePos == MtVector3::Zero) {
            safePos = myPos;
        }
        mpModel->mOldPos = safePos;
    }
    mpModel->setPos(myPos);
    mpModel->setParent(nullptr, -1);
    mpModel->mMoveVelStartPos = myPos;
    if (!mpModel->mIsOmModel) {
        MtMatrix mat = mpModel->getWorldMatrix(-1);
        MtQuaternion quat;
        quat.setRotationMatrix(mat);
        mpModel->setQuat(quat);
    }
    u32 flags = mpModel->mParentFlags;
    flags |= 2;
    mpModel->setParentFlags(flags);
    if (!mpModel->isMaster()) {
        if (!mpModel->isDDOModelFlag(1)) {
            mpModel->onDDOModelFlag(1);
        }
    }
}

void cpCatchCtrl::forceEscape() {
    if (mCaughtInfo.mCatchType == 0) {
        return;
    }
    mCaughtInfo.mCatchType = 0;
    mCaughtInfo.mEscapeType = 0;
    mCaughtInfo.mCatchUid = 0;
    mCaughtInfo.mJointNo = 0xFF;
    mCaughtInfo.mHitPos.x = MtVector3::Zero.x;
    mCaughtInfo.mHitPos.y = MtVector3::Zero.y;
    mCaughtInfo.mHitPos.z = MtVector3::Zero.z;
    mCaughtInfo.mHitPos.pad_ = 0.0f;
    mCatchType = 0;
    uDDOModel* t0 = mpModel;
    cContextInterface::setCatchType(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, static_cast<u8>(0));
    cContextInterface::setCatchTargetUID(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, mCaughtInfo.getCatchUid());
    cContextInterface::setCatchJointNo(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, mCaughtInfo.mJointNo);
}

void cpCatchCtrl::disconnectEscape() {
    if (mCaughtInfo.mCatchType == 0) {
        return;
    }
    mCaughtInfo.mCatchType = 0;
    mCaughtInfo.mEscapeType = 0;
    mCaughtInfo.mCatchUid = 0;
    mCaughtInfo.mJointNo = 0xFF;
    mCaughtInfo.mHitPos.x = MtVector3::Zero.x;
    mCaughtInfo.mHitPos.y = MtVector3::Zero.y;
    mCaughtInfo.mHitPos.z = MtVector3::Zero.z;
    mCaughtInfo.mHitPos.pad_ = 0.0f;
    mCatchType = 0;
    uDDOModel* t0 = mpModel;
    cContextInterface::setIsCaughtResult(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
    cContextInterface::setCatchType(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, mCaughtInfo.mCatchType);
    cContextInterface::setCatchTargetUID(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, mCaughtInfo.getCatchUid());
    cContextInterface::setCatchJointNo(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, mCaughtInfo.mJointNo);
}

void cpCatchCtrl::setConstrain() {
    uDDOModel* pCatch = static_cast<uDDOModel*>(sSetManager::getInstance()->getLayoutUnit(mCaughtInfo.getCatchUid()));
    if (pCatch != nullptr && pCatch->isEnable() && pCatch->getCatchCtrlPtr() != nullptr) {
        cCatchInfoParam* pCip = pCatch->getCatchCtrlPtr()->getCatchInfoParam(mCaughtInfo.mCatchType);
        if (pCip != nullptr && pCip->mIsConst) {
            cCaughtInfoParam* pCaip = getCaughtInfoParam(mCaughtInfo.mCatchType);
            if (pCip->mRevAdjust && !mpModel->getScrCollisionPtr()->isSleep()) {
                if (mpModel->getScrCollisionPtr()->isHitLand() || mpModel->getScrCollisionPtr()->isHitLandOld()) {
                    MtVector3 pos = mpModel->getWorldPos();
                    if (pCaip != nullptr) {
                        pos -= pCaip->mConstOffsetPos;
                        pCatch->setPos(pos);
                        pCatch->updateWorldMatrix();
                    }
                }
            }
            mpModel->setParent(pCatch, mCaughtInfo.mJointNo);
            if (pCaip != nullptr) {
                MtVector3 pos = pCaip->mConstOffsetPos;
                mpModel->setPos(pos);
                mpModel->mMoveVelStartPos = pos;
                MtVector3 angle;
                angle.x = pCaip->mConstOffsetAngle.x * 0.0174532942f;
                angle.y = pCaip->mConstOffsetAngle.y * 0.0174532942f;
                angle.z = pCaip->mConstOffsetAngle.z * 0.0174532942f;
                mpModel->setAngle(angle);
                if (pCip->mConstScaleOff) {
                    u32 flags = mpModel->getParentFlags();
                    flags &= ~uCoord::PARENT_SCALE;
                    mpModel->setParentFlags(flags);
                }
            }
        }
        if (!mpModel->isMaster()) {
            mpModel->onDDOModelFlag(1);
        }
    } else if (!mpModel->isMaster()) {
        cContextInstance* pInst = sContextManager::getInstance()->getContextInstFromUniqueId(mCaughtInfo.getCatchUid());
        if (pInst != nullptr) {
            MtVector3 pos = cContextInterface::getNetPos(pInst, nullptr);
            mpModel->setPos(pos);
            f32 dir = cContextInterface::getNetDir(pInst, nullptr);
            mpModel->setAngle(dir);
        }
    }
}

void cpCatchCtrl::setDispCheck() {
    if (mpModel->isMaster()) {
        return;
    }
    if (sContextManager::getInstance()->getContextInstFromUniqueId(mCatchInfo.getCatchUid()) != nullptr) {
        return;
    }
    mpModel->mDDOModelFlag = mpModel->mDDOModelFlag & 0xFFFFFFFEu;
}

void cpCatchCtrl::throwOm() {
    if (!mpModel->isOmModel()) {
        return;
    }
    if (!mpModel->isMaster()) {
        return;
    }
    
    cContextInterface& pCtx = mpModel->mContextInterface;
    uModel::Joint* pjoi = nullptr;
    if (mpModel->getParent() != nullptr) {
        uModel* pParent = static_cast<uModel*>(mpModel->getParent());
        pjoi = pParent->getJointFromNo(mCaughtInfo.mJointNo);
        if (pjoi != nullptr) {
            pCtx.setOmReleaseAngle(pParent->getAngle().y);
            pCtx.setOmReleaseQuat(pjoi->getQuat());
            pCtx.setOmReleasePos(pjoi->getWorldPos());
    
            mpModel->setVelocity(nDDOMath::calcVelocityXZ(1.0f, pCtx.getOmReleaseAngle()));
            mpModel->setQuat(pjoi->getQuat());
        }
    }
    
    mCaughtInfo.reset();
    setCatchType(0);
    
    pCtx.setIsCaughtResult();
    pCtx.setCatchType(mCaughtInfo.mCatchType);
    pCtx.setCatchTargetUID(mCaughtInfo.getCatchUid());
    pCtx.setCatchJointNo(mCaughtInfo.mJointNo);
    
    releaseConstrain();
    
    cpActionManager* pc_act = mpModel->getActMgrPtr();
    pc_act->setAction(cpOmCarrying::ACT_THROW, false, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    
    pCtx.setNetPos(mpModel->getWorldPos());
    pCtx.setNetDir(mpModel->getAngle().y);
    pCtx.setIsOmReleaseThrow(true);
}

void cpCatchCtrl::setThrowOm() {
    if (!mpModel->mIsOmModel) {
        return;
    }
    uBaseModel* t0 = sSetManager::getInstance()->getLayoutUnit(mCaughtInfo.getCatchUid());
    mpModel->getCatchCtrlPtr()->releaseConstrain();
    uDDOModel* t2 = mpModel;
    MtVector3 frame72(cContextInterface::getOmReleasePos(t2->mContextInterface.mpContextInstance, t2->mContextInterface.mpContextCharacter));
    t2->mPos.x = frame72.x;
    t2->mPos.y = frame72.y;
    t2->mPos.z = frame72.z;
    t2->mPos.pad_ = 0.0f;
    uDDOModel* t3 = mpModel;
    f32 t4 = cContextInterface::getOmReleaseAngle(t2->mContextInterface.mpContextInstance, t2->mContextInterface.mpContextCharacter);
    MtVector3 frame88(nDDOMath::calcVelocityXZ(1.0f, t4));
    t3->mVelocity.x = frame88.x;
    t3->mVelocity.y = frame88.y;
    t3->mVelocity.z = frame88.z;
    t3->mVelocity.pad_ = 0.0f;
    uDDOModel* t5 = mpModel;
    MtQuaternion frame104(cContextInterface::getOmReleaseQuat(t2->mContextInterface.mpContextInstance, t2->mContextInterface.mpContextCharacter));
    t5->mQuat = frame104;
    cpActionManager* pc_act = mpModel->getActMgrPtr();
    pc_act->setAction(3u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    if (t0 == nullptr) {
        return;
    }
    if (t0->isEnable()) {
        uDDOModel* pParent = static_cast<uDDOModel*>(t0);
        pParent->getCatchCtrlPtr()->forceCancel();
    }
}

void cpCatchCtrl::putOm() {
    if (mpModel->isOmModel() == false) {
        return;
    }
    if (mpModel->isMaster() == false) {
        return;
    }
    releaseConstrain();
    mCaughtInfo.reset();
    setCatchType(nCatch::CATCH_TYPE_NOTHING);
    cContextInterface& pCtx = mpModel->mContextInterface;
    pCtx.setIsCaughtResult();
    pCtx.setCatchType(mCaughtInfo.mCatchType);
    pCtx.setCatchTargetUID(mCaughtInfo.getCatchUid());
    pCtx.setCatchJointNo(mCaughtInfo.mJointNo);
    pCtx.setOmReleaseAngle(mpModel->getAngle().y);
    mpModel->setPos(pCtx.getOmReleasePos());
    cpActionManager* pc_act = mpModel->getActMgrPtr();
    pc_act->setAction(cpOmCarrying::ACT_PUT, false, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    pCtx.setNetPos(mpModel->getWorldPos());
    pCtx.setNetDir(mpModel->getAngle().y);
    pCtx.setIsOmReleasePut(true);
}

void cpCatchCtrl::setPutOm() {
    if (!mpModel->mIsOmModel) {
        return;
    }
    uBaseModel* t0 = sSetManager::getInstance()->getLayoutUnit(mCaughtInfo.getCatchUid());
    mpModel->getCatchCtrlPtr()->releaseConstrain();
    uDDOModel* t2 = mpModel;
    MtVector3 frame72(cContextInterface::getOmReleasePos(t2->mContextInterface.mpContextInstance, t2->mContextInterface.mpContextCharacter));
    t2->mPos.x = frame72.x;
    t2->mPos.y = frame72.y;
    t2->mPos.z = frame72.z;
    t2->mPos.pad_ = 0.0f;
    uDDOModel* t3 = mpModel;
    t3->setAngle(cContextInterface::getOmReleaseAngle(t2->mContextInterface.mpContextInstance, t2->mContextInterface.mpContextCharacter));
    cpActionManager* pc_act = mpModel->getActMgrPtr();
    pc_act->setAction(4u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    if (t0 == nullptr) {
        return;
    }
    if (t0->isEnable()) {
        uDDOModel* pParent = static_cast<uDDOModel*>(t0);
        pParent->getCatchCtrlPtr()->forceCancel();
    }
}

bool cpCatchCtrl::isOwnerBeaDown() const {
    if (mpModel != nullptr) {
        if (mCatchType == 1) {
            return mpModel->getActionStateNo() == 265;
        }
    }
    return false;
}

const MtDTI& cpCatchCtrl::getDTI() const {
    return cpCatchCtrl::DTI;
}

void cpCatchCtrl::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

const MtDTI& cCatchInfo::getDTI() const {
    return cCatchInfo::DTI;
}

const MtDTI& cCaughtInfo::getDTI() const {
    return cCaughtInfo::DTI;
}

