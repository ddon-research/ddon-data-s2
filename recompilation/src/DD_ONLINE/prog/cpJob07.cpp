// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpJob07.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
#include "../../XFramework/cArea.h"
#include "cBlowShrinkDmInfo.h"
#include "cCharParamEnemy.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cHitInfoAfter.h"
#include "cHumanActId.h"
#include "cHumanAction.h"
#include "cState.h"
#include "cStateHuman.h"
#include "cpActionManager.h"
#include "cpEffectProvider.h"
#include "cpEffectStatusManager.h"
#include "cpJobBase.h"
#include "cpKeyCommand.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpStateManager.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nKeyCommand.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAttackParam.h"
#include "rEffectProvider.h"
#include "rHumanEnemyParam.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sEffectExt.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "uHumanEnemy.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nHuman { extern const cActList HumanJob07BaseActList[29]; }
namespace nHuman { extern const cActList HumanJob07CustomActList[44]; }

nKeyCommand::stKeyCommand Job07BaseActCommand[33] = {
    {8192, 4294967295, 1, 1, 0, 1, 0, 9, 65535, 1, 113, 0, 255, false},
    {8202, 4294967295, 2, 1, 0, 1, 0, 9, 65535, 0, 119, 0, 255, false},
    {8203, 4294967295, 2, 1, 0, 1, 0, 9, 65535, 0, 120, 0, 255, false},
    {8204, 4294967295, 2, 1, 0, 1, 0, 9, 65535, 0, 121, 0, 255, false},
    {8198, 4294967295, 1, 1, 0, 2, 0, 9, 65535, 0, 113, 0, 255, false},
    {8199, 4294967295, 2, 1, 0, 2, 0, 9, 65535, 0, 113, 0, 255, false},
    {8197, 8196, 1, 1, 0, 1, 4294967296, 1, 2, 0, 25, 0, 255, false},
    {8196, 8195, 1, 1, 0, 1, 4294967296, 1, 2, 0, 25, 0, 255, false},
    {8195, 8192, 1, 1, 0, 1, 4294967296, 9, 0, 0, 57, 0, 255, false},
    {8194, 8193, 1, 1, 0, 1, 4294967296, 1, 2, 0, 25, 0, 255, false},
    {8193, 8192, 1, 1, 0, 1, 4294967296, 1, 2, 0, 25, 0, 255, false},
    {8192, 4294967295, 1, 1, 0, 1, 0, 1, 2, 1, 110, 0, 255, false},
    {8202, 4294967295, 2, 1, 0, 1, 0, 1, 2, 0, 116, 0, 255, false},
    {8203, 4294967295, 2, 1, 0, 1, 0, 1, 2, 0, 117, 0, 255, false},
    {8204, 4294967295, 2, 1, 0, 1, 0, 1, 2, 0, 118, 0, 255, false},
    {8198, 4294967295, 1, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8200, 12, 2, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8199, 4294967295, 2, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8213, 4294967295, 20, 1, 0, 1, 0, 7, 8, 0, 0, 0, 255, false},
    {8215, 8218, 1, 2, 0, 32, 0, 9, 65535, 1, 0, 0, 255, false},
    {8215, 8219, 1, 2, 0, 32, 0, 9, 65535, 1, 0, 0, 255, false},
    {8215, 8216, 1, 2, 0, 32, 0, 9, 65535, 1, 0, 0, 255, false},
    {8219, 8214, 1, 5, 0, 32, 0, 9, 65535, 1, 115, 0, 255, false},
    {8218, 8214, 1, 5, 0, 32, 0, 9, 65535, 1, 30, 0, 255, false},
    {8216, 8214, 1, 5, 0, 32, 0, 9, 65535, 1, 31, 0, 255, true},
    {8217, 8214, 10, 1, 0, 32, 0, 3, 4, 1, 0, 0, 255, false},
    {8219, 8215, 1, 5, 0, 32, 0, 9, 65535, 1, 115, 0, 255, true},
    {8218, 8215, 1, 5, 0, 32, 0, 9, 65535, 1, 30, 0, 255, false},
    {8216, 8215, 1, 5, 0, 32, 0, 9, 65535, 1, 31, 0, 255, true},
    {8217, 8215, 10, 1, 0, 32, 0, 3, 4, 1, 0, 0, 255, false},
    {8214, 4294967295, 1, 1, 0, 32, 0, 1, 2, 2, 0, 0, 255, false},
    {195, 4294967295, 24, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job07CustomSkillCommand[61] = {
    {4096, 4294967295, 3, 1, 0, 1, 0, 9, 65535, 0, 113, 0, 1, false},
    {4096, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 1, false},
    {4098, 4294967295, 3, 1, 3, 1, 0, 9, 65535, 0, 113, 0, 2, false},
    {4097, 4294967295, 3, 1, 0, 1, 0, 9, 65535, 0, 113, 0, 2, false},
    {4098, 4294967295, 3, 1, 3, 1, 0, 5, 6, 0, 0, 0, 2, false},
    {4097, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 2, false},
    {4099, 4294967295, 3, 1, 0, 1, 0, 9, 65535, 0, 113, 0, 3, false},
    {4099, 4294967295, 3, 1, 0, 1, 0, 5, 65535, 0, 0, 0, 3, false},
    {4100, 4099, 10, 1, 0, 1, 0, 9, 8, 0, 0, 0, 3, false},
    {4103, 4101, 0, 7, 0, 1, 0, 16, 17, 0, 111, 0, 4, false},
    {4102, 4101, 0, 7, 0, 1, 0, 16, 17, 0, 32, 0, 4, false},
    {4101, 4294967295, 3, 1, 0, 1, 0, 9, 65535, 0, 113, 0, 4, false},
    {4101, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 4, false},
    {4104, 4294967295, 3, 1, 0, 1, 0, 9, 65535, 0, 113, 0, 5, false},
    {4104, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 5, false},
    {4105, 4294967295, 3, 1, 0, 1, 0, 9, 65535, 0, 113, 0, 6, false},
    {4105, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 6, false},
    {4106, 4105, 3, 6, 0, 1, 0, 9, 65535, 0, 131, 0, 6, true},
    {4109, 4105, 3, 6, 0, 1, 0, 9, 65535, 0, 134, 0, 6, true},
    {4110, 4105, 3, 6, 0, 1, 0, 9, 65535, 0, 135, 0, 6, true},
    {4107, 4105, 3, 6, 0, 1, 0, 9, 65535, 0, 132, 0, 6, true},
    {4108, 4105, 3, 6, 0, 1, 0, 9, 65535, 0, 133, 0, 6, true},
    {0, 4105, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 6, false},
    {0, 4105, 20, 1, 0, 1, 0, 3, 4, 0, 0, 0, 6, false},
    {4111, 4294967295, 3, 1, 0, 1, 0, 9, 65535, 0, 113, 0, 7, false},
    {4111, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 7, false},
    {4113, 4294967295, 3, 1, 0, 1, 0, 9, 65535, 0, 113, 0, 8, false},
    {4113, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 8, false},
    {4114, 4294967295, 3, 1, 0, 1, 0, 65535, 65535, 0, 114, 0, 9, false},
    {4115, 4294967295, 3, 1, 0, 2, 0, 65535, 65535, 0, 114, 0, 9, false},
    {4116, 4294967295, 3, 1, 0, 1, 0, 5, 6, 1, 0, 0, 10, false},
    {4116, 4294967295, 3, 1, 0, 1, 0, 9, 65535, 0, 113, 0, 10, false},
    {4118, 4294967295, 3, 1, 0, 1, 0, 5, 6, 1, 0, 0, 11, false},
    {4118, 4294967295, 3, 1, 0, 1, 0, 9, 65535, 0, 113, 0, 11, false},
    {4120, 4118, 3, 6, 0, 1, 0, 9, 65535, 1, 0, 0, 11, false},
    {4123, 4121, 3, 6, 0, 1, 0, 9, 65535, 1, 0, 0, 11, false},
    {4120, 4119, 3, 6, 0, 1, 0, 9, 65535, 1, 0, 0, 11, false},
    {4123, 4122, 3, 6, 0, 1, 0, 9, 65535, 1, 0, 0, 11, false},
    {0, 4119, 10, 1, 0, 1, 0, 3, 4, 1, 0, 0, 11, false},
    {0, 4122, 10, 1, 0, 1, 0, 3, 4, 1, 0, 0, 11, false},
    {0, 4119, 20, 1, 0, 1, 0, 3, 4, 1, 0, 0, 11, false},
    {0, 4122, 20, 1, 0, 1, 0, 3, 4, 1, 0, 0, 11, false},
    {0, 4118, 10, 1, 0, 1, 0, 3, 4, 1, 0, 0, 11, false},
    {0, 4118, 20, 1, 0, 1, 0, 3, 4, 1, 0, 0, 11, false},
    {0, 4121, 10, 1, 0, 1, 0, 3, 4, 1, 0, 0, 11, false},
    {0, 4121, 20, 1, 0, 1, 0, 3, 4, 1, 0, 0, 11, false},
    {4125, 4294967295, 3, 1, 0, 1, 0, 5, 6, 1, 0, 0, 12, false},
    {4125, 4294967295, 3, 1, 0, 1, 0, 9, 65535, 0, 113, 0, 12, false},
    {4128, 4294967295, 3, 1, 0, 32, 0, 5, 6, 1, 0, 0, 13, false},
    {4128, 4294967295, 3, 2, 0, 32, 0, 9, 65535, 1, 0, 0, 13, false},
    {4137, 4294967295, 3, 1, 0, 2, 0, 5, 6, 0, 0, 0, 14, false},
    {4130, 4294967295, 3, 1, 0, 1, 0, 9, 65535, 0, 113, 0, 14, false},
    {4130, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 14, false},
    {4131, 4130, 3, 6, 0, 1, 0, 9, 9, 0, 131, 0, 14, false},
    {4133, 4130, 3, 6, 0, 1, 0, 9, 9, 0, 134, 0, 14, false},
    {4135, 4130, 3, 6, 0, 1, 0, 9, 9, 0, 135, 0, 14, false},
    {4132, 4130, 3, 6, 0, 1, 0, 9, 9, 0, 132, 0, 14, false},
    {4134, 4130, 3, 6, 0, 1, 0, 9, 9, 0, 133, 0, 14, false},
    {0, 4130, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 14, false},
    {0, 4130, 20, 1, 0, 1, 0, 3, 4, 0, 0, 0, 14, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommandForFunction Job07FuncCommandTbl[2] = {
    {8, 10, 1, static_cast<nKeyCommand::KEY_CMD_FUNC_SP>(9), 255},
    {-1, 0, 0, static_cast<nKeyCommand::KEY_CMD_FUNC_SP>(4294967295), 255},
};

inline cpJob07::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob07::MyDTI cpJob07::DTI("cpJob07", &::cpJobBase::DTI, 128ul, 0u, 0u);

MtObject* cpJob07::MyDTI::newInstance() const {
    return new (16u) cpJob07;
}

void* cpJob07::operator new(size_t sz, u32 align) {
    return cpJob07::getAllocator()->memAlloc(sz, align, cpJob07::DTI.getID());
}

cpJob07::cpJob07() {
    mActiveEndure = false;
    mFuryLevel_Gi = 0;
    mOldFuryLevel_Gi = 0;
    mBattleFury_Gi = 0.0f;
    mFuryTimer = 0.0f;
    mDecreaseFury = 1.0f;
    mOutLineCount = 0;
    mIsCanAttitudeOfFury = true;
    mAttitudeOfFuryTimer = 0.0f;
    mMemoryChargeLv = 0;
    mIsChargeJust = false;
    mIsCanAttackL = false;
    mIsFuryChargeEffectActive = false;
    mIsCanDivineCounter = false;
    mIsEndureSuccess = false;
    mIsEffectActive = false;
    mIsOutLineActive = false;
    mIsAttackHitDownEnemy = false;
}

cpJob07::~cpJob07() {
}

void cpJob07::setup() {
    this->cpJobBase::setup();
    if (!mActive) {
        return;
    }
    mDecreaseFury = mpHuman->getJobAdjustParam(10u);
    mIsEffectActive = false;
    mIsOutLineActive = false;
}

void cpJob07::setupJobDataSafeArea() {
    mFuryLevel_Gi = 0;
    mOldFuryLevel_Gi = 0;
    mBattleFury_Gi = 0.0f;
    mFuryTimer = 0.0f;
    uHuman* t0 = mpHuman;
    cContextInterface::setFJobWork0(t0->mContextInterface.mpContextInstance, 0.0f);
    cContextInterface::setFJobWork1(t0->mContextInterface.mpContextInstance, mFuryTimer);
    mIsEffectActive = false;
    mIsOutLineActive = false;
}

void cpJob07::init() {
    uHuman* t0 = mpHuman;
    cContextInterface::getCustomWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
    if (!mpHuman->isMaster()) {
        return;
    }
    mBattleFury_Gi = cContextInterface::getFJobWork0(t0->mContextInterface.mpContextInstance);
    mFuryTimer = cContextInterface::getFJobWork1(t0->mContextInterface.mpContextInstance);
}

void cpJob07::FuryNetProc() {
    cContextInterface& pCon = mpHuman->getContextInterface();
    u16 work = pCon.getCustomWork();
    if (!mpHuman->isMaster()) {
        u16 bit0 = work & 0x100;
        u16 bit1 = work & 0x200;
        if (!bit0 && !bit1) {
            setFuryLevel_Gi(0);
        } else if (bit0 && !bit1) {
            setFuryLevel_Gi(1);
        } else {
            setFuryLevel_Gi(2);
        }
    } else {
        f32 battleFury = getBattleFury_Gi();
        if (battleFury < mpHuman->getJobAdjustParam(7)) {
            work &= ~0x300;
        } else if (battleFury >= mpHuman->getJobAdjustParam(7) && battleFury < mpHuman->getJobAdjustParam(8)) {
            work &= ~0x300;
            work |= 0x100;
        } else {
            work &= ~0x300;
            work |= 0x200;
        }
        pCon.setFJobWork0(battleFury);
        pCon.setFJobWork1(mFuryTimer);
    }
    pCon.setCustomWork(work);
}

void cpJob07::FuryDecreaseProc() {
    if (!mpHuman->isMaster()) {
        return;
    }
    f32 battleFury = getBattleFury_Gi();
    if (battleFury > 0.0f) {
        if (mFuryTimer > 0.0f) {
            mFuryTimer -= sMain::getInstance()->getDeltaTime() / sMain::getInstance()->mFps;
        } else {
            f32 decval = mpHuman->getJobAdjustParam(10);
            s32 level;
            s32 param;
            if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0179, level, param, 0)) {
                decval *= static_cast<f32>(param) / 100.0f;
                if (decval < 0.0f) {
                    decval = 0.0f;
                }
            }
            battleFury -= decval * sMain::getInstance()->getDeltaTime();
            if (battleFury < 0.0f) {
                battleFury = 0.0f;
            }
            setBattleFury_Gi(battleFury);
        }
    }
}

void cpJob07::FuryLevelEffectProc() {
    if (mIsEffectActive) {
        mpHuman->mpEffectStatusManager->onSyncFlag(1125899906842624ULL);
    }
    if (mIsOutLineActive) {
        mpHuman->requestOutline(sEffectExt::OUTLINE_CMC_FURY);
    }
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
        mIsEffectActive = false;
        mIsOutLineActive = false;
        return;
    }
    u8 furyLevel = getFuryLevel();
    switch (furyLevel) {
    case FURY_LEVEL_0:
        mIsEffectActive = false;
        mIsOutLineActive = false;
        break;
    case FURY_LEVEL_1:
        mIsEffectActive = false;
        if (!mIsOutLineActive) {
            mpHuman->requestOutline(sEffectExt::OUTLINE_CMC_FURY);
            mIsOutLineActive = true;
        }
        break;
    case FURY_LEVEL_2:
        if (!mIsEffectActive) {
            rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
            sEffectExt::EfcParam param;
            rEffectProvider::EffectParam* pProParam = pEpv->getEffectInfo()->getEffectParam(4, 3);
            if (pProParam) {
                param.setParent(mpHuman, pProParam->getJointNo());
            }
            param.setLoopFrame(30);
            mpHuman->mpEffectStatusManager->setSynchronizeEffect(1125899906842624ULL, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 4, 3, param, mpHuman);
            mIsEffectActive = true;
        }
        if (!mIsOutLineActive) {
            mpHuman->requestOutline(sEffectExt::OUTLINE_CMC_FURY);
            mIsOutLineActive = true;
        }
        break;
    }
    if (mIsFuryChargeEffectActive) {
        mpHuman->mpEffectStatusManager->onSyncFlag(4503599627370496ULL);
    }
    if (mOutLineCount) {
        --mOutLineCount;
        mpHuman->requestOutline(sEffectExt::OUTLINE_CMC_CHARGE_FURY);
    }
}

u8 cpJob07::getFuryLevel() {
    if (mpHuman->isMaster()) {
        f32 needl1 = mpHuman->getJobAdjustParam(7);
        f32 needl2 = mpHuman->getJobAdjustParam(8);
        f32 battleFury = getBattleFury_Gi();
        if (battleFury <= needl1) {
            return 0;
        } else if (battleFury >= needl1 && battleFury < needl2) {
            return 1;
        } else {
            return 2;
        }
    }
    return getFuryLevel_Gi();
}

void cpJob07::update() {
    cpJobBase::update();
    if (nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_C_SPECIAL_1, nHuman::SEQ_PAGE_CANCEL_SEQ, MOT_BASE)) {
        mpHuman->addInvType(nObjCollision::INV_TYPE_SUPER_ARMOR_FOR_PLAYER);
    }
    FuryNetProc();
    FuryDecreaseProc();
    FuryLevelEffectProc();
    u8 nowLv = getFuryLevel();
    u8 oldLv = getOldFuryLevel_Gi();
    if (nowLv != oldLv) {
        if (nowLv == 1 && oldLv == 0) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), 111, mpHuman, mpHuman, -1);
        } else if (nowLv == 2 && (oldLv == 0 || oldLv == 1)) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), 112, mpHuman, mpHuman, -1);
        }
    }
    if (mIsCanAttitudeOfFury) {
        mAttitudeOfFuryTimer = 0.0f;
    } else if (mAttitudeOfFuryTimer > 0.0f) {
        mAttitudeOfFuryTimer -= mpHuman->getDeltaTime();
    } else {
        mIsCanAttitudeOfFury = true;
    }
    setOldFuryLevel_Gi(nowLv);
}

