// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStateClanBaseManage.h"
#include "Protocol/PacketData/Common.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "Protocol/UserSession/S2C.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "cTalkMsgData.h"
#include "cTalkState.h"
#include "../../XFramework/cUnit.h"
#include "cpTalk.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUIMessage.h"
#include "sArchiveManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sNpcManager.h"
#include "sTalkManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uControl.h"
#include "uDDOModel.h"
#include "uGUIBase.h"
#include "uGUIClanShop.h"
#include "uGUIPopTopSel.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkStateClanBaseManage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStateClanBaseManage::MyDTI cTalkStateClanBaseManage::DTI("cTalkStateClanBaseManage", &::cTalkState::DTI, 56ul, 0u, 0u);

MtObject* cTalkStateClanBaseManage::MyDTI::newInstance() const {
    return new (16u) cTalkStateClanBaseManage;
}

void* cTalkStateClanBaseManage::operator new(size_t sz, u32 align) {
    return cTalkStateClanBaseManage::getAllocator()->memAlloc(sz, align, cTalkStateClanBaseManage::DTI.getID());
}

nTalk::TALK_STATE cTalkStateClanBaseManage::getState() const {
    return nTalk::TALK_STATE_BASE;
}

void cTalkStateClanBaseManage::initialize() {
    this->cTalkState::initialize();
}

void cTalkStateClanBaseManage::finalize() {
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpGUIClanShop != nullptr) {
        mpGUIClanShop->kill();
        mpGUIClanShop = nullptr;
    }
    sTalkManager::getInstance()->deleteGUISingleton();
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
        cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
        if (mTicket != t0) {
            sArchiveManager::getInstance()->returnTicket(mTicket);
            mTicket = t0;
        }
        static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearPawnExpeditionMySallyInfoPacket();
        this->cTalkState::finalize();
    } else {
        cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
        if (mTicket != t0) {
            sArchiveManager::getInstance()->returnTicket(mTicket);
            mTicket = t0;
        }
        static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearPawnExpeditionMySallyInfoPacket();
        this->cTalkState::finalize();
    }
}

void cTalkStateClanBaseManage::update() {
    this->cTalkState::update();
    if (static_cast<unsigned int>(getRno0() - 3) <= 3) {
        if (!sTalkManager::getInstance()->isMoveGUISingleton()) {
            setRno0(static_cast<u8>(7), static_cast<u8>(0));
        }
    }
    switch (getRno0()) {
        case 0:
        {
            routineCreate();
            break;
        }
        case 1:
        {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::CLAN_BASE, sGUIExt::SHOPTITLE_TYPE::CLAN_POINT);
                setRno0(static_cast<u8>(2), static_cast<u8>(0));
            }
            break;
        }
        case 2:
        {
            routineTopMenu();
            break;
        }
        case 3:
        {
            routineBaseShop();
            break;
        }
        case 4:
        {
            routinePawnExpeditionShop();
            break;
        }
        case 5:
        {
            routineChangeManager();
            break;
        }
        case 6:
        {
            routinePawnExpeditionState();
            break;
        }
        case 7:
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

__attribute__((weak)) void cTalkStateClanBaseManage::routineCreate() {
    DDON_STUB("cTalkStateClanBaseManage::routineCreate")
    /* stub */
}

void cTalkStateClanBaseManage::routineTopMenu() {
    u8 t0 = getRno1();
    if (t0 == 1) {
        if (mpGUIPopTopSel != nullptr) {
            if (mpGUIPopTopSel->mSelectResult == 2) {
                sTalkManager::getInstance()->deleteGUISingleton();
                mpGUIPopTopSel = nullptr;
                setRno0(static_cast<u8>(7), static_cast<u8>(0));
            } else {
                if (mpGUIPopTopSel->mSelectResult == 1) {
                    mpGUIPopTopSel->hide();
                    if (mpGUIPopTopSel->mpListCtrl != nullptr) {
                        switch (mpGUIPopTopSel->mpListCtrl->mCurrentPos) {
                            case 0:
                            {
                                setRno0(static_cast<u8>(3), static_cast<u8>(0));
                                break;
                            }
                            case 1:
                            {
                                setRno0(static_cast<u8>(4), static_cast<u8>(0));
                                break;
                            }
                            case 2:
                            {
                                setRno0(static_cast<u8>(5), static_cast<u8>(0));
                                break;
                            }
                            case 3:
                            {
                                setRno0(static_cast<u8>(6), static_cast<u8>(0));
                                break;
                            }
                            default:
                            {
                                break;
                            }
                        }
                    } else {
                        setRno0(static_cast<u8>(3), static_cast<u8>(0));
                    }
                }
            }
        } else {
            setRno0(static_cast<u8>(7), static_cast<u8>(0));
        }
    } else {
        if (t0 == 0) {
            if (sArchiveManager::getInstance()->isTicketLoadFinish(mTicket)) {
                uGUIPopTopSel* t1 = mpGUIPopTopSel;
                if (t1 != nullptr) {
                    t1->hide();
                    t1->begin();
                    setRno1(static_cast<u8>(1));
                } else {
                    uGUIBase* t2 = sTalkManager::getInstance()->createGUISingleton(static_cast<const MtDTI*>(&uGUIPopTopSel::DTI));
                    if ((mpGUIPopTopSel = static_cast<uGUIPopTopSel*>(t2)) != nullptr) {
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t2) + 2708) = 6;
                        static_cast<uGUIPopTopSel*>(t2)->begin();
                    }
                    setRno1(static_cast<u8>(1));
                }
            }
        }
    }
}

