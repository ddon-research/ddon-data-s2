// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIWarehouseSelect.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cContextInstance.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIQuestReward.h"
#include "uGUIStorageEx.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIWarehouseSelect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIWarehouseSelect::MyDTI uGUIWarehouseSelect::DTI("uGUIWarehouseSelect", &::uGUIBase::DTI, 2848ul, 0u, 0u);

MtObject* uGUIWarehouseSelect::MyDTI::newInstance() const {
    return new (16u) uGUIWarehouseSelect;
}

uGUIWarehouseSelect::~uGUIWarehouseSelect() {
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIWarehouseSelect::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIWarehouseSelect::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_TOPSEL_GUI"), 129u, 1476264485l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIWarehouseSelect::kill() {
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
    if (mpMenu != nullptr) {
        mpMenu->mEndType = 0;
        mpMenu->end();
    }
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->kill();
        mpSystemMsg = nullptr;
    }
    this->uGUIBase::kill();
}

void uGUIWarehouseSelect::move() {
    this->uGUIBase::move();
}

void uGUIWarehouseSelect::updatePtr() {
    if (mpMenu != nullptr) {
        if (!mpMenu->isEnable()) {
            mpMenu = nullptr;
        }
    }
    if (mpSystemMsg == nullptr) {
        return;
    }
    if (mpSystemMsg->isEnable()) {
        return;
    }
    mpSystemMsg = nullptr;
}

void uGUIWarehouseSelect::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    
    static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::WAREHOUSE, sGUIExt::SHOPTITLE_TYPE::NODISP);
    
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11), true);
    setPlay(true);
    setPlayingFlow(getFlow(21), true);
    play(0.0f);
    
    mpInstNull = static_cast<cGUIInstNull*>(getInstance(5, false));
    setInstNull(mpInstNull, true);
    
    cGUIInstance* pInst;
    mClose.setup(this, getInstance(72, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&uGUIWarehouseSelect::evCtrlCancel));
    
    mGuide.setup(this, getInstance(80, false), 0.0f);
    mGuide.setVisible(false);
    
    pInst = getInstance(71, false);
    mMain.mpObjMsgTitle = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 3));
    mMain.mpObjMsgTitleSub = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 4));
    setObjectMessage(mMain.mpObjMsgTitle, getMsg(0), 0, false);
    setObjectMessage(mMain.mpObjMsgTitleSub, getMsg(1), 0, false);
    setMessageHorizontalInterval(mMain.mpObjMsgTitle, mMain.mpObjMsgTitleSub, 8.0f, true);
    
    const u32 button_id[SEL_NUM] = {48, 49, 50, 51};
    MT_CTSTR msg[SEL_NUM];
    msg[SEL_WAREHOUSE] = getMsg(2);
    msg[SEL_REWARD] = getMsg(3);
    msg[SEL_GM_REWARD] = getMsg(6);
    msg[SEL_EQUIP] = getMsg(4);
    for (u32 i = 0; i < SEL_NUM; i++) {
        stButton& button = mMain.mButton[i];
        button.mpInstAnim = static_cast<cGUIInstAnimation*>(getInstance(button_id[i], false));
        button.mpObjMsg = static_cast<cGUIObjMessage*>(getObjectFromId(button.mpInstAnim, 12));
        button.mpObjPolyMouseCollision = static_cast<cGUIObjPolygon*>(getObjectFromId(button.mpInstAnim, 18));
        button.mpObjNullPointer = static_cast<cGUIObjNull*>(getObjectFromId(button.mpInstAnim, 14));
        setObjectMessage(button.mpObjMsg, msg[i], 0, false);
    }
    
    mpDecideCtrl = createControl<cControl>(1, nullptr, 1);
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->setMessageEvent(&uGUIWarehouseSelect::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
        mpDecideCtrl->setFocus(true);
        mpDecideCtrl->setUsePresetSE(true);
    }
    mpCancelCtrl = createControl<cControl>(1, nullptr, 1);
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->setMessageEvent(&uGUIWarehouseSelect::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
        mpCancelCtrl->setFocus(true);
        mpCancelCtrl->setUsePresetSE(true);
    }
    mpListCtrl = createControl<cVerticalList>(SEL_NUM, nullptr, SEL_NUM);
    if (mpListCtrl != nullptr) {
        mpListCtrl->setMessageEvent(&uGUIWarehouseSelect::evCtrlAdjustCursor, nGUIExt::TRG_UP, nullptr);
        mpListCtrl->setMessageEvent(&uGUIWarehouseSelect::evCtrlAdjustCursor, nGUIExt::TRG_DOWN, nullptr);
        mpListCtrl->setMessageEvent(&uGUIWarehouseSelect::evCtrlMouseClick, nGUIExt::MOUSE_LCLICK, nullptr);
        for (u32 i = 0; i < SEL_NUM; i++) {
            mpListCtrl->addMouseTouchListLight(mMain.mButton[i].mpInstAnim, mMain.mButton[i].mpObjPolyMouseCollision, i, -1);
        }
        mpListCtrl->setTrgLoop(true);
        mpListCtrl->setFocus(true);
        mpListCtrl->setUsePresetSE(true);
    }
    
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 9u);
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyPawnList();
    setFlowId(FLOW_LIST);
    setNextFunc(&uGUIWarehouseSelect::updateMove);
}

