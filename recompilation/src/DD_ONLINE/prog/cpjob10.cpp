// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpjob10.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nKeyCommand.h"
#include "../../generated/shared/nSound.constants.h"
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

namespace nHuman { extern const cActList HumanJob10BaseActList[27]; }
namespace nHuman { extern const cActList HumanJob10CustomActList[34]; }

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

MtObject* cpJob10::MyDTI::newInstance() const {
    return new (16u) cpJob10;
}

void* cpJob10::operator new(size_t sz, u32 align) {
    return cpJob10::getAllocator()->memAlloc(sz, align, cpJob10::DTI.getID());
}

cpJob10::cpJob10() {
    mpSpiritMgr = new (16u) cSpiritManager(this);
    isDispHanyouEft = false;
    isDispBoostEft = false;
    isDispZanzouEft = false;
    mEfcLanceHanyouHnd = nullptr;
    mEfcLanceZanzouHnd = nullptr;
    mEfcLanceNormalHnd = nullptr;
    mEfcLanceNukeBoostHnd = nullptr;
    mEfcLanceSupportBoostHnd = nullptr;
    mEfcBoostAuraHnd = nullptr;
    mRampageType = 0u;
    mUseNumCustom02Air = 0u;
    mCustom4RotX = 0.0f;
    mCS04AimPos = MtVector3::Zero;
    mIsReqDeleteCS05 = false;
    mCS05DleteTimer = 0.0f;
    mCS05DleteTimerMax = 13.0f;
    mCS05Timer = 0.0f;
    mIsActiveSpritBarrier = false;
    mSpritBarrierCount = 0u;
    mBarrierChargeForce = 0.0f;
    mBarrierBreakImuneTimer = 0.0f;
    mpCs08EfcUnit = nullptr;
    mpCs08EfcHnd = nullptr;
    mpCs08EfcHndSphere = nullptr;
    mCs08ShlPos = MtVector3::Zero;
    mCs08ContinueFrame = 0.0f;
    mCs08ContinueFrameMax = 0.0f;
    mCs08ShlEfcEpvCenterTimer = 0.0f;
    mCs08ChargeRateCache = 0.0f;
    mCs08ShlSizeCache = 0u;
    mHsCs08Shl = false;
    isDispBoostNukeSe = false;
    isDispBoostSupSe = false;
    isJob10ActionEnd = false;
    mChargeCoolDown = 0.0f;
    mRampageType = 0u;
    mNormalSupporTimer = 0.0f;
    mDispBoostSelectHud = false;
    mIsDispNoSpiritUi = false;
    mDispNoSpiritUiTimer = 0.0f;
    mCantDispNoSpiritUiTimer = 0.0f;
    mCantDispNoSpiritSeTimer = 0.0f;
    mIsCanClimbEndure = false;
    mCanClimbEndureTimer = 0.0f;
    mIsBarrierPoweruped = false;
}

cpJob10::~cpJob10() {
    if (mpSpiritMgr != nullptr) {
        delete mpSpiritMgr;
        mpSpiritMgr = nullptr;
    }
    if (mpCs08EfcUnit != nullptr) {
        sUnit::getInstance()->remove(mpCs08EfcUnit);
        if (mpCs08EfcHnd != nullptr) {
            delete mpCs08EfcHnd;
            mpCs08EfcHnd = nullptr;
        }
    }
}

void cpJob10::setupJobData() {
    this->cpJobBase::setupJobData();
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->getActMgrPtr()->setActionList(1u, nHuman::HumanJob10CustomActList, static_cast<rActionParam*>(nullptr));
    mpHuman->getActMgrPtr()->setActionList(2u, nHuman::HumanJob10BaseActList, static_cast<rActionParam*>(nullptr));
    setJobMotion("job10", "RES_ID_M0010_CO_LMT", 768u);
    setJobMotion("job10", "RES_ID_M0010_AT_LMT", 1024u);
    setJobMotion("job10", "RES_ID_M0010_BOOST_AT_LMT", 3584u);
    setJobMotionParam("job10", "RES_ID_M0010_CO_MOTPARAM", 768u);
    setJobMotionParam("job10", "RES_ID_M0010_AT_MOTPARAM", 1024u);
    setJobMotionParam("job10", "RES_ID_M0010_AT_MOTPARAM", 3584u);
    setJobParam("job10", "RES_ID_JOB10PARAM_AJP");
    setJumpParam("job10", "RES_ID_JOB10JMPPARAM_JMP");
    setCollision("job10", "RES_ID_JOB10_ATK_COL", 1u);
    setShlParam("job10", "RES_ID_JOB10_SHL");
    setEpvData("job10", "RES_ID_P_PL0010_EPV");
    setJobSe("job10", "RES_ID_JOB_10_SRQR");
    setStaminaParam("job10", "RES_ID_JOB10_SDT");
    if (mpHuman->mpKeyCommand != nullptr) {
        mpHuman->mpKeyCommand->setCommandTbl(1, Job10BaseActCommand);
        mpHuman->mpKeyCommand->setCommandTbl(0, Job10CustomSkillCommand);
        mpHuman->mpKeyCommand->mpFuncCmdTbl.elems[0] = Job10FuncCommandTbl;
    }
    if (mpHuman->isMaster()) {
        setCameraParam("job10", "RES_ID_PL10_CPL");
        uHuman* t0 = mpHuman;
        if (t0->isMaster()) {
            if (t0->uDDOModel::mIsPlayer) {
                static_cast<sGUIExt*>(sGUI::getInstance())->createHudJob10Gauge();
            }
        }
    } else {
        uHuman* t0 = mpHuman;
        if (t0->isMaster()) {
            if (t0->uDDOModel::mIsPlayer) {
                static_cast<sGUIExt*>(sGUI::getInstance())->createHudJob10Gauge();
            }
        }
    }
}

void cpJob10::setupJobDataSafeArea() {
    cSpiritManager* t0 = mpSpiritMgr;
    t0->mSpirit_Gi = 0.0f;
    t0->mpStateNow->setSpiritTimer(0.0f);
    uHuman* t1 = t0->mpParent->mpHuman;
    cContextInterface::setFJobWork0(t1->mContextInterface.mpContextInstance, t0->mSpirit_Gi);
    f32 t2 = t0->mpStateNow->getSpiritTimer();
    cContextInterface::setFJobWork1(t1->mContextInterface.mpContextInstance, t2);
    uHuman* t3 = mpHuman;
    if (t3 == nullptr) {
        return;
    }
    if (!t3->isMaster()) {
        return;
    }
    if (!t3->uDDOModel::mIsPlayer) {
        return;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->createHudJob10Gauge();
    static_cast<sGUIExt*>(sGUI::getInstance())->HudJob10Gauge_updateState(nGUIHudJob10::GAUGE_MODE_NORMAL, 0.0f, 1.0f);
}

void cpJob10::init() {
    mpSpiritMgr->readContext();
}

void cpJob10::setup() {
    this->cpJobBase::setup();
    cpRootComponent* pRootComponent = static_cast<cpRootComponent*>(getRootComponent());
    if (pRootComponent == nullptr) {
        return;
    }
    pRootComponent->compMoveAfter.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpJob10::compMoveAfter, "");
}

