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

inline uGUIContentsBoard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIContentsBoard::MyDTI uGUIContentsBoard::DTI("uGUIContentsBoard", &::uGUIQuestBoardBase::DTI, 8352ul, 0u, 0u);

inline uGUIContentsBoard::cListItemInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIContentsBoard::cListItemInfo::MyDTI uGUIContentsBoard::cListItemInfo::DTI("uGUIContentsBoard::cListItemInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

MtObject* uGUIContentsBoard::MyDTI::newInstance() const {
    return new (16u) uGUIContentsBoard;
}

void* uGUIContentsBoard::operator new(size_t sz, u32 align) {
    return uGUIContentsBoard::getAllocator()->memAlloc(sz, align, uGUIContentsBoard::DTI.getID());
}

MtObject* uGUIContentsBoard::cListItemInfo::MyDTI::newInstance() const {
    return new (16u) uGUIContentsBoard::cListItemInfo;
}

uGUIContentsBoard::uGUIContentsBoard() : uGUIQuestBoardBase(1u), mpGMDRes(nullptr), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpChkoutCtrl(nullptr), mMissionInfoPos(MtVector3::Zero), mFlowId(FLOW_NONE), mFlowIdNext(FLOW_NONE), mbCallNews(false), mIsDecide(false), mIsDecideMouse(false), mIsCancel(false), mIsExecuteCtrl(true), mIsSetupMissionInfo(false), mIsFromNewspPaper(false) {
    memset(&mTblGuide[0], 0, sizeof(mTblGuide));
    setCheckExitGUIFunc(&uGUIContentsBoard::isExitContentBoard);
}

bool uGUIContentsBoard::isExitContentBoard() {
    return static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isExecuteMenuJump();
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

void uGUIContentsBoard::kill() {
    this->uGUIQuestBoardBase::kill();
}

void uGUIContentsBoard::updatePtr() {
}

void uGUIContentsBoard::move() {
    this->uGUIBase::move();
}

void uGUIContentsBoard::setup() {
    uGUIQuestBoardBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPlayingFlow(getFlow(5), true);
    play(0.0f);
    mList.mItemBasePos = cGUIUtility::getPosY(mList.mList[0].mpInstNull);
    mMain.mClose.setup(this, getInstance(64, false), static_cast<uGUIBase::cReferenceUICloseBtn::CloseFunc>(&uGUIContentsBoard::evCtrlCancel));
    mList.mListCtrl.setup(this, getInstance(50, false), getInstance(17, false), mList.mpObjPolyMaskCenter, &uGUIContentsBoard::setupListItem, &uGUIContentsBoard::hideListItem);
    mList.mListCtrl.setAutoDispPointer(true);
    const MtFloat2 size(static_cast<f32>(mVar.param_cr_list_x), static_cast<f32>(mVar.param_cr_list_y));
    mList.mListCtrl.setupCursor(getInstance(67, false), size, 0.0f);
    mpDecideCtrl = createControl<cControl>(1, nullptr, 1);
    if (mpDecideCtrl) {
        mpDecideCtrl->setUsePresetSE(true);
        mpDecideCtrl->setMessageEvent(&uGUIContentsBoard::evCtrlDecide, static_cast<nGUIExt::MSG_REASON>(4), nullptr);
        mpDecideCtrl->setMessageEvent(&uGUIContentsBoard::evCtrlMouse, static_cast<nGUIExt::MSG_REASON>(36), nullptr);
        mpDecideCtrl->setFocus(false);
    }
    mpCancelCtrl = createControl<cControl>(1, nullptr, 1);
    if (mpCancelCtrl) {
        mpCancelCtrl->setUsePresetSE(true);
        mpCancelCtrl->setMessageEvent(&uGUIContentsBoard::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
        mpCancelCtrl->setFocus(false);
    }
    mpChkoutCtrl = createControl<cControl>(1, nullptr, 1);
    if (mpChkoutCtrl) {
        mpChkoutCtrl->setUsePresetSE(true);
        mpChkoutCtrl->setMessageEvent(&uGUIContentsBoard::evCtrlChkout, static_cast<nGUIExt::MSG_REASON>(6), nullptr);
        mpChkoutCtrl->setFocus(false);
    }
    setObjectMessage(mMain.mpObjMsgTitle, getGMDMsg(53), 0, false);
    setObjectMessage(mMain.mpObjMsgTitleSub, getGMDMsg(54), 0, false);
    setMessageHorizontalInterval(mMain.mpObjMsgTitle, mMain.mpObjMsgTitleSub, 8.0f, true);
    cGUIInstNull* pQuestInfo_null = static_cast<cGUIInstNull*>(getInstance(35, false));
    cGUIInstNull* pAll_null = static_cast<cGUIInstNull*>(getInstance(43, false));
    mMissionInfoPos = getInstancePositionRoot(pQuestInfo_null, nullptr);
    cGUIInstance* pInst = getInstance(66, false);
    pInst->setVisible(false);
    mBtnGuide.setup(this, getInstance(8, false), 0.0f);
    const uGUIBase::cReferenceUIBtnGuide::stGuideBtnData tblCBGuide[2] = {
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_DECIDE),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_X, false, getGMDMsg(55), "", nGUIExt::ICONTAGKB_2WAY)
    };
    for (u32 i = 0; i < 2; ++i) {
        mTblGuide[i].copy(tblCBGuide[i]);
    }
    mBtnGuide.setGuideTable(mTblGuide);
    if (sQuestManagerExt::getInstance()->getNowCallEntryBoardContentsType() == static_cast<nNetSv::E_CONTENT_TYPE>(3)) {
        mList.mItemBasePos += static_cast<f32>(mVar.param_header_base_y);
    }
    setFlowId(1);
    setNextFunc(&uGUIContentsBoard::updateInit);
}

u32 uGUIContentsBoard::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    mIsCancel = true;
    return 0;
}

