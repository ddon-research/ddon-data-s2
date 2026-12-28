// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIInfo.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNet.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "sCaplinkManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "sTutorialGuide.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIInfo::MyDTI uGUIInfo::DTI("uGUIInfo", &::uGUIBase::DTI, 7264ul, 0u, 0u);

inline uGUIInfo::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIInfo::cListItem::MyDTI uGUIInfo::cListItem::DTI("uGUIInfo::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 112ul, 0u, 0u);

inline uGUIInfo::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIInfo::cListInfo::MyDTI uGUIInfo::cListInfo::DTI("uGUIInfo::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

MtObject* uGUIInfo::MyDTI::newInstance() const {
    return new (16u) uGUIInfo;
}

void* uGUIInfo::operator new(size_t sz, u32 align) {
    return uGUIInfo::getAllocator()->memAlloc(sz, align, uGUIInfo::DTI.getID());
}

MtObject* uGUIInfo::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIInfo::cListItem;
}

MtObject* uGUIInfo::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIInfo::cListInfo;
}

uGUIInfo::uGUIInfo() : uGUIBase(0u, false), mpGUIRes(nullptr), mInfoResult(INFO_RESULT_NONE), mFlowId(FLOW_NONE), mSubFlowId(ANNOUNCE_NONE), mpButtonCtrl(nullptr), mpMouseCtrl(nullptr), mScrollCounter(0.0f), mIsAnalyzeAnnounce(true), mIsTouchSingle(false) {
    orBaseF(BASEF_HUD);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIInfo"), 0, false);
}

uGUIInfo::~uGUIInfo() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
}

void uGUIInfo::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIInfo::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_INFO_GUI"), 129u, 1425031023l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIInfo::kill() {
    this->uGUIBase::kill();
}

void uGUIInfo::move() {
    this->uGUIBase::move();
}

__attribute__((weak)) void uGUIInfo::setup() {
    DDON_STUB("uGUIInfo::setup")
    /* stub */
}

void uGUIInfo::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr) {
        return;
    }
    if (pInfoBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mpInstNull), true);
    if (pItem->mpInstNull != nullptr) {
        pItem->mpInstNull->setPositionY(mList.mListBasePos + static_cast<float>(index * mList.mListDist));
    }
    cListInfo* pInfo = static_cast<cListInfo*>(pInfoBase);
    setupListMessage(pItem->mpObjMsg, pInfo->mFlag, pInfo->mID);
}

void uGUIInfo::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mpInstNull), false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsg), "", 0u, false);
}

u32 uGUIInfo::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIInfo::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIInfo::evCtrlMouse(cControl::Message* msg) {
    if (mFlowId == 3) {
        if (msg != nullptr) {
            if (msg->mouse_hit_id == 1) {
                setInputEvent(67u);
            }
        }
    } else {
        if (mFlowId == 2) {
            if (msg != nullptr) {
                if (msg->mouse_hit_id == 0) {
                    if (mList.mListCtrl.mInfoArray.mLength != 0) {
                        mIsTouchSingle = true;
                    }
                }
            }
        }
    }
    return 0;
}

void uGUIInfo::updateMove() {
    if (mFlowId == FLOW_SINGLE || mFlowId == FLOW_LIST) {
        checkListUpdate();
    }
    
    if (mFlowId != FLOW_LIST) {
        if (mFlowId == FLOW_ANNOUNCE) {
            updateAnnounce();
        }
    } else {
        mList.mListCtrl.update(getDeltaTime());
        if (static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.isMouseMode()) {
            setInstanceVisible(mList.mpInstAnimSmallIcon, true);
        }
    }
    
    if (mInputGuideMonitor.checkUpdate()) {
        nGUIExt::StringKeyCustomIconTag t1;
        cGUIUtility::getIconTag(t1, static_cast<nKeyCustom::KB_CUSTOM>(0x3e),
                               cGUIUtility::ICON_TAG_OUT_TYPE_ALL,
                               cGUIUtility::ICON_TAG_JOINT_TYPE_PLUS,
                               cGUIUtility::ICON_TAG_FLAG_NONE);
        // workaround
        setObjectMessage(mMain.mpObjMsgBtn,
                         reinterpret_cast<const char*>(&t1) + sizeof(u32), 0u, false);
    }
    
    if (static_cast<sGUIExt*>(sGUI::getInstance())->getSingletonMenu() == nullptr &&
        (mFlowId == FLOW_SINGLE || mFlowId == FLOW_LIST)) {
        setFlowId(FLOW_NONE);
    }
}