void cpJob10::compMoveAfter() {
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

void cpJob10::reset() {
    this->cpJobBase::reset();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->uDDOModel::mIsPlayer) {
        return;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteHudJob10Gauge();
}

void cpJob10::update() {
    this->cpJobBase::update();
    if (mChargeCoolDown > 0.0f) {
        mChargeCoolDown = mChargeCoolDown - sMain::getInstance()->mDeltaTime;
        cSpiritManager* t0 = mpSpiritMgr;
        t0->mpStateNow->update();
        if (t0->mpParent->mpHuman->isMaster()) {
            t0->writeContext();
        } else {
            t0->readContext();
        }
        t0->decreaseSpirit();
        BoostBoostProc();
        if (mNormalSupporTimer > 0.0f) {
            mNormalSupporTimer = mNormalSupporTimer - sMain::getInstance()->mDeltaTime;
            if (mpHuman == nullptr) {
                EffectProc();
                updateJob10UI();
                uHuman* t1 = mpHuman;
                if (t1->isMaster()) {
                    if (t1->uDDOModel::mIsPawn) {
                        if (mpSpiritMgr->mpStateNow->getSpiritState() == cpJob10::cSpiritManager::SPIRIT_STATE_BOOST) {
                            if (sSoundManager::getInstance()->getBattleState() != sBattleState::SYS_STATE_BATTLE) {
                                mCantDispNoSpiritUiTimer = 15.0f;
                                mpSpiritMgr->reqEndBoost();
                            }
                        }
                    }
                }
                updateCS04();
                updateCS05();
                updateCs06();
                updateCs08();
            } else {
                if (0.0f >= mNormalSupporTimer) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpHuman) + 9024) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpHuman) + 9024)) | 2;
                    EffectProc();
                    updateJob10UI();
                    uHuman* t1 = mpHuman;
                    if (t1->isMaster()) {
                        if (t1->uDDOModel::mIsPawn) {
                            if (mpSpiritMgr->mpStateNow->getSpiritState() == cpJob10::cSpiritManager::SPIRIT_STATE_BOOST) {
                                if (sSoundManager::getInstance()->getBattleState() != sBattleState::SYS_STATE_BATTLE) {
                                    mCantDispNoSpiritUiTimer = 15.0f;
                                    mpSpiritMgr->reqEndBoost();
                                }
                            }
                        }
                    }
                    updateCS04();
                    updateCS05();
                    updateCs06();
                    updateCs08();
                } else {
                    EffectProc();
                    updateJob10UI();
                    uHuman* t1 = mpHuman;
                    if (t1->isMaster()) {
                        if (t1->uDDOModel::mIsPawn) {
                            if (mpSpiritMgr->mpStateNow->getSpiritState() == cpJob10::cSpiritManager::SPIRIT_STATE_BOOST) {
                                if (sSoundManager::getInstance()->getBattleState() != sBattleState::SYS_STATE_BATTLE) {
                                    mCantDispNoSpiritUiTimer = 15.0f;
                                    mpSpiritMgr->reqEndBoost();
                                }
                            }
                        }
                    }
                    updateCS04();
                    updateCS05();
                    updateCs06();
                    updateCs08();
                }
            }
        } else {
            EffectProc();
            updateJob10UI();
            uHuman* t1 = mpHuman;
            if (t1->isMaster()) {
                if (t1->uDDOModel::mIsPawn) {
                    if (mpSpiritMgr->mpStateNow->getSpiritState() == cpJob10::cSpiritManager::SPIRIT_STATE_BOOST) {
                        if (sSoundManager::getInstance()->getBattleState() != sBattleState::SYS_STATE_BATTLE) {
                            mCantDispNoSpiritUiTimer = 15.0f;
                            mpSpiritMgr->reqEndBoost();
                        }
                    }
                }
            }
            updateCS04();
            updateCS05();
            updateCs06();
            updateCs08();
        }
    } else {
        cSpiritManager* t0 = mpSpiritMgr;
        t0->mpStateNow->update();
        if (t0->mpParent->mpHuman->isMaster()) {
            t0->writeContext();
        } else {
            t0->readContext();
        }
        t0->decreaseSpirit();
        BoostBoostProc();
        if (mNormalSupporTimer > 0.0f) {
            mNormalSupporTimer = mNormalSupporTimer - sMain::getInstance()->mDeltaTime;
            if (mpHuman == nullptr) {
                EffectProc();
                updateJob10UI();
                uHuman* t1 = mpHuman;
                if (t1->isMaster()) {
                    if (t1->uDDOModel::mIsPawn) {
                        if (mpSpiritMgr->mpStateNow->getSpiritState() == cpJob10::cSpiritManager::SPIRIT_STATE_BOOST) {
                            if (sSoundManager::getInstance()->getBattleState() != sBattleState::SYS_STATE_BATTLE) {
                                mCantDispNoSpiritUiTimer = 15.0f;
                                mpSpiritMgr->reqEndBoost();
                            }
                        }
                    }
                }
                updateCS04();
                updateCS05();
                updateCs06();
                updateCs08();
            } else {
                if (0.0f >= mNormalSupporTimer) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpHuman) + 9024) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpHuman) + 9024)) | 2;
                    EffectProc();
                    updateJob10UI();
                    uHuman* t1 = mpHuman;
                    if (t1->isMaster()) {
                        if (t1->uDDOModel::mIsPawn) {
                            if (mpSpiritMgr->mpStateNow->getSpiritState() == cpJob10::cSpiritManager::SPIRIT_STATE_BOOST) {
                                if (sSoundManager::getInstance()->getBattleState() != sBattleState::SYS_STATE_BATTLE) {
                                    mCantDispNoSpiritUiTimer = 15.0f;
                                    mpSpiritMgr->reqEndBoost();
                                }
                            }
                        }
                    }
                    updateCS04();
                    updateCS05();
                    updateCs06();
                    updateCs08();
                } else {
                    EffectProc();
                    updateJob10UI();
                    uHuman* t1 = mpHuman;
                    if (t1->isMaster()) {
                        if (t1->uDDOModel::mIsPawn) {
                            if (mpSpiritMgr->mpStateNow->getSpiritState() == cpJob10::cSpiritManager::SPIRIT_STATE_BOOST) {
                                if (sSoundManager::getInstance()->getBattleState() != sBattleState::SYS_STATE_BATTLE) {
                                    mCantDispNoSpiritUiTimer = 15.0f;
                                    mpSpiritMgr->reqEndBoost();
                                }
                            }
                        }
                    }
                    updateCS04();
                    updateCS05();
                    updateCs06();
                    updateCs08();
                }
            }
        } else {
            EffectProc();
            updateJob10UI();
            uHuman* t1 = mpHuman;
            if (t1->isMaster()) {
                if (t1->uDDOModel::mIsPawn) {
                    if (mpSpiritMgr->mpStateNow->getSpiritState() == cpJob10::cSpiritManager::SPIRIT_STATE_BOOST) {
                        if (sSoundManager::getInstance()->getBattleState() != sBattleState::SYS_STATE_BATTLE) {
                            mCantDispNoSpiritUiTimer = 15.0f;
                            mpSpiritMgr->reqEndBoost();
                        }
                    }
                }
            }
            updateCS04();
            updateCS05();
            updateCs06();
            updateCs08();
        }
    }
}

void cpJob10::BoostBoostProc() {
    if (mIsCanClimbEndure) {
        if (mpHuman->getInputPtr() != nullptr && !mpHuman->getInputPtr()->mBtnInfo.on.touch) {
            mIsCanClimbEndure = false;
        }
    }
    if (mCanClimbEndureTimer > 0.0f) {
        mCanClimbEndureTimer -= sMain::getInstance()->mDeltaTime;
    }
    if (nHumanActUtility::cheakSequence(*mpHuman, 18, 1, MOT_BASE)) {
        if (mpSpiritMgr->getBoostMode() == BOOST_MODE_NUKE && !isDispBoostEft) {
            MtTypedArray<uShlBase> shl_array;
            sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB10_ATTACK_BOOST, &shl_array, mpHuman);
            if (shl_array.length() == 0) {
                isDispBoostEft = true;
                cpShlShotCtrl::cShlShotReqInfo info;
                info.mPos = mpHuman->getWorldPos();
                info.mDirection = mpHuman->mQuat.getDirection();
                info.mShotGroup = 1;
                info.mShotIndex = 0;
                info.addShotSts(cpShlShotCtrl::SHL_NET_FILTER_DIR);
                mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
            }
        }
    } else {
        MtTypedArray<uShlBase> shl_array;
        sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB10_ATTACK_BOOST, &shl_array, mpHuman);
        if (shl_array.length() != 0) {
            mpHuman->addShlDeleteBit(1);
        }
        isDispBoostEft = false;
    }
}

