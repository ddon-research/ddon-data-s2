// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cpjob10.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cArea.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cDelegate.h"
#include "cEfcHandle.h"
#include "cHitInfoAfter.h"
#include "cHitNode.h"
#include "cHumanAction.h"
#include "cJob10Action.h"
#include "cNetGameServer.h"
#include "cStateHuman.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpChargeCtrl.h"
#include "cpComponent.h"
#include "cpCorePointCtrl.h"
#include "cpEffectProvider.h"
#include "cpEquip.h"
#include "cpInput.h"
#include "cpJobBase.h"
#include "cpKeyCommand.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpRootComponent.h"
#include "cpShlShotCtrl.h"
#include "cpStateManager.h"
#include "cpVibration.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "nHumanMsg.h"
#include "nKeyCommand.h"
#include "rAttackParam.h"
#include "rCollNode.h"
#include "rEffectProvider.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sContextManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sEnemyManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sInputManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sSetManager.h"
#include "sShlManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sSoundManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uCameraGame.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "uShlBase.h"
#include "uShlJob10CS06.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const u32 boostMotTbl[34] = {
    1034,
    1035,
    1036,
    1044,
    1045,
    1046,
    1049,
    1050,
    1051,
    1052,
    1053,
    1064,
    1065,
    1066,
    1067,
    1124,
    1126,
    1128,
    1129,
    1130,
    1134,
    1135,
    1136,
    1137,
    1139,
    1140,
    1141,
    1142,
    1143,
    1175,
    1177,
    1176,
    1178,
    4294967295,
};

nKeyCommand::stKeyCommand Job10BaseActCommand[17] = {
    {8197, 8196, 1, 1, 0, 1, 4294967296, 1, 2, 0, 0, 0, 255, false},
    {8196, 8192, 1, 1, 0, 1, 4294967296, 17, 65535, 0, 57, 0, 255, false},
    {8194, 8193, 1, 1, 0, 1, 4294967296, 1, 2, 0, 0, 0, 255, false},
    {8193, 8192, 1, 1, 0, 1, 4294967296, 1, 2, 0, 0, 0, 255, false},
    {8192, 4294967295, 1, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8202, 4294967295, 2, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8204, 4294967295, 2, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8204, 8199, 2, 1, 0, 2, 0, 16, 17, 0, 0, 0, 255, false},
    {8198, 4294967295, 14, 1, 0, 1, 0, 7, 8, 0, 0, 0, 255, false},
    {8199, 4294967295, 1, 1, 3, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8200, 8199, 1, 1, 0, 2, 0, 16, 17, 0, 0, 0, 255, false},
    {8200, 4294967295, 1, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8209, 4294967295, 27, 1, 0, 1, 0, 1, 2, 0, 156, 0, 255, false},
    {8208, 4294967295, 28, 1, 0, 1, 0, 1, 2, 0, 156, 0, 255, false},
    {8206, 4294967295, 1, 1, 0, 32, 0, 1, 2, 1, 0, 0, 255, false},
    {72, 8199, 13, 1, 0, 2, 16384, 16, 17, 1, 28, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job10CustomSkillCommand[29] = {
    {4096, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 1, true},
    {4099, 4097, 3, 1, 0, 2, 0, 16, 17, 0, 32, 0, 1, true},
    {4099, 4097, 38, 1, 0, 2, 0, 16, 17, 0, 32, 0, 1, true},
    {4102, 4294967295, 3, 1, 0, 1, 0, 65535, 65535, 0, 165, 0, 2, true},
    {4101, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 168, 0, 2, true},
    {4101, 4294967295, 3, 1, 0, 1, 0, 7, 8, 0, 169, 0, 2, true},
    {4101, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 170, 0, 2, true},
    {4104, 4294967295, 3, 1, 0, 2, 0, 65535, 65535, 0, 166, 0, 2, true},
    {4103, 4294967295, 3, 1, 0, 2, 0, 7, 8, 0, 159, 0, 2, true},
    {8198, 4105, 14, 1, 0, 1, 0, 7, 8, 0, 0, 0, 255, true},
    {4106, 4105, 33, 1, 0, 1, 0, 3, 4, 0, 0, 0, 3, true},
    {4105, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 3, true},
    {0, 4110, 33, 1, 0, 1, 0, 3, 4, 0, 0, 0, 4, true},
    {4111, 4110, 3, 6, 0, 1, 0, 16, 17, 0, 160, 0, 4, true},
    {4112, 4110, 3, 6, 0, 1, 0, 16, 17, 0, 161, 0, 4, true},
    {4113, 4110, 3, 6, 0, 1, 0, 16, 17, 0, 162, 0, 4, true},
    {4110, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 4, true},
    {4116, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 163, 0, 5, true},
    {4118, 4294967295, 3, 1, 0, 2, 0, 5, 6, 0, 163, 0, 5, true},
    {4114, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 5, true},
    {4122, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 164, 0, 6, true},
    {4123, 4294967295, 3, 1, 0, 32, 0, 5, 6, 0, 164, 0, 6, true},
    {4120, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 6, true},
    {4124, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 7, true},
    {0, 4126, 33, 1, 0, 1, 0, 3, 4, 0, 0, 0, 8, false},
    {4129, 4128, 33, 1, 0, 1, 0, 3, 4, 0, 0, 0, 8, true},
    {4127, 4126, 3, 6, 0, 1, 0, 16, 17, 0, 167, 0, 8, true},
    {4126, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 8, true},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommandForFunction Job10FuncCommandTbl[6] = {
    {16, 28, 1, static_cast<nKeyCommand::KEY_CMD_FUNC_SP>(14), 255},
    {16, 27, 1, static_cast<nKeyCommand::KEY_CMD_FUNC_SP>(14), 255},
    {17, 27, 1, static_cast<nKeyCommand::KEY_CMD_FUNC_SP>(15), 255},
    {17, 28, 1, static_cast<nKeyCommand::KEY_CMD_FUNC_SP>(15), 255},
    {8, 10, 1, static_cast<nKeyCommand::KEY_CMD_FUNC_SP>(9), 255},
    {-1, 0, 0, static_cast<nKeyCommand::KEY_CMD_FUNC_SP>(4294967295), 255},
};

const MtDTI& cpJob10::getDTI() const {
    return cpJob10::DTI;
}

void* cpJob10::operator new(size_t sz, u32 align) {
    return cpJob10::getAllocator()->memAlloc(sz, align, cpJob10::DTI.getID());
}

cpJob10::cpJob10() {
    DDON_STUB("cpJob10::cpJob10")
    /* stub */
}

cpJob10::~cpJob10() {
    DDON_STUB("cpJob10::~cpJob10")
    /* stub */
}

void cpJob10::init() {
    mpSpiritMgr->readContext();
}

__attribute__((weak)) void cpJob10::setup() {
    DDON_STUB("cpJob10::setup")
    /* stub */
}

__attribute__((weak)) void cpJob10::setupJobData() {
    DDON_STUB("cpJob10::setupJobData")
    /* stub */
}

__attribute__((weak)) void cpJob10::setupJobDataSafeArea() {
    DDON_STUB("cpJob10::setupJobDataSafeArea")
    /* stub */
}

void cpJob10::before() {
    this->cpJobBase::before();
    isJob10ActionEnd = false;
    if ((mpHuman->mObjStatus & 2ul) != 0) {
        return;
    }
    mUseNumCustom02Air = 0;
}

void cpJob10::updatePtr() {
    this->cpJobBase::updatePtr();
    if (mpCs08EfcUnit == nullptr) {
        return;
    }
    if (mpCs08EfcUnit->isEnable()) {
        return;
    }
    mpCs08EfcUnit = nullptr;
}

void cpJob10::updateEfcHandle() {
    // Approximate from the ELF
    if (mEfcLanceNormalHnd != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mEfcLanceNormalHnd)) {
            mEfcLanceNormalHnd->mpOwner = nullptr;
            mEfcLanceNormalHnd = nullptr;
        }
    }
    if (mEfcLanceNukeBoostHnd != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mEfcLanceNukeBoostHnd)) {
            mEfcLanceNukeBoostHnd->mpOwner = nullptr;
            mEfcLanceNukeBoostHnd = nullptr;
        }
    }
    if (mEfcLanceSupportBoostHnd != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mEfcLanceSupportBoostHnd)) {
            mEfcLanceSupportBoostHnd->mpOwner = nullptr;
            mEfcLanceSupportBoostHnd = nullptr;
        }
    }
    if (mEfcBoostAuraHnd != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mEfcBoostAuraHnd)) {
            mEfcBoostAuraHnd->mpOwner = nullptr;
            mEfcBoostAuraHnd = nullptr;
        }
    }
    if (mEfcLanceHanyouHnd != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mEfcLanceHanyouHnd)) {
            mEfcLanceHanyouHnd->mpOwner = nullptr;
            mEfcLanceHanyouHnd = nullptr;
        }
    }
    if (mEfcLanceZanzouHnd != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mEfcLanceZanzouHnd)) {
            mEfcLanceZanzouHnd->mpOwner = nullptr;
            mEfcLanceZanzouHnd = nullptr;
        }
    }
    if (mpCs08EfcHnd != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpCs08EfcHnd)) {
            mpCs08EfcHnd->mpOwner = nullptr;
            mpCs08EfcHnd = nullptr;
        }
    }
    if (mpCs08EfcHndSphere != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpCs08EfcHndSphere)) {
            mpCs08EfcHndSphere->mpOwner = nullptr;
            mpCs08EfcHndSphere = nullptr;
        }
    }
}

