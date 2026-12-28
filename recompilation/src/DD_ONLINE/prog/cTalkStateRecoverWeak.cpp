// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cTalkStateRecoverWeak.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Pawn.h"
#include "Protocol/UserSession/S2C.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cNetGameServer.h"
#include "cTalkMsgData.h"
#include "cTalkState.h"
#include "cpOcdCtrl.h"
#include "cpTalk.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nJobParam.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "rSoundAreaInfo.h"
#include "res_ptr.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sPlayerManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sTalkManager.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkStateRecoverWeak::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateRecoverWeak::MyDTI cTalkStateRecoverWeak::DTI("cTalkStateRecoverWeak", &::cTalkState::DTI, 16ul, 0u, 0u);

MtObject* cTalkStateRecoverWeak::MyDTI::newInstance() const {
    return new (16u) cTalkStateRecoverWeak;
}

void* cTalkStateRecoverWeak::operator new(size_t sz, u32 align) {
    return cTalkStateRecoverWeak::getAllocator()->memAlloc(sz, align, cTalkStateRecoverWeak::DTI.getID());
}

nTalk::TALK_STATE cTalkStateRecoverWeak::getState() const {
    return nTalk::TALK_STATE_RECOVER_WEAK;
}

void cTalkStateRecoverWeak::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateRecoverWeak::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateRecoverWeak::update() {
    this->cTalkState::update();
    switch (getRno0()) {
        case 0:
        {
            routineCheck();
            break;
        }
        case 1:
        {
            if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[362] != sNetworkExt::NET_STAT_ERROR) {
                if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[362] == sNetworkExt::NET_STAT_SUCCESS) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::INN, sGUIExt::SHOPTITLE_TYPE::GOLD);
                    setRno0(static_cast<u8>(2), static_cast<u8>(0));
                }
            } else {
                setRno0(static_cast<u8>(8), static_cast<u8>(0));
            }
            break;
        }
        case 2:
        {
            routineCreate();
            break;
        }
        case 3:
        {
            routineDisp();
            break;
        }
        case 4:
        {
            routineStay();
            break;
        }
        case 5:
        {
            if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[363] == sNetworkExt::NET_STAT_ERROR) {
                sGame::getInstance()->fadeIn(15.0f, 0u);
                setRno0(static_cast<u8>(8), static_cast<u8>(0));
            } else {
                if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[363] == sNetworkExt::NET_STAT_SUCCESS) {
                    (sGame::mpInstance)->sGame::fadeIn(15.0f, 0u);
                    setRno0(static_cast<u8>(7), static_cast<u8>(0));
                }
            }
            break;
        }
        case 6:
        {
            if ((sGame::mpInstance)->sGame::isFadeEnd()) {
                setRno0(static_cast<u8>(4), static_cast<u8>(0));
            }
            break;
        }
        case 7:
        {
            if ((sGame::mpInstance)->sGame::isFadeEnd()) {
                setRno0(static_cast<u8>(10), static_cast<u8>(0));
            }
            break;
        }
        case 8:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::mpInstance)->isDispErrorDialog()) {
                setRno0(static_cast<u8>(10), static_cast<u8>(0));
            }
            break;
        }
        case 9:
        {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                talkEnd();
            }
            break;
        }
        case 10:
        {
            static_cast<sGUIExt*>(sGUI::mpInstance)->deleteShopTitle();
            talkEnd();
            break;
        }
        default:
        {
            break;
        }
    }
}

void cTalkStateRecoverWeak::routineCheck() {
    if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
        if (sPlayerManager::getInstance()->getMyPlayer()->getOcdCtrlPtr()->isOcdActive(12294u)) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPenaltyHealStayPrice();
            setRno0(static_cast<u8>(1), static_cast<u8>(0));
        } else {
            if (sTalkManager::getInstance()->getTalkComponent() != nullptr) {
                sTalkManager::getInstance()->requestMessageFromGroupType(50u);
                setRno0(static_cast<u8>(9), static_cast<u8>(0));
            } else {
                setRno0(static_cast<u8>(10), static_cast<u8>(0));
            }
        }
    } else {
        talkEnd();
    }
}

void cTalkStateRecoverWeak::routineCreate() {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp != nullptr) {
        cTalkMsgData& MsgData = pTalkCp->getTalkMsgData();
        MsgData.setDispGrpNoFromGrpType(49u, false, true);
        static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
        sGUI* t0 = sGUI::getInstance();
        MtString::STRING* t1 = pTalkCp->mName.value;
        static_cast<sGUIExt*>(t0)->setNpcWindowInfo(pTalkCp->mName.ptr(), sTalkManager::getInstance()->getNpcSex(), 0u, false);
        sTalkManager::getInstance()->setNpcWindowText(MsgData);
        sGUI* t2 = sGUI::getInstance();
        static_cast<sGUIExt*>(t2)->setNpcWindowMAWText(0u, static_cast<s32>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetPenaltyHealStayPricePacket()->Point()), -1);
        setRno0(static_cast<u8>(3), static_cast<u8>(0));
    } else {
        setRno0(static_cast<u8>(10), static_cast<u8>(0));
    }
}