__attribute__((weak)) void cpJob10::EffectProc() {
    DDON_STUB("cpJob10::EffectProc")
    /* stub */
}

void cpJob10::updateJob10UI() {
    if (mpHuman != nullptr && mpHuman->isMyPlayer()) {
        nGUIHudJob10::GAUGE_MODE mode = nGUIHudJob10::GAUGE_MODE_NORMAL;
        if (getBoostMode() == BOOST_MODE_NUKE) {
            mode = nGUIHudJob10::GAUGE_MODE_BOOST_ATTACK;
        } else if (getBoostMode() == BOOST_MODE_SUPPORT) {
            mode = nGUIHudJob10::GAUGE_MODE_BOOST_SUPPORT;
        }
        static_cast<sGUIExt*>(sGUI::getInstance())->HudJob10Gauge_updateState(mode, mpSpiritMgr->getSpiritRate(), 1.0f);
    }
    if (mCantDispNoSpiritUiTimer > 0.0f) {
        mCantDispNoSpiritUiTimer -= sMain::getInstance()->getDeltaTime();
        if (mCantDispNoSpiritUiTimer < 0.0f) {
            mCantDispNoSpiritUiTimer = 0.0f;
        }
    }
    if (mCantDispNoSpiritSeTimer > 0.0f) {
        mCantDispNoSpiritSeTimer -= sMain::getInstance()->getDeltaTime();
        if (mCantDispNoSpiritSeTimer < 0.0f) {
            mCantDispNoSpiritSeTimer = 0.0f;
        }
    }
    if (mIsDispNoSpiritUi) {
        if (mDispNoSpiritUiTimer <= 0.0f) {
            if (mpHuman->isMyPlayer()) {
                static_cast<sGUIExt*>(sGUI::getInstance())->endTextHud();
            }
            mIsDispNoSpiritUi = false;
        } else {
            mDispNoSpiritUiTimer -= sMain::getInstance()->getDeltaTime();
        }
    } else if (mDispNoSpiritUiTimer > 0.0f) {
        mIsDispNoSpiritUi = true;
    }
}

bool cpJob10::isBoosting() {
    return mpSpiritMgr->mpStateNow->getSpiritState() == cpJob10::cSpiritManager::SPIRIT_STATE_BOOST;
}

void cpJob10::rgeEndBoostMode() {
    mCantDispNoSpiritUiTimer = 15.0f;
    mpSpiritMgr->reqEndBoost();
}

void cpJob10::updateCS04() {
    uHuman* t0 = mpHuman;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->uDDOModel::mIsPlayer) {
        return;
    }
    f32 t1 = mpHuman->getJobAdjustParam(35u);
    uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
    f32 t2 = pCamera->mTargetPos.x;
    f32 t3 = pCamera->mTargetPos.y;
    f32 t4 = pCamera->mCameraPos.x;
    f32 t5 = pCamera->mCameraPos.y;
    f32 t6 = pCamera->mTargetPos.z;
    f32 t7 = pCamera->mCameraPos.z;
    mCS04AimPos.x = t2 + ((t2 - t4) * (t1 * (1.0f / __builtin_sqrtf((((t2 - t4) * (t2 - t4)) + ((t3 - t5) * (t3 - t5))) + ((t6 - t7) * (t6 - t7))))));
    mCS04AimPos.y = t3 + ((t3 - t5) * (t1 * (1.0f / __builtin_sqrtf((((t2 - t4) * (t2 - t4)) + ((t3 - t5) * (t3 - t5))) + ((t6 - t7) * (t6 - t7))))));
    mCS04AimPos.z = t6 + ((t6 - t7) * (t1 * (1.0f / __builtin_sqrtf((((t2 - t4) * (t2 - t4)) + ((t3 - t5) * (t3 - t5))) + ((t6 - t7) * (t6 - t7))))));
    mCS04AimPos.pad_ = 0.0f;
}

void cpJob10::updateCS05() {
    if (isExistImpactForce()) {
        mCS05Timer += sMain::getInstance()->getDeltaTime();
        MtVector3 pos = MtVector3::Zero;
        MtVector3 mypos = mpHuman->getPos();
        if (isExistImpactForce()) {
            pos = getImpactForcePos(true);
            if (pos == MtVector3::Zero) {
                pos = getImpactForcePos(false);
            }
        }
        if (pos != MtVector3::Zero) {
            if ((pos - mypos).length() > 2500.0f) {
                mpHuman->addShlDeleteBit(8);
            }
        }
        if (mIsReqDeleteCS05) {
            if (mCS05DleteTimer <= 0.0f) {
                mIsReqDeleteCS05 = false;
                mpHuman->addShlDeleteBit(8);
            }
            mCS05DleteTimer -= sMain::getInstance()->getDeltaTime();
        }
    }
}

void cpJob10::updateCs06() {
    if (mpHuman == nullptr) {
        return;
    }
    if (!mIsActiveSpritBarrier && mpHuman->isMaster()) {
        MtTypedArray<uShlBase> shl_array;
        sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB10_CS06_AULA, &shl_array, mpHuman);
        if (shl_array.length() != 0) {
            mpHuman->addShlDeleteBit(64);
        }
    }
    if (mIsActiveSpritBarrier) {
        if (mSpritBarrierCount == 1) {
            MtTypedArray<uShlBase> shl_array;
            sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB10_CS06_LV2, &shl_array, mpHuman);
            if (shl_array.length() != 0) {
                for (u32 i = 0; i < shl_array.length(); i++) {
                    if (shl_array.at(i)->isShlBase() && shl_array.at(i)->getOwner() != nullptr && mpHuman->getUnitParam() == shl_array.at(i)->getOwner()->getUnitParam()) {
                        uShlBase* pSb = shl_array.at(i);
                        pSb->requestKill();
                    }
                }
            }
        }
        if (mIsActiveSpritBarrier) {
            if (mBarrierBreakImuneTimer > 0.0f) {
                mBarrierBreakImuneTimer -= sMain::getInstance()->mDeltaTime;
            }
            if (!nHumanActUtility::searchMyShlFromShlID(*mpHuman, nShlBase::SHL_ID_JOB10_CS06)) {
                u32 nowAct = nHumanActUtility::getActionNo(*mpHuman);
                if (nowAct != 4121 && nowAct != 4122 && nowAct != 4123) {
                    if (mpHuman->getActMgrPtr() != nullptr) {
                        u32 oldAct = mpHuman->getActMgrPtr()->getActionNoOld();
                        if (oldAct != 4122 && oldAct != 4123) {
                            mIsActiveSpritBarrier = false;
                        }
                    }
                }
            }
        }
    }
    if (mIsActiveSpritBarrier) {
        mpHuman->addInvType(nObjCollision::INV_TYPE_NO_REACTION_ACTIVE_HITSTOP);
        mpHuman->setDamageProtectPercent(100.0f);
        mpHuman->onUsingDamageProtect();
    } else {
        mpHuman->offUsingDamageProtect();
        u32 nowAct = nHumanActUtility::getActionNo(*mpHuman);
        if (nowAct != 4122 && nowAct != 4123) {
            if (nHumanActUtility::searchMyShlFromShlID(*mpHuman, nShlBase::SHL_ID_JOB10_CS06) && mpHuman->isMaster()) {
                mpHuman->addShlDeleteBit(16);
            }
        }
    }
}