__attribute__((weak)) void cpJob10::update() {
    DDON_STUB("cpJob10::update")
    /* stub */
}

__attribute__((weak)) void cpJob10::compMoveAfter() {
}

void cpJob10::reset() {
    // Approximate from the ELF
    this->cpJobBase::reset();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    if (!t0->isMaster()) {
        return;
    }
    if ((t0->uDDOModel::mUnitId & 8u) == 0) {
        return;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteHudJob10Gauge();
}

void cpJob10::callbackAttack(cHitInfo* pHitInfo) {
    // Approximate from the ELF
    if (pHitInfo == nullptr) {
        return;
    }
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    u32 nowActNo = nHumanActUtility::getActionNo(*mpHuman);
    reqAttackChargeSpirit(pHitInfo);
    if ((nowActNo & 0xFFFFFFFEu) == 8210) {
        if (pHitInfo->mpDfdModel != nullptr) {
            mRampageType = 2;
            uHuman* t0 = mpHuman;
            if (t0->isMaster()) {
                if ((t0->uDDOModel::mUnitId & 8u) != 0) {
                    if (nowActNo != 8206) {
                        if ((nowActNo - 8192u) <= 2u) {
                            nDDOUtility::requestOnTutorialFlg(99);
                        }
                    } else {
                        nDDOUtility::requestOnTutorialFlg(104);
                    }
                }
            }
        } else {
            uHuman* t0 = mpHuman;
            if (t0->isMaster()) {
                if ((t0->uDDOModel::mUnitId & 8u) != 0) {
                    if (nowActNo != 8206) {
                        if ((nowActNo - 8192u) <= 2u) {
                            nDDOUtility::requestOnTutorialFlg(99);
                        }
                    } else {
                        nDDOUtility::requestOnTutorialFlg(104);
                    }
                }
            }
        }
    } else {
        uHuman* t0 = mpHuman;
        if (t0->isMaster()) {
            if ((t0->uDDOModel::mUnitId & 8u) != 0) {
                if (nowActNo != 8206) {
                    if ((nowActNo - 8192u) <= 2u) {
                        nDDOUtility::requestOnTutorialFlg(99);
                    }
                } else {
                    nDDOUtility::requestOnTutorialFlg(104);
                }
            }
        }
    }
}

__attribute__((weak)) void cpJob10::callbackDamage(cHitInfo* pHitLocalInfo) {
    DDON_STUB("cpJob10::callbackDamage")
    /* stub */
}

__attribute__((weak)) void cpJob10::callbackDamageTest(cHitInfo* pHitInfo) {
    cpStateManager* t1 = mpHuman->getStateActionPtr();
    if (t1->mpCurrentState == nullptr || t1->getStateNo() != 283) {
        return;
    }
    
    const cAttackParam* t2 = pHitInfo->getAttackParam();
    if (t2 == nullptr || t2->mGuardAngle == 2 || t2->mAttackID == 70) {
        return;
    }
    
    cState* pDodgeState = mpHuman->getStateActionPtr()->mpCurrentState;
    if (reinterpret_cast<u8*>(pDodgeState)[0x4c] != 0) {
        return;
    }
    reinterpret_cast<u8*>(pDodgeState)[0x4c] = 1;
    mpSpiritMgr->dodge();
    
    const cContextPlayerInfo* t3 = mpHuman->getContextPlayerInfo();
    if (t3 != nullptr) {
        s32 level = 0;
        s32 param = 0;
        const bool isEnableAbility0409 = t3->checkAbility(static_cast<nAbility::ABILITY_ID>(409), level, param, 0);
        if (isEnableAbility0409) {
            mpHuman->requestStaminaUpdate(static_cast<nHuman::STMN_TBL_BANK>(1), 12, level, false);
        }
    }
    
    uHuman* t4 = mpHuman;
    if (t4->isMaster() && t4->mIsPlayer) {
        mpHuman->requestOutline(12);
        nDDOUtility::requestOnTutorialFlg(101);
    }
}

__attribute__((weak)) void cpJob10::callbackCaughtTest(cHitInfo* pHitInfo) {
    cpStateManager* t1 = mpHuman->getStateActionPtr();
    if (t1->mpCurrentState == nullptr || t1->getStateNo() != 283) {
        return;
    }
    
    const cAttackParam* t2 = pHitInfo->getAttackParam();
    if (t2 == nullptr || t2->mGuardAngle == 2 || t2->mAttackID == 70) {
        return;
    }
    
    cState* pDodgeState = mpHuman->getStateActionPtr()->mpCurrentState;
    if (reinterpret_cast<u8*>(pDodgeState)[0x4c] != 0) {
        return;
    }
    reinterpret_cast<u8*>(pDodgeState)[0x4c] = 1;
    mpSpiritMgr->dodge();
    
    const cContextPlayerInfo* t3 = mpHuman->getContextPlayerInfo();
    if (t3 != nullptr) {
        s32 level = 0;
        s32 param = 0;
        const bool isEnableAbility0409 = t3->checkAbility(static_cast<nAbility::ABILITY_ID>(409), level, param, 0);
        if (isEnableAbility0409) {
            mpHuman->requestStaminaUpdate(static_cast<nHuman::STMN_TBL_BANK>(1), 12, level, false);
        }
    }
    
    uHuman* t4 = mpHuman;
    if (t4->isMaster() && t4->mIsPlayer) {
        mpHuman->requestOutline(12);
        nDDOUtility::requestOnTutorialFlg(101);
    }
}

__attribute__((weak)) void cpJob10::makeShlDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpJob10::makeShlDamageAttackInfo")
    /* stub */
}

