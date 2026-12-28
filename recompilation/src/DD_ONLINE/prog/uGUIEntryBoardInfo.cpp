// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIEntryBoardInfo.h"
#include "Protocol/PacketData/EntryBoard.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cControl.h"
#include "cEquipData.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cMenuEntryBoard.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "../../XFramework/cResource.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNet.h"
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
#include "../../XFramework/uCoord.h"
#include "uGUIBase.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace {
static const u32 SEQ_LIST[2][3] = {
    {1, 4, 5},
    {1000002, 1000005, 1000006},
};
}

inline uGUIEntryBoardInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIEntryBoardInfo::MyDTI uGUIEntryBoardInfo::DTI("uGUIEntryBoardInfo", &::uGUIsMenuBase::DTI, 3424ul, 0u, 0u);

inline uGUIEntryBoardInfo::cData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIEntryBoardInfo::cData::MyDTI uGUIEntryBoardInfo::cData::DTI("uGUIEntryBoardInfo::cData", &::MtObject::DTI, 1064ul, 0u, 0u);

MtObject* uGUIEntryBoardInfo::MyDTI::newInstance() const {
    return new (16u) uGUIEntryBoardInfo;
}

MtObject* uGUIEntryBoardInfo::cData::MyDTI::newInstance() const {
    return new (16u) uGUIEntryBoardInfo::cData;
}

uGUIEntryBoardInfo::~uGUIEntryBoardInfo() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
}

bool uGUIEntryBoardInfo::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ENTRYBOARD_INFO_GUI"), 129u, 1463467966l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(rArchiveListArray::convTagId("uGUIEntryBoard"), "RES_ID_ENTRY_BOARD_GMD", 0u);
}

__attribute__((weak)) void uGUIEntryBoardInfo::setup() {
    DDON_STUB("uGUIEntryBoardInfo::setup")
    /* stub */
}

u32 uGUIEntryBoardInfo::evCtrlDecide(cControl::Message* msg) {
    if (mProc == PR_SELECT) {
        if (mpVCtrl != nullptr) {
            if (static_cast<cData*>(mDataArray.getBuffer()[mpVCtrl->mCurrentPos])->mCharacterId != static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
                if (static_cast<cData*>(mDataArray.getBuffer()[mpVCtrl->mCurrentPos])->mbValid) {
                    if (sQuestManagerExt::getInstance()->mNowCallEntryBoardContentsType == nNetSv::CONTENT_TYPE_END) {
                        if (!sQuestManagerExt::getInstance()->mEntrySolo) {
                            setInputEvent(66u);
                        }
                    } else {
                        setInputEvent(66u);
                    }
                }
            }
        } else {
            if (sQuestManagerExt::getInstance()->mNowCallEntryBoardContentsType == nNetSv::CONTENT_TYPE_END) {
                if (!sQuestManagerExt::getInstance()->mEntrySolo) {
                    setInputEvent(66u);
                }
            } else {
                setInputEvent(66u);
            }
        }
    }
    return 0;
}

u32 uGUIEntryBoardInfo::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIEntryBoardInfo::evCtrlClickWindow(cControl::Message* msg) {
    if (mProc == PR_VIEW) {
        setInputEvent(69u);
    }
    return 0;
}