void cpJob10::updateCs08() {
    updateCs08Effect();
    MtTypedArray<uShlBase> shl_array;
    sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB10_CS08_ITEM_SPHERE, &shl_array, mpHuman);
    if (shl_array.length() == 0) {
        if (mpCs08EfcHndSphere != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpCs08EfcHndSphere, 1);
            mpCs08EfcHndSphere = nullptr;
        }
    }
    if (mHsCs08Shl) {
        if (mpCs08EfcHndSphere == nullptr && shl_array.length() != 0) {
            uDDOModel* pModel = shl_array[0];
            sEffectExt::EfcParam param;
            param.setParent(pModel, -1);
            rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(mpHuman->getCustomEffectEpvIndex(nHuman::CUSTOM_SKILL_ID_08)));
            if (getBoostMode() == BOOST_MODE_SUPPORT) {
                mpCs08EfcHndSphere = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 0, 3, param, mpCs08EfcUnit);
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(2), 104, mpHuman, mCs08ShlPos);
            } else {
                mpCs08EfcHndSphere = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 0, 1, param, mpCs08EfcUnit);
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(2), 103, mpHuman, mCs08ShlPos);
            }
            static const f32 SHL_SIZE_TIMER[6] = {50.0f, 100.0f, 150.0f, 200.0f, 250.0f, 300.0f};
            mCs08ShlKeyFrame.keyNum = 2;
            mCs08ShlKeyFrame.value[0].key = 0.0f;
            mCs08ShlKeyFrame.value[0].value = 0.0f;
            mCs08ShlKeyFrame.value[1].key = 5.0f;
            mCs08ShlKeyFrame.value[1].value = SHL_SIZE_TIMER[mCs08ShlSizeCache];
            mCs08ShlEfcEpvCenterTimer = 0.0f;
        }
        mCs08ContinueFrame += mpHuman->getDeltaTime();
        mCs08ShlEfcEpvCenterTimer += mpHuman->getDeltaTime();
        static_cast<sEffectExt*>(sEffect::getInstance())->epvSetTimer(mpCs08EfcHndSphere, static_cast<u32>(mCs08ShlKeyFrame.getValue(mCs08ShlEfcEpvCenterTimer)));
        if (mCs08ContinueFrame > mCs08ContinueFrameMax) {
            if (mpCs08EfcHndSphere != nullptr) {
                static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpCs08EfcHndSphere, 1);
                mpCs08EfcHndSphere = nullptr;
            }
            mpHuman->addShlDeleteBit(4);
            mHsCs08Shl = false;
            mCs08ShlEfcEpvCenterTimer = 0.0f;
        }
    }
}

u32 cpJob10::getBoostMode() const {
    return static_cast<u32>(mpSpiritMgr->mpStateNow->getBoostMode());
}

void cpJob10::callbackAttack(cHitInfo* pHitInfo) {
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
                if (t0->uDDOModel::mIsPlayer) {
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
                if (t0->uDDOModel::mIsPlayer) {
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
            if (t0->uDDOModel::mIsPlayer) {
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

void cpJob10::reqAttackChargeSpirit(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr || mpHuman == nullptr || mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    u32 nowActNo = nHumanActUtility::getActionNo(*mpHuman);
    f32 addval = pHitInfo->mpAttackParam != nullptr ? static_cast<f32>(pHitInfo->mpAttackParam->mWork2) : 0.0f;
    if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo() == 550) {
        addval *= 5.0f;
    }
    if (mChargeCoolDown <= 0.0f) {
        if (pHitInfo->mpDfdModel != nullptr && pHitInfo->mpDfdModel->isCharacter() && !pHitInfo->mpDfdModel->isShlBase() && !pHitInfo->mpDfdModel->isOmModel()) {
            uCharacter* pDfdChar = static_cast<uCharacter*>(pHitInfo->mpDfdModel);
            if (!pDfdChar->isReturnTerritoryFlag()) {
                mpSpiritMgr->attack(addval);
                if (mIsActiveSpritBarrier) {
                    spritBarrierAttackNotice(addval);
                }
                mChargeCoolDown = mpHuman->getJobAdjustParam(59);
            }
        }
    }
}

__attribute__((weak)) void cpJob10::spritBarrierAttackNotice(f32 attackval) {
    DDON_STUB("cpJob10::spritBarrierAttackNotice")
    /* stub */
}

void cpJob10::callbackDamage(cHitInfo* pHitLocalInfo) {
    bool isSBCancel = false;
    if (pHitLocalInfo != nullptr) {
        if (pHitLocalInfo->mpAtkNode != nullptr && pHitLocalInfo->mpAtkNode->getCollNode() != nullptr) {
            isSBCancel = (pHitLocalInfo->mpAtkNode->getCollNode()->mColNodeFlag & 8) != 0;
        }
        if (pHitLocalInfo->mpAtkModel != nullptr && pHitLocalInfo->mpAtkModel->isShlBase()) {
            uShlBase* pShl = static_cast<uShlBase*>(pHitLocalInfo->mpAtkModel);
            if (pShl->getShlId() == nShlBase::SHL_ID_BLOOD_ORB) {
                isSBCancel = true;
            }
        }
    }
    if (isSBCancel) {
        return;
    }
    spritBarrierDamageNotice(pHitLocalInfo);
}

void cpJob10::spritBarrierDamageNotice(cHitInfo* pHitLocalInfo) {
    if (!mIsActiveSpritBarrier || pHitLocalInfo == nullptr) {
        return;
    }
    if (mSpritBarrierCount == 0) {
        return;
    }
    u32 nowAct = nHumanActUtility::getActionNo(*mpHuman);
    if (nowAct == 0x101a || nowAct == 0x101b) {
        return;
    }
    if (mBarrierBreakImuneTimer <= 0.0f) {
        mSpritBarrierCount--;
        if (mpHuman->isMaster()) {
            mpHuman->addShlDeleteBit(0x80);
        }
        if (mSpritBarrierCount != 0) {
            mBarrierBreakImuneTimer = mpHuman->getJobAdjustParam(0x3a);
        }
        if (isSpritBarrier()) {
            MtVector3 pos(pHitLocalInfo->mHitPos.x, 0.0f, pHitLocalInfo->mHitPos.z);
            MtVector3 mypos = mpHuman->getWorldPos();
            mypos.y = 0.0f;
            if ((mypos - pos).length() < 40.0f) {
                pos = mypos + pHitLocalInfo->mHitNormal * 45.0f;
            }
            pos.y = mpHuman->getWorldPos().y + 130.0f;
            cpShlShotCtrl::cShlShotReqInfo info;
            info.mPos = pos;
            info.mDirection = pHitLocalInfo->mHitNormal;
            info.mShotGroup = 7;
            info.mShotIndex = 2;
            if (isSpritBarrierCharged()) {
                info.mShotIndex = 3;
            }
            info.addShotSts(cpShlShotCtrl::SHL_NET_FILTER_DIR);
            mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
        }
    }
    if (mSpritBarrierCount == 0) {
        mIsActiveSpritBarrier = false;
    }
}

void cpJob10::makeShlDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    if (mpHuman->isMaster() && pHitInfo != nullptr && pHitInfo->mCommonInfo.mpAttackParam != nullptr) {
        if (pHitInfo->mCommonInfo.mpAttackParam->mAttackID != 67) {
            return;
        }
        uDDOModel* pDm = pHitInfo->mCommonInfo.mpDfdModel;
        if (pDm == nullptr || !pDm->isEnemy()) {
            return;
        }
        uEnemy* pEm = static_cast<uEnemy*>(pDm);
        f32 times = mpHuman->getJobAdjustParam(56);
        if (pEm->mpCorePointCtrl == nullptr) {
            return;
        }
        if (pEm->isRageNow()) {
            s32 level;
            s32 param;
            if (mpHuman->getContextPlayerInfo() != nullptr
                && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0054, level, param, 0)
                && static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
                times *= static_cast<f32>(param) / 100.0f;
            }
            pEm->mpCorePointCtrl->reqCorePointAllActive(times, nRegionStatus::CORE_POINT_TYPE_CORE_POINT);
            if (mpHuman->isMyPlayer()) {
                nDDOUtility::requestOnTutorialFlg(105);
            }
        } else if (pEm->isErosionSuperEnemy()) {
            times *= sEnemyManager::getInstance()->getEmAdjustParam(nEnemy::EM_ADJUST_SUPER_EROSION_COREPOINT_ADJ);
            s32 level;
            s32 param;
            if (mpHuman->getContextPlayerInfo() != nullptr
                && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0412, level, param, 0)
                && static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
                times *= static_cast<f32>(param) / 100.0f;
            }
            pEm->mpCorePointCtrl->reqCorePointAllActive(times, nRegionStatus::CORE_POINT_TYPE_EROSION_TENTACLE_ALL);
        }
    }
}

