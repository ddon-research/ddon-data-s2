// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <ymath.h>
#include "cpJob02.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "cCharParamEnemy.h"
#include "cContext.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cDelegate.h"
#include "cHitGeom.h"
#include "cHitInfoAfter.h"
#include "cHitNode.h"
#include "cHumanActId.h"
#include "cHumanAction.h"
#include "cOcdBase.h"
#include "cOcdCustomReqInfo.h"
#include "../../XFramework/cResource.h"
#include "cShlNotifyInfo.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpComponent.h"
#include "cpHeadCtrl.h"
#include "cpHmHeadCtrl.h"
#include "cpHpDamageCtrl.h"
#include "cpInput.h"
#include "cpJobBase.h"
#include "cpKeyCommand.h"
#include "cpLockOn.h"
#include "cpLockOnTargetManager.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpRootComponent.h"
#include "cpScrCollision.h"
#include "cpShlShotCtrl.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "nKeyCommand.h"
#include "nObjCondition.h"
#include "rAttackParam.h"
#include "../../XFramework/rSoundRequest.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sLockOnManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCamera.h"
#include "uCameraGame.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "uJobEquip.h"
#include "../../XFramework/uModel.h"
#include "uShlBakuensen.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

nKeyCommand::stKeyCommand Job02BaseActCommand[34] = {
    {8242, 4294967295, 10, 1, 4, 2, 0, 3, 4, 1, 66, 0, 255, false},
    {8237, 4294967295, 10, 1, 4, 2, 0, 3, 4, 1, 66, 0, 255, false},
    {8238, 4294967295, 10, 1, 4, 2, 0, 3, 4, 1, 66, 0, 255, false},
    {8241, 4294967295, 10, 1, 4, 2, 0, 3, 4, 1, 66, 0, 255, false},
    {8239, 4294967295, 10, 1, 4, 2, 0, 3, 4, 1, 66, 0, 255, false},
    {8240, 4294967295, 10, 1, 4, 2, 0, 3, 4, 1, 66, 0, 255, false},
    {8231, 4294967295, 10, 1, 4, 2, 0, 3, 4, 1, 66, 0, 255, false},
    {8232, 4294967295, 10, 1, 4, 2, 0, 3, 4, 1, 66, 0, 255, false},
    {8203, 4294967295, 10, 1, 1, 2, 0, 3, 4, 1, 47, 0, 255, false},
    {8204, 4294967295, 10, 1, 4, 2, 0, 3, 4, 1, 47, 0, 255, false},
    {8201, 4294967295, 15, 1, 0, 1, 0, 7, 8, 0, 0, 0, 255, false},
    {8194, 8193, 1, 1, 0, 1, 4294967296, 1, 2, 0, 0, 0, 255, false},
    {8228, 8227, 1, 1, 0, 1, 4294967296, 9, 10, 0, 57, 0, 255, false},
    {8227, 8226, 1, 1, 0, 1, 4294967296, 9, 10, 0, 57, 0, 255, false},
    {8226, 8225, 1, 1, 0, 1, 4294967296, 9, 10, 0, 57, 0, 255, false},
    {8225, 8192, 1, 1, 0, 1, 4294967296, 9, 10, 0, 57, 0, 255, false},
    {8193, 8192, 1, 1, 0, 1, 4294967296, 1, 2, 0, 0, 0, 255, false},
    {8192, 4294967295, 1, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8196, 8195, 0, 0, 0, 1, 0, 65535, 65535, 0, 0, 2, 255, true},
    {8195, 4294967295, 2, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8198, 8220, 1, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8198, 8197, 1, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8220, 8213, 1, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8220, 8214, 1, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8197, 4294967295, 1, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8211, 4294967295, 12, 1, 0, 1, 0, 1, 2, 1, 0, 0, 255, false},
    {8212, 4294967295, 12, 1, 0, 2, 0, 1, 2, 1, 0, 0, 255, false},
    {8221, 8213, 2, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8221, 8214, 2, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8199, 4294967295, 2, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8224, 8223, 0, 0, 0, 32, 0, 65535, 65535, 0, 0, 2, 255, true},
    {8223, 4294967295, 1, 1, 0, 32, 0, 1, 2, 1, 0, 0, 255, false},
    {195, 4294967295, 24, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job02CustomSkillCommand[62] = {
    {4294967295, 4294967295, 3, 1, 0, 2, 0, 65535, 65535, 4, 69, 0, 11, false},
    {4294967295, 4294967295, 3, 1, 0, 32, 0, 65535, 65535, 4, 69, 0, 11, false},
    {4096, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 1, false},
    {4099, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 2, false},
    {4101, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 3, false},
    {4104, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 4, false},
    {4106, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 5, false},
    {4107, 4294967295, 3, 1, 0, 2, 0, 5, 6, 0, 0, 0, 5, false},
    {4112, 4294967295, 3, 1, 0, 1, 0, 65535, 65535, 0, 68, 0, 6, false},
    {4112, 4294967295, 3, 1, 0, 2, 0, 65535, 65535, 0, 68, 0, 6, false},
    {4111, 4294967295, 3, 1, 0, 1, 0, 65535, 65535, 0, 68, 0, 6, false},
    {4111, 4294967295, 3, 1, 0, 2, 0, 65535, 65535, 0, 68, 0, 6, false},
    {4110, 4294967295, 3, 1, 0, 1, 0, 65535, 65535, 0, 68, 0, 6, false},
    {4110, 4294967295, 3, 1, 0, 2, 0, 65535, 65535, 0, 68, 0, 6, false},
    {4116, 4294967295, 3, 1, 0, 2, 0, 5, 6, 0, 0, 0, 7, false},
    {4113, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 7, false},
    {4120, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 67, 0, 8, false},
    {4119, 4294967295, 3, 1, 0, 1, 0, 5, 6, 1, 0, 0, 8, false},
    {4122, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 9, false},
    {4125, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 10, false},
    {4130, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 69, 0, 11, false},
    {4128, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 11, false},
    {4131, 4294967295, 3, 1, 0, 1, 0, 7, 8, 0, 0, 0, 12, false},
    {4131, 8201, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 12, false},
    {4132, 4294967295, 3, 1, 0, 1, 0, 65535, 65535, 1, 70, 0, 12, false},
    {4136, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 13, false},
    {4137, 4294967295, 3, 1, 0, 2, 0, 5, 6, 0, 71, 0, 13, false},
    {4154, 4151, 3, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4141, 3, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4154, 4151, 38, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4141, 38, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4152, 4141, 33, 1, 0, 2, 0, 3, 4, 0, 0, 0, 14, false},
    {4151, 4142, 3, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4142, 38, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4152, 4142, 33, 1, 0, 2, 0, 3, 4, 0, 0, 0, 14, false},
    {4151, 4143, 3, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4143, 38, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4152, 4143, 33, 1, 0, 2, 0, 3, 4, 0, 0, 0, 14, false},
    {4151, 4144, 3, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4144, 38, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4152, 4144, 33, 1, 0, 2, 0, 3, 4, 0, 0, 0, 14, false},
    {4151, 4145, 3, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4145, 38, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4152, 4145, 33, 1, 0, 2, 0, 3, 4, 0, 0, 0, 14, false},
    {4151, 4146, 3, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4147, 3, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4148, 3, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4149, 3, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4150, 3, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4146, 38, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4147, 38, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4148, 38, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4149, 38, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4151, 4150, 38, 1, 0, 2, 0, 9, 10, 0, 0, 0, 14, false},
    {4152, 4146, 33, 1, 0, 2, 0, 3, 4, 0, 0, 0, 14, false},
    {4152, 4147, 33, 1, 0, 2, 0, 3, 4, 0, 0, 0, 14, false},
    {4152, 4148, 33, 1, 0, 2, 0, 3, 4, 0, 0, 0, 14, false},
    {4152, 4149, 33, 1, 0, 2, 0, 3, 4, 0, 0, 0, 14, false},
    {4152, 4150, 33, 1, 0, 2, 0, 3, 4, 0, 0, 0, 14, false},
    {4140, 4294967295, 3, 1, 0, 2, 0, 5, 6, 0, 72, 0, 14, false},
    {4139, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 14, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommandForFunction Job02FuncCommandTbl[2] = {
    {13, 3, 1, static_cast<nKeyCommand::KEY_CMD_FUNC_SP>(10), 11},
    {-1, 0, 0, static_cast<nKeyCommand::KEY_CMD_FUNC_SP>(4294967295), 255},
};

const MtDTI& cpJob02::getDTI() const {
    return cpJob02::DTI;
}

void* cpJob02::operator new(size_t sz, u32 align) {
    return cpJob02::getAllocator()->memAlloc(sz, align, cpJob02::DTI.getID());
}

cpJob02::cpJob02() {
    DDON_STUB("cpJob02::cpJob02")
    /* stub */
}

cpJob02::~cpJob02() {
    // Approximate from the ELF
}

__attribute__((weak)) void cpJob02::setup() {
    DDON_STUB("cpJob02::setup")
    /* stub */
}

void cpJob02::before() {
    this->cpJobBase::before();
    if ((mpHuman->mObjStatus & 2ul) != 0) {
        return;
    }
    mSeocndJumpCount = 0;
    mAirCountCS13 = 0;
    mAirCountCS14 = 0;
}

void cpJob02::update() {
    // Approximate from the ELF
    this->cpJobBase::update();
    mKaenkoromoInfo.update(*mpHuman);
    updateLookAtPos();
    updateLockOnMode();
    uHuman* t0 = mpHuman;
    if (mCustom06WaitTime > 0.0f) {
        mCustom06WaitTime = mCustom06WaitTime - t0->mDeltaTime;
        if (0.0f > mCustom06WaitTime) {
            mCustom06WaitTime = 0.0f;
        }
    }
    if (!t0->isMaster()) {
        return;
    }
    if ((t0->uDDOModel::mUnitId & 8u) == 0) {
        return;
    }
    if (!mIsCs10HitCamera) {
        return;
    }
    mCs10HitCameraTimer = mCs10HitCameraTimer - mpHuman->mDeltaTime;
    if (0.0f >= mCs10HitCameraTimer) {
        mIsCs10HitCamera = false;
        mCs10HitCameraTimer = 0.0f;
        if (sGame::getInstance()->mCharData.mCharData.mOption.mIsCamDrama) {
            mpHuman->mCameraExPos.x = mCs10HitPos.x;
            mpHuman->mCameraExPos.y = mCs10HitPos.y;
            mpHuman->mCameraExPos.z = mCs10HitPos.z;
            mpHuman->mCameraExPos.pad_ = 0.0f;
            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(103u, static_cast<const uDDOModel*>(mpHuman), false);
        }
    }
}

void cpJob02::updatePtr() {
    this->cpJobBase::updatePtr();
    if (mpWire != nullptr) {
        if (!mpWire->isEnable()) {
            mpWire = nullptr;
        }
    }
    if (mpShlBakuensen == nullptr) {
        return;
    }
    if (mpShlBakuensen->isEnable()) {
        return;
    }
    mpShlBakuensen = nullptr;
}

void cpJob02::reset() {
    this->cpJobBase::reset();
    if (mpWire == nullptr) {
        return;
    }
    mpWire->kill();
    mpWire = nullptr;
}

__attribute__((weak)) void cpJob02::setupJobData() {
    DDON_STUB("cpJob02::setupJobData")
    /* stub */
}

void cpJob02::setupJobDataSafeArea() {
    createWireModel("job02safe");
}

void cpJob02::compMoveAfter() {
    if (mCheckPhase == 0) {
        if (mPullUpInfo.mInfoArray.elems[0].mIsEnable) {
            mCheckPhase = 1;
        }
    }
    if ((mpHuman->mObjStatus & 1ul) == 0) {
        return;
    }
    mAirKamaeNaoshiCnt = 0;
}

void cpJob02::kill() {
    if (mpWire == nullptr) {
        return;
    }
    mpWire->kill();
    mpWire = nullptr;
}

__attribute__((weak)) void cpJob02::init() {
    DDON_STUB("cpJob02::init")
    /* stub */
}

void cpJob02::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mWireHitPos.x = offset.x + mWireHitPos.x;
    mWireHitPos.y = offset.y + mWireHitPos.y;
    mWireHitPos.z = offset.z + mWireHitPos.z;
    mLookAtPos.x = offset.x + mLookAtPos.x;
    mLookAtPos.y = offset.y + mLookAtPos.y;
    mLookAtPos.z = offset.z + mLookAtPos.z;
}

__attribute__((weak)) void cpJob02::callbackCatch(cHitInfo* pHitInfo) {
}

__attribute__((weak)) void cpJob02::callbackCatch_Shl(cShlNotifyInfo* pInfo) {
    const cAttackParam* pAtkParam = *reinterpret_cast<const cAttackParam* const*>(reinterpret_cast<const char*>(pInfo) + 0x8);
    uDDOModel* pDfdModel = *reinterpret_cast<uDDOModel* const*>(reinterpret_cast<const char*>(pInfo) + 0x18);
    MtVector3 hitPos = *reinterpret_cast<const MtVector3*>(reinterpret_cast<const char*>(pInfo) + 0x30);
    callbackCatch_sub(pAtkParam, pDfdModel, hitPos);
}

__attribute__((weak)) void cpJob02::callbackDamage(cHitInfo* pHitInfo) {
}

void cpJob02::callbackAttack(cHitInfo* pHitInfo) {
    // Approximate from the ELF
    uHuman* t0 = mpHuman;
    if (t0 != nullptr) {
        if (t0->isMaster()) {
            if ((t0->uDDOModel::mUnitId & 8u) != 0) {
                if (!mIsCs10HitCamera) {
                    if (mpHuman->getActMgrPtr()->getActionNo() == 4126) {
                        mCs10HitPos.x = pHitInfo->mHitPos.x;
                        mCs10HitPos.y = pHitInfo->mHitPos.y;
                        mCs10HitPos.z = pHitInfo->mHitPos.z;
                        mCs10HitPos.pad_ = 0.0f;
                    }
                }
            }
        }
        uHuman* t1 = mpHuman;
        if (t1->isMaster()) {
            if ((t1->uDDOModel::mUnitId & 8u) != 0) {
                u32 t2 = mpHuman->getActMgrPtr()->getActionNo();
                if ((t2 - 8192u) <= 2u) {
                    nDDOUtility::requestOnTutorialFlg(6);
                }
                if ((t2 - 8195u) <= 1u) {
                    nDDOUtility::requestOnTutorialFlg(7);
                }
                if ((t2 - 8199u) <= 1u) {
                    nDDOUtility::requestOnTutorialFlg(8);
                }
            }
        }
    }
}

__attribute__((weak)) void cpJob02::callbackAttackTest(cHitInfo* pHitInfo) {
    if (mpHuman != nullptr) {
        uDDOModel* pDfdModel = pHitInfo->mpDfdModel;
        const cAttackParam* pAtkParam = pHitInfo->mpAtkNode->getAttackParam();
        MtVector3 hitPos(pHitInfo->mHitPos);
        callbackCatch_sub(pAtkParam, pDfdModel, hitPos);
    }
}

void cpJob02::callbackDamageTest(cHitInfo* pHitInfo) {
    // Approximate from the ELF
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->mGuardComponent.mpActMgr != nullptr) {
        if (mpHuman->mGuardComponent.mpActMgr->getActionNo() == 4101) {
            mIsAvoid_CS03 = true;
            uHuman* t0 = mpHuman;
            if (t0->isMaster()) {
                if ((t0->uDDOModel::mUnitId & 8u) != 0) {
                    if (mpHuman->getActMgrPtr()->getActionNo() == 8201) {
                        nDDOUtility::requestOnTutorialFlg(66);
                    }
                }
            }
        } else {
            uHuman* t0 = mpHuman;
            if (t0->isMaster()) {
                if ((t0->uDDOModel::mUnitId & 8u) != 0) {
                    if (mpHuman->getActMgrPtr()->getActionNo() == 8201) {
                        nDDOUtility::requestOnTutorialFlg(66);
                    }
                }
            }
        }
    } else {
        uHuman* t0 = mpHuman;
        if (t0->isMaster()) {
            if ((t0->uDDOModel::mUnitId & 8u) != 0) {
                if (mpHuman->getActMgrPtr()->getActionNo() == 8201) {
                    nDDOUtility::requestOnTutorialFlg(66);
                }
            }
        }
    }
}

void cpJob02::callbackCaughtTest(cHitInfo* pHitInfo) {
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    if (mpHuman->mGuardComponent.mpActMgr->getActionNo() != 4101) {
        return;
    }
    mIsAvoid_CS03 = true;
}

void cpJob02::callbackCreateShl(uShlBase* pShl) {
    // Approximate from the ELF
    if (pShl != nullptr) {
        const MtDTI& t0 = pShl->getDTI();
        MT_CTSTR v0_1 = uShlBakuensen::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                if (mpShlBakuensen != nullptr) {
                    mpShlBakuensen->kill();
                    mpShlBakuensen = nullptr;
                }
                mpShlBakuensen = static_cast<uShlBakuensen*>(pShl);
                mIsBakuensenSet = true;
                return;
            }
        }
    }
}