void cTalkStateRecoverWeak::routineDisp() {
    sGUI* t0 = sGUI::getInstance();
    bool t1 = static_cast<sGUIExt*>(t0)->isNpcWindowEnd();
    if (!t1) {
        return;
    }
    sGUI* t3 = sGUI::getInstance();
    u32 selectPos = static_cast<sGUIExt*>(t3)->getNpcWindowChoiceSelectedPos(-1);
    sTalkManager* t5 = sTalkManager::getInstance();
    const nTalk::cSelectData* pData = t5->getSelectData(static_cast<s32>(selectPos));
    if (pData != nullptr) {
        if (pData->getParam0() == 0) {
            sItemManager* t8 = sItemManager::getInstance();
            u64 t9 = t8->getGold();
            sNetwork* t10 = sNetwork::getInstance();
            cNetGameServer* t11 = static_cast<sNetworkExt*>(t10)->getGameServer();
            nUserSession::CPacket_S2C_GET_PENALTY_HEAL_STAY_PRICE_RES* t12 = t11->getGetPenaltyHealStayPricePacket();
            u32 t14 = t12->m_unPoint;
            if (t9 < t14) {
                sGUI* t15 = sGUI::getInstance();
                rGUIMessage* t16 = static_cast<sGUIExt*>(t15)->getMsgCommonDialog();
                MT_CTSTR msg = static_cast<sGUIExt*>(t15)->getMsgFromIdxInfo(t16, 135u);
                sGUI* t18 = sGUI::getInstance();
                static_cast<sGUIExt*>(t18)->requestAnnounce(msg, 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                setRno0(static_cast<u8>(10), static_cast<u8>(0));
            } else {
                sSound* t20 = sSound::getInstance();
                rSoundAreaInfo* pSndInfo = static_cast<sSoundExt*>(t20)->getSoundAreaInfoToInn();
                if (pSndInfo != nullptr) {
                    rSoundStreamRequest* pRequest = pSndInfo->mpCycleBgmSTQRes.mpPtr;
                    if (pRequest != nullptr) {
                        sSound* t22 = sSound::getInstance();
                        static_cast<sSoundExt*>(t22)->requestStream(pRequest, 15u, reinterpret_cast<const uintptr>(this), static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                        static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
                        sGame* t25 = sGame::getInstance();
                        float t26 = 15.0f;
                    } else {
                        sGUI* t24 = sGUI::getInstance();
                        static_cast<sGUIExt*>(t24)->deleteShopTitle();
                        sGame* t25 = sGame::getInstance();
                        float t26 = 15.0f;
                    }
                } else {
                    sGUI* t24 = sGUI::getInstance();
                    static_cast<sGUIExt*>(t24)->deleteShopTitle();
                    sGame* t25 = sGame::getInstance();
                    float t26 = 15.0f;
                }
                sGame::getInstance()->fadeOut(15.0f, 0u);
                setRno0(static_cast<u8>(6), static_cast<u8>(0));
            }
        } else {
            setRno0(static_cast<u8>(10), static_cast<u8>(0));
        }
    } else {
        setRno0(static_cast<u8>(10), static_cast<u8>(0));
    }
}

void cTalkStateRecoverWeak::routineStay() {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (!pTalkCp) {
        talkEnd();
        return;
    }
    u32 maxHp = 0;
    PawnHpVec pawnMaxHpList;
    pawnMaxHpList.setAutoDelete(true);
    if (sPlayerManager::getInstance()->getMyPlayer() && sPlayerManager::getInstance()->getMyPlayer()->getContextPlayerInfo()) {
        maxHp = static_cast<u32>(sPlayerManager::getInstance()->getMyPlayer()->getContextPlayerInfo()->mNoBadHpMax_pri);
        u32 cur = 0;
        cContextInstHm* p_pawn = sContextManager::getInstance()->getMyPawnPartyContextSequential(cur, 0);
        while (p_pawn) {
            cContextPlayerInfo* p_pl_info = cContextInterface::getContextPlayerInfo(p_pawn);
            if (p_pl_info) {
                CDataPawnHp* pPawnHp = new (16u) CDataPawnHp(cContextInterface::getPawnId(p_pawn), static_cast<u32>(p_pl_info->getFinalMaxHP()));
                if (pPawnHp) {
                    pawnMaxHpList.add(pPawnHp);
                }
            }
            p_pawn = sContextManager::getInstance()->getMyPawnPartyContextSequential(cur, 0);
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->stayPenaltyHealInn(maxHp, pawnMaxHpList)) {
        setRno0(R0_STAY_WAIT, 0);
    } else {
        setRno0(R0_END, 0);
    }
}

cTalkStateRecoverWeak::cTalkStateRecoverWeak() {
}

cTalkStateRecoverWeak::~cTalkStateRecoverWeak() {
}

void cTalkStateRecoverWeak::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStateRecoverWeak::getDTI() const {
    return cTalkStateRecoverWeak::DTI;
}

