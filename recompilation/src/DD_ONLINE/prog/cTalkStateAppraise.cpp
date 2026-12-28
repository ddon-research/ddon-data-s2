// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateAppraise.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cCharacterData.h"
#include "cNetGameServer.h"
#include "cTalkMsgData.h"
#include "cTalkState.h"
#include "../../XFramework/cUnit.h"
#include "cpTalk.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sTalkManager.h"
#include "uGUIBase.h"
#include "uGUIItemAppraise.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkStateAppraise::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateAppraise::MyDTI cTalkStateAppraise::DTI("cTalkStateAppraise", &::cTalkState::DTI, 24ul, 0u, 0u);

MtObject* cTalkStateAppraise::MyDTI::newInstance() const {
    return new (16u) cTalkStateAppraise;
}

void* cTalkStateAppraise::operator new(size_t sz, u32 align) {
    return cTalkStateAppraise::getAllocator()->memAlloc(sz, align, cTalkStateAppraise::DTI.getID());
}

nTalk::TALK_STATE cTalkStateAppraise::getState() const {
    return nTalk::TALK_STATE_JOB_MASTER;
}

void cTalkStateAppraise::initialize() {
    this->cTalkState::initialize();
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp != nullptr) {
        setRno0(static_cast<u8>(0), static_cast<u8>(0));
        u8 t0 = getRno0();
        if (t0 == 2) {
            mpGUIItemAppraise = static_cast<uGUIItemAppraise*>((sTalkManager::mpInstance)->sTalkManager::createGUISingleton(static_cast<const MtDTI*>(&uGUIItemAppraise::DTI)));
            static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::APPRAISE, sGUIExt::SHOPTITLE_TYPE::GOLD);
        } else {
            if (t0 == 1) {
                routineFirstTalkInit();
            }
        }
    } else {
        talkEnd();
    }
}

void cTalkStateAppraise::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateAppraise::routineFirstTalkInit() {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp != nullptr) {
        cTalkMsgData& MsgData = pTalkCp->getTalkMsgData();
        MsgData.setDispGrpNoFromGrpType(67u, false, true);
        sTalkManager::getInstance()->clearSelectData();
        static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
        sGUI* t0 = sGUI::getInstance();
        MtString::STRING* t1 = pTalkCp->mName.value;
        static_cast<sGUIExt*>(t0)->setNpcWindowInfo(pTalkCp->mName.ptr(), sTalkManager::getInstance()->getNpcSex(), 0u, false);
        sTalkManager::getInstance()->setNpcWindowText(MsgData);
    } else {
        talkEnd();
    }
}

void cTalkStateAppraise::update() {
    this->cTalkState::update();
    switch (getRno0()) {
        case 0:
        {
            routineInit();
            break;
        }
        case 1:
        {
            routineFirstTalk();
            break;
        }
        case 2:
        {
            routineAppraiseMenu();
            break;
        }
        case 3:
        {
            talkEnd();
            break;
        }
        default:
        {
            break;
        }
    }
}

void cTalkStateAppraise::routineInit() {
    if (sGame::getInstance()->mCharData.isAppraiseTalked()) {
        setRno0(static_cast<u8>(2), static_cast<u8>(0));
        u8 t0 = getRno0();
        if (t0 == 2) {
            mpGUIItemAppraise = static_cast<uGUIItemAppraise*>((sTalkManager::mpInstance)->sTalkManager::createGUISingleton(static_cast<const MtDTI*>(&uGUIItemAppraise::DTI)));
            static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::APPRAISE, sGUIExt::SHOPTITLE_TYPE::GOLD);
        } else {
            if (t0 == 1) {
                routineFirstTalkInit();
            }
        }
    } else {
        setRno0(static_cast<u8>(1), static_cast<u8>(0));
        u8 t0 = getRno0();
        if (t0 == 2) {
            mpGUIItemAppraise = static_cast<uGUIItemAppraise*>((sTalkManager::mpInstance)->sTalkManager::createGUISingleton(static_cast<const MtDTI*>(&uGUIItemAppraise::DTI)));
            static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::APPRAISE, sGUIExt::SHOPTITLE_TYPE::GOLD);
        } else {
            if (t0 == 1) {
                routineFirstTalkInit();
            }
        }
    }
}