void cpJob02::callbackOcdSeal() {
    mKaenkoromoInfo.clear(*mpHuman);
}

__attribute__((weak)) void cpJob02::checkReplaceInfo(cHitInfoAfter& HitInfo) {
    DDON_STUB("cpJob02::checkReplaceInfo")
    /* stub */
}

bool cpJob02::checkCndEnableDelayCombo() const {
    // Approximate from the ELF
    if (mpHuman != nullptr) {
        nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(8225u, nHuman::JOB_ID_02);
        unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
        if (t0 != 0) {
            if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) > 9) {
                return false;
            } else {
                u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                u32 t2 = nHuman::getNormalSkillIdArrayIndex(skillID);
                return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 40)) + (static_cast<unsigned long>(t2) * 4)) + 3176)) != 0;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

__attribute__((weak)) void cpJob02::updateLookAtPos() {
    DDON_STUB("cpJob02::updateLookAtPos")
    /* stub */
}

__attribute__((weak)) void cpJob02::updateLockOnMode() {
    DDON_STUB("cpJob02::updateLockOnMode")
    /* stub */
}

bool cpJob02::isCheckLockOnModeActPal() const {
    // Approximate from the ELF
    uHuman* t0 = mpHuman;
    if (t0->isMaster()) {
        if ((t0->uDDOModel::mUnitId & 8u) != 0) {
            if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
                return false;
            } else {
                u32 ActNo = mpHuman->getActMgrPtr()->getActionNo();
                if (static_cast<int>(ActNo) <= 8210) {
                    if ((ActNo - 29u) > 1u) {
                        if (ActNo != 195) {
                            return ((!static_cast<sGUIExt*>(sGUI::getInstance())->mIsEnableMenuUI && ((mpHuman->mObjStatus & 41012ul) == 0)) || mIsLockOnMode) && !mIsLockOnMode;
                        }
                    }
                    return ((((mpHuman->mObjStatus & 41012ul) == 0) && ((static_cast<unsigned long>(static_cast<sGUIExt*>(sGUI::getInstance())->mIsEnableMenuUI) | 1) == 0)) || mIsLockOnMode) && !mIsLockOnMode;
                } else {
                    if ((ActNo - 8211u) <= 6u) {
                        if (((79ul >> static_cast<unsigned long>((ActNo - 8211u) & 31u)) & 1ul) != 0) {
                            return ((((mpHuman->mObjStatus & 41012ul) == 0) && ((static_cast<unsigned long>(static_cast<sGUIExt*>(sGUI::getInstance())->mIsEnableMenuUI) | 1) == 0)) || mIsLockOnMode) && !mIsLockOnMode;
                        }
                    }
                    return ((!static_cast<sGUIExt*>(sGUI::getInstance())->mIsEnableMenuUI && ((mpHuman->mObjStatus & 41012ul) == 0)) || mIsLockOnMode) && !mIsLockOnMode;
                }
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

__attribute__((weak)) const cpLockOn::cLockOnTarget* cpJob02::getLockonTarget(f32 range, f32 angle) {
    DDON_STUB("cpJob02::getLockonTarget")
    return nullptr;
}

__attribute__((weak)) f32 cpJob02::getWireLookAtLength() const {
    DDON_STUB("cpJob02::getWireLookAtLength")
    return {};
}

__attribute__((weak)) f32 cpJob02::getWireLockRange() const {
    DDON_STUB("cpJob02::getWireLockRange")
    return {};
}

f32 cpJob02::getWireLockAngle(bool isWide) const {
    if (isWide) {
        return mpHuman->getJobAdjustParam(31u);
    } else {
        return mpHuman->getJobAdjustParam(32u);
    }
}

bool cpJob02::checkSkillLevel(s32 ActNo, nHuman::HM_SKILL_LV skillLv) const {
    // Approximate from the ELF
    if (mpHuman != nullptr) {
        nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId((ActNo == 8203) ? 8204u : static_cast<unsigned int>(ActNo), nHuman::JOB_ID_02);
        unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
        if (t0 != 0) {
            if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) <= 9) {
                u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                u32 t2 = nHuman::getNormalSkillIdArrayIndex(skillID);
                nHuman::HM_SKILL_LV SkillLv = static_cast<nHuman::HM_SKILL_LV>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 40)) + (static_cast<unsigned long>(t2) * 4)) + 3176));
                return static_cast<int>(SkillLv) >= static_cast<int>(skillLv);
            }
        }
        return static_cast<int>(skillLv) <= 0;
    } else {
        return false;
    }
}

