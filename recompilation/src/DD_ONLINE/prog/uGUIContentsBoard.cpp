// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIContentsBoard.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "Protocol/PacketData/Quest.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cControl.h"
#include "cEndContentsManager.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIQuestBoardBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIContentsBoard::getDTI() const {
    return uGUIContentsBoard::DTI;
}

void* uGUIContentsBoard::operator new(size_t sz, u32 align) {
    return uGUIContentsBoard::getAllocator()->memAlloc(sz, align, uGUIContentsBoard::DTI.getID());
}

uGUIContentsBoard::uGUIContentsBoard() : uGUIQuestBoardBase(1u), mpGMDRes(nullptr), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpChkoutCtrl(nullptr), mMissionInfoPos(MtVector3::Zero), mFlowId(FLOW_NONE), mFlowIdNext(FLOW_NONE), mbCallNews(false), mIsDecide(false), mIsDecideMouse(false), mIsCancel(false), mIsExecuteCtrl(true), mIsSetupMissionInfo(false), mIsFromNewspPaper(false) {
    memset(&mTblGuide[0], 0, sizeof(mTblGuide));
    setCheckExitGUIFunc(&uGUIContentsBoard::isExitContentBoard);
}

uGUIContentsBoard::~uGUIContentsBoard() {
    if (mpGMDRes == nullptr) {
        return;
    }
    mpGMDRes->release();
    mpGMDRes = nullptr;
}

void uGUIContentsBoard::createProperty(MtPropertyList& s) {
    this->uGUIQuestBoardBase::createProperty(s);
}

bool uGUIContentsBoard::loadResource() {
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(rArchiveListArray::convTagId("uGUIEntryBoard"), rArchiveListArray::convSearchId("RES_ID_ENTRY_BOARD_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return this->uGUIQuestBoardBase::loadResource();
}

__attribute__((weak)) void uGUIContentsBoard::setup() {
    DDON_STUB("uGUIContentsBoard::setup")
    /* stub */
}

void uGUIContentsBoard::move() {
    this->uGUIBase::move();
}

void uGUIContentsBoard::kill() {
    this->uGUIQuestBoardBase::kill();
}

void uGUIContentsBoard::updatePtr() {
}

void uGUIContentsBoard::cancelMissionInfo() {
    mFlowIdNext = 2;
}

void uGUIContentsBoard::outsideDecide() {
    mList.mListCtrl.mIsDecide = true;
    mList.mListCtrl.setListFocus(false);
}

void uGUIContentsBoard::setFlowId(u32 flow_id) {
    mFlowId = flow_id;
    
    if (mpDecideCtrl) {
        reinterpret_cast<void (*)(cControl*, bool)>(
            (*reinterpret_cast<void***>(mpDecideCtrl))[0x78 / sizeof(void*)])(mpDecideCtrl, false);
    }
    if (mpCancelCtrl) {
        reinterpret_cast<void (*)(cControl*, bool)>(
            (*reinterpret_cast<void***>(mpCancelCtrl))[0x78 / sizeof(void*)])(mpCancelCtrl, false);
    }
    if (mpChkoutCtrl) {
        reinterpret_cast<void (*)(cControl*, bool)>(
            (*reinterpret_cast<void***>(mpChkoutCtrl))[0x78 / sizeof(void*)])(mpChkoutCtrl, false);
    }
    
    switch (mFlowId) {
    case 4: {
        u32& t1 = reinterpret_cast<u32*>(this)[0x10 / sizeof(u32)];
        const u32 t2 = t1;
        const u32 t3 = t2 & 0x4807u;
        t1 = t2 & 0xfffff7ffu;
    
        if (t3 == 0x4802u) {
            reinterpret_cast<void (*)(uGUIContentsBoard*)>(
                (*reinterpret_cast<void***>(this))[0x98 / sizeof(void*)])(this);
        }
    
        reinterpret_cast<volatile decltype(sizeof(void*))* >(&mpCurrentFunc)[1] = 0;
        reinterpret_cast<volatile decltype(sizeof(void*))* >(&mpCurrentFunc)[0] = 0x2e1;
        break;
    }
    
    case 3:
        mList.mListCtrl.mIsDecide = true;
        return mList.mListCtrl.setListFocus(false);
    
    case 2:
        mList.mListCtrl.mIsDecide = false;
        mList.mListCtrl.setListFocus(false);
        if (mpCancelCtrl) {
            reinterpret_cast<void (*)(cControl*, bool)>(
                (*reinterpret_cast<void***>(mpCancelCtrl))[0x78 / sizeof(void*)])(mpCancelCtrl, true);
        }
        if (mpDecideCtrl) {
            reinterpret_cast<void (*)(cControl*, bool)>(
                (*reinterpret_cast<void***>(mpDecideCtrl))[0x78 / sizeof(void*)])(mpDecideCtrl, true);
        }
        if (mpChkoutCtrl) {
            reinterpret_cast<void (*)(cControl*, bool)>(
                (*reinterpret_cast<void***>(mpChkoutCtrl))[0x78 / sizeof(void*)])(mpChkoutCtrl, true);
        }
        return adjustListCursor();
    
    default:
        break;
    }
}

void uGUIContentsBoard::moveInput() {
    mIsDecide = false;
    mIsDecideMouse = false;
    mIsCancel = false;
    if (isWindowActive()) {
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
        }
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
        }
        if (mpChkoutCtrl != nullptr) {
            mpChkoutCtrl->mCtrlF = mpChkoutCtrl->mCtrlF & 0xFFFFFFF7u;
        }
        mMain.mClose.mEnable = true;
        mList.mListCtrl.setEnableKey(true);
    } else {
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
        }
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF | 8u;
        }
        if (mpChkoutCtrl != nullptr) {
            mpChkoutCtrl->mCtrlF = mpChkoutCtrl->mCtrlF | 8u;
        }
        mMain.mClose.mEnable = false;
        mList.mListCtrl.setEnableKey(false);
    }
    if (!mIsExecuteCtrl) {
        return;
    }
    mMain.mClose.execute();
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->execute();
    }
    if (!mIsSetupMissionInfo) {
        return;
    }
    mList.mListCtrl.executeCtrl();
    if (mpChkoutCtrl != nullptr) {
        mpChkoutCtrl->execute();
    }
    if (mpDecideCtrl == nullptr) {
        return;
    }
    mpDecideCtrl->execute();
}