void uGUIContentsBoard::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (!pItemBase || !pInfoBase) {
        return;
    }
    uGUIQuestBoardBase::cListItem* pItem = static_cast<uGUIQuestBoardBase::cListItem*>(pItemBase);
    cListItemInfo* pInfo = static_cast<cListItemInfo*>(pInfoBase);
    pItem->mpInstNull->setVisible(true);
    pItem->mpInstNull->setExecute(true);
    pItem->mpInstNull->setPositionY(mList.mItemBasePos + pInfo->mTopPos);
    if (sQuestManagerExt::getInstance()->mNowCallEntryBoardContentsType == nNetSv::CONTENT_TYPE_END) {
        setObjectMessage(pItem->mpObjMsgTitle, sQuestManagerExt::getInstance()->getQuestName(nQuest::QUEST_ID(pInfo->mQuestId)), 0, false);
        setObjectMessage(pItem->mpObjMsgLv, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 21), 0, false);
        setMsgAnalyzerWork(0, pInfo->mLv);
        setObjectMessage(pItem->mpObjMsgLvVal, getGMDMsg(58), 0, false);
    } else {
        const nQuest::cCycleContentsSituationInfo* pQuestInfo = sQuestManagerExt::getInstance()->getCycleContentsSituationData(nQuest::SCHEDULE_ID(pInfo->mScheduleId));
        if (pQuestInfo) {
            setObjectMessage(pItem->mpObjMsgTitle, pQuestInfo->getContentsName(), 0, false);
            setObjectMessage(pItem->mpObjMsgLv, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 21), 0, false);
            setMsgAnalyzerWork(0, pQuestInfo->getBaseLevel());
            setObjectMessage(pItem->mpObjMsgLvVal, getGMDMsg(58), 0, false);
        }
    }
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

void uGUIContentsBoard::updateInit() {
    if (sQuestManagerExt::getInstance()->isUpdateIndexList(nQuest::QUEST_TYPE_TIME_LIMITED)) {
        return;
    }
    createList();
    setFlowId(2u);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIContentsBoard::updateMove);
}

void uGUIContentsBoard::updateExit() {
    end();
}