bool cpJob02::checkTransCS06(s32 ActNo) {
    // Approximate from the ELF
    if (mpHuman != nullptr) {
        if (mpHuman->isDead()) {
            return false;
        } else {
            if (0.0f >= mCustom06WaitTime) {
                if (mpHuman->isCanCustomCancelAction()) {
                    if (ActNo != 4112) {
                        if (ActNo == 4111) {
                            return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpHuman) + 8945)) & 32) >> 5);
                        } else {
                            if ((ActNo == 4110) && (((mpHuman->mObjStatus >> 8) & 32ul) == 0)) {
                                return (mpHuman->mObjStatus & 4ul) == 0;
                            }
                            return false;
                        }
                    } else {
                        if ((mpHuman->mObjStatus & 4ul) != 0) {
                            nHuman::CUSTOM_SKILL_ENUM skillID = cHumanActId::getCustomSkillId(4110u, nHuman::JOB_ID_02);
                            unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
                            if (t0 != 0) {
                                if (static_cast<int>(skillID) <= 20) {
                                    if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) > 9) {
                                        return false;
                                    } else {
                                        u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                                        u32 t2 = nHuman::getCustomSkillIdArrayIndex(skillID);
                                        return static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 80)) + (static_cast<unsigned long>(t2) * 4)) + 2376)) > 5;
                                    }
                                } else {
                                    return false;
                                }
                            } else {
                                return false;
                            }
                        } else {
                            return false;
                        }
                    }
                } else {
                    return false;
                }
            } else {
                return false;
            }
        }
    } else {
        return false;
    }
}