void cpJob10::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mCS04AimPos.x = offset.x + mCS04AimPos.x;
    mCS04AimPos.y = offset.y + mCS04AimPos.y;
    mCS04AimPos.z = offset.z + mCS04AimPos.z;
    mCs08ShlPos.x = offset.x + mCs08ShlPos.x;
    mCs08ShlPos.y = offset.y + mCs08ShlPos.y;
    mCs08ShlPos.z = offset.z + mCs08ShlPos.z;
}

__attribute__((weak)) void cpJob10::callbackReqEnchant() {
    DDON_STUB("cpJob10::callbackReqEnchant")
    /* stub */
}

__attribute__((weak)) void cpJob10::EffectProc() {
    DDON_STUB("cpJob10::EffectProc")
    /* stub */
}

__attribute__((weak)) void cpJob10::BoostBoostProc() {
    DDON_STUB("cpJob10::BoostBoostProc")
    /* stub */
}

void cpJob10::reqBoostMode(cpJob10::BOOST_MODE mode) {
    // Approximate from the ELF
    cSpiritManager* t0 = mpSpiritMgr;
    if (static_cast<unsigned int>(mode - 1) <= 1) {
        if (t0->mpStateNow->getSpiritState() != cpJob10::cSpiritManager::SPIRIT_STATE_BOOST) {
            t0->mpStateNow = static_cast<cSpiritManager::cSpiritState*>(&t0->mStateBoost);
            (&t0->mStateBoost)->init();
            t0->mpStateNow->setBoostMode(mode);
        }
    } else {
        if (mode == BOOST_MODE_NORMAL) {
            if (t0->mpStateNow->getSpiritState() != cpJob10::cSpiritManager::SPIRIT_STATE_NORMAL) {
                t0->mpStateNow = static_cast<cSpiritManager::cSpiritState*>(&t0->mStateNormal);
                (&t0->mStateNormal)->init();
            }
        }
    }
}