void cpJob07::setupJobData() {
    this->cpJobBase::setupJobData();
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->getActMgrPtr()->setActionList(1u, nHuman::HumanJob07CustomActList, static_cast<rActionParam*>(nullptr));
    mpHuman->getActMgrPtr()->setActionList(2u, nHuman::HumanJob07BaseActList, static_cast<rActionParam*>(nullptr));
    setJobMotion("job07", "RES_ID_M0007_CO_LMT", 768u);
    setJobMotion("job07", "RES_ID_M0007_AT_LMT", 1024u);
    setJobMotionParam("job07", "RES_ID_M0007_CO_MOTPARAM", 768u);
    setJobMotionParam("job07", "RES_ID_M0007_AT_MOTPARAM", 1024u);
    setJobParam("job07", "RES_ID_JOB07PARAM_AJP");
    setJumpParam("job07", "RES_ID_JOB07JMPPARAM_JMP");
    setCollision("job07", "RES_ID_JOB07_ATK_COL", 1u);
    setShlParam("job07", "RES_ID_JOB07_SHL");
    setEpvData("job07", "RES_ID_P_PL0007_EPV");
    setJobSe("job07", "RES_ID_JOB_07_SRQR");
    setStaminaParam("job07", "RES_ID_JOB07_SDT");
    if (mpHuman->mpKeyCommand != nullptr) {
        mpHuman->mpKeyCommand->setCommandTbl(1, Job07BaseActCommand);
        mpHuman->mpKeyCommand->setCommandTbl(0, Job07CustomSkillCommand);
        mpHuman->mpKeyCommand->mpFuncCmdTbl.elems[0] = Job07FuncCommandTbl;
    }
    if (!mpHuman->isMaster()) {
        return;
    }
    setCameraParam("job07", "RES_ID_PL07_CPL");
}