u32 uGUIWarehouseSelect::evCtrlCancel(cControl::Message* msg) {
    if (mFlowId == 1) {
        if (msg != nullptr) {
            msg->changeSE = 10;
        }
    }
    setInputEvent(67u);
    return 1;
}

u32 uGUIWarehouseSelect::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(66u);
    return 1;
}

u32 uGUIWarehouseSelect::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 1;
    }
    setInputEvent(68u);
    return 1;
}

u32 uGUIWarehouseSelect::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(66u);
    return 1;
}

void uGUIWarehouseSelect::setFlowId(u32 flow_id) {
    mFlowId = flow_id;
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->setFocus(false);
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->setFocus(false);
    }
    if (mpListCtrl != nullptr) {
        mpListCtrl->setFocus(false);
    }
    mPointerPos = MtVector2::Zero;
    switch (mFlowId) {
        case FLOW_LIST:
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->setFocus(true);
            }
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->setFocus(true);
            }
            if (mpListCtrl != nullptr) {
                mpListCtrl->setFocus(true);
            }
            adjustCursor();
            break;
        case FLOW_CHARA_SELECT_WAIT:
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->setFocus(true);
            }
            break;
        case FLOW_CHARA_SELECT:
            setupCharaSelect();
            break;
        case FLOW_MENU:
            setupMenu();
            break;
        case FLOW_END:
            setDraw(false);
            setNextFunc(&uGUIWarehouseSelect::updateExit);
            break;
    }
    setupWindowActive();
}

void uGUIWarehouseSelect::updateMove() {
    switch (mFlowId) {
        case FLOW_CHARA_SELECT_WAIT:
            updateCharaSelectWait();
            break;
        case FLOW_CHARA_SELECT:
            updateCharaSelect();
            break;
        case FLOW_MENU:
            updateMenu();
            break;
    }
    if (mFlowId == FLOW_LIST) {
        mClose.update();
        adjustCursor();
        setPointerPosReq(mPointerPos + MtVector2(mPos));
    }
}

void uGUIWarehouseSelect::updateExit() {
    end();
}