void cpJob10::callbackDamageTest(cHitInfo* pHitInfo) {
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

void cpJob10::callbackCaughtTest(cHitInfo* pHitInfo) {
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

void cpJob10::SetNSTimer() {
    if (mpHuman->getNormalSkillLv(static_cast<nHuman::GROW_NORMAL_SKILL_ENUM>(2)) != nHuman::HM_SKILL_LV_NONE) {
        mNormalSupporTimer = mpHuman->getJobAdjustParam(42);
    } else {
        mNormalSupporTimer = mpHuman->getJobAdjustParam(41);
    }
    s32 level;
    s32 param;
    if (mpHuman != nullptr && mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0410, level, param, 0)) {
        mNormalSupporTimer += param;
    }
}

void cpJob10::reqHealPartyHealAll() {
    u32 partyNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mPartyMemberInfoVec.size();
    for (u32 i = 0; i < partyNum; i++) {
        bool isEnableShift = false;
        const cPartyMemberInfo* pMemInfo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mPartyMemberInfoVec[i];
        const cContextInstHm* pCtxtHuman = sContextManager::getInstance()->getContextPartyPlayerFromMemberIndex(pMemInfo->m_nMemberIndex);
        if (pCtxtHuman != nullptr) {
            MtVector3 oneHumanPos = cContextInterface::getNetPos(pCtxtHuman, nullptr);
            MtVector3 myPos = mpHuman->getWorldPos();
            if (!mpHuman->isMaster()) {
                cContextInterface& pCon = mpHuman->getContextInterface();
                myPos = pCon.getNetPos();
            }
            f32 range = mpHuman->getJobAdjustParam(62);
            f32 heightrange = mpHuman->getJobAdjustParam(63);
            if ((oneHumanPos - myPos).length() < range) {
                if (MtMath::absf(oneHumanPos.y - myPos.y) < heightrange) {
                    u32 uId = cContextInterface::getUniqueId(pCtxtHuman, nullptr);
                    uBaseModel* pUnit = sSetManager::getInstance()->getLayoutUnit(uId);
                    if (pUnit != nullptr && pUnit->isEnable()) {
                        uDDOModel* pMel = static_cast<uDDOModel*>(pUnit);
                        if (pMel->isHuman()) {
                            uHuman* pHu = static_cast<uHuman*>(pMel);
                            if (pHu->isCanShlConst() && !pHu->isDead()) {
                                isEnableShift = true;
                            }
                        }
                    }
                }
            }
        }
        if (isEnableShift) {
            u32 uId = cContextInterface::getUniqueId(pCtxtHuman, nullptr);
            {
                cpShlShotCtrl::cShlShotReqInfo info;
                info.mConstUId = uId;
                info.mConstJoint = 2;
                info.mIsConst = true;
                info.mPos = MtVector3::Zero;
                info.mShotGroup = 10;
                info.mShotIndex = 0;
                info.addShotSts(cpShlShotCtrl::SHL_NET_FILTER_DIR);
                mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
            }
            if (uId != mpHuman->getUnitParam()) {
                cpShlShotCtrl::cShlShotReqInfo info;
                info.mConstUId = uId;
                info.mConstJoint = 2;
                info.mIsConst = true;
                info.mPos = MtVector3::Zero;
                info.mShotGroup = 10;
                info.mShotIndex = 1;
                info.addShotSts(cpShlShotCtrl::SHL_NET_FILTER_DIR);
                mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
            }
            s32 level = 0;
            s32 param = 0;
            if (mpHuman->getContextPlayerInfo() != nullptr) {
                mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0407, level, param, 0);
            }
            cpShlShotCtrl::cShlShotReqInfo info;
            info.mConstUId = uId;
            info.mConstJoint = 2;
            info.mIsConst = true;
            info.mPos = MtVector3::Zero;
            info.mShotGroup = 10;
            if (level < 0 || level > 6) {
                level = 0;
            }
            info.mShotIndex = level + 2;
            info.addShotSts(cpShlShotCtrl::SHL_NET_FILTER_DIR);
            mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
        }
    }
}

void cpJob10::reqBoostMode(cpJob10::BOOST_MODE mode) {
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

bool cpJob10::canReqBoost() const {
    f32 t0 = mpSpiritMgr->mSpirit_Gi;
    if (t0 >= mpSpiritMgr->mpParent->mpHuman->getJobAdjustParam(73u)) {
        cSpiritManager::SPIRIT_STATE t1 = mpSpiritMgr->mpStateNow->getSpiritState();
        return t1 == cpJob10::cSpiritManager::SPIRIT_STATE_NORMAL;
    } else {
        return false;
    }
}

void cpJob10::addSpirit(f32 addval) {
    mpSpiritMgr->addSpirit(addval, 1.0f);
}

void cpJob10::cSpiritManager::addSpirit(f32 addval, f32 rate) {
    f32 maxspirit = getHuman()->getJobAdjustParam(73);
    bool haveSeCallChance = false;
    if (getSpirit() < maxspirit) {
        haveSeCallChance = true;
    }
    f32 spirit = getSpirit() + addval * rate;
    if (spirit >= maxspirit) {
        spirit = maxspirit;
        if (haveSeCallChance && getHuman() != nullptr && getHuman()->isMyPlayer()) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(getHuman()->mpMotionSe->getRequest(3), 151, getHuman(), getHuman(), -1);
        }
    }
    if (spirit < 0.0f) {
        spirit = 0.0f;
    }
    setSpirit(spirit);
}

f32 cpJob10::getSpiritRate() const {
    f32 t0 = mpSpiritMgr->mSpirit_Gi;
    return t0 / mpSpiritMgr->mpParent->mpHuman->getJobAdjustParam(73u);
}

u32 cpJob10::convertBoostMotNo(u32 motNo) {
    if (mpSpiritMgr->mpStateNow->getSpiritState() == cpJob10::cSpiritManager::SPIRIT_STATE_BOOST) {
        return (mpSpiritMgr->mpStateNow->getBoostMode() == BOOST_MODE_NUKE) ? (motNo | 3584u) : motNo;
    } else {
        return motNo;
    }
}

void cpJob10::setJob10Motion(u32 motNo, bool forcible, u32 attr, f32 hokan, f32 frame, f32 speed) {
    for (u32 i = 0; boostMotTbl[i] != 0xffffffff; i++) {
        if (boostMotTbl[i] == motNo) {
            motNo = mpHuman->mpJob10->convertBoostMotNo(motNo);
            break;
        }
    }
    mpHuman->setDDOMotion(MOT_BASE, motNo, forcible, attr, hokan, frame, speed);
}

u16 cpJob10::getActFreeWork() const {
    return static_cast<unsigned short>(cContextInterface::getActFreeWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter));
}

void cpJob10::setActFreeWork(u16 work) {
    cContextInterface::setActFreeWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter, static_cast<u32>(work));
}