void uGUIInfo::checkListUpdate() {
    u32 flagTemp[stList::LIST_MAX];
    u32 IDTemp[stList::LIST_MAX];
    memcpy(flagTemp, mList.mFlag, sizeof(flagTemp));
    memcpy(IDTemp, mList.mID, sizeof(IDTemp));
    createFlagList();
    for (u32 i = 0; i < stList::LIST_MAX; ++i) {
        if (mList.mFlag[i] != flagTemp[i] || mList.mID[i] != IDTemp[i]) {
            createList();
            if (mList.mListCtrl.getInfoNum() > 0) {
                setFlowId(mFlowId);
            } else {
                eventCancel();
                endInfoWindow();
            }
            break;
        }
    }
}

void uGUIInfo::updateAnnounce() {
    const f32 delta_time = getDeltaTime();
    switch (mSubFlowId) {
    case ANNOUNCE_IN:
        setDraw(true);
        if (mSlideCtrl.update(delta_time)) {
            cGUIUtility::setPosX(mMain.mpInstNull, mSlideCtrl.getPos());
        } else {
            mSubFlowId = ANNOUNCE_WAIT;
        }
        break;
    case ANNOUNCE_WAIT:
        if (!mMain.mTextSlider.update(delta_time)) {
            mSlideCtrl.start(800.0f, 12.0f);
            mSubFlowId = ANNOUNCE_OUT;
        }
        break;
    case ANNOUNCE_OUT:
        if (mSlideCtrl.update(delta_time)) {
            cGUIUtility::setPosX(mMain.mpInstNull, mSlideCtrl.getPos());
        } else {
            setDraw(false);
            mMsg = static_cast<MT_CTSTR>(nullptr);
            mSubFlowId = ANNOUNCE_NONE;
            setFlowId(FLOW_NONE);
        }
        break;
    }
}

void uGUIInfo::setFlowId(u32 flow_id) {
    mFlowId = flow_id;
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->mCtrlF = mpButtonCtrl->mCtrlF | 8u;
    }
    if (mList.mListCtrl.getCtrl() != nullptr) {
        mList.mListCtrl.getCtrl()->mCtrlF = mList.mListCtrl.getCtrl()->mCtrlF | 8u;
    }
    if (mpMouseCtrl != nullptr) {
        mpMouseCtrl->setFocus(false);
    }
    u32 v3_0;
    if (mList.mListCtrl.mpOwner == nullptr) {
        v3_0 = 10;
    } else {
        v3_0 = mList.mListCtrl.mpOwner->getBasePointerPriority();
    }
    mList.mListCtrl.mIsAutoDispPointer = false;
    mList.mListCtrl.mPointerPrio = v3_0;
    mInfoResult = 0;
    mIsTouchSingle = false;
    switch (mFlowId) {
        case 0:
        {
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
            if ((t0 & 18439u) == 18434) {
                callbackChangeVisibleTrueToFalse();
                return;
            } else {
                return;
            }
            break;
        }
        case 1:
        {
            unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t1 & 0xFFFFF7FFu;
            if ((t1 & 18439u) != 18434) {
                goto region_ac28a2;
            } else {
                callbackChangeVisibleTrueToFalse();
                goto region_ac28a2;
            }
            break;
        }
        case 2:
        {
            unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t2 | 2048u;
            if ((t2 & 18439u) != 18434) {
                goto region_ac28e1;
            } else {
                if (((t2 | 2048u) & 18439u) == 18434) {
                    goto region_ac28e1;
                } else {
                    callbackChangeVisibleTrueToFalse();
                    goto region_ac28e1;
                }
            }
            break;
        }
        case 3:
        {
            unsigned int t3 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t3 | 2048u;
            if ((t3 & 18439u) == 18434) {
                if (((t3 | 2048u) & 18439u) != 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
            }
            break;
        }
        default:
        {
            return;
        }
    }
    setWindowActive(true);
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->mCtrlF = mpButtonCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    if (mList.mListCtrl.getCtrl() != nullptr) {
        mList.mListCtrl.getCtrl()->mCtrlF = mList.mListCtrl.getCtrl()->mCtrlF & 0xFFFFFFF7u;
    }
    if (mpMouseCtrl != nullptr) {
        mpMouseCtrl->setFocus(true);
    }
    u32 v8_0;
    if (mList.mListCtrl.mpOwner == nullptr) {
        v8_0 = 10;
    } else {
        v8_0 = mList.mListCtrl.mpOwner->getBasePointerPriority();
    }
    mList.mListCtrl.mIsAutoDispPointer = true;
    mList.mListCtrl.mPointerPrio = v8_0;
    static_cast<sGUIExt*>(sGUI::getInstance())->clearInfomation(false);
    initList();
    mList.mListCtrl.setListPos(false);
    return;
    region_ac28e1:;
    if (mpMouseCtrl != nullptr) {
        mpMouseCtrl->setFocus(true);
    }
    uGUIInfo::setFlagList(&mList);
    createList();
    initSingle();
    return;
    region_ac28a2:;
    initAnnounce();
}