bool cpJob10::isBoosting() {
    return mpSpiritMgr->mpStateNow->getSpiritState() == cpJob10::cSpiritManager::SPIRIT_STATE_BOOST;
}

u32 cpJob10::getBoostMode() const {
    return static_cast<u32>(mpSpiritMgr->mpStateNow->getBoostMode());
}

__attribute__((weak)) bool cpJob10::canReqBoost() const {
    DDON_STUB("cpJob10::canReqBoost")
    return {};
}

void cpJob10::addSpirit(f32 addval) {
    mpSpiritMgr->addSpirit(addval, 1.0f);
}

__attribute__((weak)) f32 cpJob10::getSpiritRate() const {
    DDON_STUB("cpJob10::getSpiritRate")
    return {};
}

__attribute__((weak)) void cpJob10::reqAttackChargeSpirit(cHitInfo* pHitInfo) {
    DDON_STUB("cpJob10::reqAttackChargeSpirit")
    /* stub */
}

u32 cpJob10::convertBoostMotNo(u32 motNo) {
    if (mpSpiritMgr->mpStateNow->getSpiritState() == cpJob10::cSpiritManager::SPIRIT_STATE_BOOST) {
        return (mpSpiritMgr->mpStateNow->getBoostMode() == BOOST_MODE_NUKE) ? (motNo | 3584u) : motNo;
    } else {
        return motNo;
    }
}

__attribute__((weak)) void cpJob10::setJob10Motion(u32 motNo, bool forcible, u32 attr, f32 hokan, f32 frame, f32 speed) {
    DDON_STUB("cpJob10::setJob10Motion")
    /* stub */
}

u16 cpJob10::getActFreeWork() const {
    return static_cast<unsigned short>(cContextInterface::getActFreeWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter));
}

void cpJob10::setActFreeWork(u16 work) {
    // Approximate from the ELF
    cContextInterface::setActFreeWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter, static_cast<u32>(work));
}

void cpJob10::reqDispNoSpirit() {
    // Approximate from the ELF
    mIsDispNoSpiritUi = true;
    if (0.0f >= mCantDispNoSpiritUiTimer) {
        uHuman* t0 = mpHuman;
        if (t0->isMaster()) {
            if ((t0->uDDOModel::mUnitId & 8u) != 0) {
                mDispNoSpiritUiTimer = mpHuman->getJobAdjustParam(65u);
                static_cast<sGUIExt*>(sGUI::getInstance())->startTextHud(69u, 0xFFFFFFFFu);
                if (0.0f >= mCantDispNoSpiritSeTimer) {
                    mCantDispNoSpiritSeTimer = mpHuman->getJobAdjustParam(68u);
                    sSound* t1 = sSound::getInstance();
                    rSoundRequest* t2 = mpHuman->mpMotionSe->getRequest(3u);
                    static_cast<sSoundExt*>(t1)->requestSeEx(t2, 161u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 8);
                }
            }
        }
    }
}

__attribute__((weak)) bool cpJob10::canEndureInClimb() {
    DDON_STUB("cpJob10::canEndureInClimb")
    return {};
}

