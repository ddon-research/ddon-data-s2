// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <system_error>
#include "cTalkStateOrbPlPowerUp.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cEfcHandle.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "cTalkMsgData.h"
#include "cTalkState.h"
#include "cpComponent.h"
#include "cpKeyCommand.h"
#include "cpTalk.h"
#include "nCharacterData.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "rArchiveListArray.h"
#include "rEffectProvider.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/rTexture.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sContextManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sResource.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sTalkManager.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uFilter.h"
#include "uGUIBase.h"
#include "uGUIDogmaOrb.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkStateOrbPlPowerUp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateOrbPlPowerUp::MyDTI cTalkStateOrbPlPowerUp::DTI("cTalkStateOrbPlPowerUp", &::cTalkState::DTI, 72ul, 0u, 0u);

MtObject* cTalkStateOrbPlPowerUp::MyDTI::newInstance() const {
    return new (16u) cTalkStateOrbPlPowerUp;
}

void* cTalkStateOrbPlPowerUp::operator new(size_t sz, u32 align) {
    return cTalkStateOrbPlPowerUp::getAllocator()->memAlloc(sz, align, cTalkStateOrbPlPowerUp::DTI.getID());
}

nTalk::TALK_STATE cTalkStateOrbPlPowerUp::getState() const {
    return nTalk::TALK_STATE_ORB_PL_POWER_UP;
}

void cTalkStateOrbPlPowerUp::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateOrbPlPowerUp::finalize() {
    this->cTalkState::finalize();
    if (mpPowerUpEfcHandle[0] != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpPowerUpEfcHandle[0], 2u);
        mpPowerUpEfcHandle[0] = nullptr;
    }
    if (mpPowerUpEfcHandle[1] != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpPowerUpEfcHandle[1], 2u);
        mpPowerUpEfcHandle[1] = nullptr;
    }
    if (mpPowerUpEfcHandle[2] != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpPowerUpEfcHandle[2], 2u);
        mpPowerUpEfcHandle[2] = nullptr;
    }
    if (mpSoundRes != nullptr) {
        mpSoundRes->release();
        mpSoundRes = nullptr;
    }
    if (mpPowerUpEfcPvd != nullptr) {
        mpPowerUpEfcPvd->release();
        mpPowerUpEfcPvd = nullptr;
    }
    if (mpWhiteFilter == nullptr) {
        return;
    }
    mpWhiteFilter->kill();
    mpWhiteFilter = nullptr;
}

void cTalkStateOrbPlPowerUp::update() {
    this->cTalkState::update();
    switch (getRno0()) {
        case 0:
        {
            if ((sTalkManager::mpInstance)->sTalkManager::getTalkTarget() != nullptr) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyPawnList();
                    setRno0(static_cast<u8>(1), static_cast<u8>(0));
                } else {
                    talkEnd();
                }
            } else {
                talkEnd();
            }
            break;
        }
        case 1:
        {
            if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[61] != sNetworkExt::NET_STAT_REQ) {
                if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[61] == sNetworkExt::NET_STAT_ERROR) {
                    setRno0(static_cast<u8>(13), static_cast<u8>(0));
                } else {
                    setRno0(static_cast<u8>(2), static_cast<u8>(0));
                }
            }
            break;
        }
        case 2:
        {
            routineSelectInit();
            break;
        }
        case 3:
        {
            routineSelect();
            break;
        }
        case 4:
        {
            routineEffectStart();
            break;
        }
        case 5:
        {
            routineEffectMove();
            break;
        }
        case 6:
        {
            mPowerUpEfcTimer = (sMain::mpInstance)->mDeltaTime + mPowerUpEfcTimer;
            if (mPowerUpEfcTimer > (sMain::mpInstance)->mFps) {
                setRno0(static_cast<u8>(7), static_cast<u8>(0));
                if ((sArea::mpInstance)->mpArea[2] != nullptr) {
                    static_cast<aStage*>((sArea::mpInstance)->mpArea[2])->requestCameraEvt(28u, static_cast<const uDDOModel*>(nullptr));
                }
            } else {
                if ((sArea::mpInstance)->mpArea[2] != nullptr) {
                    static_cast<aStage*>((sArea::mpInstance)->mpArea[2])->requestCameraEvt(28u, static_cast<const uDDOModel*>(nullptr));
                }
            }
            break;
        }
        case 7:
        {
            routineInit();
            break;
        }
        case 8:
        {
            routineMain();
            break;
        }
        case 9:
        {
            routineFade();
            break;
        }
        case 10:
        {
            routineFadeWait();
            break;
        }
        case 11:
        {
            routineFadeWait();
            break;
        }
        case 12:
        {
            if (mpPowerUpEfcHandle[2] == nullptr) {
                setRno0(static_cast<u8>(14), static_cast<u8>(0));
            }
            break;
        }
        case 13:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::mpInstance)->isDispErrorDialog()) {
                talkEnd();
            }
            break;
        }
        case 14:
        {
            routineExit();
            break;
        }
        default:
        {
            break;
        }
    }
}