void uGUIContentsBoard::moveEvent() {
    // Approximate from the ELF
    if (mList.mListCtrl.moveEvent()) {
        if (mFlowId == 2) {
            adjustListCursor();
        }
        mList.mListCtrl.mIsDecide = false;
        mList.mListCtrl.setListFocus(false);
        setWindowActive(true);
        if (mFlowId != 2) {
            setFlowId(2u);
        }
        if (mList.mListCtrl.getInputEvent() == 14) {
            if (!mList.mListCtrl.mIsDecide) {
                mList.mListCtrl.mIsDecide = true;
                mList.mListCtrl.setListFocus(false);
                mIsDecideMouse = true;
                setWindowActive(true);
            }
        }
    } else {
        if (static_cast<int>(getInputEvent()) <= 85) {
            if (getInputEvent() != 66) {
                if (getInputEvent() == 67) {
                    if (mFlowId == 2) {
                        setFlowId(4u);
                    }
                } else {
                    if (getInputEvent() == 68) {
                        if (mFlowId == 2) {
                            if (sQuestManagerExt::getInstance()->mNowCallEntryBoardContentsType == nNetSv::CONTENT_TYPE_CYCLE) {
                                mbCallNews = true;
                            }
                        }
                    }
                }
            } else {
                if (mList.mListCtrl.mpVCtrl != nullptr) {
                    if (static_cast<unsigned int>(mList.mListCtrl.mpVCtrl->getCurrentPos()) < mList.mListCtrl.mInfoArray.mLength) {
                        setFlowId(3u);
                    }
                } else {
                    if (mList.mListCtrl.mInfoArray.mLength > 0u) {
                        setFlowId(3u);
                    }
                }
                mIsDecide = true;
            }
        } else {
            if (getInputEvent() == 86) {
                if ((mFlowId & 0xFFFFFFFEu) == 2) {
                    setFlowId(4u);
                }
            }
        }
    }
}

void uGUIContentsBoard::updateInit() {
    if (sQuestManagerExt::getInstance()->isUpdateIndexList(nQuest::QUEST_TYPE_TIME_LIMITED)) {
        return;
    }
    createList();
    setFlowId(2u);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIContentsBoard::updateMove);
}

void uGUIContentsBoard::updateMove() {
    if (mIsExecuteCtrl) {
        if (mFlowIdNext != 0) {
            setFlowId(mFlowIdNext);
            mFlowIdNext = 0;
        }
        mMain.mClose.uGUIBase::cReferenceUICloseBtn::update();
        if (isWindowActive()) {
            if (!mIsFromNewspPaper) {
                if (sQuestManagerExt::getInstance()->mNowCallEntryBoardContentsType != nNetSv::CONTENT_TYPE_END) {
                    mList.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                    mBtnGuide.setDispBit(3u);
                } else {
                    mList.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                    mBtnGuide.setDispBit(1u);
                }
            } else {
                mList.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                mBtnGuide.setDispBit(1u);
            }
        } else {
            mList.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
            mBtnGuide.setDispBit(0u);
        }
    } else {
        mBtnGuide.setDispBit(0u);
    }
    mBtnGuide.uGUIBase::cReferenceUIBtnGuide::update();
}