bool cpJob10::checkCndEnableDelayCombo() const {
    // Approximate from the ELF
    if (mpHuman != nullptr) {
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

__attribute__((weak)) void cpJob10::callbackFantasticBoost() {
    DDON_STUB("cpJob10::callbackFantasticBoost")
    /* stub */
}

void cpJob10::rgeEndBoostMode() {
    mCantDispNoSpiritUiTimer = 15.0f;
    mpSpiritMgr->reqEndBoost();
}

bool cpJob10::checkCanEndBoost() {
    // Approximate from the ELF
    u32 nowAct = nHumanActUtility::getActionNo(*mpHuman);
    if (mpSpiritMgr->mpStateNow->getBoostMode() != BOOST_MODE_NORMAL) {
        if (!nHumanActUtility::cheakSequence(*mpHuman, 0u, 1u, MOT_BASE)) {
            if (!nHumanActUtility::cheakSequence(*mpHuman, 1u, 1u, MOT_BASE)) {
                if (!nHumanActUtility::cheakSequence(*mpHuman, 5u, 1u, MOT_BASE)) {
                    if ((mpHuman->mObjStatus & 8192ul) != 0) {
                        if (mpHuman->mpKeyCommand != nullptr) {
                            if (!mpHuman->mpKeyCommand->mIsCanceled) {
                                if (mpHuman->mpJob10->isJob10ActionEnd) {
                                    if (nowAct != 4105) {
                                        if (nowAct == 4110) {
                                        }
                                    }
                                    return true;
                                } else {
                                    if (nowAct != 4105) {
                                        if (nowAct == 4110) {
                                            return true;
                                        } else {
                                            return false;
                                        }
                                    } else {
                                        return true;
                                    }
                                }
                            } else {
                                if (nowAct != 4105) {
                                    if (nowAct == 4110) {
                                    }
                                }
                                return true;
                            }
                        } else {
                            if (mpHuman->mpJob10->isJob10ActionEnd) {
                                if (nowAct != 4105) {
                                    if (nowAct == 4110) {
                                    }
                                }
                                return true;
                            } else {
                                if (nowAct != 4105) {
                                    if (nowAct == 4110) {
                                        return true;
                                    } else {
                                        return false;
                                    }
                                } else {
                                    return true;
                                }
                            }
                        }
                    } else {
                        if (nowAct != 4105) {
                            if (nowAct == 4110) {
                            }
                        }
                        return true;
                    }
                } else {
                    if (nowAct != 4105) {
                        if (nowAct == 4110) {
                        }
                    }
                    return true;
                }
            } else {
                if (nowAct != 4105) {
                    if (nowAct == 4110) {
                    }
                }
                return true;
            }
        } else {
            if (nowAct != 4105) {
                if (nowAct == 4110) {
                }
            }
            return true;
        }
    } else {
        return false;
    }
}

__attribute__((weak)) void cpJob10::updateJob10UI() {
    DDON_STUB("cpJob10::updateJob10UI")
    /* stub */
}

__attribute__((weak)) void cpJob10::SetNSTimer() {
    DDON_STUB("cpJob10::SetNSTimer")
    /* stub */
}

__attribute__((weak)) void cpJob10::reqHealPartyHealAll() {
    DDON_STUB("cpJob10::reqHealPartyHealAll")
    /* stub */
}

bool cpJob10::canUseCs02Air() const {
    f32 t0 = mpHuman->getJobAdjustParam(36u);
    return mUseNumCustom02Air < static_cast<unsigned int>(static_cast<long>(t0));
}

void cpJob10::useCs02Air() {
    mUseNumCustom02Air = mUseNumCustom02Air + 1u;
}

bool cpJob10::canUseCs02Shrink() const {
    // Approximate from the ELF
    uHuman* t0 = mpHuman;
    u64 t1 = t0->mObjStatus;
    if ((t0->mObjStatus & 0x1000001ul) == 0x1000001) {
        cpOcdCtrl* pOcdCtrl = t0->getOcdCtrlPtr();
        if (pOcdCtrl != nullptr) {
            if (pOcdCtrl->isOcdActive(4103u)) {
                return false;
            } else {
                if (pOcdCtrl->isOcdActive(4108u)) {
                    return false;
                } else {
                    if (pOcdCtrl->isOcdActive(4100u)) {
                        return false;
                    } else {
                        if (pOcdCtrl->isOcdActive(4106u)) {
                            return false;
                        } else {
                            if (pOcdCtrl->isOcdActive(4107u)) {
                                return false;
                            } else {
                                if (pOcdCtrl->isOcdActive(4110u)) {
                                    return false;
                                } else {
                                    if (pOcdCtrl->isOcdActive(4111u)) {
                                        return false;
                                    } else {
                                        uHuman* t9 = mpHuman;
                                        unsigned long t10 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
                                        if (t10 != 0) {
                                            unsigned char t11 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t10) + 40);
                                            if (static_cast<unsigned char>(t11 + 255) > 9) {
                                                return false;
                                            } else {
                                                u32 t12 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(t11));
                                                u32 t14 = nHuman::getCustomSkillIdArrayIndex(nHuman::CUSTOM_SKILL_ID_02);
                                                return static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t10 + (static_cast<unsigned long>(t12) * 80)) + (static_cast<unsigned long>(t14) * 4)) + 2376)) > 5;
                                            }
                                        } else {
                                            return false;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        } else {
            unsigned long t10 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
            if (t10 != 0) {
                unsigned char t11 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t10) + 40);
                if (static_cast<unsigned char>(t11 + 255) > 9) {
                    return false;
                } else {
                    u32 t12 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(t11));
                    u32 t14 = nHuman::getCustomSkillIdArrayIndex(nHuman::CUSTOM_SKILL_ID_02);
                    return static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t10 + (static_cast<unsigned long>(t12) * 80)) + (static_cast<unsigned long>(t14) * 4)) + 2376)) > 5;
                }
            } else {
                return false;
            }
        }
    } else {
        return false;
    }
}

bool cpJob10::canUseCs02AirBlow() const {
    // Approximate from the ELF
    uHuman* t0 = mpHuman;
    f32 t1 = t0->getJobAdjustParam(36u);
    const u32 t2 = mUseNumCustom02Air;
    if (t2 < static_cast<unsigned int>(static_cast<long>(t1))) {
        uHuman* t3 = mpHuman;
        u64 t4 = t3->mObjStatus;
        if ((t3->mObjStatus & 10ul) == 10) {
            cpOcdCtrl* pOcdCtrl = t3->getOcdCtrlPtr();
            if (pOcdCtrl != nullptr) {
                if (pOcdCtrl->isOcdActive(4103u)) {
                    return false;
                } else {
                    if (pOcdCtrl->isOcdActive(4108u)) {
                        return false;
                    } else {
                        if (pOcdCtrl->isOcdActive(4100u)) {
                            return false;
                        } else {
                            if (pOcdCtrl->isOcdActive(4106u)) {
                                return false;
                            } else {
                                if (pOcdCtrl->isOcdActive(4107u)) {
                                    return false;
                                } else {
                                    if (pOcdCtrl->isOcdActive(4110u)) {
                                        return false;
                                    } else {
                                        if (pOcdCtrl->isOcdActive(4111u)) {
                                            return false;
                                        } else {
                                            uHuman* t12 = mpHuman;
                                            unsigned long t13 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
                                            if (t13 != 0) {
                                                unsigned char t14 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t13) + 40);
                                                if (static_cast<unsigned char>(t14 + 255) > 9) {
                                                    return false;
                                                } else {
                                                    u32 t15 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(t14));
                                                    u32 t17 = nHuman::getCustomSkillIdArrayIndex(nHuman::CUSTOM_SKILL_ID_02);
                                                    return static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t13 + (static_cast<unsigned long>(t15) * 80)) + (static_cast<unsigned long>(t17) * 4)) + 2376)) > 5;
                                                }
                                            } else {
                                                return false;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                unsigned long t13 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
                if (t13 != 0) {
                    unsigned char t14 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t13) + 40);
                    if (static_cast<unsigned char>(t14 + 255) > 9) {
                        return false;
                    } else {
                        u32 t15 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(t14));
                        u32 t17 = nHuman::getCustomSkillIdArrayIndex(nHuman::CUSTOM_SKILL_ID_02);
                        return static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t13 + (static_cast<unsigned long>(t15) * 80)) + (static_cast<unsigned long>(t17) * 4)) + 2376)) > 5;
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