void cpJob02::setCS06WaitTimer(nHuman::HM_SKILL_LV skillLv) {
    // Approximate from the ELF
    switch (static_cast<unsigned int>(skillLv - 1)) {
        case 0:
        {
            mCustom06WaitTime = mpHuman->getJobAdjustParam(59u);
            break;
        }
        case 1:
        {
            mCustom06WaitTime = mpHuman->getJobAdjustParam(60u);
            break;
        }
        case 2:
        {
            mCustom06WaitTime = mpHuman->getJobAdjustParam(61u);
            break;
        }
        case 3:
        {
            mCustom06WaitTime = mpHuman->getJobAdjustParam(62u);
            break;
        }
        case 4:
        {
            mCustom06WaitTime = mpHuman->getJobAdjustParam(63u);
            break;
        }
        case 5:
        {
            mCustom06WaitTime = mpHuman->getJobAdjustParam(64u);
            break;
        }
        case 6:
        {
            mCustom06WaitTime = mpHuman->getJobAdjustParam(65u);
            break;
        }
        case 7:
        {
            mCustom06WaitTime = mpHuman->getJobAdjustParam(66u);
            break;
        }
        case 8:
        {
            mCustom06WaitTime = mpHuman->getJobAdjustParam(67u);
            break;
        }
        case 9:
        {
            mCustom06WaitTime = mpHuman->getJobAdjustParam(68u);
            break;
        }
        default:
        {
            break;
        }
    }
}