void uGUIContentsBoard::createList() {
    mList.mListCtrl.clearInfo();
    clearItem();
    u32 scheduleId = 0;
    u32 list_num;
    if (sQuestManagerExt::getInstance()->getNowCallEntryBoardContentsType() == nNetSv::CONTENT_TYPE_END) {
        const CEndContentsGroup& group = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getEndContentsGroupPacket()->EndContentsGroup();
        list_num = group.m_TimeGainQuestList.size();
        for (u32 i = 0; i < list_num; i++) {
            cListItemInfo* pItemInfo = new (16u) cListItemInfo();
            pItemInfo->mTopPos = i * mVar.param_spacing;
            pItemInfo->mBottomPos = pItemInfo->mTopPos + mVar.param_spacing;
            pItemInfo->mScheduleId = group.m_TimeGainQuestList[i]->m_Param.m_unQuestScheduleId;
            pItemInfo->mQuestId = group.m_TimeGainQuestList[i]->m_Param.m_unQuestId;
            pItemInfo->mLv = group.m_TimeGainQuestList[i]->m_Param.m_unBaseLevel;
            pItemInfo->mItemType = 1;
            mList.mListCtrl.addInfo(pItemInfo);
        }
    } else {
        QuestContentsSituationInfoVec& contents = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getQuestCOntentsSituationInfoRef();
        list_num = contents.length();
        for (u32 i = 0; i < list_num; i++) {
            cListItemInfo* pItemInfo = new (16u) cListItemInfo();
            pItemInfo->mTopPos = i * mVar.param_spacing;
            pItemInfo->mBottomPos = pItemInfo->mTopPos + mVar.param_spacing;
            pItemInfo->mLv = i;
            pItemInfo->mScheduleId = contents[i]->m_unQuestScheduleId;
            pItemInfo->mQuestId = contents[i]->m_unQuestId;
            pItemInfo->mItemType = 1;
            mList.mListCtrl.addInfo(pItemInfo);
            if (scheduleId == 0) {
                scheduleId = pItemInfo->mScheduleId;
            }
        }
    }
    const f32 disp_range = cGUIUtility::getSize(mList.mpObjPolyMaskCenter).y;
    const f32 visible_top = -cGUIUtility::getSize(mList.mpObjPolyMaskTop).y;
    const f32 visible_bottom = disp_range + cGUIUtility::getSize(mList.mpObjPolyMaskBottom).y;
    mList.mListCtrl.setupList(disp_range, disp_range, visible_top, visible_bottom, 0, 0.0f, true);
    if (sQuestManagerExt::getInstance()->getNowCallEntryBoardContentsType() == nNetSv::CONTENT_TYPE_CYCLE) {
        cListHeader& header = mList.mHeader[0];
        setInstanceVisible(header.mpInstNull, true);
        setInstanceVisible(header.mpInstNullBase, true);
        const nQuest::SCHEDULE_ID scId(scheduleId);
        const nQuest::SCHEDULE_ID cotScId = sQuestManagerExt::getInstance()->getCycleContentsScheduleIdFromSituation(scId);
        const u32 index = sQuestManagerExt::getInstance()->getHoldingCycleContentsListIndex(cotScId);
        if (index < sQuestManagerExt::getInstance()->getHoldingCycleContentsNum()) {
            const nQuest::cCycleContentsInfo* pinfo = sQuestManagerExt::getInstance()->getHoldingCycleContentsInfo(index);
            if (pinfo == nullptr) {
                setObjectMessage(header.mpObjMsgTitle, "", 0, false);
            } else {
                setObjectMessage(header.mpObjMsgTitle, pinfo->getContentsName(), 0, false);
            }
        } else {
            setObjectMessage(header.mpObjMsgTitle, "", 0, false);
        }
        uGUIBase::cReferenceUIVlCursor* cursor = mList.mListCtrl.getCursor();
        MtVector4 pos = cGUIUtility::getPos(cursor->getInstance());
        pos.y += mVar.param_header_base_y;
        cursor->setPosInit(pos);
        cGUIUtility::setCurrentFrame(header.mpObjTexQuestIcon, 0.0f, true);
    }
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
    if (mList.mListCtrl.moveEvent()) {
        eventAdjustCursor();
        mList.mListCtrl.setDecide(false);
        setWindowActive(true);
        if (mFlowId != 2) {
            setFlowId(2);
        }
        if (mList.mListCtrl.getInputEvent() == 14) {
            eventDecide(true);
        }
    } else {
        switch (static_cast<s32>(getInputEvent())) {
        case 66:
            eventDecide(false);
            break;
        case 67:
            eventCancel();
            break;
        case 86:
            eventClose();
            break;
        case 68:
            eventChkout();
            break;
        }
    }
}

void uGUIContentsBoard::outsideDecide() {
    mList.mListCtrl.mIsDecide = true;
    mList.mListCtrl.setListFocus(false);
}

void uGUIContentsBoard::cancelMissionInfo() {
    mFlowIdNext = 2;
}

const MtDTI& uGUIContentsBoard::getDTI() const {
    return uGUIContentsBoard::DTI;
}

const MtDTI& uGUIContentsBoard::cListItemInfo::getDTI() const {
    return uGUIContentsBoard::cListItemInfo::DTI;
}