void cpJob07::callbackDamageTest(cHitInfo* pHitInfo) {
    if (mpHuman->getStateActionPtr()->mpCurrentState == nullptr) {
        return;
    }
    if (mpHuman->getStateActionPtr()->getStateNo() != 283) {
        return;
    }
    uHuman* t0 = mpHuman;
    cStateActDodgeAction* pDodgeState = static_cast<cStateActDodgeAction*>(t0->getStateActionPtr()->mpCurrentState);
    if (!pDodgeState->mIsDodgeSuccess) {
        pDodgeState->mIsDodgeSuccess = true;
        sSound* t1 = sSound::getInstance();
        rSoundRequest* t2 = t0->mpMotionSe->getRequest(2u);
        static_cast<sSoundExt*>(t1)->requestSeEx(t2, 101u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
    }
}

void cpJob07::callbackCaughtTest(cHitInfo* pHitInfo) {
    if (mpHuman->getStateActionPtr()->mpCurrentState == nullptr) {
        return;
    }
    if (mpHuman->getStateActionPtr()->getStateNo() != 283) {
        return;
    }
    uHuman* t0 = mpHuman;
    cStateActDodgeAction* pDodgeState = static_cast<cStateActDodgeAction*>(t0->getStateActionPtr()->mpCurrentState);
    if (!pDodgeState->mIsDodgeSuccess) {
        pDodgeState->mIsDodgeSuccess = true;
        sSound* t1 = sSound::getInstance();
        rSoundRequest* t2 = t0->mpMotionSe->getRequest(2u);
        static_cast<sSoundExt*>(t1)->requestSeEx(t2, 101u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
    }
}

void cpJob07::callbackAttack(cHitInfo* pHitInfo) {
    mpHuman->getActMgrPtr()->getActionNo();
    shlHitCountTutorialFlg();
}

void cpJob07::shlHitCountTutorialFlg() {
    uHuman* t0 = mpHuman;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->uDDOModel::mIsPlayer) {
        return;
    }
    u32 actno = mpHuman->getActMgrPtr()->getActionNo();
    switch (actno - 8192u) {
        case 0:
        {
            nDDOUtility::requestOnTutorialFlg(29);
            break;
        }
        case 6:
        {
            nDDOUtility::requestOnTutorialFlg(97);
            break;
        }
        case 13:
        {
            nDDOUtility::requestOnTutorialFlg(30);
            break;
        }
        case 14:
        {
            nDDOUtility::requestOnTutorialFlg(33);
            nDDOUtility::requestOnTutorialFlg(30);
            break;
        }
        case 15:
        {
            nDDOUtility::requestOnTutorialFlg(30);
            break;
        }
        case 16:
        {
            nDDOUtility::requestOnTutorialFlg(33);
            nDDOUtility::requestOnTutorialFlg(30);
            break;
        }
        case 17:
        {
            nDDOUtility::requestOnTutorialFlg(33);
            nDDOUtility::requestOnTutorialFlg(30);
            break;
        }
        case 18:
        {
            nDDOUtility::requestOnTutorialFlg(30);
            break;
        }
        case 19:
        {
            nDDOUtility::requestOnTutorialFlg(33);
            nDDOUtility::requestOnTutorialFlg(30);
            break;
        }
        case 20:
        {
            nDDOUtility::requestOnTutorialFlg(33);
            nDDOUtility::requestOnTutorialFlg(30);
            break;
        }
        case 22:
        {
            nDDOUtility::requestOnTutorialFlg(52);
            break;
        }
        case 24:
        {
            nDDOUtility::requestOnTutorialFlg(52);
            break;
        }
        case 25:
        {
            nDDOUtility::requestOnTutorialFlg(52);
            break;
        }
        case 26:
        {
            nDDOUtility::requestOnTutorialFlg(52);
            break;
        }
        case 27:
        {
            nDDOUtility::requestOnTutorialFlg(52);
            break;
        }
        default:
        {
            break;
        }
    }
}

void cpJob07::makeBlowShrinkAttackInfo(cBlowShrinkDmInfo* pInfo, uDDOModel* pAttacker, uDDOModel* pDefender, u32 atkAdjustUniqueId) {
    if (pInfo == nullptr) {
        return;
    }
    if (pAttacker == nullptr) {
        return;
    }
    if (pDefender == nullptr) {
        return;
    }
    f32 t0 = pAttacker->getBlowRate(static_cast<unsigned short>(atkAdjustUniqueId));
    pInfo->mBlowAttackAdj[3] = pInfo->mBlowAttackAdj[3] + t0;
    f32 t1 = pAttacker->getShrinkRate(static_cast<unsigned short>(atkAdjustUniqueId));
    pInfo->mShrinkAttackAdj[3] = pInfo->mShrinkAttackAdj[3] + t1;
}

void cpJob07::makeDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    uDDOModel* pAttacker = pHitInfo->mCommonInfo.getAttckerPtr();
    if (pHitInfo->mCommonInfo.mpAttackParam == nullptr || pAttacker == nullptr) {
        return;
    }
    if (mpHuman->getActMgrPtr()->getActionNo() >= nHuman::ACT_JOB_07_BASE_L_RELEASE_C00_F00 && mpHuman->getActMgrPtr()->getActionNo() <= nHuman::ACT_JOB_07_BASE_L_RELEASE_C01_F02_JUST) {
        f32 hosei = 1.0f;
        u32 ActNo = nHuman::ACT_JOB_07_BASE_L_CHARGE;
        nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(ActNo, mpHuman->getJob());
        nHuman::HM_SKILL_LV SkillLv = mpHuman->getNormalSkillLv(skillID);
        if (SkillLv != nHuman::HM_SKILL_LV_NONE) {
            hosei = mpHuman->getJobAdjustParam(5);
        }
        pHitInfo->mCommonInfo.mpAttackParam->mPhysAttackRate *= hosei;
    }
    pHitInfo->mHpDamageInfo.addDamageAttackAdj(nObjCollision::HP_DAMAGE_ATTACK_ADJ_STATUS, pAttacker->getAtkRate(pHitInfo->mCommonInfo.mAtkAdjustUniqueId));
}