void uGUIWarehouseSelect::updateCharaSelect() {
    if (mpSystemMsg != nullptr) {
        if (mpSystemMsg->mResult == RESULT_EXIT) {
            mPawnId = 0;
            const s32 select = mpSystemMsg->getChoicePos(-1);
            if (select != 0) {
                if (select > 0) {
                    if (static_cast<unsigned int>(select - 1) < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength) {
                        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mpArray[static_cast<unsigned int>(select - 1)] != nullptr) {
                            mPawnId = static_cast<u32>(static_cast<cPawnListParam*>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mpArray[static_cast<unsigned int>(select - 1)])->m_nPawnId);
                            setFlowId(4u);
                        } else {
                            setFlowId(1u);
                        }
                    } else {
                        setFlowId(1u);
                    }
                } else {
                    setFlowId(1u);
                }
            } else {
                setFlowId(4u);
            }
            if (mpSystemMsg != nullptr) {
                mpSystemMsg->mEndType = 0;
                mpSystemMsg->end();
            }
            mpSystemMsg = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        }
    } else {
        mPawnId = 0;
        setFlowId(1u);
        if (mpSystemMsg != nullptr) {
            mpSystemMsg->mEndType = 0;
            mpSystemMsg->end();
        }
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
    }
}

void uGUIWarehouseSelect::updateMenu() {
    if (mpListCtrl != nullptr) {
        const u32 select = mpListCtrl->getCurrentPos();
        if (select != 3) {
            if (select <= 2u) {
                if (mpMenu != nullptr) {
                    if (mpMenu->mResult == RESULT_EXIT) {
                        mpMenu->mEndType = 0;
                        mpMenu = nullptr;
                        setFlowId(1u);
                        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
                        if ((t0 & 18439u) == 18434) {
                            if (((t0 | 2048u) & 18439u) != 18434) {
                                callbackChangeVisibleTrueToFalse();
                            }
                        }
                    }
                } else {
                    setFlowId(1u);
                    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
                    if ((t0 & 18439u) == 18434) {
                        if (((t0 | 2048u) & 18439u) != 18434) {
                            callbackChangeVisibleTrueToFalse();
                        }
                    }
                }
            }
        } else {
            if (sMenu::getInstance()->mMenuDispStatus.moveDispStatus() == nMenu::MENU_RET_EXIT) {
                setFlowId(3u);
                unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
                if ((t0 & 18439u) == 18434) {
                    if (((t0 | 2048u) & 18439u) != 18434) {
                        callbackChangeVisibleTrueToFalse();
                    }
                }
            }
        }
    } else {
        if (mpMenu != nullptr) {
            if (mpMenu->mResult == RESULT_EXIT) {
                mpMenu->mEndType = 0;
                mpMenu = nullptr;
                setFlowId(1u);
                unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
                if ((t0 & 18439u) == 18434) {
                    if (((t0 | 2048u) & 18439u) != 18434) {
                        callbackChangeVisibleTrueToFalse();
                    }
                }
            }
        } else {
            setFlowId(1u);
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
            if ((t0 & 18439u) == 18434) {
                if (((t0 | 2048u) & 18439u) != 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
            }
        }
    }
}

void uGUIWarehouseSelect::setupCharaSelect() {
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->mEndType = 0;
        mpSystemMsg->end();
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        mpSystemMsg = cGUIUtility::createPawnSelectDialog(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 5u), mPawnId);
        sUnit* t0 = sUnit::getInstance();
        t0->addBottom(static_cast<MOVE_LINE>(t0->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
    } else {
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        mpSystemMsg = cGUIUtility::createPawnSelectDialog(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 5u), mPawnId);
        sUnit* t0 = sUnit::getInstance();
        t0->addBottom(static_cast<MOVE_LINE>(t0->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
    }
    mpSystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
}

void uGUIWarehouseSelect::setupMenu() {
    const u32 select = (mpListCtrl != nullptr) ? mpListCtrl->getCurrentPos() : SEL_WAREHOUSE;
    switch (select) {
    case SEL_WAREHOUSE: {
        uGUIItemBaggageEx::START_STORAGE_DATA storageData = {
            nItem::STORAGE_TYPE_STORAGE_ALL,
            nItem::STORAGE_TYPE_BAG_USE
        };
        mpMenu = new (16u) uGUIStorageEx(&storageData);
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpMenu, sUnitExt::GPT_UI_SUB);
        sQuestManagerExt::getInstance()->notifyOpenWarehouse();
        break;
    }
    case SEL_REWARD: {
        mpMenu = new (16u) uGUIQuestReward(uGUIQuestReward::MODE_NORMAL);
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpMenu, sUnitExt::GPT_UI_SUB);
        sQuestManagerExt::getInstance()->notifyOpneRewardBox();
        break;
    }
    case SEL_GM_REWARD: {
        mpMenu = new (16u) uGUIQuestReward(uGUIQuestReward::MODE_CYCLE_CONTENTS);
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpMenu, sUnitExt::GPT_UI_SUB);
        sQuestManagerExt::getInstance()->notifyOpneRewardBox();
        break;
    }
    case SEL_EQUIP: {
        const bool isPawn = (mPawnId != 0);
        const cContextInstHm* pContext = isPawn
            ? sContextManager::getInstance()->getMyPawnContext(mPawnId, 0)
            : sContextManager::getInstance()->getContextMyPlayer();
        if (pContext != nullptr) {
            sMenu::getInstance()->getMenuDispStatus()->initDispStatus(0, *pContext, getNextBasePointerPriority(), false);
        } else if (isPawn) {
            sMenu::getInstance()->getMenuDispStatus()->initDispStatus(0, 1, mPawnId, 0, getNextBasePointerPriority(), false);
        }
        break;
    }
    default:
        break;
    }
    setDraw(false);
}