void cTalkStateOrbPlPowerUp::routineSelectInit() {
    sTalkManager::getInstance()->clearSelectMember();
    
    sTalkManager::getInstance()->addSelectMember(0, cContextInterface::getName(sContextManager::getInstance()->getContextMyPlayer()), 0);
    
    u32 cur = 0;
    cContextInstHm* p_pw_context = sContextManager::getInstance()->getMyPawnPartyContextSequential(cur, 1);
    cPawnListVec& list = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList;
    while (p_pw_context != nullptr) {
        for (u32 i = 0; i < list.length(); i++) {
            if (cContextInterface::getPawnId(p_pw_context) == list.at(i)->m_nPawnId) {
                sTalkManager::getInstance()->addSelectMember(list.at(i)->m_unSlotNo, cContextInterface::getName(p_pw_context), list.at(i)->m_nPawnId);
                p_pw_context = sContextManager::getInstance()->getMyPawnPartyContextSequential(cur, 1);
                break;
            }
        }
    }
    
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp == nullptr) {
        talkEnd();
        return;
    }
    
    cTalkMsgData& MsgData = pTalkCp->getTalkMsgData();
    MsgData.setDispGrpNoFromGrpType(nTalk::TALK_STATE_UNLOCK_JOB, false, true);
    static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
    static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowInfo(pTalkCp->getName(), sTalkManager::getInstance()->getNpcSex(), 0, false);
    sTalkManager::getInstance()->setNpcWindowText(MsgData);
    u32 uFinalPageIdx = static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowFinalPageIdx();
    
    MT_CHAR str[512];
    MT_CTSTR name;
    for (u32 i = 0; i < sTalkManager::getInstance()->getSelectMemberNum(); i++) {
        const nTalk::cSelectMember* pMember = sTalkManager::getInstance()->getSelectMember(i);
        snprintf(str, sizeof(str), "%s %s", pMember->getName().mFirstName, pMember->getName().getLastName());
        name = str;
        static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(name, 0, nHuman::JOB_ID_NONE, uFinalPageIdx, true);
        sTalkManager::getInstance()->addSelectData(i, i, nTalk::TALK_STATE_JOB_CHANGE);
    }
    
    setRno0(R0_SELECT, 0);
}

void cTalkStateOrbPlPowerUp::routineSelect() {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
        return;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->finishNpcWindow();
    if (static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowChoiceSelectedPos(-1) > -1) {
        if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
            if (sPlayerManager::getInstance()->getMyPlayer()->mpKeyCommand != nullptr) {
                if (sPlayerManager::getInstance()->getMyPlayer()->mpKeyCommand->isActive()) {
                    sPlayerManager::getInstance()->getMyPlayer()->mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_SYS);
                }
            }
        }
        setRno0(static_cast<u8>(4), static_cast<u8>(0));
    } else {
        sTalkManager::getInstance()->clearSelectMember();
        talkEnd();
    }
}

void cTalkStateOrbPlPowerUp::routineEffectStart() {
    if (mpPowerUpEfcPvd != nullptr) {
        mpPowerUpEfcPvd->release();
        mpPowerUpEfcPvd = nullptr;
    }
    rEffectProvider* pRes = static_cast<rEffectProvider*>(sResource::getInstance()->create(rEffectProvider::DTI, "effect\\epv\\ui\\p_ui002", 1));
    if (pRes == nullptr) {
        setRno0(R0_INIT, 0);
        return;
    }
    mpPowerUpEfcPvd = pRes;
    pRes->addRef();
    pRes->release();
    for (u32 i = 0; i < POWER_UP_EFC_NUM; ++i) {
        mpPowerUpEfcHandle[i] = nullptr;
    }
    sEffectExt::EfcParam efcParam;
    mpPowerUpEfcHandle[POWER_UP_EFC_HANDLE_AURA] = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(mpPowerUpEfcPvd, 0, 1, efcParam, sTalkManager::getInstance()->getTalkTarget());
    mPowerUpEfcTimer = 0.0f;
    if (mpSoundRes != nullptr) {
        mpSoundRes->release();
        mpSoundRes = nullptr;
    }
    rSoundRequest* pSnd = static_cast<rSoundRequest*>(sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId("uGUIDogmaOrb"), rArchiveListArray::convSearchId("RES_ID_ID_ORB_SRQR"), 1, false));
    if (pSnd != nullptr) {
        mpSoundRes = pSnd;
        pSnd->addRef();
        pSnd->release();
    }
    if (mpSoundRes != nullptr) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, 30, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
    }
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp != nullptr) {
        pTalkCp->callVoice(100 + (MtRandom::getInstance().randomU32() % 2));
    }
    requestPowerUpCamera();
    setRno0(R0_EFFECT_MOVE, 0);
}