void uGUIContentsBoard::updateExit() {
    end();
}

__attribute__((weak)) void uGUIContentsBoard::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIContentsBoard::setupListItem")
    /* stub */
}

void uGUIContentsBoard::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    if (pItemBase->mItemType != 1) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    pItem->mpInstNull->setVisible(false);
    pItem->mpInstNull->setExecute(false);
}

__attribute__((weak)) void uGUIContentsBoard::createList() {
    DDON_STUB("uGUIContentsBoard::createList")
    /* stub */
}

void uGUIContentsBoard::adjustListCursor() {
    const u32 select = mList.mListCtrl.getCurrentPos();
    
    u32 id = getScheduleID();
    sQuestManagerExt::getInstance()->setNowCallEntryBoardScheduleID(id);
    sQuestManagerExt::getInstance()->setNowCallEntryBoardQuestID(getQuestID());
    
    if (sQuestManagerExt::getInstance()->getNowCallEntryBoardContentsType() == nNetSv::CONTENT_TYPE_END) {
        sQuestManagerExt::getInstance()->setNowCallCycleContentsScheduleId(0u);
        static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->setEndContentsListIndex(select);
        static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->setQuestId(getQuestID());
        static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->setScheduleId(getScheduleID());
    } else {
        u32 csid = sQuestManagerExt::getInstance()->getCycleContentsScheduleIdFromQuestScheduleId(nQuest::SCHEDULE_ID(id));
        sQuestManagerExt::getInstance()->setNowCallCycleContentsScheduleId(csid);
    }
}

bool uGUIContentsBoard::isExitContentBoard() {
    return static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isExecuteMenuJump();
}

u32 uGUIContentsBoard::evCtrlDecide(cControl::Message* msg) {
    if (mFlowId == FLOW_LIST) {
        u32 list_num = 0;
        if (sQuestManagerExt::getInstance()->getNowCallEntryBoardContentsType() == nNetSv::CONTENT_TYPE_END) {
            const CEndContentsGroup& group = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getEndContentsGroupPacket()->EndContentsGroup();
            list_num = group.m_TimeGainQuestList.size();
        } else {
            QuestContentsSituationInfoVec& contents = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getQuestCOntentsSituationInfoRef();
            list_num = contents.length();
        }
        if (list_num > 0) {
            setInputEvent(INPUTEVENT_DECIDE);
        }
    }
    return 0;
}

u32 uGUIContentsBoard::evCtrlMouse(cControl::Message* msg) {
    if (msg->reason == nGUIExt::MOUSE_LCLICK) {
        setWindowActive(true);
    }
    return 1;
}

u32 uGUIContentsBoard::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    mIsCancel = true;
    return 0;
}

u32 uGUIContentsBoard::evCtrlChkout(cControl::Message* msg) {
    if (mFlowId == 2) {
        if (sQuestManagerExt::getInstance()->mNowCallEntryBoardContentsType == nNetSv::CONTENT_TYPE_CYCLE) {
            if (mIsFromNewspPaper) {
                if (msg != nullptr) {
                    msg->changeSE = 0;
                }
            } else {
                setInputEvent(68u);
            }
        } else {
            if (msg != nullptr) {
                msg->changeSE = 0;
            }
        }
    } else {
        if (msg != nullptr) {
            msg->changeSE = 0;
        }
    }
    return 0;
}

inline uGUIContentsBoard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIContentsBoard::MyDTI uGUIContentsBoard::DTI("uGUIContentsBoard", &::uGUIQuestBoardBase::DTI, 8352ul, 0u, 0u);

MtObject* uGUIContentsBoard::MyDTI::newInstance() const {
    return new (16u) uGUIContentsBoard;
}

const MtDTI& uGUIContentsBoard::cListItemInfo::getDTI() const {
    return uGUIContentsBoard::cListItemInfo::DTI;
}

inline uGUIContentsBoard::cListItemInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIContentsBoard::cListItemInfo::MyDTI uGUIContentsBoard::cListItemInfo::DTI("uGUIContentsBoard::cListItemInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

MtObject* uGUIContentsBoard::cListItemInfo::MyDTI::newInstance() const {
    return new (16u) uGUIContentsBoard::cListItemInfo;
}