f32 cpJob02::getCS06WaitTimeMax() const {
    // Approximate from the ELF
    nHuman::CUSTOM_SKILL_ENUM skillID = cHumanActId::getCustomSkillId(4110u, nHuman::JOB_ID_02);
    unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
    if (t0 != 0) {
        if (static_cast<int>(skillID) <= 20) {
            if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) <= 9) {
                u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                nHuman::HM_SKILL_LV SkillLv = static_cast<nHuman::HM_SKILL_LV>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 80)) + (static_cast<unsigned long>(nHuman::getCustomSkillIdArrayIndex(skillID)) * 4)) + 2376));
                switch (static_cast<unsigned int>(SkillLv - 1)) {
                    case 0:
                    {
                        return mpHuman->getJobAdjustParam(59u);
                    }
                    case 1:
                    {
                        return mpHuman->getJobAdjustParam(60u);
                    }
                    case 2:
                    {
                        return mpHuman->getJobAdjustParam(61u);
                    }
                    case 3:
                    {
                        return mpHuman->getJobAdjustParam(62u);
                    }
                    case 4:
                    {
                        return mpHuman->getJobAdjustParam(63u);
                    }
                    case 5:
                    {
                        return mpHuman->getJobAdjustParam(64u);
                    }
                    case 6:
                    {
                        return mpHuman->getJobAdjustParam(65u);
                    }
                    case 7:
                    {
                        return mpHuman->getJobAdjustParam(66u);
                    }
                    case 8:
                    {
                        return mpHuman->getJobAdjustParam(67u);
                    }
                    case 9:
                    {
                        return mpHuman->getJobAdjustParam(68u);
                    }
                    default:
                    {
                        return mpHuman->getJobAdjustParam(59u);
                    }
                }
            } else {
                return mpHuman->getJobAdjustParam(59u);
            }
        } else {
            return mpHuman->getJobAdjustParam(59u);
        }
    } else {
        return mpHuman->getJobAdjustParam(59u);
    }
}