bool cpJob10::canUseCs02Dodge() const {
    return mpHuman->getStateActionPtr()->getStateNo() == 283;
}

bool cpJob10::canUseCs02() const {
    return (mpHuman->getActMgrPtr()->getActionNo() - 4105u) > 4u;
}

bool cpJob10::canUseCs02FromCs03() const {
    return (mpHuman->getActMgrPtr()->getActionNo() - 4105u) <= 4u;
}

__attribute__((weak)) f32 cpJob10::getCs04LockOnRange() const {
    DDON_STUB("cpJob10::getCs04LockOnRange")
    return {};
}

__attribute__((weak)) void cpJob10::updateCS04() {
    DDON_STUB("cpJob10::updateCS04")
    /* stub */
}

bool cpJob10::isExistImpactForce() {
    if (!nHumanActUtility::searchMyShlFromShlID(*mpHuman, nShlBase::SHL_ID_JOB10_CS05)) {
        return nHumanActUtility::searchMyShlFromShlID(*mpHuman, nShlBase::SHL_ID_JOB10_CS05_LV2);
    } else {
        return true;
    }
}

__attribute__((weak)) const MtVector3 cpJob10::getImpactForcePos(bool isNextLv) const {
    DDON_STUB("cpJob10::getImpactForcePos")
    __builtin_unreachable();
}

__attribute__((weak)) void cpJob10::reqCS05Explosion(bool islv6) {
    DDON_STUB("cpJob10::reqCS05Explosion")
    /* stub */
}

__attribute__((weak)) void cpJob10::updateCS05() {
    DDON_STUB("cpJob10::updateCS05")
    /* stub */
}

bool cpJob10::isSpritBarrier() {
    return mIsActiveSpritBarrier;
}

__attribute__((weak)) void cpJob10::updateCs06() {
    DDON_STUB("cpJob10::updateCs06")
    /* stub */
}

void cpJob10::reqActiveSpritBarrier(bool isLv2) {
    mIsActiveSpritBarrier = true;
    mBarrierChargeForce = 0.0f;
    mSpritBarrierCount = static_cast<u32>(isLv2 + 1);
}

void cpJob10::reqReleaseSpritBarrier() {
    mIsActiveSpritBarrier = false;
    mSpritBarrierCount = 0;
}

void cpJob10::reqPoseSpritBarrier() {
    mIsActiveSpritBarrier = false;
}

bool cpJob10::isSpritBarrierCharged() {
    f32 t1 = mpHuman->getJobAdjustParam(43u);
    return mBarrierChargeForce >= t1;
}

bool cpJob10::isBarrierPoweruped() {
    return mIsBarrierPoweruped;
}

void cpJob10::setBarrierPoweruped(bool flg) {
    mIsBarrierPoweruped = flg;
}

__attribute__((weak)) void cpJob10::spritBarrierDamageNotice(cHitInfo* pHitLocalInfo) {
    DDON_STUB("cpJob10::spritBarrierDamageNotice")
    /* stub */
}

__attribute__((weak)) void cpJob10::spritBarrierAttackNotice(f32 attackval) {
    DDON_STUB("cpJob10::spritBarrierAttackNotice")
    /* stub */
}

const MtVector3& cpJob10::getCs08Pos() const {
    return mCs08ShlPos;
}

__attribute__((weak)) f32 cpJob10::getCs08ChargeRate() const {
    DDON_STUB("cpJob10::getCs08ChargeRate")
    return {};
}

f32 cpJob10::getCs08ChargeRateCache() const {
    return mCs08ChargeRateCache;
}

__attribute__((weak)) cpJob10::CS08_SHL_SIZE cpJob10::getCs08ShlSize() const {
    DDON_STUB("cpJob10::getCs08ShlSize")
    return {};
}

cpJob10::CS08_SHL_SIZE cpJob10::getCs08ShlSizeCache() const {
    // Approximate from the ELF
    return static_cast<CS08_SHL_SIZE>(mCs08ShlSizeCache);
}

__attribute__((weak)) void cpJob10::setCs08ShlSizeCache(cpJob10::CS08_SHL_SIZE shlSize) {
    DDON_STUB("cpJob10::setCs08ShlSizeCache")
    /* stub */
}

f32 cpJob10::getCs08PreShlChargeFrameMax() const {
    // Approximate from the ELF
    f32 chargeFrameMax = mpHuman->getJobAdjustParam(51u);
    unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
    if (t0 != 0) {
        if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) <= 9) {
            u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
            if (static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 80)) + (static_cast<unsigned long>(nHuman::getCustomSkillIdArrayIndex(nHuman::CUSTOM_SKILL_ID_08)) * 4)) + 2376)) > 5) {
                return mpHuman->getJobAdjustParam(52u);
            } else {
                return chargeFrameMax;
            }
        } else {
            return chargeFrameMax;
        }
    } else {
        return chargeFrameMax;
    }
}

void cpJob10::generateShlCs08(u32 skillLv) {
    static const u32 levelMultiply[11] = {
        0,
        0,
        1,
        2,
        3,
        4,
        5,
        6,
        7,
        8,
        10,
    };
    const f32 min = mpHuman->getJobAdjustParam(39u);
    const f32 max = mpHuman->getJobAdjustParam(40u);
    const unsigned int t0 = levelMultiply[skillLv];
    mCs08ContinueFrameMax = min + (((max - min) * static_cast<float>(t0)) / 10.0f);
    if (mCs08ChargeRateCache == 1.0f) {
        const f32 bonusMin = mpHuman->getJobAdjustParam(69u);
        const f32 bonusMax = mpHuman->getJobAdjustParam(70u);
        mCs08ContinueFrameMax = mCs08ContinueFrameMax + (bonusMin + (((bonusMax - bonusMin) * static_cast<float>(t0)) / 10.0f));
        mCs08ContinueFrame = 0.0f;
        mHsCs08Shl = true;
    } else {
        mCs08ContinueFrame = 0.0f;
        mHsCs08Shl = true;
    }
}