void uGUIInfo::beginAnnounce(u32 flag, MT_CTSTR msg, MT_CTSTR pAnalyzerMsg0, MT_CTSTR pAnalyzerMsg1, bool isAnalyze) {
    mMsg = msg;
    mAnalyzerMsg[0] = pAnalyzerMsg0;
    mAnalyzerMsg[1] = pAnalyzerMsg1;
    mIsAnalyzeAnnounce = isAnalyze;
    mMain.mFlag = flag;
    setFlowId(FLOW_ANNOUNCE);
}

bool uGUIInfo::isEnableAnnounce() {
    if (mFlowId != 0) {
        if (mFlowId == 1) {
            if (mSubFlowId != 0) {
                if (mSubFlowId != 3) {
                    return false;
                }
            }
            return true;
        } else {
            return false;
        }
    } else {
        return true;
    }
}

void uGUIInfo::initAnnounce() {
    setPlayingFlow(getFlow(3), true);
    play(0.0f);
    cGUIUtility::setPosX(mMain.mpInstNull, 800.0f);
    mSlideCtrl.setPos(800.0f);
    mSlideCtrl.start(0.0f, 4.0f);
    for (u32 i = 0; i < 2; i++) {
        if (mAnalyzerMsg[i].length() == 0) {
            break;
        }
        setMsgAnalyzerWork(i, mAnalyzerMsg[i].ptr());
    }
    cGUIUtility::setAnalyzeTag(mMain.mTextSlider.getMsgObject(), mIsAnalyzeAnnounce);
    mMain.mTextSlider.start(mMsg);
    switch (mMain.mFlag) {
    case 0:
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 302u);
        break;
    case 1:
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 312u);
        break;
    case 9:
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 449u);
        break;
    case 7:
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 401u);
        break;
    case 2:
    case 3:
    case 4:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 403u);
        break;
    default:
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 405u);
        break;
    }
    setInstanceVisible(mMain.mpInstAnimBtn, false);
    setInstanceVisible(mList.mpInstAnimSmallIcon, false);
    mSubFlowId = ANNOUNCE_IN;
}

void uGUIInfo::createList() {
    mList.mListCtrl.clearInfo();
    for (u32 i = 0; i < uGUIInfo::stList::LIST_MAX; ++i) {
        if (mList.mFlag[i] == 0xFFFFFFFFu) {
            break;
        }
        const u32 current = mList.mListCtrl.length();
        uGUIInfo::cListInfo& info = mList.mListInfo[current];
        info.mFlag = mList.mFlag[i];
        info.mID = mList.mID[i];
        info.mTopPos = current * mList.mListDist;
        info.mBottomPos = info.mTopPos + mList.mListDist;
        mList.mListCtrl.addInfo(&info);
    }
}

void uGUIInfo::initSingle() {
    setPlayingFlow(getFlow(3u), true);
    play(0.0f);
    if (mMain.mpInstNull != nullptr) {
        mMain.mpInstNull->setPositionX(0.0f);
    }
    if (mList.mListCtrl.mInfoArray.mLength != 0) {
        setInstanceVisible(static_cast<cGUIInstance*>(mMain.mpInstAnimBtn), true);
        setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimSmallIcon), false);
        if (mList.mListCtrl.mInfoArray.mLength != 0) {
            if ((*mList.mListCtrl.mInfoArray.mpArray) != nullptr) {
                setupListMessage(mMain.mAnnounce.mpObjMsg, *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*mList.mListCtrl.mInfoArray.mpArray) + 40), *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*mList.mListCtrl.mInfoArray.mpArray) + 44));
            } else {
                setupListMessage(mMain.mAnnounce.mpObjMsg, 0xFFFFFFFFu, 0u);
            }
        } else {
            setupListMessage(mMain.mAnnounce.mpObjMsg, 0xFFFFFFFFu, 0u);
        }
        if (mMain.mAnnounce.mpObjMsg != nullptr) {
            mMain.mAnnounce.mpObjMsg->setPositionX(0.0f);
        }
    } else {
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
        if ((t0 & 18439u) == 18434) {
            callbackChangeVisibleTrueToFalse();
        }
        if (mpMouseCtrl != nullptr) {
            mpMouseCtrl->setFocus(false);
        }
    }
}