void cpJob07::checkReplaceInfo(cHitInfoAfter& HitInfo) {
    if (!mpHuman->checkCanCounter(HitInfo)) {
        return;
    }
    u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
    if (nHumanActUtility::cheakSequence(*mpHuman, 9u, 1u, MOT_BASE)) {
        if (actNo == 4111) {
            if (!mIsCanDivineCounter) {
                if (mpHuman->isMaster()) {
                    mIsCanDivineCounter = true;
                }
                mpHuman->clearHitEffectFlag(HitInfo);
                mpHuman->clearHitSEFlag(HitInfo);
                mpHuman->clearHitStop(HitInfo);
                mpHuman->clearPhysAttack(HitInfo);
                mpHuman->clearMgcAttack(HitInfo);
                mpHuman->clearShrinkDamage(HitInfo);
                mpHuman->clearBlowDamage(HitInfo);
                mpHuman->clearDownDamage(HitInfo);
                mpHuman->setAnyFlag(HitInfo, 0x18000ul);
            }
        }
    }
}

void cpJob07::callbackDamage(cHitInfo* pHitLocalInfo) {
}

__attribute__((weak)) void cpJob07::callbackDamageAfter(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpJob07::callbackDamageAfter")
    /* stub */
}

f32 cpJob07::getAttitudeOfFuryIncreaseFuryParam() {
    nHuman::CUSTOM_SKILL_ENUM customSkillID = cHumanActId::getCustomSkillId(nHuman::ACT_JOB07_CUSTOM09, mpHuman->getJob());
    nHuman::HM_SKILL_LV skillLv = mpHuman->getCustomSkillLv(customSkillID);
    u32 paramNo;
    switch (skillLv) {
    case 1:
        paramNo = 42;
        break;
    case 2:
        paramNo = 43;
        break;
    case 3:
        paramNo = 44;
        break;
    case 4:
        paramNo = 45;
        break;
    case 5:
        paramNo = 46;
        break;
    case 6:
        paramNo = 47;
        break;
    case 7:
        paramNo = 48;
        break;
    case 8:
        paramNo = 49;
        break;
    case 9:
        paramNo = 50;
        break;
    case 10:
        paramNo = 51;
        break;
    default:
        paramNo = 51;
        break;
    }
    return mpHuman->getJobAdjustParam(paramNo);
}

