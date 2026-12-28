// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateOrbPlPowerUp2.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cEfcHandle.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "cTalkState.h"
#include "cpComponent.h"
#include "cpKeyCommand.h"
#include "cpTalk.h"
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
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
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
#include "uGUIJobOrbTree.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkStateOrbPlPowerUp2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateOrbPlPowerUp2::MyDTI cTalkStateOrbPlPowerUp2::DTI("cTalkStateOrbPlPowerUp2", &::cTalkState::DTI, 72ul, 0u, 0u);

MtObject* cTalkStateOrbPlPowerUp2::MyDTI::newInstance() const {
    return new (16u) cTalkStateOrbPlPowerUp2;
}

void* cTalkStateOrbPlPowerUp2::operator new(size_t sz, u32 align) {
    return cTalkStateOrbPlPowerUp2::getAllocator()->memAlloc(sz, align, cTalkStateOrbPlPowerUp2::DTI.getID());
}

nTalk::TALK_STATE cTalkStateOrbPlPowerUp2::getState() const {
    return nTalk::TALK_STATE_ORB_PL_POWER_UP2;
}

void cTalkStateOrbPlPowerUp2::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateOrbPlPowerUp2::finalize() {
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

void cTalkStateOrbPlPowerUp2::update() {
    this->cTalkState::update();
    switch (getRno0()) {
        case 0:
        {
            if ((sTalkManager::mpInstance)->sTalkManager::getTalkTarget() != nullptr) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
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
            routineEffectStart();
            break;
        }
        case 2:
        {
            routineEffectMove();
            break;
        }
        case 3:
        {
            mPowerUpEfcTimer = (sMain::mpInstance)->mDeltaTime + mPowerUpEfcTimer;
            if (mPowerUpEfcTimer > (sMain::mpInstance)->mFps) {
                setRno0(static_cast<u8>(4), static_cast<u8>(0));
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
        case 4:
        {
            (sTalkManager::mpInstance)->sTalkManager::createGUISingleton(static_cast<const MtDTI*>(&uGUIJobOrbTree::DTI));
            if ((sArea::mpInstance)->mpArea[2] != nullptr) {
                static_cast<aStage*>((sArea::mpInstance)->mpArea[2])->requestCameraEvt(28u, static_cast<const uDDOModel*>(nullptr));
                setRno0(static_cast<u8>(5), static_cast<u8>(0));
            } else {
                setRno0(static_cast<u8>(5), static_cast<u8>(0));
            }
            break;
        }
        case 5:
        {
            routineMain();
            break;
        }
        case 6:
        {
            routineFade();
            break;
        }
        case 7:
        {
            routineFadeWait();
            break;
        }
        case 8:
        {
            routineFadeWait();
            break;
        }
        case 9:
        {
            if (mpPowerUpEfcHandle[2] == nullptr) {
                setRno0(static_cast<u8>(11), static_cast<u8>(0));
            }
            break;
        }
        case 10:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::mpInstance)->isDispErrorDialog()) {
                talkEnd();
            }
            break;
        }
        case 11:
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

void cTalkStateOrbPlPowerUp2::routineEffectStart() {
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
    rSoundRequest* pSnd = static_cast<rSoundRequest*>(sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId("uGUIJobOrbTree"), rArchiveListArray::convSearchId("RES_ID_ID_ORB_SRQR"), 1, false));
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
        pTalkCp->callVoice(100 + MtRandom::getInstance().randomU32() % 2);
    }
    requestPowerUpCamera();
    setRno0(R0_EFFECT_MOVE, 0);
}

void cTalkStateOrbPlPowerUp2::routineEffectMove() {
    mPowerUpEfcTimer += sMain::getInstance()->getDeltaTime();
    if (mPowerUpEfcTimer > sMain::getInstance()->getFps()) {
        sEffectExt::EfcParam efcParam;
        mpPowerUpEfcHandle[POWER_UP_EFC_HANDLE_BACK] = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(mpPowerUpEfcPvd, 0, 0, efcParam, sTalkManager::getInstance()->getTalkTarget());
        mPowerUpEfcTimer = 0.0f;
        setRno0(R0_EFFECT_WAIT, 0);
    }
    requestPowerUpCamera();
}

void cTalkStateOrbPlPowerUp2::routineMain() {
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

void cTalkStateOrbPlPowerUp2::routineFade() {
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

void cTalkStateOrbPlPowerUp2::routineFadeWait() {
    mFadeTimer -= sMain::getInstance()->mDeltaTime;
    bool isFadeEnd = false;
    f32 rate = mFadeTimer / sMain::getInstance()->mFps;
    if (rate < 0.0f) {
        isFadeEnd = true;
    }
    if (mpWhiteFilter) {
        mpWhiteFilter->setColor(MtVector4(1.0f, 1.0f, 1.0f, rate < 0.0f ? 0.0f : rate));
    }
    if (isFadeEnd) {
        if (getRno0() == R0_FADE_WAIT_EFF) {
            sEffectExt::EfcParam efcParam;
            efcParam.setParent(sPlayerManager::getInstance()->getMyPlayer(), -1);
            mpPowerUpEfcHandle[POWER_UP_EFC_HANDLE_LIGHT] = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(mpPowerUpEfcPvd, 0, 2, efcParam, sTalkManager::getInstance()->getTalkTarget());
            if (mpSoundRes) {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, 50, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
            }
            setRno0(R0_FINISH, 0);
        } else {
            setRno0(R0_EXIT, 0);
        }
    }
}

void cTalkStateOrbPlPowerUp2::routineExit() {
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

void cTalkStateOrbPlPowerUp2::updateUnitPtr() {
    if (mpPowerUpEfcHandle[2] == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpPowerUpEfcHandle[2])) {
        return;
    }
    mpPowerUpEfcHandle[2]->mpOwner = nullptr;
    mpPowerUpEfcHandle[2] = nullptr;
}

cTalkStateOrbPlPowerUp2::cTalkStateOrbPlPowerUp2() {
    mPowerUpEfcTimer = 0.0f;
    mFadeTimer = 0.0f;
    mpWhiteFilter = nullptr;
    mpSoundRes = nullptr;
    mpPowerUpEfcHandle[2] = nullptr;
    mpPowerUpEfcHandle[1] = nullptr;
    mpPowerUpEfcHandle[0] = nullptr;
    mpPowerUpEfcPvd = nullptr;
}

cTalkStateOrbPlPowerUp2::~cTalkStateOrbPlPowerUp2() {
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

void cTalkStateOrbPlPowerUp2::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStateOrbPlPowerUp2::getDTI() const {
    return cTalkStateOrbPlPowerUp2::DTI;
}