void uGUIInfo::initList() {
    setPlayingFlow(getFlow(5u), true);
    play(0.0f);
    setInstanceVisible(static_cast<cGUIInstance*>(mMain.mpInstAnimBtn), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimSmallIcon), static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.mIsMouseMode);
    s32 t0 = getVariableInitParamS32FromId(8u);
    mList.mListCtrl.setupList(static_cast<float>(t0), static_cast<float>(static_cast<int>(mList.mListDist * ((static_cast<int>(mList.mListCtrl.length()) <= 6) ? mList.mListCtrl.length() : 6u))), 0.0f, static_cast<float>(static_cast<int>(mList.mListDist * ((static_cast<int>(mList.mListCtrl.length()) <= 6) ? mList.mListCtrl.length() : 6u))), 0, 0.0f, true);
    if (mList.mListCtrl.length() == 0) {
        return;
    }
    if (mMain.mpInstAnimWindow == nullptr) {
        return;
    }
    mMain.mpInstAnimWindow->setCurrentFrame(static_cast<float>(mList.mListCtrl.length() - 1u), true);
}

void uGUIInfo::moveInput() {
    if (mFlowId == 3) {
        mList.mListCtrl.executeCtrl();
        if (mpButtonCtrl != nullptr) {
            mpButtonCtrl->execute();
        }
        if (mpMouseCtrl != nullptr) {
            mpMouseCtrl->execute();
        }
    } else {
        if (mFlowId == 2) {
            if (mpMouseCtrl != nullptr) {
                mpMouseCtrl->execute();
            }
        }
    }
}

void uGUIInfo::moveEvent() {
    mInfoResult = 0;
    const u32 input_event = getInputEvent();
    bool t0 = mList.mListCtrl.moveEvent();
    if (t0) {
        u32 t2 = mFlowId;
        if (t2 == 3) {
            mList.mListCtrl.setListPos(false);
            u32 t4 = mList.mListCtrl.getInputEvent();
            if (t4 == 14) {
                u32 t6 = mFlowId;
                if (t6 == 3) {
                    mInfoResult = 1;
                }
            }
        } else {
            u32 t4 = mList.mListCtrl.getInputEvent();
            if (t4 == 14) {
                u32 t6 = mFlowId;
                if (t6 == 3) {
                    mInfoResult = 1;
                }
            }
        }
    } else {
        if (input_event != 68) {
            if (input_event == 67) {
                u32 t7 = mFlowId;
                if (t7 == 3) {
                    mInfoResult = 2;
                    sQuestManagerExt* t8 = sQuestManagerExt::getInstance();
                    t8->offEndDistributionQuestCnacel();
                    sGUI* t10 = sGUI::getInstance();
                    static_cast<sGUIExt*>(t10)->requestSE(0u, 5u);
                } else {
                    sGUI* t10 = sGUI::getInstance();
                    static_cast<sGUIExt*>(t10)->requestSE(0u, 5u);
                }
            } else {
                if (input_event == 66) {
                    u32 t12 = mFlowId;
                    if (t12 == 3) {
                        mInfoResult = 1;
                    }
                }
            }
        } else {
            u32 t11 = mFlowId;
            if (t11 == 3) {
                mList.mListCtrl.setListPos(false);
            }
        }
    }
}

