// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cTalkStateInn.h"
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
#include "sNpcManager.h"
#include "sPlayerManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sTalkManager.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkStateInn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateInn::MyDTI cTalkStateInn::DTI("cTalkStateInn", &::cTalkState::DTI, 16ul, 0u, 0u);

MtObject* cTalkStateInn::MyDTI::newInstance() const {
    return new (16u) cTalkStateInn;
}

void* cTalkStateInn::operator new(size_t sz, u32 align) {
    return cTalkStateInn::getAllocator()->memAlloc(sz, align, cTalkStateInn::DTI.getID());
}

nTalk::TALK_STATE cTalkStateInn::getState() const {
    return nTalk::TALK_STATE_INN;
}

void cTalkStateInn::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateInn::finalize() {
    this->cTalkState::finalize();
}

void cTalkStateInn::update() {
    this->cTalkState::update();
    switch (getRno0()) {
        case 0:
        {
            routinePrice();
            break;
        }
        case 1:
        {
            if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[360] == sNetworkExt::NET_STAT_SUCCESS) {
                static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::INN, sGUIExt::SHOPTITLE_TYPE::GOLD);
                setRno0(static_cast<u8>(2), static_cast<u8>(0));
            } else {
                if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[360] == sNetworkExt::NET_STAT_ERROR) {
                    setRno0(static_cast<u8>(8), static_cast<u8>(0));
                }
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
            if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[361] == sNetworkExt::NET_STAT_SUCCESS) {
                sGame::getInstance()->fadeIn(15.0f, 0u);
                setRno0(static_cast<u8>(7), static_cast<u8>(0));
            } else {
                if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mStatus[361] == sNetworkExt::NET_STAT_ERROR) {
                    (sGame::mpInstance)->sGame::fadeIn(15.0f, 0u);
                    setRno0(static_cast<u8>(8), static_cast<u8>(0));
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
                setRno0(static_cast<u8>(9), static_cast<u8>(0));
            }
            break;
        }
        case 8:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::mpInstance)->isDispErrorDialog()) {
                setRno0(static_cast<u8>(9), static_cast<u8>(0));
            }
            break;
        }
        case 9:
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

void cTalkStateInn::routinePrice() {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp != nullptr) {
        const u32 inn_id = sNpcManager::getInstance()->getFunctionParam(static_cast<u32>(pTalkCp->getNpcId()), 7u);
        sTalkManager::getInstance()->clearSelectData();
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStayPrice(inn_id)) {
            setRno0(static_cast<u8>(1), static_cast<u8>(0));
        } else {
            setRno0(static_cast<u8>(9), static_cast<u8>(0));
        }
    } else {
        talkEnd();
    }
}

void cTalkStateInn::routineCreate() {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp != nullptr) {
        cTalkMsgData& MsgData = pTalkCp->getTalkMsgData();
        if (MsgData.isExistGrpType(static_cast<u32>(sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_STAY_DISCOUNT) + 31), false)) {
            nUserSession::CPacket_S2C_GET_STAY_PRICE_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetStayPricePacket();
            if (pData != nullptr) {
                MsgData.setDispGrpNoFromGrpType(static_cast<u32>(sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_STAY_DISCOUNT) + 31), false, true);
                static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
                sGUI* t0 = sGUI::getInstance();
                MtString::STRING* t1 = pTalkCp->mName.value;
                static_cast<sGUIExt*>(t0)->setNpcWindowInfo(pTalkCp->mName.ptr(), sTalkManager::getInstance()->getNpcSex(), 0u, false);
                sTalkManager::getInstance()->setNpcWindowText(MsgData);
                setRno0(static_cast<u8>(3), static_cast<u8>(0));
            } else {
                setRno0(static_cast<u8>(9), static_cast<u8>(0));
            }
        } else {
            setRno0(static_cast<u8>(9), static_cast<u8>(0));
        }
    } else {
        talkEnd();
    }
}