bool cpJob02::checkForceTransCS12() {
    // Approximate from the ELF
    if (mpHuman != nullptr) {
        if (mpHuman->getActMgrPtr()->getActionNo() == 4131) {
            return false;
        } else {
            if (mpHuman->getActMgrPtr()->getActionNo() == 4133) {
                return false;
            } else {
                if ((mpHuman->mObjStatus & 4ul) != 0) {
                    return false;
                } else {
                    if (mpHuman->isCanCustomCancelAction()) {
                        nHuman::CUSTOM_SKILL_ENUM skillID = cHumanActId::getCustomSkillId(4131u, nHuman::JOB_ID_02);
                        unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
                        if (t0 != 0) {
                            if (static_cast<int>(skillID) <= 20) {
                                if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) > 9) {
                                    return false;
                                } else {
                                    u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                                    u32 t2 = nHuman::getCustomSkillIdArrayIndex(skillID);
                                    return static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 80)) + (static_cast<unsigned long>(t2) * 4)) + 2376)) > 5;
                                }
                            } else {
                                return false;
                            }
                        } else {
                            return false;
                        }
                    } else {
                        return false;
                    }
                }
            }
        }
    } else {
        return false;
    }
}

bool cpJob02::isCanSecondJump() const {
    f32 t0 = mpHuman->getJobAdjustParam(94u);
    return mSeocndJumpCount < static_cast<unsigned int>(static_cast<long>(t0));
}