void cTalkStateOrbPlPowerUp::routineEffectMove() {
    mPowerUpEfcTimer += sMain::getInstance()->getDeltaTime();
    if (mPowerUpEfcTimer > sMain::getInstance()->getFps()) {
        sEffectExt::EfcParam efcParam;
        mpPowerUpEfcHandle[POWER_UP_EFC_HANDLE_BACK] = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(mpPowerUpEfcPvd, 0, 0, efcParam, sTalkManager::getInstance()->getTalkTarget());
        mPowerUpEfcTimer = 0.0f;
        setRno0(R0_EFFECT_WAIT, 0);
    }
    requestPowerUpCamera();
}

void cTalkStateOrbPlPowerUp::routineInit() {
    s32 target = static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowChoiceSelectedPos(-1);
    const nTalk::cSelectMember* pMember = sTalkManager::getInstance()->getSelectMember(target);
    if (pMember != nullptr) {
        uGUIBase* t0 = sTalkManager::getInstance()->createGUISingleton(static_cast<const MtDTI*>(&uGUIDogmaOrb::DTI));
        if (t0 != nullptr) {
            if (target != 0) {
                u32 t1 = pMember->getPawnId();
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 2745) = 0;
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 2748) = t1;
                if ((sArea::mpInstance)->mpArea[2] != nullptr) {
                    static_cast<aStage*>((sArea::mpInstance)->mpArea[2])->requestCameraEvt(28u, static_cast<const uDDOModel*>(nullptr));
                }
                setRno0(static_cast<u8>(8), static_cast<u8>(0));
            } else {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 2745) = 1;
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 2748) = 0;
                if ((sArea::mpInstance)->mpArea[2] != nullptr) {
                    static_cast<aStage*>((sArea::mpInstance)->mpArea[2])->requestCameraEvt(28u, static_cast<const uDDOModel*>(nullptr));
                }
                setRno0(static_cast<u8>(8), static_cast<u8>(0));
            }
        } else {
            if ((sArea::mpInstance)->mpArea[2] != nullptr) {
                static_cast<aStage*>((sArea::mpInstance)->mpArea[2])->requestCameraEvt(28u, static_cast<const uDDOModel*>(nullptr));
            }
            setRno0(static_cast<u8>(8), static_cast<u8>(0));
        }
    } else {
        setRno0(static_cast<u8>(14), static_cast<u8>(0));
    }
}

void cTalkStateOrbPlPowerUp::routineMain() {
    bool end = sTalkManager::getInstance()->isEndGUISingleton();
    if (end) {
        mpWhiteFilter = new (16u) uImagePlaneFilter;
        if (mpWhiteFilter != nullptr) {
            mpWhiteFilter->setBlendType(uImagePlaneFilter::BLEND_ALPHA);
            mpWhiteFilter->setColor(MtVector4(1.0f, 1.0f, 1.0f, 0.0f));
            mpWhiteFilter->setPass(uFilter::PASS_SCREEN);
            mpWhiteFilter->setPriority(1048574);
            mpWhiteFilter->setScreenLayer(127);
            sUnit::getInstance()->addBottom(LINE_3, mpWhiteFilter, static_cast<u64>(0));
            rTexture* pTex = static_cast<rTexture*>(sResource::getInstance()->create(rTexture::DTI, "fade\\NullWhite", 1));
            if (pTex != nullptr) {
                mpWhiteFilter->setTexture(pTex);
                pTex->release();
            }
        }
        mFadeTimer = 0.0f;
        if (mpSoundRes != nullptr) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, 35, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
        }
        setRno0(R0_FADE, 0);
    }
    requestPowerUpCamera();
}

void cTalkStateOrbPlPowerUp::routineFade() {
    mFadeTimer += sMain::getInstance()->getDeltaTime();
    bool isFadeEnd = false;
    f32 rate = mFadeTimer / sMain::getInstance()->getFps();
    if (rate > 1.0f) {
        rate = 1.0f;
        isFadeEnd = true;
    }
    if (mpWhiteFilter != nullptr) {
        mpWhiteFilter->setColor(MtVector4(1.0f, 1.0f, 1.0f, rate));
    }
    if (isFadeEnd) {
        if (mpPowerUpEfcHandle[POWER_UP_EFC_HANDLE_BACK] != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpPowerUpEfcHandle[POWER_UP_EFC_HANDLE_BACK], sEffectExt::EFC_END_TYPE_KILL);
            mpPowerUpEfcHandle[POWER_UP_EFC_HANDLE_BACK] = nullptr;
        }
        if (mpPowerUpEfcHandle[POWER_UP_EFC_HANDLE_AURA] != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpPowerUpEfcHandle[POWER_UP_EFC_HANDLE_AURA], sEffectExt::EFC_END_TYPE_KILL);
            mpPowerUpEfcHandle[POWER_UP_EFC_HANDLE_AURA] = nullptr;
        }
        mFadeTimer = sMain::getInstance()->getFps();
        sTalkManager::getInstance()->deleteGUISingleton();
        if (sQuestManagerExt::getInstance()->isDogmaOrb()) {
            setRno0(R0_FADE_WAIT_EFF, 0);
        } else {
            setRno0(R0_FADE_WAIT, 0);
        }
    }
}