void uGUIWarehouseSelect::moveInput() {
    if (mFlowId != 2) {
        if (mFlowId == 1) {
            mClose.execute();
            if (mpListCtrl != nullptr) {
                mpListCtrl->execute();
            }
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->execute();
            }
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->execute();
            }
        }
    } else {
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->execute();
        }
    }
}

void uGUIWarehouseSelect::moveEvent() {
    switch (getInputEvent()) {
    case INPUTEVENT_DECIDE:
        eventAdjustCursor();
        eventDecide();
        break;
    case INPUTEVENT_CANCEL:
        eventCancel();
        break;
    case INPUTEVENT_ADJUST_CURSOR:
        eventAdjustCursor();
        break;
    }
}

void uGUIWarehouseSelect::setBtnFocus(u32 index) {
    if (mMain.mButton[0].mIsEnable) {
        setSequenceId(mMain.mButton[0].mpInstAnim, static_cast<u32>((index == 0) ? 4 : 1), true);
    } else {
        setSequenceId(mMain.mButton[0].mpInstAnim, (index == 0) ? 0xF4243u : 7u, true);
    }
    if (mMain.mButton[1].mIsEnable) {
        setSequenceId(mMain.mButton[1].mpInstAnim, static_cast<u32>((index == 1) ? 4 : 1), true);
    } else {
        setSequenceId(mMain.mButton[1].mpInstAnim, (index == 1) ? 0xF4243u : 7u, true);
    }
    if (mMain.mButton[2].mIsEnable) {
        setSequenceId(mMain.mButton[2].mpInstAnim, static_cast<u32>((index == 2) ? 4 : 1), true);
    } else {
        setSequenceId(mMain.mButton[2].mpInstAnim, (index == 2) ? 0xF4243u : 7u, true);
    }
    if (mMain.mButton[3].mIsEnable) {
        setSequenceId(mMain.mButton[3].mpInstAnim, static_cast<u32>((index == 3) ? 4 : 1), true);
    } else {
        setSequenceId(mMain.mButton[3].mpInstAnim, (index == 3) ? 0xF4243u : 7u, true);
    }
}

const MtDTI& uGUIWarehouseSelect::getDTI() const {
    return uGUIWarehouseSelect::DTI;
}