void cTalkStateInn::routineDisp() {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
        return;
    }
    u32 selectPos = static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowChoiceSelectedPos(-1);
    const nTalk::cSelectData* t0 = sTalkManager::getInstance()->getSelectData(static_cast<s32>(selectPos));
    if (t0 != nullptr) {
        if (t0->getParam0() == 0) {
            nUserSession::CPacket_S2C_GET_STAY_PRICE_RES* t1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetStayPricePacket();
            if (t1 != nullptr) {
                if (t1->m_ucPointType == 2) {
                    if (sItemManager::getInstance()->mPoint[2] >= t1->m_unPoint) {
                        rSoundAreaInfo* pSndInfo = static_cast<sSoundExt*>(sSound::getInstance())->getSoundAreaInfoToInn();
                        if (pSndInfo != nullptr) {
                            rSoundStreamRequest* pRequest = pSndInfo->mpCycleBgmSTQRes.mpPtr;
                            if (pRequest != nullptr) {
                                static_cast<sSoundExt*>(sSound::getInstance())->requestStream(pRequest, 15u, reinterpret_cast<const uintptr>(this), static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                            }
                            static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
                        } else {
                            static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
                        }
                        sGame::getInstance()->fadeOut(15.0f, 0u);
                        setRno0(static_cast<u8>(6), static_cast<u8>(0));
                    } else {
                        MT_CTSTR msg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 135u);
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(msg, 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                        setRno0(static_cast<u8>(9), static_cast<u8>(0));
                    }
                } else {
                    if (t1->m_ucPointType == 3) {
                        if (sItemManager::getInstance()->mPoint[3] >= t1->m_unPoint) {
                            rSoundAreaInfo* pSndInfo = static_cast<sSoundExt*>(sSound::getInstance())->getSoundAreaInfoToInn();
                            if (pSndInfo != nullptr) {
                                rSoundStreamRequest* pRequest = pSndInfo->mpCycleBgmSTQRes.mpPtr;
                                if (pRequest != nullptr) {
                                    static_cast<sSoundExt*>(sSound::getInstance())->requestStream(pRequest, 15u, reinterpret_cast<const uintptr>(this), static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                                }
                                static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
                            } else {
                                static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
                            }
                            sGame::getInstance()->fadeOut(15.0f, 0u);
                            setRno0(static_cast<u8>(6), static_cast<u8>(0));
                        } else {
                            MT_CTSTR msg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 135u);
                            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(msg, 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                            setRno0(static_cast<u8>(9), static_cast<u8>(0));
                        }
                    } else {
                        if (sItemManager::getInstance()->mPoint[1] >= t1->m_unPoint) {
                            rSoundAreaInfo* pSndInfo = static_cast<sSoundExt*>(sSound::getInstance())->getSoundAreaInfoToInn();
                            if (pSndInfo != nullptr) {
                                rSoundStreamRequest* pRequest = pSndInfo->mpCycleBgmSTQRes.mpPtr;
                                if (pRequest != nullptr) {
                                    static_cast<sSoundExt*>(sSound::getInstance())->requestStream(pRequest, 15u, reinterpret_cast<const uintptr>(this), static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                                }
                                static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
                            } else {
                                static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
                            }
                            sGame::getInstance()->fadeOut(15.0f, 0u);
                            setRno0(static_cast<u8>(6), static_cast<u8>(0));
                        } else {
                            MT_CTSTR msg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 135u);
                            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(msg, 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                            setRno0(static_cast<u8>(9), static_cast<u8>(0));
                        }
                    }
                }
            } else {
                MT_CTSTR msg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 135u);
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(msg, 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                setRno0(static_cast<u8>(9), static_cast<u8>(0));
            }
        } else {
            setRno0(static_cast<u8>(9), static_cast<u8>(0));
        }
    } else {
        setRno0(static_cast<u8>(9), static_cast<u8>(0));
    }
}

void cTalkStateInn::routineStay() {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp == nullptr) {
        talkEnd();
        return;
    }
    const u32 inn_id = sNpcManager::getInstance()->getFunctionParam(static_cast<u32>(pTalkCp->getNpcId()), 7u);
    u32 maxHp = 0;
    PawnHpVec pawnMaxHpList;
    pawnMaxHpList.setAutoDelete(true);
    if (sPlayerManager::getInstance()->getMyPlayer() != nullptr && sPlayerManager::getInstance()->getMyPlayer()->getContextPlayerInfo() != nullptr) {
        maxHp = static_cast<u32>(sPlayerManager::getInstance()->getMyPlayer()->getContextPlayerInfo()->getFinalMaxHP());
        u32 cur = 0;
        cContextInstHm* p_pawn = sContextManager::getInstance()->getMyPawnPartyContextSequential(cur, 0);
        while (p_pawn != nullptr) {
            cContextPlayerInfo* p_pl_info = cContextInterface::getContextPlayerInfo(p_pawn);
            if (p_pl_info != nullptr) {
                CDataPawnHp* pPawnHp = new (16u) CDataPawnHp(cContextInterface::getPawnId(p_pawn), static_cast<u32>(p_pl_info->getFinalMaxHP()));
                if (pPawnHp != nullptr) {
                    pawnMaxHpList.add(pPawnHp);
                }
            }
            p_pawn = sContextManager::getInstance()->getMyPawnPartyContextSequential(cur, 0);
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->stayInn(inn_id, maxHp, pawnMaxHpList)) {
        setRno0(R0_STAY_WAIT, 0);
    } else {
        setRno0(R0_END, 0);
    }
}

cTalkStateInn::cTalkStateInn() {
}

cTalkStateInn::~cTalkStateInn() {
}

void cTalkStateInn::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStateInn::getDTI() const {
    return cTalkStateInn::DTI;
}

template MtTypedArray<CDataPawnHp>::~MtTypedArray();