u32 uGUIEntryBoardInfo::evCtrlAdjustCursor(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUIEntryBoardInfo::evCtrlClick(cControl::Message* msg) {
    if (mProc == PR_SELECT) {
        if (mpVCtrl != nullptr) {
            if (static_cast<cData*>(mDataArray.getBuffer()[mpVCtrl->mCurrentPos])->mCharacterId != static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
                if (static_cast<cData*>(mDataArray.getBuffer()[mpVCtrl->mCurrentPos])->mbValid) {
                    if (sQuestManagerExt::getInstance()->mNowCallEntryBoardContentsType == nNetSv::CONTENT_TYPE_END) {
                        if (!sQuestManagerExt::getInstance()->mEntrySolo) {
                            setInputEvent(66u);
                        }
                    } else {
                        setInputEvent(66u);
                    }
                }
            }
        } else {
            if (sQuestManagerExt::getInstance()->mNowCallEntryBoardContentsType == nNetSv::CONTENT_TYPE_END) {
                if (!sQuestManagerExt::getInstance()->mEntrySolo) {
                    setInputEvent(66u);
                }
            } else {
                setInputEvent(66u);
            }
        }
        if (mInputEventId == 0) {
            setInputEvent(68u);
            if (msg != nullptr) {
                msg->changeSE = 2;
            }
        }
    } else {
        if (mProc == PR_VIEW) {
            setInputEvent(69u);
        }
    }
    return 0;
}

bool uGUIEntryBoardInfo::setProc(uGUIEntryBoardInfo::PR proc, bool force) {
    if (mProc == proc && !force) {
        return false;
    }
    mProc = proc;
    if (proc == PR_SELECT) {
        evAdjustCursor();
    } else if (proc == PR_VIEW) {
        for (u32 i = 0; i < mDataArray.size(); i++) {
            mDataArray[i]->mCursorState = CURSOR_UNFOCUS;
        }
    }
    setNextFunc<uGUIEntryBoardInfo>(&uGUIEntryBoardInfo::updateInit);
    return true;
}

void uGUIEntryBoardInfo::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIEntryBoardInfo::updatePtr() {
}

__attribute__((weak)) void uGUIEntryBoardInfo::updateInit() {
    DDON_STUB("uGUIEntryBoardInfo::updateInit")
    /* stub */
}

void uGUIEntryBoardInfo::updateWait() {
    if (mpVCtrl != nullptr) {
        if (mProc == PR_SELECT) {
            MtVector2 pos(
                mDataArray[mpVCtrl->getCurrentPos()]->mInst.getScreenPos().x + mDataArray[mpVCtrl->getCurrentPos()]->mpNullPointer->mPosition.x,
                mDataArray[mpVCtrl->getCurrentPos()]->mInst.getScreenPos().y + mDataArray[mpVCtrl->getCurrentPos()]->mpNullPointer->mPosition.y
            );
            setPointerPosReq(pos);
        } else if (mProc == PR_POPUP) {
            if (isWindowActive()) {
                MtVector2 pos(
                    mDataArray[mpVCtrl->getCurrentPos()]->mInst.getScreenPos().x + mDataArray[mpVCtrl->getCurrentPos()]->mpNullPointer->mPosition.x,
                    mDataArray[mpVCtrl->getCurrentPos()]->mInst.getScreenPos().y + mDataArray[mpVCtrl->getCurrentPos()]->mpNullPointer->mPosition.y
                );
                setPointerPosReq(pos);
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true)) {
        updatePartyMember();
    } else {
        updateMember();
    }
}

__attribute__((weak)) void uGUIEntryBoardInfo::updatePartyMember() {
    DDON_STUB("uGUIEntryBoardInfo::updatePartyMember")
    /* stub */
}

__attribute__((weak)) void uGUIEntryBoardInfo::updateMember() {
    DDON_STUB("uGUIEntryBoardInfo::updateMember")
    /* stub */
}

void uGUIEntryBoardInfo::moveInput() {
    mReqChangeWindow = false;
    if (mReqCancel) {
        if (mProc == PR_SELECT) {
            setInputEvent(INPUTEVENT_CANCEL);
        }
        mReqCancel = false;
    }
    if (!mIsExecuteCtrl) {
        return;
    }
    switch (mProc) {
        case PR_VIEW:
        case PR_SELECT:
            if (mpVCtrl != nullptr && mpButtonCtrl != nullptr) {
                mpVCtrl->execute();
                mpButtonCtrl->execute();
            }
            break;
        case PR_POPUP:
            switch (sMenu::getInstance()->getMenuSubMenu()->moveSubMenu()) {
                case nMenu::MENU_RET_SUCCESS:
                    setWindowActive(true);
                    setProc(PR_SELECT, false);
                    break;
                case nMenu::MENU_RET_CANCEL:
                case nMenu::MENU_RET_EXIT:
                    setWindowActive(true);
                    setProc(PR_SELECT, false);
                    break;
                default:
                    break;
            }
            break;
        default:
            break;
    }
}

void uGUIEntryBoardInfo::changeDispList(u8 index, uGUIEntryBoardInfo::DISP_STATE state) {
    switch (state) {
    case DISP_PLAYER:
        mDataArray[index]->mInst.setVisible(true);
        mDataArray[index]->mpMsgNum->setVisible(true);
        mDataArray[index]->mpMsgLv->setVisible(true);
        mDataArray[index]->mpMsgName->setVisible(true);
        mDataArray[index]->mpMsgJob->setVisible(false);
        break;
    case DISP_UNLIMITED_RECRUIT:
    case DISP_LIMITED_RECRUIT:
        mDataArray[index]->mInst.setVisible(true);
        mDataArray[index]->mpMsgNum->setVisible(false);
        mDataArray[index]->mpMsgLv->setVisible(false);
        mDataArray[index]->mpMsgName->setVisible(false);
        mDataArray[index]->mpMsgJob->setVisible(state == DISP_UNLIMITED_RECRUIT);
        break;
    default:
        break;
    }
}

void uGUIEntryBoardInfo::updateTime(bool time_update) {
    mDataObj.msg_info_m_time->setVisible(time_update);
    mDataObj.msg_info_m_txt01->setVisible(time_update);
    mDataObj.msg_info_m_time_icon->setVisible(time_update);
    
    if (time_update) {
        MtStringEx<128> tmp;
        f32 minute = 0.0f;
        f32 second = 0.0f;
        f32 time = static_cast<sNetworkExt*>(sNetwork::getInstance())->getEntryBoardAliveTimer();
        if (time != 0.0f) {
            minute = time / 1800.0f;
            time -= static_cast<s32>(minute) * 1800.0f;
            if (time != 0.0f) {
                second = time / 30.0f;
            }
        }
        tmp.format("%02d:%02d", static_cast<s32>(minute), static_cast<s32>(second));
        setObjectMessage(mDataObj.msg_info_m_time, tmp.ptr(), 0u, false);
    }
}

void uGUIEntryBoardInfo::updateItemRank() {
    nNet::stEntryBoardItemInfo* pBoard = sMenu::getInstance()->mMenuEntryBoardItem.getBoardInfo();
    if (pBoard == nullptr) {
        return;
    }
    u32 itemRankMin = pBoard->itemRankMin;
    bool enableItemRank = itemRankMin != 0;
    mDataObj.msg_info_m_ir->setVisible(enableItemRank);
    mDataObj.msg_info_m_ir01->setVisible(enableItemRank);
    mDataObj.msg_info_m_txt02->setVisible(enableItemRank);
    mDataObj.msg_info_m_txt03->setVisible(enableItemRank);
    if (enableItemRank) {
        cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
        u32 myItemRank = 0;
        if (pContext != nullptr) {
            myItemRank = cContextInterface::getContextEquipConst(pContext).getItemRankAverage();
        }
        setObjectMessageColor(mDataObj.msg_info_m_txt02, getGMDMsgValNum(58, 0, myItemRank, -1, -1), myItemRank < itemRankMin ? MtColor::Red : MtColor::White, 0, false);
        setObjectMessageColor(mDataObj.msg_info_m_txt03, getGMDMsgValNum(58, 0, itemRankMin, -1, -1), sGUIExt::FONT_COLOR_DEFAULT, 0, false);
    }
}

void uGUIEntryBoardInfo::moveEvent() {
    switch (getInputEvent()) {
    case INPUTEVENT_DECIDE:
        evAdjustCursor();
        evDecide();
        break;
    case INPUTEVENT_CANCEL:
        evCancel();
        break;
    case INPUTEVENT_ADJUST_CURSOR:
        evAdjustCursor();
        break;
    case INPUTEVENT_CHANGE_WINDOW:
        evChangeWindow();
        break;
    }
}

const MtDTI& uGUIEntryBoardInfo::getDTI() const {
    return uGUIEntryBoardInfo::DTI;
}

const MtDTI& uGUIEntryBoardInfo::cData::getDTI() const {
    return uGUIEntryBoardInfo::cData::DTI;
}

template MtTypedArray<uGUIEntryBoardInfo::cData>::~MtTypedArray();

