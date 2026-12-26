// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateCreateMyPawn.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cNetGameServer.h"
#include "cTalkMsgData.h"
#include "cTalkState.h"
#include "cpTalk.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sTalkManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cTalkStateCreateMyPawn::getDTI() const {
    return cTalkStateCreateMyPawn::DTI;
}

void* cTalkStateCreateMyPawn::operator new(size_t sz, u32 align) {
    return cTalkStateCreateMyPawn::getAllocator()->memAlloc(sz, align, cTalkStateCreateMyPawn::DTI.getID());
}

nTalk::TALK_STATE cTalkStateCreateMyPawn::getState() const {
    return nTalk::TALK_STATE_CREATE_MY_PAWN;
}

void cTalkStateCreateMyPawn::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateCreateMyPawn::finalize() {
    this->cTalkState::finalize();
}

__attribute__((weak)) void cTalkStateCreateMyPawn::update() {
    DDON_STUB("cTalkStateCreateMyPawn::update")
    /* stub */
}

void cTalkStateCreateMyPawn::routineCheck() {
    // Approximate from the ELF
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[61] != sNetworkExt::NET_STAT_REQ) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[61] == sNetworkExt::NET_STAT_SUCCESS) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength < static_cast<unsigned int>(static_cast<sNetworkExt*>(sNetwork::getInstance())->mMyPawnMaxNum)) {
                sItemManager::cItemBag* pItemBag = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_PL);
                if (pItemBag != nullptr) {
                    u32 t0 = pItemBag->getItemTotalNum(sGame::getInstance()->getPawnCreateItemID());
                    sItemManager::cItemBag* t1 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_EX_STORAGE);
                    if (t1 != nullptr) {
                        u32 t2 = t1->getItemTotalNum(sGame::getInstance()->getPawnCreateItemID());
                        sItemManager::cItemBag* t3 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_STORAGE);
                        if (t3 != nullptr) {
                            u32 t4 = t3->getItemTotalNum(sGame::getInstance()->getPawnCreateItemID());
                            if (((t0 + t2) + t4) < sGame::getInstance()->mPawnCreateItemNum) {
                                sTalkManager::getInstance()->requestMessageFromGroupSerial(14306u);
                                setRno0(static_cast<u8>(5), static_cast<u8>(1));
                            } else {
                                setRno0(static_cast<u8>(2), static_cast<u8>(0));
                            }
                        } else {
                            if ((t0 + t2) < sGame::getInstance()->mPawnCreateItemNum) {
                                sTalkManager::getInstance()->requestMessageFromGroupSerial(14306u);
                                setRno0(static_cast<u8>(5), static_cast<u8>(1));
                            } else {
                                setRno0(static_cast<u8>(2), static_cast<u8>(0));
                            }
                        }
                    } else {
                        sItemManager::cItemBag* t3 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_STORAGE);
                        if (t3 != nullptr) {
                            u32 t4 = t3->getItemTotalNum(sGame::getInstance()->getPawnCreateItemID());
                            if ((t0 + t4) < sGame::getInstance()->mPawnCreateItemNum) {
                                sTalkManager::getInstance()->requestMessageFromGroupSerial(14306u);
                                setRno0(static_cast<u8>(5), static_cast<u8>(1));
                            } else {
                                setRno0(static_cast<u8>(2), static_cast<u8>(0));
                            }
                        } else {
                            if (t0 < sGame::getInstance()->mPawnCreateItemNum) {
                                sTalkManager::getInstance()->requestMessageFromGroupSerial(14306u);
                                setRno0(static_cast<u8>(5), static_cast<u8>(1));
                            } else {
                                setRno0(static_cast<u8>(2), static_cast<u8>(0));
                            }
                        }
                    }
                } else {
                    sItemManager::cItemBag* t1 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_EX_STORAGE);
                    if (t1 != nullptr) {
                        u32 t2 = t1->getItemTotalNum(sGame::getInstance()->getPawnCreateItemID());
                        sItemManager::cItemBag* t3 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_STORAGE);
                        if (t3 != nullptr) {
                            u32 t4 = t3->getItemTotalNum(sGame::getInstance()->getPawnCreateItemID());
                            if ((t2 + t4) < sGame::getInstance()->mPawnCreateItemNum) {
                                sTalkManager::getInstance()->requestMessageFromGroupSerial(14306u);
                                setRno0(static_cast<u8>(5), static_cast<u8>(1));
                            } else {
                                setRno0(static_cast<u8>(2), static_cast<u8>(0));
                            }
                        } else {
                            if (t2 < sGame::getInstance()->mPawnCreateItemNum) {
                                sTalkManager::getInstance()->requestMessageFromGroupSerial(14306u);
                                setRno0(static_cast<u8>(5), static_cast<u8>(1));
                            } else {
                                setRno0(static_cast<u8>(2), static_cast<u8>(0));
                            }
                        }
                    } else {
                        sItemManager::cItemBag* t3 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_STORAGE);
                        if (t3 != nullptr) {
                            u32 t4 = t3->getItemTotalNum(sGame::getInstance()->getPawnCreateItemID());
                            if (t4 < sGame::getInstance()->mPawnCreateItemNum) {
                                sTalkManager::getInstance()->requestMessageFromGroupSerial(14306u);
                                setRno0(static_cast<u8>(5), static_cast<u8>(1));
                            } else {
                                setRno0(static_cast<u8>(2), static_cast<u8>(0));
                            }
                        } else {
                            if (sGame::getInstance()->mPawnCreateItemNum > 0u) {
                                sTalkManager::getInstance()->requestMessageFromGroupSerial(14306u);
                                setRno0(static_cast<u8>(5), static_cast<u8>(1));
                            } else {
                                setRno0(static_cast<u8>(2), static_cast<u8>(0));
                            }
                        }
                    }
                }
            } else {
                setRno0(static_cast<u8>(5), static_cast<u8>(0));
            }
        } else {
            setRno0(static_cast<u8>(6), static_cast<u8>(0));
        }
    }
}