void cpJob10::reqDispNoSpirit() {
    mIsDispNoSpiritUi = true;
    if (0.0f >= mCantDispNoSpiritUiTimer) {
        uHuman* t0 = mpHuman;
        if (t0->isMaster()) {
            if (t0->uDDOModel::mIsPlayer) {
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

bool cpJob10::canEndureInClimb() {
    if (mIsCanClimbEndure) {
        if (mCanClimbEndureTimer > 0.0f) {
            return false;
        }
    }
    if (mpSpiritMgr->mpStateNow->getSpiritState() == cpJob10::cSpiritManager::SPIRIT_STATE_BOOST) {
        if ((mpHuman->getInputPtr()->mBtnInfo.on.raw & 4ul) != 0) {
            return false;
        } else {
            return (mpHuman->getInputPtr()->mBtnInfo.on.raw & 8ul) == 0;
        }
    } else {
        return true;
    }
}

bool cpJob10::checkCndEnableDelayCombo() const {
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

void cpJob10::callbackFantasticBoost() {
    s32 level = 0;
    s32 param = 0;
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0413, level, param, 0)) {
        mpHuman->catchAbnormalCondition(2, param, nObjCondition::OCD_REASON_NONE, -1.0f, false, nObjCondition::IMMUNE_BOOST_LV_INVALID);
        mpHuman->catchAbnormalCondition(4, param, nObjCondition::OCD_REASON_NONE, -1.0f, false, nObjCondition::IMMUNE_BOOST_LV_INVALID);
    }
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0408, level, param, 0)) {
        mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_JOB, 11, level, false);
    }
    if (nHumanActUtility::getActionNo(*mpHuman) != nHuman::ACT_JOB_10_NUKE_BOOST_MODE) {
        mpHuman->mpJob10->reqHealPartyHealAll();
    }
}

void cpJob10::cSpiritManager::reqEndBoost() {
    u32 nowAct = nHumanActUtility::getActionNo(*getHuman());
    bool ret = false;
    if (getHuman()->mpJob10 != nullptr) {
        ret = getHuman()->mpJob10->checkCanEndBoost();
    }
    if (!ret) {
        return;
    }
    if (nowAct == 0x2010 || nowAct == 0x2011 || nowAct == 0x101c) {
        return;
    }
    if (getHuman()->isMyPlayer()) {
        static_cast<sCameraExt*>(sCamera::getInstance())->setQuakePos(0xb4, 0x6, getHuman()->getWorldPos());
        getHuman()->mpVibration->reqVibration(0, 2, 0xff);
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(getHuman()->mpMotionSe->getRequest(3), 0x6b, getHuman(), getHuman(), -1);
    }
    if (getHuman()->isObjStatus(0x20) && sInputManager::getInstance()->getInputMode() == 0) {
        getHuman()->mpJob10->mCanClimbEndureTimer = getHuman()->getJobAdjustParam(0x43);
        getHuman()->mpJob10->mIsCanClimbEndure = true;
    }
    reqChangeBoostMode(BOOST_MODE_NORMAL);
    getHuman()->addShlDeleteBit(0x100);
    f32 spirit = getSpirit();
    f32 decval = getHuman()->getJobAdjustParam(0x42);
    if (spirit <= decval) {
        spirit = 0.0f;
    } else {
        spirit -= decval;
    }
    mpStateNow->setSpiritTimer(getHuman()->getJobAdjustParam(0xc));
    setSpirit(spirit);
}

bool cpJob10::checkCanEndBoost() {
    u32 nowAct = nHumanActUtility::getActionNo(*mpHuman);
    bool ret = false;
    if (getBoostMode() != BOOST_MODE_NORMAL) {
        if (nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_C_MOVE, nHuman::SEQ_PAGE_CANCEL_SEQ, MOT_BASE)
            || nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_C_NORMAL_ATTACK, nHuman::SEQ_PAGE_CANCEL_SEQ, MOT_BASE)
            || nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_C_SKILL, nHuman::SEQ_PAGE_CANCEL_SEQ, MOT_BASE)
            || !mpHuman->isObjStatus(0x2000) || (mpHuman->mpKeyCommand != nullptr && mpHuman->mpKeyCommand->mIsCanceled)
            || mpHuman->mpJob10->isJob10ActionEnd) {
            ret = true;
        }
        if (nowAct == nHuman::ACT_JOB10_CUSTOM03 || nowAct == nHuman::ACT_JOB10_CUSTOM04) {
            ret = true;
        }
    }
    return ret;
}

bool cpJob10::canUseCs02Air() const {
    f32 t0 = mpHuman->getJobAdjustParam(36u);
    return mUseNumCustom02Air < static_cast<unsigned int>(static_cast<long>(t0));
}

void cpJob10::useCs02Air() {
    mUseNumCustom02Air = mUseNumCustom02Air + 1u;
}

bool cpJob10::canUseCs02Shrink() const {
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

f32 cpJob10::getCs04LockOnRange() const {
    f32 t0 = mpHuman->getJobAdjustParam(77u);
    uCameraGame* t1 = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
    return t0 + __builtin_sqrtf((((t1->mTargetPos.x - t1->mCameraPos.x) * (t1->mTargetPos.x - t1->mCameraPos.x)) + ((t1->mTargetPos.y - t1->mCameraPos.y) * (t1->mTargetPos.y - t1->mCameraPos.y))) + ((t1->mTargetPos.z - t1->mCameraPos.z) * (t1->mTargetPos.z - t1->mCameraPos.z)));
}

bool cpJob10::isExistImpactForce() {
    if (!nHumanActUtility::searchMyShlFromShlID(*mpHuman, nShlBase::SHL_ID_JOB10_CS05)) {
        return nHumanActUtility::searchMyShlFromShlID(*mpHuman, nShlBase::SHL_ID_JOB10_CS05_LV2);
    } else {
        return true;
    }
}

const MtVector3 cpJob10::getImpactForcePos(bool isNextLv) const {
    MtTypedArray<uShlBase> shl_array;
    if (isNextLv) {
        sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB10_CS05_LV2, &shl_array, mpHuman);
    } else {
        sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB10_CS05, &shl_array, mpHuman);
    }
    if (shl_array.length() != 0) {
        for (u32 i = 0; i < shl_array.length(); i++) {
            if (shl_array.at(i)->getOwner() != nullptr && mpHuman->getUnitParam() == shl_array.at(i)->getOwner()->getUnitParam()) {
                return shl_array.at(i)->getWorldPos();
            }
        }
    }
    return MtVector3::Zero;
}

void cpJob10::reqCS05Explosion(bool islv6) {
    bool isBoost = false;
    bool isHitMaxShl = false;
    if (getBoostMode() == BOOST_MODE_NUKE) {
        isBoost = true;
    }
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mPos = mpHuman->getWorldPos() + nDDOMath::alignVectorXZ(MtVector3(30.0f, 0.0f, 100.0f), mpHuman->mQuat.getDirection());
    if (isExistImpactForce()) {
        MtVector3 pos = MtVector3::Zero;
        if (isExistImpactForce()) {
            isHitMaxShl = true;
            pos = getImpactForcePos(true);
            if (pos == MtVector3::Zero) {
                isHitMaxShl = false;
                pos = getImpactForcePos(false);
            }
        }
        info.mPos = pos;
    }
    mIsReqDeleteCS05 = true;
    mCS05DleteTimer = 0.0f;
    if (isHitMaxShl) {
        mCS05DleteTimer = mCS05DleteTimerMax;
    }
    info.mDirection = mpHuman->mQuat.getDirection();
    info.mShotGroup = 6;
    info.mShotIndex = islv6 ? 15 : 5;
    if (isBoost) {
        info.mShotIndex = islv6 ? 20 : 10;
    }
    if (isHitMaxShl) {
        info.mShotIndex = islv6 ? 16 : 6;
        if (isBoost) {
            info.mShotIndex = islv6 ? 21 : 11;
        }
    }
    info.addShotSts(cpShlShotCtrl::SHL_NET_FILTER_DIR);
    mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
}