void cpJob02::setupKaenKoromo(f32 time, u32 skillLv) {
    mKaenkoromoInfo.setup(*mpHuman, time, skillLv);
    uHuman* t0 = mpHuman;
    nHumanActUtility::reqSetSynchronizeEffect(t0, t0->getCustomEffectEpvIndex(nHuman::CUSTOM_SKILL_ID_11), 0x2000000000000ul, 1u, 0, 0, -1, MtVector3::Zero);
}

void cpJob02::clearKaenKoromo() {
    mKaenkoromoInfo.clear(*mpHuman);
}

bool cpJob02::isSetBakuensen() const {
    return mIsBakuensenSet && (mpShlBakuensen != nullptr);
}

void cpJob02::igniteBakuensenShl() {
    if (mIsBakuensenSet) {
        if (mpShlBakuensen != nullptr) {
            mpShlBakuensen->requestIgnite();
        }
    }
    mIsBakuensenSet = false;
    mpShlBakuensen = nullptr;
}

__attribute__((weak)) void cpJob02::callbackCatch_sub(const cAttackParam* pAttackParam, uDDOModel* pDfdModel, const MtVector3& hitPos) {
    DDON_STUB("cpJob02::callbackCatch_sub")
    /* stub */
}

__attribute__((weak)) void cpJob02::createWireModel(MT_CTSTR jobTag) {
    DDON_STUB("cpJob02::createWireModel")
    /* stub */
}