void cTalkStateOrbPlPowerUp::routineFadeWait() {
    mFadeTimer -= sMain::getInstance()->getDeltaTime();
    bool isFadeEnd = false;
    f32 rate = mFadeTimer / sMain::getInstance()->getFps();
    if (rate < 0.0f) {
        rate = 0.0f;
        isFadeEnd = true;
    }
    if (mpWhiteFilter != nullptr) {
        mpWhiteFilter->setColor(MtVector4(1.0f, 1.0f, 1.0f, rate));
    }
    if (isFadeEnd) {
        if (getRno0() == R0_FADE_WAIT_EFF) {
            sEffectExt::EfcParam efcParam;
            efcParam.setParent(sPlayerManager::getInstance()->getMyPlayer(), -1);
            mpPowerUpEfcHandle[POWER_UP_EFC_HANDLE_LIGHT] = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(mpPowerUpEfcPvd, 0, 2, efcParam, sTalkManager::getInstance()->getTalkTarget());
            if (mpSoundRes != nullptr) {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, 50, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
            }
            setRno0(R0_FINISH, 0);
        } else {
            setRno0(R0_EXIT, 0);
        }
    }
}

void cTalkStateOrbPlPowerUp::routineExit() {
    sTalkManager::getInstance()->clearSelectMember();
    if (mpPowerUpEfcPvd != nullptr) {
        mpPowerUpEfcPvd->release();
        mpPowerUpEfcPvd = nullptr;
    }
    if (mpWhiteFilter != nullptr) {
        mpWhiteFilter->kill();
        mpWhiteFilter = nullptr;
    }
    if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
        if (sPlayerManager::getInstance()->getMyPlayer()->mpKeyCommand != nullptr) {
            if (sPlayerManager::getInstance()->getMyPlayer()->mpKeyCommand->isActive()) {
                sPlayerManager::getInstance()->getMyPlayer()->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_SYS);
            }
        }
    }
    if (mpSoundRes != nullptr) {
        mpSoundRes->release();
        mpSoundRes = nullptr;
    }
    talkEnd();
}

void cTalkStateOrbPlPowerUp::updateUnitPtr() {
    if (mpPowerUpEfcHandle[2] == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpPowerUpEfcHandle[2])) {
        return;
    }
    mpPowerUpEfcHandle[2]->mpOwner = nullptr;
    mpPowerUpEfcHandle[2] = nullptr;
}

cTalkStateOrbPlPowerUp::cTalkStateOrbPlPowerUp() {
    mPowerUpEfcTimer = 0.0f;
    mFadeTimer = 0.0f;
    mpWhiteFilter = nullptr;
    mpSoundRes = nullptr;
    mpPowerUpEfcHandle[2] = nullptr;
    mpPowerUpEfcHandle[1] = nullptr;
    mpPowerUpEfcHandle[0] = nullptr;
    mpPowerUpEfcPvd = nullptr;
}

cTalkStateOrbPlPowerUp::~cTalkStateOrbPlPowerUp() {
    if (mpPowerUpEfcHandle[0] != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpPowerUpEfcHandle[0], 2u);
        mpPowerUpEfcHandle[0] = nullptr;
    }
    if (mpPowerUpEfcHandle[1] != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpPowerUpEfcHandle[1], 2u);
        mpPowerUpEfcHandle[1] = nullptr;
    }
    if (mpPowerUpEfcHandle[2] != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpPowerUpEfcHandle[2], 2u);
        mpPowerUpEfcHandle[2] = nullptr;
    }
    if (mpSoundRes != nullptr) {
        mpSoundRes->release();
        mpSoundRes = nullptr;
    }
    if (mpPowerUpEfcPvd != nullptr) {
        mpPowerUpEfcPvd->release();
        mpPowerUpEfcPvd = nullptr;
    }
    if (mpWhiteFilter == nullptr) {
        return;
    }
    mpWhiteFilter->kill();
    mpWhiteFilter = nullptr;
}

void cTalkStateOrbPlPowerUp::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStateOrbPlPowerUp::getDTI() const {
    return cTalkStateOrbPlPowerUp::DTI;
}