void cTalkStateCreateMyPawn::routineMessage() {
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp != nullptr) {
        sTalkManager::getInstance()->clearSelectData();
        cTalkMsgData& MsgData = pTalkCp->getTalkMsgData();
        MsgData.setDispGrpSerialNo(14304u);
        static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
        sGUI* t0 = sGUI::getInstance();
        MtString::STRING* t1 = pTalkCp->mName.value;
        static_cast<sGUIExt*>(t0)->setNpcWindowInfo(pTalkCp->mName.ptr(), sTalkManager::getInstance()->getNpcSex(), 0u, false);
        sTalkManager::getInstance()->setNpcWindowText(MsgData);
        static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowMAWText(0u, static_cast<s32>(sGame::getInstance()->getPawnCreateItemID()), -1);
        static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowMAWText(1u, static_cast<s32>(sGame::getInstance()->getPawnCreateItemNum()), -1);
        u32 uFinalPageIdx = static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowFinalPageIdx();
        sGUI* t2 = sGUI::getInstance();
        static_cast<sGUIExt*>(t2)->addNpcWindowChoiceInfo(static_cast<sGUIExt*>(t2)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t2)->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
        sTalkManager::getInstance()->addSelectData(4u, 0u, 0u);
        sGUI* t3 = sGUI::getInstance();
        static_cast<sGUIExt*>(t3)->addNpcWindowChoiceInfo(static_cast<sGUIExt*>(t3)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t3)->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
        sTalkManager::getInstance()->addSelectData(4u, 1u, 0u);
        setRno0(static_cast<u8>(3), static_cast<u8>(0));
    } else {
        talkEnd();
    }
}

void cTalkStateCreateMyPawn::routineSelect() {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
        return;
    }
    u32 selectPos = static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowChoiceSelectedPos(-1);
    const nTalk::cSelectData* pData = sTalkManager::getInstance()->getSelectData(static_cast<s32>(selectPos));
    if (pData != nullptr) {
        if (pData->getParam0() != 0) {
            talkEnd();
        } else {
            setRno0(static_cast<u8>(4), static_cast<u8>(0));
        }
    } else {
        talkEnd();
    }
}

void cTalkStateCreateMyPawn::routineError() {
    static u32 err_serial[2] = {
        14305,
        14306,
    };
    cpTalk* pTalkCp = sTalkManager::getInstance()->getTalkComponent();
    if (pTalkCp != nullptr) {
        u8 t0 = getRno1();
        if (t0 != 2) {
            if (t0 <= 1) {
                sTalkManager* t1 = sTalkManager::getInstance();
                t1->requestMessageFromGroupSerial(err_serial[getRno1()]);
                static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowMAWText(0u, static_cast<s32>(sGame::getInstance()->getPawnCreateItemID()), 0);
                static_cast<sGUIExt*>(sGUI::getInstance())->setNpcWindowMAWText(0u, static_cast<s32>(sGame::getInstance()->getPawnCreateItemNum()), 1);
                setRno1(static_cast<u8>(2));
            }
        } else {
            if (static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
                talkEnd();
            }
        }
    } else {
        talkEnd();
    }
}

cTalkStateCreateMyPawn::cTalkStateCreateMyPawn() {
}

cTalkStateCreateMyPawn::~cTalkStateCreateMyPawn() {
}

void cTalkStateCreateMyPawn::createProperty(MtPropertyList& s) {
}

inline cTalkStateCreateMyPawn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateCreateMyPawn::MyDTI cTalkStateCreateMyPawn::DTI("cTalkStateCreateMyPawn", &::cTalkState::DTI, 16ul, 0u, 0u);

MtObject* cTalkStateCreateMyPawn::MyDTI::newInstance() const {
    return new (16u) cTalkStateCreateMyPawn;
}