__attribute__((weak)) void cpJob10::updateCs08() {
    DDON_STUB("cpJob10::updateCs08")
    /* stub */
}

__attribute__((weak)) void cpJob10::requestCs08Effect() {
    DDON_STUB("cpJob10::requestCs08Effect")
    /* stub */
}

__attribute__((weak)) void cpJob10::updateCs08Effect() {
    DDON_STUB("cpJob10::updateCs08Effect")
    /* stub */
}

__attribute__((weak)) void cpJob10::updateCs08Pos() {
    DDON_STUB("cpJob10::updateCs08Pos")
    /* stub */
}

bool cpJob10::canShotCs08Shl() const {
    cpChargeCtrl* pChargeCtrl = mpHuman->getChargeCtrlPtr();
    f32 t1 = mpHuman->getJobAdjustParam(55u);
    return pChargeCtrl->mCharge_Gi[0] > t1;
}

__attribute__((weak)) void cpJob10::updateChargeRateCache() {
    DDON_STUB("cpJob10::updateChargeRateCache")
    /* stub */
}

inline cpJob10::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob10::MyDTI cpJob10::DTI("cpJob10", &::cpJobBase::DTI, 416ul, 0u, 0u);

__attribute__((weak)) MtObject* cpJob10::MyDTI::newInstance() const {
    DDON_STUB("cpJob10::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cpJob10::cSpiritManager::getDTI() const {
    return cpJob10::cSpiritManager::DTI;
}

__attribute__((weak)) void cpJob10::cSpiritManager::addSpirit(f32 addval, f32 rate) {
    DDON_STUB("cpJob10::cSpiritManager::addSpirit")
    /* stub */
}

__attribute__((weak)) void cpJob10::cSpiritManager::reqEndBoost() {
    DDON_STUB("cpJob10::cSpiritManager::reqEndBoost")
    /* stub */
}

void cpJob10::cSpiritManager::writeContext() {
    // Approximate from the ELF
    uHuman* t0 = getHuman();
    u16 work = cContextInterface::getCustomWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
    BOOST_MODE t1 = mpStateNow->getBoostMode();
    if (t1 == cpJob10::BOOST_MODE_NUKE) {
        if (static_cast<unsigned int>(mpStateNow->getBoostMode()) <= 2) {
            cContextInterface::setFJobWork0(t0->mContextInterface.mpContextInstance, getSpirit());
            f32 t2 = mpStateNow->getSpiritTimer();
            cContextInterface::setFJobWork1(t0->mContextInterface.mpContextInstance, t2);
            cContextInterface::setCustomWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, (work & 63999) | 1024);
        } else {
            cContextInterface::setCustomWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, (work & 63999) | 1024);
        }
    } else {
        if (t1 == cpJob10::BOOST_MODE_SUPPORT) {
            if (static_cast<unsigned int>(mpStateNow->getBoostMode()) <= 2) {
                cContextInterface::setFJobWork0(t0->mContextInterface.mpContextInstance, getSpirit());
                f32 t2 = mpStateNow->getSpiritTimer();
                cContextInterface::setFJobWork1(t0->mContextInterface.mpContextInstance, t2);
                cContextInterface::setCustomWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, (work & 63999) | 512);
            } else {
                cContextInterface::setCustomWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, (work & 63999) | 512);
            }
        } else {
            if (static_cast<unsigned int>(mpStateNow->getBoostMode()) <= 2) {
                cContextInterface::setFJobWork0(t0->mContextInterface.mpContextInstance, getSpirit());
                f32 t2 = mpStateNow->getSpiritTimer();
                cContextInterface::setFJobWork1(t0->mContextInterface.mpContextInstance, t2);
                cContextInterface::setCustomWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, work & 63999);
            } else {
                cContextInterface::setCustomWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, work & 63999);
            }
        }
    }
}

__attribute__((weak)) void cpJob10::cSpiritManager::readContext() {
    DDON_STUB("cpJob10::cSpiritManager::readContext")
    /* stub */
}

__attribute__((weak)) void cpJob10::cSpiritManager::decreaseSpirit() {
    DDON_STUB("cpJob10::cSpiritManager::decreaseSpirit")
    /* stub */
}

__attribute__((weak)) bool cpJob10::cSpiritManager::boostEndCheck() {
    u32 nowAct = nHumanActUtility::getActionNo(*getHuman());
    bool ret = false;
    
    if (getSpirit() <= 0.0f && mpStateNow->getSpiritState() == SPIRIT_STATE_BOOST) {
        if (nHumanActUtility::cheakSequence(*getHuman(), 0u, 1u, MOT_BASE) ||
            nHumanActUtility::cheakSequence(*getHuman(), 1u, 1u, MOT_BASE) ||
            nHumanActUtility::cheakSequence(*getHuman(), 5u, 1u, MOT_BASE) ||
            (getHuman()->mObjStatus & 8192ul) == 0 ||
            (getHuman()->mpKeyCommand && getHuman()->mpKeyCommand->mIsCanceled) ||
            getHuman()->mpJob10->isJob10ActionEnd) {
            ret = true;
        }
    }
    
    if (getSpirit() <= 0.0f && mpStateNow->getSpiritState() == SPIRIT_STATE_BOOST) {
        switch (nowAct) {
        case 4105:
        case 4110:
            ret = true;
            break;
        case 4124:
            ret = false;
            break;
        case 8206:
            if (nHumanActUtility::cheakSequence(*getHuman(), 16u, 1u, MOT_BASE)) {
                ret = true;
            }
            break;
        }
    }
    return ret;
}