u32 uGUIInfo::setFlagList(uGUIInfo::stList* pList) {
    u32 count = 0;
    if (pList != nullptr) {
        for (u32 i = 0; i < stList::LIST_MAX; i++) {
            pList->mFlag[i] = sGUIExt::INFO_FLAG_NONE;
            pList->mID[i] = 0;
        }
    }
    for (u32 i = 0; i < sGUIExt::INFO_FLAG_MAX; i++) {
        u32 addNum = 0;
        switch (i) {
        case sGUIExt::INFO_FLAG_PARTY:
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyInvited()) { addNum = 1; }
            break;
        case sGUIExt::INFO_FLAG_FRIEND:
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isAppliedFriend()) { addNum = 1; }
            break;
        case sGUIExt::INFO_FLAG_PARTY_READY:
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isJoinPartyWait()) { addNum = 1; }
            break;
        case sGUIExt::INFO_FLAG_QUICK_READY:
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isQuickMatchReadyWait()) { addNum = 1; }
            break;
        case sGUIExt::INFO_FLAG_ENTRY_BOARD_READY:
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isEntryBoardReadyWait()) { addNum = 1; }
            break;
        case sGUIExt::INFO_FLAG_ENTRY_BOARD_TIMEOUT:
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->enableEntryBoardExtend()) { addNum = 1; }
            break;
        case sGUIExt::INFO_FLAG_TUTORIAL:
            if (sTutorialGuide::getInstance()->getDispGuideNo() != static_cast<sGUIExt*>(sGUI::getInstance())->mDispGuideNo) { addNum = 1; }
            break;
        case sGUIExt::INFO_FLAG_LEAVE_ON_THE_WAY:
            if (sQuestManagerExt::getInstance()->isEnableInterruptBarricade() && static_cast<sNetworkExt*>(sNetwork::getInstance())->isLeaveOnTheWayBusy() && !static_cast<sNetworkExt*>(sNetwork::getInstance())->mLeaveOnTheWayAnswer && !static_cast<sNetworkExt*>(sNetwork::getInstance())->isLeaveOnTheWayResult()) { addNum = 1; }
            break;
        case sGUIExt::INFO_FLAG_QUEST_END_DIST:
            if (sQuestManagerExt::getInstance()->isEndDistributionQuestCancel()) { addNum = 1; }
            break;
        case sGUIExt::INFO_FLAG_NO_LEADER:
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLeaderMemberIndex() == -1 && sGame::getInstance()->isParty()) { addNum = 1; }
            break;
        case sGUIExt::INFO_FLAG_MAIL:
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getUnreadMailNum()) { addNum = 1; }
            break;
        case sGUIExt::INFO_FLAG_CLAN_SCOUT:
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanInvited()) { addNum = 1; }
            break;
        case sGUIExt::INFO_FLAG_CLAN_APPROVE:
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanApproved()) { addNum = 1; }
            break;
        case sGUIExt::INFO_FLAG_CLAN_DIRECT_INVITE:
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getClanDirectInvitedNum()) { addNum = 1; }
            break;
        case sGUIExt::INFO_FLAG_CAPLINK_FRIEND_ONLINE:
            if (sCaplinkManager::getInstance()->isInfoFriendOnline()) { addNum = 1; }
            break;
        case sGUIExt::INFO_FLAG_CAPLINK_FRIEND_REQUEST:
            if (sCaplinkManager::getInstance()->isInfoFriendRequest()) { addNum = 1; }
            break;
        case sGUIExt::INFO_FLAG_CAPLINK_FRIEND_CONSENT:
            if (sCaplinkManager::getInstance()->isInfoFriendConsent()) { addNum = 1; }
            break;
        case sGUIExt::INFO_FLAG_CAPLINK_FRIEND_MODIFY:
            if (sCaplinkManager::getInstance()->isInfoFriendModify()) { addNum = 1; }
            break;
        case sGUIExt::INFO_FLAG_CAPLINK_INVITE:
            if (sCaplinkManager::getInstance()->isInfoInvite()) { addNum = 1; }
            break;
        case sGUIExt::INFO_FLAG_CAPLINK_NEW_CHAT:
            if (sCaplinkManager::getInstance()->isInfoNewChat()) { addNum = 1; }
            break;
        case sGUIExt::INFO_FLAG_CAPLINK_MESSAGE:
            if (sCaplinkManager::getInstance()->isInfoMessage()) { addNum = 1; }
            break;
        case sGUIExt::INFO_FLAG_CAPLINK_MAINTENANCE:
            if (sCaplinkManager::getInstance()->isNoticeMaintenance()) { addNum = 1; }
            break;
        case sGUIExt::INFO_FLAG_INVITE_ENTRY:
            addNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getEntryInviteNum();
            break;
        case sGUIExt::INFO_FLAG_DLC_NOT_RECEIVE:
            if (static_cast<sGUIExt*>(sGUI::getInstance())->isNoUseDLC()) { addNum = 1; }
            break;
        }
        if (addNum == 0) { continue; }
        if (count + addNum >= stList::LIST_MAX) { addNum = stList::LIST_MAX - count; }
        if (pList != nullptr) {
            for (u32 j = 0; j < addNum; j++) {
                pList->mFlag[count + j] = i;
                pList->mID[count + j] = j;
            }
        }
        count += addNum;
        if (count >= stList::LIST_MAX) { break; }
    }
    return count;
}