bool cpJob10::isSpritBarrier() {
    return mIsActiveSpritBarrier;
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

void cpJob10::reqActiveSpritBarrier(bool isLv2) {
    mIsActiveSpritBarrier = true;
    mBarrierChargeForce = 0.0f;
    mSpritBarrierCount = static_cast<u32>(isLv2 + 1);
}

const MtVector3& cpJob10::getCs08Pos() const {
    return mCs08ShlPos;
}

f32 cpJob10::getCs08ChargeRate() const {
    u32 maxChargeFrame;
    if (mpHuman->getCustomSkillLv(nHuman::CUSTOM_SKILL_ID_08) >= nHuman::HM_SKILL_LV_06) {
        maxChargeFrame = mpHuman->getJobAdjustParam(52);
    } else {
        maxChargeFrame = mpHuman->getJobAdjustParam(51);
    }
    if (maxChargeFrame == 0) {
        maxChargeFrame = 1;
    }
    cpChargeCtrl* pChargeCtrl = mpHuman->getChargeCtrlPtr();
    f32 rate = 1.0f;
    f32 charge = pChargeCtrl->getCharge();
    if (charge < maxChargeFrame) {
        rate = charge / maxChargeFrame;
    }
    return rate;
}

f32 cpJob10::getCs08ChargeRateCache() const {
    return mCs08ChargeRateCache;
}

cpJob10::CS08_SHL_SIZE cpJob10::getCs08ShlSize() const {
    f32 rate = this->mpHuman->getCustomSkillLv(static_cast<nHuman::CUSTOM_SKILL_ENUM>(8)) > nHuman::HM_SKILL_LV_05 ? 6.0f : 4.0f;
    switch (static_cast<u32>(this->mCs08ChargeRateCache * rate)) {
    case 2u:
        return cpJob10::CS08_SHL_SIZE_2;
    case 3u:
        return cpJob10::CS08_SHL_SIZE_3;
    case 4u:
        return cpJob10::CS08_SHL_SIZE_4;
    case 5u:
        return cpJob10::CS08_SHL_SIZE_5;
    case 6u:
        return cpJob10::CS08_SHL_SIZE_6;
    }
    return cpJob10::CS08_SHL_SIZE_1;
}

cpJob10::CS08_SHL_SIZE cpJob10::getCs08ShlSizeCache() const {
    return static_cast<CS08_SHL_SIZE>(mCs08ShlSizeCache);
}

void cpJob10::setCs08ShlSizeCache(cpJob10::CS08_SHL_SIZE shlSize) {
    mCs08ShlSizeCache = static_cast<u16>(shlSize);
}

f32 cpJob10::getCs08PreShlChargeFrameMax() const {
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
    }
    mCs08ContinueFrame = 0.0f;
    mHsCs08Shl = true;
}

void cpJob10::updateCs08Effect() {
    if (!canShotCs08PreShl()) {
        return;
    }
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    if (mpCs08EfcHnd == nullptr) {
        return;
    }
    if (mpCs08EfcUnit == nullptr) {
        return;
    }
    u32 nowAct = mpHuman->getActMgrPtr()->getActionNo();
    if (nowAct != 4126u) {
        killCs08Effect();
        return;
    }
    updateChargeRateCache();
    cpChargeCtrl* pChargeCtrl = mpHuman->getChargeCtrlPtr();
    if (getBoostMode() == BOOST_MODE_SUPPORT) {
        pChargeCtrl->setChargeSpeed(mpHuman->getJobAdjustParam(53) + 1.0f, 0);
    } else {
        pChargeCtrl->setChargeSpeed(1.0f, 0);
    }
    mpCs08EfcUnit->updateLocalMatrix();
    mpCs08EfcUnit->updateWorldMatrix();
    static_cast<sEffectExt*>(sEffect::getInstance())->epvSetTimer(mpCs08EfcHnd, static_cast<u32>(getCs08PreShlEffectTimerMax() * getCs08ChargeRate()));
}

void cpJob10::requestCs08Effect() {
    if (mpHuman->isMaster() && mpHuman->isMyPlayer() && mpCs08EfcUnit == nullptr && mpCs08EfcHnd == nullptr) {
        estUnitType<uDDOModel, void> unit = sUnitManager::newDDOModel(uDDOModel::DTI, nullptr);
        mpCs08EfcUnit = *reinterpret_cast<uDDOModel**>(&unit);
        if (mpCs08EfcUnit != nullptr) {
            sUnit* pUnit = sUnit::getInstance();
            pUnit->addBottom(static_cast<MOVE_LINE>(pUnit->getNextMoveLineId(mpHuman->getMoveLine())), mpCs08EfcUnit, sUnitExt::GPT_PLAYER_SUB1);
            mpCs08EfcUnit->mPos = mCs08ShlPos;
            rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(
                mpHuman->getCustomEffectEpvIndex(static_cast<nHuman::CUSTOM_SKILL_ENUM>(8))));
            sEffectExt::EfcParam param;
            param.setParent(mpCs08EfcUnit, -1);
            mpCs08EfcHnd = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 0, 0, param, mpCs08EfcUnit);
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(
                mpHuman->mpMotionSe->getRequest(2u), 102u, mpHuman, mCs08ShlPos);
        }
    }
}

void cpJob10::updateChargeRateCache() {
    const f32 chargeRate = getCs08ChargeRate();
    if ((mCs08ChargeRateCache != 1.0f) && (chargeRate == 1.0f)) {
        sSound* t0 = sSound::getInstance();
        rSoundRequest* t1 = mpHuman->mpMotionSe->getRequest(3u);
        static_cast<sSoundExt*>(t0)->requestSeEx(t1, 105u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
    }
    mCs08ChargeRateCache = chargeRate;
}

void cpJob10::updateCs08Pos() {
    mCs08ShlPos = MtVector3(-30.0f, 30.0f, 100.0f).transform(mpHuman->getWorldMatrix(-1));
}

bool cpJob10::canShotCs08Shl() const {
    cpChargeCtrl* pChargeCtrl = mpHuman->getChargeCtrlPtr();
    f32 t1 = mpHuman->getJobAdjustParam(55u);
    return pChargeCtrl->mCharge_Gi[0] > t1;
}

MtObject* cpJob10::cSpiritManager::cSpiritState::MyDTI::newInstance() const {
    return new (16u) cpJob10::cSpiritManager::cSpiritState;
}

MtObject* cpJob10::cSpiritManager::cSpiritStateNormal::MyDTI::newInstance() const {
    return new (16u) cpJob10::cSpiritManager::cSpiritStateNormal;
}

void cpJob10::cSpiritManager::cSpiritStateNormal::attack(f32 addval) {
    f32 rate = 1.0f;
    if (getHuman()->getContextPlayerInfo() != nullptr) {
        s32 level = 0;
        s32 param = 0;
        const bool isEnableAbility0404 = getHuman()->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0404, level, param, 0);
        if (isEnableAbility0404 && getHuman()->getContextPlayerInfo()->checkDying()) {
            rate += param / 100.0f - 1.0f;
        }
        if (getHuman()->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0440, level, param, 0)) {
            rate += param / 100.0f - 1.0f;
        }
    }
    mpParent->addSpirit(addval, rate);
    mSpiritTimer = getHuman()->getJobAdjustParam(12);
}

void cpJob10::cSpiritManager::cSpiritStateNormal::dodge() {
    f32 addval = getHuman()->getJobAdjustParam(0);
    f32 rate = 1.0f;
    s32 level = 0;
    s32 param = 0;
    if (getHuman()->getContextPlayerInfo() != nullptr && getHuman()->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0414, level, param, 0)) {
        rate = param / 100.0f;
    }
    mpParent->addSpirit(addval, rate);
    mSpiritTimer = getHuman()->getJobAdjustParam(12);
}