__attribute__((weak)) bool cpJob02::calcHitPos(const cHitGeom* pGeom, const MtVector3& pos, MtVector3* pPos, MtVector3* pNormal) {
    DDON_STUB("cpJob02::calcHitPos")
    return {};
}

void cpJob02::onCs10HitCamera() {
    mIsCs10HitCamera = true;
    mCs10HitCameraTimer = mpHuman->getJobAdjustParam(126u);
}

bool cpJob02::isCanAirCS13() const {
    f32 t0 = mpHuman->getJobAdjustParam(127u);
    return mAirCountCS13 < static_cast<unsigned int>(static_cast<long>(t0));
}

bool cpJob02::isCanAirCS14() const {
    f32 t0 = mpHuman->getJobAdjustParam(137u);
    return mAirCountCS14 < static_cast<unsigned int>(static_cast<long>(t0));
}

void cpJob02::callbackCSChange() {
    mKaenkoromoInfo.clear(*mpHuman);
}

inline cpJob02::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob02::MyDTI cpJob02::DTI("cpJob02", &::cpJobBase::DTI, 400ul, 0u, 0u);

__attribute__((weak)) MtObject* cpJob02::MyDTI::newInstance() const {
    DDON_STUB("cpJob02::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cpJob02::cPullUpInfo::getDTI() const {
    return cpJob02::cPullUpInfo::DTI;
}

inline cpJob02::cPullUpInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob02::cPullUpInfo::MyDTI cpJob02::cPullUpInfo::DTI("cpJob02::cPullUpInfo", &::MtObject::DTI, 128ul, 0u, 0u);

__attribute__((weak)) MtObject* cpJob02::cPullUpInfo::MyDTI::newInstance() const {
    void* t1 = MtMemoryAllocator::getAllocator(cpJob02::cPullUpInfo::DTI)->memAlloc(sizeof(cpJob02::cPullUpInfo), 16u, cpJob02::cPullUpInfo::DTI.getID());
    // workaround
    cpJob02::cPullUpInfo* t2 = new (t1) cpJob02::cPullUpInfo(*static_cast<cpJob02::cPullUpInfo*>(t1));
    t2->mCheckPhase = 0;
    t2->mInfoArray.elems[0].mIsEnable = false;
    t2->mInfoArray.elems[1].mIsEnable = false;
    t2->mInfoArray.elems[2].mIsEnable = false;
    return t2;
}

const MtDTI& cpJob02::cKaenKoromoInfo::getDTI() const {
    return cpJob02::cKaenKoromoInfo::DTI;
}

__attribute__((weak)) void cpJob02::cKaenKoromoInfo::update(uHuman& human) {
    DDON_STUB("cpJob02::cKaenKoromoInfo::update")
    /* stub */
}

__attribute__((weak)) void cpJob02::cKaenKoromoInfo::setup(uHuman& human, f32 time, u32 skillLv) {
    DDON_STUB("cpJob02::cKaenKoromoInfo::setup")
    /* stub */
}

__attribute__((weak)) void cpJob02::cKaenKoromoInfo::clear(uHuman& human) {
    DDON_STUB("cpJob02::cKaenKoromoInfo::clear")
    /* stub */
}

inline cpJob02::cKaenKoromoInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob02::cKaenKoromoInfo::MyDTI cpJob02::cKaenKoromoInfo::DTI("cpJob02::cKaenKoromoInfo", &::MtObject::DTI, 32ul, 0u, 0u);

MtObject* cpJob02::cKaenKoromoInfo::MyDTI::newInstance() const {
    return new (16u) cpJob02::cKaenKoromoInfo;
}