void cpJob07::callbackDamageAfter_make(cHitInfoAfter* pHitInfo) {
}

void cpJob07::callbackDamageAfter_calc(cHitInfoAfter* pHitInfo) {
}

void cpJob07::callbackDamageAfter_apply(cHitInfoAfter* pHitInfo) {
}

void cpJob07::callbackHitLand() {
}

void cpJob07::callbackDie() {
}

void cpJob07::payFury(u8 charge) {
    u8 nowLevel = getFuryLevel();
    if (mpHuman->isMaster()) {
        switch (charge) {
        case 0:
        case 1:
            if (nowLevel > 0) {
                f32 battleFury = getBattleFury_Gi();
                battleFury -= 1000.0f;
                if (battleFury < 0.0f) {
                    battleFury = 0.0f;
                }
                setBattleFury_Gi(battleFury);
            }
            break;
        case 2:
            if (nowLevel > 0) {
                f32 battleFury = getBattleFury_Gi();
                battleFury -= 1000.0f;
                if (battleFury < 0.0f) {
                    battleFury = 0.0f;
                }
                setBattleFury_Gi(battleFury);
            }
            break;
        }
    }
}

__attribute__((weak)) bool cpJob07::checkCndIsAttitudeOfFury() const {
    DDON_STUB("cpJob07::checkCndIsAttitudeOfFury")
    return {};
}