void cTalkStateClanBaseManage::routineBaseShop() {
    u8 t0 = getRno1();
    if (t0 == 1) {
        if (mpGUIClanShop != nullptr) {
            if (mpGUIClanShop->mResult == uGUIBase::RESULT_EXIT) {
                mpGUIClanShop->kill();
                mpGUIClanShop = nullptr;
                setRno0(static_cast<u8>(2), static_cast<u8>(0));
            }
        } else {
            setRno0(static_cast<u8>(2), static_cast<u8>(0));
        }
    } else {
        if (t0 == 0) {
            uGUIClanShop* t1 = new (16u) uGUIClanShop;
            mpGUIClanShop = t1;
            t1->mMode = 0;
            sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t1), sUnitExt::GPT_UI_SUB);
            setRno1(static_cast<u8>(1));
        }
    }
}

void cTalkStateClanBaseManage::routinePawnExpeditionShop() {
    u8 t0 = getRno1();
    if (t0 == 1) {
        if (mpGUIClanShop != nullptr) {
            if (mpGUIClanShop->mResult == uGUIBase::RESULT_EXIT) {
                mpGUIClanShop->kill();
                mpGUIClanShop = nullptr;
                setRno0(static_cast<u8>(2), static_cast<u8>(0));
            }
        } else {
            setRno0(static_cast<u8>(2), static_cast<u8>(0));
        }
    } else {
        if (t0 == 0) {
            uGUIClanShop* t1 = new (16u) uGUIClanShop;
            mpGUIClanShop = t1;
            t1->mMode = 1;
            sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t1), sUnitExt::GPT_UI_SUB);
            setRno1(static_cast<u8>(1));
        }
    }
}

void cTalkStateClanBaseManage::routineChangeManager() {
    u8 t0 = getRno1();
    if (t0 == 1) {
        if (mpGUIClanShop != nullptr) {
            if (mpGUIClanShop->mResult == uGUIBase::RESULT_EXIT) {
                bool t1 = mpGUIClanShop->isChangeConcierge();
                mpGUIClanShop->kill();
                mpGUIClanShop = nullptr;
                if (t1) {
                    sTalkManager::getInstance()->mIsChangeClanManager = true;
                    setRno0(static_cast<u8>(7), static_cast<u8>(0));
                } else {
                    setRno0(static_cast<u8>(2), static_cast<u8>(0));
                }
            }
        } else {
            setRno0(static_cast<u8>(2), static_cast<u8>(0));
        }
    } else {
        if (t0 == 0) {
            uGUIClanShop* t2 = new (16u) uGUIClanShop;
            mpGUIClanShop = t2;
            t2->mMode = 2;
            sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t2), sUnitExt::GPT_UI_SUB);
            setRno1(static_cast<u8>(1));
        }
    }
}

__attribute__((weak)) void cTalkStateClanBaseManage::routinePawnExpeditionState() {
    DDON_STUB("cTalkStateClanBaseManage::routinePawnExpeditionState")
    /* stub */
}

void cTalkStateClanBaseManage::updateUnitPtr() {
    this->cTalkState::updateUnitPtr();
    if (mpGUIPopTopSel != nullptr) {
        if (!mpGUIPopTopSel->cUnit::isEnable()) {
            mpGUIPopTopSel = nullptr;
        }
    }
    if (mpGUIClanShop != nullptr) {
        if (!mpGUIClanShop->isEnable()) {
            mpGUIClanShop = nullptr;
        }
    }
    if (mpGUISystemMsg == nullptr) {
        return;
    }
    if (mpGUISystemMsg->isEnable()) {
        return;
    }
    mpGUISystemMsg = nullptr;
}

cTalkStateClanBaseManage::cTalkStateClanBaseManage() {
    mTicket = sArchiveManager::INVALID_TICKET;
    mpGUISystemMsg = nullptr;
    mpGUIClanShop = nullptr;
    mpGUIPopTopSel = nullptr;
    mpGMDRes = nullptr;
}

cTalkStateClanBaseManage::~cTalkStateClanBaseManage() {
}

void cTalkStateClanBaseManage::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStateClanBaseManage::getDTI() const {
    return cTalkStateClanBaseManage::DTI;
}

