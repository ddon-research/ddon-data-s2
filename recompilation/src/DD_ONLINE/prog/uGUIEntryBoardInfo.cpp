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

const MtDTI& uGUIEntryBoardInfo::getDTI() const {
    return uGUIEntryBoardInfo::DTI;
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

void uGUIEntryBoardInfo::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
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

__attribute__((weak)) void uGUIEntryBoardInfo::updateMember() {
    DDON_STUB("uGUIEntryBoardInfo::updateMember")
    /* stub */
}

__attribute__((weak)) void uGUIEntryBoardInfo::updatePartyMember() {
    DDON_STUB("uGUIEntryBoardInfo::updatePartyMember")
    /* stub */
}

void uGUIEntryBoardInfo::updatePtr() {
}

__attribute__((weak)) void uGUIEntryBoardInfo::updateInit() {
    DDON_STUB("uGUIEntryBoardInfo::updateInit")
    /* stub */
}

__attribute__((weak)) void uGUIEntryBoardInfo::updateWait() {
    DDON_STUB("uGUIEntryBoardInfo::updateWait")
    /* stub */
}

__attribute__((weak)) void uGUIEntryBoardInfo::updateTime(bool time_update) {
    DDON_STUB("uGUIEntryBoardInfo::updateTime")
    /* stub */
}

void uGUIEntryBoardInfo::updateItemRank() {
    // Approximate from the ELF
    nNet::stEntryBoardItemInfo* pBoard = sMenu::getInstance()->mMenuEntryBoardItem.getBoardInfo();
    if (pBoard == nullptr) {
        return;
    }
    u16 t0 = pBoard->itemRankMin;
    mDataObj.msg_info_m_ir->setVisible(t0 != 0);
    mDataObj.msg_info_m_ir01->setVisible(t0 != 0);
    mDataObj.msg_info_m_txt02->setVisible(t0 != 0);
    mDataObj.msg_info_m_txt03->setVisible(t0 != 0);
    if (t0 == 0) {
        return;
    }
    cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
    if (pContext != nullptr) {
        u32 t1 = cContextInterface::getContextEquipConst(pContext).getItemRankAverage();
        cGUIObjMessage* t2 = mDataObj.msg_info_m_txt02;
        MT_CTSTR t3 = getGMDMsgValNum(58u, 0u, static_cast<s32>(t1), -1, -1);
        MtColor* t4 = &MtColor::Red;
        setObjectMessage(static_cast<cGUIObject*>(t2), t3, 0u, false);
        setMessageColor(static_cast<cGUIObject*>(t2), *((t1 < t0) ? t4 : (&MtColor::White)));
        cGUIObjMessage* t5 = mDataObj.msg_info_m_txt03;
        setObjectMessage(static_cast<cGUIObject*>(t5), getGMDMsgValNum(58u, 0u, t0, -1, -1), 0u, false);
        setMessageColor(static_cast<cGUIObject*>(t5), sGUIExt::FONT_COLOR_DEFAULT);
    } else {
        cGUIObjMessage* t2 = mDataObj.msg_info_m_txt02;
        MT_CTSTR t3 = getGMDMsgValNum(58u, 0u, 0, -1, -1);
        MtColor* t4 = &MtColor::Red;
        setObjectMessage(static_cast<cGUIObject*>(t2), t3, 0u, false);
        setMessageColor(static_cast<cGUIObject*>(t2), *((t0 <= 0) ? (&MtColor::White) : t4));
        cGUIObjMessage* t5 = mDataObj.msg_info_m_txt03;
        setObjectMessage(static_cast<cGUIObject*>(t5), getGMDMsgValNum(58u, 0u, t0, -1, -1), 0u, false);
        setMessageColor(static_cast<cGUIObject*>(t5), sGUIExt::FONT_COLOR_DEFAULT);
    }
}

__attribute__((weak)) void uGUIEntryBoardInfo::changeDispList(u8 index, uGUIEntryBoardInfo::DISP_STATE state) {
    DDON_STUB("uGUIEntryBoardInfo::changeDispList")
    /* stub */
}

void uGUIEntryBoardInfo::moveInput() {
    // Approximate from the ELF
    mReqChangeWindow = false;
    if (mReqCancel) {
        if (mProc == PR_SELECT) {
            setInputEvent(67u);
        }
        mReqCancel = false;
    }
    if (mIsExecuteCtrl) {
        if (mProc != PR_POPUP) {
            if (static_cast<unsigned int>(mProc) <= 1) {
                if (mpVCtrl != nullptr) {
                    if (mpButtonCtrl != nullptr) {
                        mpVCtrl->execute();
                        mpButtonCtrl->execute();
                    }
                }
            }
            return;
        } else {
            nMenu::MENU_RET t0 = sMenu::getInstance()->mMenuSubMenu.moveSubMenu();
            if (static_cast<unsigned int>(t0 - 2) <= 1) {
                setWindowActive(true);
                if (mProc == PR_SELECT) {
                    return;
                } else {
                    mProc = PR_SELECT;
                    if (mpVCtrl != nullptr) {
                        u32 v0_5 = mDataArray.size();
                        if (v0_5 != 0) {
                            s32 v0_1 = mpVCtrl->getCurrentPos();
                            MtObject* * v0_2 = mDataArray.getBuffer();
                            for (unsigned int i0_3 = 0;;) {
                                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_2[static_cast<int>(i0_3)]) + 1048) = static_cast<unsigned int>(v0_1 == static_cast<int>(i0_3));
                                if (v0_5 != (i0_3 + 1u)) {
                                    i0_3 += 1u;
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                }
            } else {
                if (t0 != nMenu::MENU_RET_SUCCESS) {
                    return;
                } else {
                    setWindowActive(true);
                    if (mProc == PR_SELECT) {
                        return;
                    } else {
                        mProc = PR_SELECT;
                        if (mpVCtrl != nullptr) {
                            u32 v2_5 = mDataArray.size();
                            if (v2_5 != 0) {
                                s32 v2_1 = mpVCtrl->getCurrentPos();
                                MtObject* * v2_2 = mDataArray.getBuffer();
                                for (unsigned int i2_3 = 0;;) {
                                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v2_2[static_cast<int>(i2_3)]) + 1048) = static_cast<unsigned int>(v2_1 == static_cast<int>(i2_3));
                                    if (v2_5 != (i2_3 + 1u)) {
                                        i2_3 += 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        return;
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIEntryBoardInfo::updateInit);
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

u32 uGUIEntryBoardInfo::evCtrlAdjustCursor(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUIEntryBoardInfo::evCtrlClickWindow(cControl::Message* msg) {
    if (mProc == PR_VIEW) {
        setInputEvent(69u);
    }
    return 0;
}

inline uGUIEntryBoardInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIEntryBoardInfo::MyDTI uGUIEntryBoardInfo::DTI("uGUIEntryBoardInfo", &::uGUIsMenuBase::DTI, 3424ul, 0u, 0u);

MtObject* uGUIEntryBoardInfo::MyDTI::newInstance() const {
    return new (16u) uGUIEntryBoardInfo;
}

const MtDTI& uGUIEntryBoardInfo::cData::getDTI() const {
    return uGUIEntryBoardInfo::cData::DTI;
}

inline uGUIEntryBoardInfo::cData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIEntryBoardInfo::cData::MyDTI uGUIEntryBoardInfo::cData::DTI("uGUIEntryBoardInfo::cData", &::MtObject::DTI, 1064ul, 0u, 0u);

MtObject* uGUIEntryBoardInfo::cData::MyDTI::newInstance() const {
    return new (16u) uGUIEntryBoardInfo::cData;
}

template MtTypedArray<uGUIEntryBoardInfo::cData>::~MtTypedArray();