bool cpJob07::checkCndIsSuccessEndure() const {
    if (mpHuman != nullptr) {
        u32 nowAct = mpHuman->getActMgrPtr()->getActionNo();
        if (mIsEndureSuccess) {
            if ((nowAct - 4114u) > 1u) {
                if (nowAct != 8213) {
                    return false;
                }
            }
            return true;
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool cpJob07::checkCndCheckAttackS() const {
    if (mpHuman != nullptr) {
        if ((mpHuman->getActMgrPtr()->getActionNo() - 8192u) <= 5u) {
            return mpHuman->isBeforeAttackHit();
        } else {
            return true;
        }
    } else {
        return false;
    }
}

bool cpJob07::checkCndEnableDelayCombo() const {
    if (mpHuman != nullptr) {
        if (!mpHuman->mIsBeforeAttackHit && !mpHuman->isBeforeGuarded()) {
            return false;
        }
        unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
        if (t0 != 0) {
            if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) > 9) {
                return false;
            } else {
                u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                u32 t2 = nHuman::getNormalSkillIdArrayIndex(nHuman::GROW_NORMAL_SKILL_ID_TOP);
                return static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 40)) + (static_cast<unsigned long>(t2) * 4)) + 3176)) > 0;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

void cpJob07::NoticeAttitudeOfFury() {
    mIsCanAttitudeOfFury = false;
    mAttitudeOfFuryTimer = mpHuman->getJobAdjustParam(53u);
}