inline cpJob10::cSpiritManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob10::cSpiritManager::MyDTI cpJob10::cSpiritManager::DTI("cpJob10::cSpiritManager", &::MtObject::DTI, 80ul, 0u, 0u);

MtObject* cpJob10::cSpiritManager::MyDTI::newInstance() const {
    return new (16u) cpJob10::cSpiritManager;
}

const MtDTI& cpJob10::cSpiritManager::cSpiritStateNormal::getDTI() const {
    return cpJob10::cSpiritManager::cSpiritStateNormal::DTI;
}

__attribute__((weak)) void cpJob10::cSpiritManager::cSpiritStateNormal::attack(f32 addval) {
    DDON_STUB("cpJob10::cSpiritManager::cSpiritStateNormal::attack")
    /* stub */
}

__attribute__((weak)) void cpJob10::cSpiritManager::cSpiritStateNormal::dodge() {
    DDON_STUB("cpJob10::cSpiritManager::cSpiritStateNormal::dodge")
    /* stub */
}

__attribute__((weak)) f32 cpJob10::cSpiritManager::cSpiritStateNormal::getDecreaseVal() {
    DDON_STUB("cpJob10::cSpiritManager::cSpiritStateNormal::getDecreaseVal")
    return {};
}

void cpJob10::cSpiritManager::cSpiritStateNormal::init() {
    mSpiritTimer = 0.0f;
}

f32 cpJob10::cSpiritManager::cSpiritStateNormal::getSpiritTimer() const {
    return mSpiritTimer;
}

void cpJob10::cSpiritManager::cSpiritStateNormal::setSpiritTimer(f32 val) {
    mSpiritTimer = val;
}

inline cpJob10::cSpiritManager::cSpiritStateNormal::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob10::cSpiritManager::cSpiritStateNormal::MyDTI cpJob10::cSpiritManager::cSpiritStateNormal::DTI("cpJob10::cSpiritManager::cSpiritStateNormal", &::cpJob10::cSpiritManager::cSpiritState::DTI, 24ul, 0u, 0u);

MtObject* cpJob10::cSpiritManager::cSpiritStateNormal::MyDTI::newInstance() const {
    return new (16u) cpJob10::cSpiritManager::cSpiritStateNormal;
}

const MtDTI& cpJob10::cSpiritManager::cSpiritState::getDTI() const {
    return cpJob10::cSpiritManager::cSpiritState::DTI;
}

cpJob10::cSpiritManager::SPIRIT_STATE cpJob10::cSpiritManager::cSpiritState::getSpiritState() const {
    return cpJob10::cSpiritManager::SPIRIT_STATE_NORMAL;
}

f32 cpJob10::cSpiritManager::cSpiritState::getDecreaseVal() {
    return 0.0f;
}

f32 cpJob10::cSpiritManager::cSpiritState::getSpiritTimer() const {
    return 0.0f;
}

f32 cpJob10::cSpiritManager::cSpiritState::getBreakTimer() const {
    return 0.0f;
}

cpJob10::BOOST_MODE cpJob10::cSpiritManager::cSpiritState::getBoostMode() const {
    return cpJob10::BOOST_MODE_NORMAL;
}

inline cpJob10::cSpiritManager::cSpiritState::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob10::cSpiritManager::cSpiritState::MyDTI cpJob10::cSpiritManager::cSpiritState::DTI("cpJob10::cSpiritManager::cSpiritState", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* cpJob10::cSpiritManager::cSpiritState::MyDTI::newInstance() const {
    return new (16u) cpJob10::cSpiritManager::cSpiritState;
}

const MtDTI& cpJob10::cSpiritManager::cSpiritStateBoost::getDTI() const {
    return cpJob10::cSpiritManager::cSpiritStateBoost::DTI;
}

cpJob10::cSpiritManager::SPIRIT_STATE cpJob10::cSpiritManager::cSpiritStateBoost::getSpiritState() const {
    return cpJob10::cSpiritManager::SPIRIT_STATE_BOOST;
}

__attribute__((weak)) f32 cpJob10::cSpiritManager::cSpiritStateBoost::getDecreaseVal() {
    DDON_STUB("cpJob10::cSpiritManager::cSpiritStateBoost::getDecreaseVal")
    return {};
}

cpJob10::BOOST_MODE cpJob10::cSpiritManager::cSpiritStateBoost::getBoostMode() const {
    // Approximate from the ELF
    return static_cast<BOOST_MODE>(mBoostMode);
}

__attribute__((weak)) void cpJob10::cSpiritManager::cSpiritStateBoost::setBoostMode(cpJob10::BOOST_MODE boostMode) {
    DDON_STUB("cpJob10::cSpiritManager::cSpiritStateBoost::setBoostMode")
    /* stub */
}

inline cpJob10::cSpiritManager::cSpiritStateBoost::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob10::cSpiritManager::cSpiritStateBoost::MyDTI cpJob10::cSpiritManager::cSpiritStateBoost::DTI("cpJob10::cSpiritManager::cSpiritStateBoost", &::cpJob10::cSpiritManager::cSpiritState::DTI, 24ul, 0u, 0u);

MtObject* cpJob10::cSpiritManager::cSpiritStateBoost::MyDTI::newInstance() const {
    return new (16u) cpJob10::cSpiritManager::cSpiritStateBoost;
}

template MtTypedArray<uShlBase>::~MtTypedArray();