__attribute__((weak)) void uGUIInfo::setupListMessage(cGUIObjMessage* pObj, u32 flag, u32 id) {
    if (pObj == nullptr) {
        return;
    }
    MT_CTSTR msg = "";
    cGUIUtility::setAnalyzeTag(pObj, true);
    switch (flag) {
    case 0: {
        CClientPartyListInfo& partyInfo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mInvitePartyListInfo;
        MtString charName;
        cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, partyInfo.m_LeaderBaseInfo.m_CharacterName.m_wstrFirstName.ptr(), partyInfo.m_LeaderBaseInfo.m_CharacterName.m_wstrLastName.ptr(), nullptr);
        msg = getInfoMsg(1);
        setMsgAnalyzerWork(0, charName.ptr());
        break;
    }
    case 1: msg = getInfoMsg(3); setMsgAnalyzerWork(0, 1); break;
    case 3: msg = getInfoMsg(7); break;
    case 4: msg = getInfoMsg(9); break;
    case 5: msg = getInfoMsg(11); break;
    case 6: msg = getInfoMsg(13); break;
    case 7: msg = getInfoMsg(15); break;
    case 8: msg = getInfoMsg(17); break;
    case 9:
        msg = getInfoMsg(19);
        setMsgAnalyzerWork(0, sTutorialGuide::getInstance()->getGuideName(sTutorialGuide::getInstance()->getDispGuideNo()));
        break;
    case 10: msg = getInfoMsg(21); setMsgAnalyzerWork(0, 1); break;
    case 12: msg = getInfoMsg(34); break;
    case 13: msg = getInfoMsg(30); break;
    case 14: msg = getInfoMsg(31); break;
    case 15: msg = getInfoMsg(33); break;
    case 18: msg = getInfoMsg(29); break;
    case 19: msg = getInfoMsg(32); break;
    case 20: msg = getInfoMsg(23); break;
    case 21: msg = getInfoMsg(25); break;
    case 22: msg = getInfoMsg(41); break;
    case 24: msg = getInfoMsg(5); break;
    case 25: msg = getInfoMsg(36); break;
    case 30: msg = getInfoMsg(59); break;
    case 31: msg = getInfoMsg(47); break;
    case 32: msg = getInfoMsg(48); break;
    case 33: msg = getInfoMsg(49); break;
    case 34: msg = getInfoMsg(52); break;
    case 35: msg = getInfoMsg(50); break;
    case 36: msg = getInfoMsg(45); break;
    case 37: msg = getInfoMsg(51); break;
    case 38: {
        msg = getInfoMsg(46);
        const sCaplinkManager::cDate& date = sCaplinkManager::getInstance()->mMaintenanceDate;
        mTempStr.format("%d/%d %d:%02d", date.mMonth, date.mDay, date.mHour, date.mMin);
        setMsgAnalyzerWork(0, mTempStr.ptr());
        break;
    }
    case 39: {
        const sNetworkExt::stEntryInvitedInfo& info = static_cast<sNetworkExt*>(sNetwork::getInstance())->getEntryInviteInfo(id);
        msg = getInfoMsg(57);
        MtString charName;
        cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, info.mHostInfo.m_CharacterName.m_wstrFirstName.ptr(), info.mHostInfo.m_CharacterName.m_wstrLastName.ptr(), nullptr);
        setMsgAnalyzerWork(0, charName.ptr());
        break;
    }
    case 41: msg = getInfoMsg(60); break;
    default: break;
    }
    if (msg != nullptr) {
        setObjectMessage(pObj, msg, 0, false);
    }
}

const MtDTI& uGUIInfo::getDTI() const {
    return uGUIInfo::DTI;
}

const MtDTI& uGUIInfo::cListInfo::getDTI() const {
    return uGUIInfo::cListInfo::DTI;
}

const MtDTI& uGUIInfo::cListItem::getDTI() const {
    return uGUIInfo::cListItem::DTI;
}