f32 cpJob07::getAttitudeOfFuryTimerMax() const {
    return mpHuman->getJobAdjustParam(53u);
}

void cpJob07::callbackReplaceHitInfo_Atk(cHitInfo* pHitInfo) {
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    u32 ActNo = mpHuman->getActMgrPtr()->getActionNo();
    if ((ActNo - 4131u) <= 7u) {
        if (((159u >> ((ActNo - 4131u) & 31u)) & 1u) != 0) {
            replaceHitInfo_CUSTOM_14(pHitInfo);
        }
    }
}

void cpJob07::replaceHitInfo_CUSTOM_14(cHitInfo* pHitInfo) {
    uHuman* j0;
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    const cAttackParam* pAttackParam = pHitInfo->getAttackParam();
    if (pAttackParam == nullptr) {
        return;
    }
    if (pAttackParam->mAttackID != 24) {
        return;
    }
    if (pHitInfo->mpDfdModel == nullptr) {
        return;
    }
    if ((pHitInfo->mpDfdModel->mObjStatus & 512ul) == 0) {
        return;
    }
    if (t0->getObjCollisionPtr() != nullptr) {
        t0->getObjCollisionPtr()->mGripAttackOnly.add(pHitInfo->mpDfdModel);
        j0 = mpHuman;
    } else {
        j0 = t0;
    }
    if (j0->getActMgrPtr() != nullptr) {
        u32 ActNo = j0->getActMgrPtr()->getActionNo();
        switch (ActNo - 4131u) {
            case 0:
            {
                mpHuman->attackParamReplace(pHitInfo, 6);
                mIsAttackHitDownEnemy = true;
                break;
            }
            case 1:
            {
                mpHuman->attackParamReplace(pHitInfo, 6);
                mIsAttackHitDownEnemy = true;
                break;
            }
            case 2:
            {
                mpHuman->attackParamReplace(pHitInfo, 6);
                mIsAttackHitDownEnemy = true;
                break;
            }
            case 3:
            {
                mpHuman->attackParamReplace(pHitInfo, 6);
                mIsAttackHitDownEnemy = true;
                break;
            }
            case 4:
            {
                mpHuman->attackParamReplace(pHitInfo, 6);
                mIsAttackHitDownEnemy = true;
                break;
            }
            case 7:
            {
                mpHuman->attackParamReplace(pHitInfo, 6);
                mIsAttackHitDownEnemy = true;
                break;
            }
            default:
            {
                mIsAttackHitDownEnemy = true;
                break;
            }
        }
    } else {
        mIsAttackHitDownEnemy = true;
    }
}

void cpJob07::resetFuryGaugerTime() {
    mFuryTimer = mpHuman->getJobAdjustParam(11u);
}

const MtDTI& cpJob07::getDTI() const {
    return cpJob07::DTI;
}

