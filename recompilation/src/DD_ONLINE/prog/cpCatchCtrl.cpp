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

const MtDTI& cCatchInfo::getDTI() const {
    return cCatchInfo::DTI;
}

cCatchInfo::~cCatchInfo() {
}

inline cCatchInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCatchInfo::MyDTI cCatchInfo::DTI("cCatchInfo", &::MtObject::DTI, 32ul, 0u, 0u);

MtObject* cCatchInfo::MyDTI::newInstance() const {
    return new (16u) cCatchInfo;
}

const MtDTI& cCaughtInfo::getDTI() const {
    return cCaughtInfo::DTI;
}

cCaughtInfo::~cCaughtInfo() {
}

inline cCaughtInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCaughtInfo::MyDTI cCaughtInfo::DTI("cCaughtInfo", &::MtObject::DTI, 32ul, 0u, 0u);

MtObject* cCaughtInfo::MyDTI::newInstance() const {
    return new (16u) cCaughtInfo;
}

const MtDTI& cpCatchCtrl::getDTI() const {
    return cpCatchCtrl::DTI;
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

void cpCatchCtrl::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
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

bool cpCatchCtrl::isCatch(u8 catchType) {
    // Approximate from the ELF
    uDDOModel* v0_1 = mpModel;
    if (catchType != 10) {
        if (v0_1 != nullptr) {
            if (v0_1->isEnable()) {
                if ((v0_1->mUnitId & 1026u) != 0) {
                    if ((v0_1->mObjStatus & 1ul) != 0) {
                        if ((v0_1->mObjStatus & 0x1000200ul) == 0) {
                            return false;
                        } else {
                            goto region_4546da;
                        }
                    } else {
                        return false;
                    }
                }
            } else {
                goto region_4546da;
            }
        } else {
            goto region_4547e0;
        }
    }
    if (v0_1 == nullptr) {
        goto region_4547e0;
    }
    region_4546da:;
    uDDOModel* v2_4;
    if (v0_1->isEnable()) {
        if (v0_1->mIsEnemy) {
            if (static_cast<uEnemy*>(v0_1)->isHangedEnemy()) {
                return false;
            }
            v2_4 = mpModel;
        } else {
            v2_4 = v0_1;
        }
    } else {
        v2_4 = v0_1;
    }
    uDDOModel* v3_4;
    if (v2_4 != nullptr) {
        if (v2_4->isEnable()) {
            if (v2_4->isDead()) {
                return false;
            } else {
                if (mpModel == nullptr) {
                    goto region_4547e0;
                } else {
                    v3_4 = mpModel;
                }
            }
        } else {
            v3_4 = v2_4;
        }
    } else {
        goto region_4547e0;
    }
    uDDOModel* v4_4;
    if (v3_4->getInvincibleCtrlPtr() != nullptr) {
        if (v3_4->getInvincibleCtrlPtr()->isInvTypeActive(nObjCollision::INV_TYPE_NO_DAMAGE)) {
            return false;
        }
        v4_4 = mpModel;
    } else {
        v4_4 = v3_4;
    }
    if (v4_4 != nullptr) {
        if (v4_4->isEnable()) {
            if (v4_4->isAbnormalConditionActive(4109u)) {
                return false;
            } else {
                if (mpModel->isAbnormalConditionActive(4107u)) {
                    return false;
                } else {
                    if (mpModel->isAbnormalConditionActive(4106u)) {
                        return false;
                    } else {
                        if (mpModel->isAbnormalConditionActive(4126u)) {
                            return false;
                        }
                    }
                }
            }
        }
    }
    region_4547e0:;
    cCaughtInfoParam* v8_0;
    if (mpCaughtInfoParam == nullptr) {
        v8_0 = nullptr;
    } else {
        u32 v6_9 = mpCaughtInfoParam->getDataNum();
        if (v6_9 == 0) {
            v8_0 = nullptr;
        } else {
            for (unsigned int i6_2 = 0;;) {
                cCaughtInfoParam* t0 = mpCaughtInfoParam->getData(i6_2);
                if (t0 != nullptr) {
                    if (t0->mCatchType == catchType) {
                        v8_0 = t0;
                        break;
                    }
                }
                if ((i6_2 + 1u) < v6_9) {
                    i6_2 += 1u;
                } else {
                    v8_0 = nullptr;
                    break;
                }
            }
        }
    }
    return v8_0 != nullptr;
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

bool cpCatchCtrl::checkCatch(u8 catchType, u32 uniqId) {
    return mCaughtInfo.mCatchUid == uniqId;
}

__attribute__((weak)) void cpCatchCtrl::setCatch(u8 catchType, u32 uniqId) {
    DDON_STUB("cpCatchCtrl::setCatch")
    /* stub */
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

__attribute__((weak)) bool cpCatchCtrl::checkClutched(u8 catchType, uDDOModel& Catcher, MtVector3& hitPos) {
    DDON_STUB("cpCatchCtrl::checkClutched")
    return {};
}

__attribute__((weak)) void cpCatchCtrl::setClutched(u8 catchType, u32 uniqId, u8 jointNo) {
    DDON_STUB("cpCatchCtrl::setClutched")
    /* stub */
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

__attribute__((weak)) void cpCatchCtrl::setCaught() {
    DDON_STUB("cpCatchCtrl::setCaught")
    /* stub */
}

__attribute__((weak)) bool cpCatchCtrl::checkEscape() {
    DDON_STUB("cpCatchCtrl::checkEscape")
    return {};
}

__attribute__((weak)) void cpCatchCtrl::setEscape() {
    DDON_STUB("cpCatchCtrl::setEscape")
    /* stub */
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

void cpCatchCtrl::setDispCheck() {
    if (mpModel->isMaster()) {
        return;
    }
    if (sContextManager::getInstance()->getContextInstFromUniqueId(mCatchInfo.getCatchUid()) != nullptr) {
        return;
    }
    mpModel->mDDOModelFlag = mpModel->mDDOModelFlag & 0xFFFFFFFEu;
}

__attribute__((weak)) void cpCatchCtrl::setConstrain() {
    DDON_STUB("cpCatchCtrl::setConstrain")
    /* stub */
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

__attribute__((weak)) void cpCatchCtrl::throwOm() {
    DDON_STUB("cpCatchCtrl::throwOm")
    /* stub */
}

__attribute__((weak)) void cpCatchCtrl::putOm() {
    DDON_STUB("cpCatchCtrl::putOm")
    /* stub */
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

__attribute__((weak)) u32 cpCatchCtrl::callbackGetCatchAction() {
    DDON_STUB("cpCatchCtrl::callbackGetCatchAction")
    return {};
}

__attribute__((weak)) bool cpCatchCtrl::catchHitGroupPlayer(cHitInfo* pHitInfo, uDDOModel* pAtk, const cAttackParam* pAtkParam) {
    DDON_STUB("cpCatchCtrl::catchHitGroupPlayer")
    return {};
}

__attribute__((weak)) bool cpCatchCtrl::catchHitGroupOther(cHitInfo* pHitInfo, uDDOModel* pAtk, const cAttackParam* pAtkParam) {
    DDON_STUB("cpCatchCtrl::catchHitGroupOther")
    return {};
}

bool cpCatchCtrl::isOwnerBeaDown() const {
    if (mpModel != nullptr) {
        if (mCatchType == 1) {
            return mpModel->getActionStateNo() == 265;
        }
    }
    return false;
}

inline cpCatchCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpCatchCtrl::MyDTI cpCatchCtrl::DTI("cpCatchCtrl", &::cpComponent::DTI, 240ul, 0u, 0u);

MtObject* cpCatchCtrl::MyDTI::newInstance() const {
    return new (16u) cpCatchCtrl;
}