f32 cpJob10::cSpiritManager::cSpiritStateNormal::getDecreaseVal() {
    mSpiritTimer -= sMain::getInstance()->getDeltaTime();
    if (mSpiritTimer > 0.0f) {
        return 0.0f;
    }
    mSpiritTimer = 0.0f;
    f32 decval = getHuman()->getJobAdjustParam(9);
    s32 level = 0;
    s32 param = 0;
    if (getHuman()->getContextPlayerInfo() != nullptr && getHuman()->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0405, level, param, 0)) {
        decval *= param / 100.0f;
    }
    return decval;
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

MtObject* cpJob10::cSpiritManager::cSpiritStateBoost::MyDTI::newInstance() const {
    return new (16u) cpJob10::cSpiritManager::cSpiritStateBoost;
}

f32 cpJob10::cSpiritManager::cSpiritStateBoost::getDecreaseVal() {
    f32 val = this->getHuman()->getJobAdjustParam(10u);
    s32 lv = 0;
    s32 ability = 0;
    cContextPlayerInfo* pInfo = this->getHuman()->getContextPlayerInfo();
    if (pInfo != nullptr && pInfo->checkAbility(static_cast<nAbility::ABILITY_ID>(0x197), lv, ability, 0u)) {
        val *= static_cast<f32>(ability) / 100.0f;
    }
    return val;
}

cpJob10::BOOST_MODE cpJob10::cSpiritManager::cSpiritStateBoost::getBoostMode() const {
    return static_cast<BOOST_MODE>(mBoostMode);
}

void cpJob10::cSpiritManager::cSpiritStateBoost::setBoostMode(cpJob10::BOOST_MODE boostMode) {
    mBoostMode = static_cast<u8>(boostMode);
}

MtObject* cpJob10::cSpiritManager::MyDTI::newInstance() const {
    return new (16u) cpJob10::cSpiritManager;
}

void cpJob10::cSpiritManager::readContext() {
    cContextInterface& contxt = getHuman()->mContextInterface;
    u16 work = contxt.getCustomWork();
    const u16 boostModeBit = work & 0x600;
    if (boostModeBit == 0) {
        reqChangeBoostMode(BOOST_MODE_NORMAL);
    } else if (boostModeBit == 0x200) {
        reqChangeBoostMode(BOOST_MODE_SUPPORT);
    } else if (boostModeBit == 0x400) {
        reqChangeBoostMode(BOOST_MODE_NUKE);
    }
    switch (getBoostMode()) {
    case BOOST_MODE_NORMAL:
    case BOOST_MODE_NUKE:
    case BOOST_MODE_SUPPORT:
        setSpirit(contxt.getFJobWork0());
        mpStateNow->setSpiritTimer(contxt.getFJobWork1());
        break;
    default:
        break;
    }
}

void cpJob10::cSpiritManager::decreaseSpirit() {
    if (!getHuman()->isMaster()) {
        return;
    }
    f32 decval = mpStateNow->getDecreaseVal() * sMain::getInstance()->getDeltaTime();
    u32 nowAct = nHumanActUtility::getActionNo(*getHuman());
    if (nowAct == nHuman::ACT_JOB_10_NUKE_BOOST_MODE || nowAct == nHuman::ACT_JOB_10_SUPPORT_BOOST_MODE) {
        if (getHuman()->getActMgrPtr()->getAction() != nullptr && getHuman()->getActMgrPtr()->getAction()->getDTI() == cJob10ExecuteBoost::DTI) {
            cJob10ExecuteBoost* pNowAct = static_cast<cJob10ExecuteBoost*>(getHuman()->getActMgrPtr()->getAction());
            if (!pNowAct->getIsStartDecSpirit()) {
                return;
            }
        }
    }
    f32 spirit = getSpirit() - decval;
    if (spirit <= 0.0f) {
        spirit = 0.0f;
    }
    setSpirit(spirit);
    if (boostEndCheck()) {
        reqChangeBoostMode(BOOST_MODE_NORMAL);
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(getHuman()->mpMotionSe->getRequest(3), 107, getHuman(), getHuman(), -1);
    }
}

void cpJob10::cSpiritManager::writeContext() {
    cContextInterface& contxt = getHuman()->getContextInterface();
    u16 work = contxt.getCustomWork();
    work &= ~0x600;
    switch (getBoostMode()) {
        case BOOST_MODE_SUPPORT:
        work |= 0x200;
        break;
    case BOOST_MODE_NUKE:
        work |= 0x400;
        break;
    }
    switch (getBoostMode()) {
    case BOOST_MODE_NORMAL:
    case BOOST_MODE_NUKE:
    case BOOST_MODE_SUPPORT:
        contxt.setFJobWork0(getSpirit());
        contxt.setFJobWork1(mpStateNow->getSpiritTimer());
        break;
    }
    contxt.setCustomWork(work);
}

bool cpJob10::cSpiritManager::boostEndCheck() {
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

const MtDTI& cpJob10::getDTI() const {
    return cpJob10::DTI;
}

const MtDTI& cpJob10::cSpiritManager::cSpiritStateNormal::getDTI() const {
    return cpJob10::cSpiritManager::cSpiritStateNormal::DTI;
}

cpJob10::cSpiritManager::SPIRIT_STATE cpJob10::cSpiritManager::cSpiritState::getSpiritState() const {
    return cpJob10::cSpiritManager::SPIRIT_STATE_NORMAL;
}

f32 cpJob10::cSpiritManager::cSpiritState::getBreakTimer() const {
    return 0.0f;
}

cpJob10::BOOST_MODE cpJob10::cSpiritManager::cSpiritState::getBoostMode() const {
    return cpJob10::BOOST_MODE_NORMAL;
}

const MtDTI& cpJob10::cSpiritManager::cSpiritStateBoost::getDTI() const {
    return cpJob10::cSpiritManager::cSpiritStateBoost::DTI;
}

cpJob10::cSpiritManager::SPIRIT_STATE cpJob10::cSpiritManager::cSpiritStateBoost::getSpiritState() const {
    return cpJob10::cSpiritManager::SPIRIT_STATE_BOOST;
}

f32 cpJob10::cSpiritManager::cSpiritState::getSpiritTimer() const {
    return 0.0f;
}

const MtDTI& cpJob10::cSpiritManager::getDTI() const {
    return cpJob10::cSpiritManager::DTI;
}

const MtDTI& cpJob10::cSpiritManager::cSpiritState::getDTI() const {
    return cpJob10::cSpiritManager::cSpiritState::DTI;
}

f32 cpJob10::cSpiritManager::cSpiritState::getDecreaseVal() {
    return 0.0f;
}

inline cpJob10::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob10::MyDTI cpJob10::DTI("cpJob10", &::cpJobBase::DTI, 416ul, 0u, 0u);

inline cpJob10::cSpiritManager::cSpiritState::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob10::cSpiritManager::cSpiritState::MyDTI cpJob10::cSpiritManager::cSpiritState::DTI("cpJob10::cSpiritManager::cSpiritState", &::MtObject::DTI, 16ul, 0u, 0u);

inline cpJob10::cSpiritManager::cSpiritStateNormal::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob10::cSpiritManager::cSpiritStateNormal::MyDTI cpJob10::cSpiritManager::cSpiritStateNormal::DTI("cpJob10::cSpiritManager::cSpiritStateNormal", &::cpJob10::cSpiritManager::cSpiritState::DTI, 24ul, 0u, 0u);

inline cpJob10::cSpiritManager::cSpiritStateBoost::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob10::cSpiritManager::cSpiritStateBoost::MyDTI cpJob10::cSpiritManager::cSpiritStateBoost::DTI("cpJob10::cSpiritManager::cSpiritStateBoost", &::cpJob10::cSpiritManager::cSpiritState::DTI, 24ul, 0u, 0u);

inline cpJob10::cSpiritManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob10::cSpiritManager::MyDTI cpJob10::cSpiritManager::DTI("cpJob10::cSpiritManager", &::MtObject::DTI, 80ul, 0u, 0u);

template MtTypedArray<uShlBase>::~MtTypedArray();