void cTalkStateAppraise::routineFirstTalk() {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
        return;
    }
    sGame::getInstance()->mCharData.mCharData.mIsAppraiseTalked = true;
    setRno0(static_cast<u8>(2), static_cast<u8>(0));
    u8 t0 = getRno0();
    if (t0 == 2) {
        mpGUIItemAppraise = static_cast<uGUIItemAppraise*>((sTalkManager::mpInstance)->sTalkManager::createGUISingleton(static_cast<const MtDTI*>(&uGUIItemAppraise::DTI)));
        static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::APPRAISE, sGUIExt::SHOPTITLE_TYPE::GOLD);
    } else {
        if (t0 == 1) {
            routineFirstTalkInit();
        }
    }
}

void cTalkStateAppraise::routineAppraiseMenu() {
    if (mpGUIItemAppraise != nullptr) {
        if (mpGUIItemAppraise->mResult != uGUIBase::RESULT_EXIT) {
            if (mpGUIItemAppraise != static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
                sTalkManager::getInstance()->deleteGUISingleton();
                mpGUIItemAppraise = nullptr;
                setRno0(static_cast<u8>(3), static_cast<u8>(0));
                u8 t0 = getRno0();
                if (t0 == 2) {
                    mpGUIItemAppraise = static_cast<uGUIItemAppraise*>((sTalkManager::mpInstance)->sTalkManager::createGUISingleton(static_cast<const MtDTI*>(&uGUIItemAppraise::DTI)));
                    static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::APPRAISE, sGUIExt::SHOPTITLE_TYPE::GOLD);
                } else {
                    if (t0 == 1) {
                        routineFirstTalkInit();
                    }
                }
            }
        } else {
            sTalkManager::getInstance()->deleteGUISingleton();
            mpGUIItemAppraise = nullptr;
            setRno0(static_cast<u8>(3), static_cast<u8>(0));
            u8 t0 = getRno0();
            if (t0 == 2) {
                mpGUIItemAppraise = static_cast<uGUIItemAppraise*>((sTalkManager::mpInstance)->sTalkManager::createGUISingleton(static_cast<const MtDTI*>(&uGUIItemAppraise::DTI)));
                static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::APPRAISE, sGUIExt::SHOPTITLE_TYPE::GOLD);
            } else {
                if (t0 == 1) {
                    routineFirstTalkInit();
                }
            }
        }
    } else {
        sTalkManager::getInstance()->deleteGUISingleton();
        mpGUIItemAppraise = nullptr;
        setRno0(static_cast<u8>(3), static_cast<u8>(0));
        u8 t0 = getRno0();
        if (t0 == 2) {
            mpGUIItemAppraise = static_cast<uGUIItemAppraise*>((sTalkManager::mpInstance)->sTalkManager::createGUISingleton(static_cast<const MtDTI*>(&uGUIItemAppraise::DTI)));
            static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::APPRAISE, sGUIExt::SHOPTITLE_TYPE::GOLD);
        } else {
            if (t0 == 1) {
                routineFirstTalkInit();
            }
        }
    }
}

void cTalkStateAppraise::updateUnitPtr() {
    this->cTalkState::updateUnitPtr();
    if (mpGUIItemAppraise == nullptr) {
        return;
    }
    if (mpGUIItemAppraise->isEnable()) {
        return;
    }
    mpGUIItemAppraise = nullptr;
}

cTalkStateAppraise::cTalkStateAppraise() {
    mpGUIItemAppraise = nullptr;
}

cTalkStateAppraise::~cTalkStateAppraise() {
    if (mpGUIItemAppraise != nullptr) {
        mpGUIItemAppraise->mEndType = 0;
        mpGUIItemAppraise->end();
    }
    mpGUIItemAppraise = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearDispelItemListPacket();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearExchangeDispelItemPacket();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearDispelItemSettingPacket();
}

void cTalkStateAppraise::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStateAppraise::getDTI() const {
    return cTalkStateAppraise::DTI;
}

