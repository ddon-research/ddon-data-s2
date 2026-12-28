// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIMenuAreaInfo.h"
#include "Protocol/PacketData/AreaMaster.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cCharacterData.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIAreaMaster.h"
#include "uGUIBase.h"
#include "uGUIPopCmd01.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uGUIMenuAreaInfo::MyDTI::newInstance() const {
    return new (16u) uGUIMenuAreaInfo;
}

void* uGUIMenuAreaInfo::operator new(size_t sz, u32 align) {
    return uGUIMenuAreaInfo::getAllocator()->memAlloc(sz, align, uGUIMenuAreaInfo::DTI.getID());
}

MtObject* uGUIMenuAreaInfo::cHeaderItem::MyDTI::newInstance() const {
    return new (16u) uGUIMenuAreaInfo::cHeaderItem;
}

MtObject* uGUIMenuAreaInfo::cHeaderInfo::MyDTI::newInstance() const {
    return new (16u) uGUIMenuAreaInfo::cHeaderInfo;
}

MtObject* uGUIMenuAreaInfo::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIMenuAreaInfo::cListItem;
}

MtObject* uGUIMenuAreaInfo::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIMenuAreaInfo::cListInfo;
}

uGUIMenuAreaInfo::uGUIMenuAreaInfo() : uGUIBase(1u, false), mpGUIRes(nullptr), mMode(MODE_GAMEMENU), mListMode(LIST_NORMAL), mFlowId(FLOW_NONE), mFlowIdNext(FLOW_NONE), mCmdResult(CMD_NONE), mRequestFlag(0u), mpObjMsgSection02(nullptr), mpObjMsgSection03(nullptr), mCursorOffset(0.0f), mpCtrl(nullptr), mpGUIPopCmd(nullptr), mpGUIAreaMaster(nullptr) {
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIMenuAreaInfo"), 0, false);
    setArcTag(rArchiveListArray::convTagId("uGUIAreaMaster"), 1, true);
    setOpenSE(35);
}

uGUIMenuAreaInfo::~uGUIMenuAreaInfo() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIMenuAreaInfo::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIMenuAreaInfo::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_AREADIARY_GUI"), 129u, 1473927593l))) != nullptr) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_MENUAREAINFO_RES_GMD", 0u)) {
                return loadGMDarc(getArcTag(0u), "RES_ID_POPTOP_SEL_RES_GMD", 1u);
            }
        }
    } else {
        if (loadGMDarc(getArcTag(0u), "RES_ID_MENUAREAINFO_RES_GMD", 0u)) {
            return loadGMDarc(getArcTag(0u), "RES_ID_POPTOP_SEL_RES_GMD", 1u);
        }
    }
    return false;
}

__attribute__((weak)) void uGUIMenuAreaInfo::setup() {
    DDON_STUB("uGUIMenuAreaInfo::setup")
    /* stub */
}

u32 uGUIMenuAreaInfo::evCtrlClose(cControl::Message* msg) {
    setInputEvent(68u);
    return 1;
}

void uGUIMenuAreaInfo::setupSectionMessage() {
    cGUIObjMessage* t0 = mpObjMsgSection02;
    if (mListMode == 1) {
        setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 8u), 0u, false);
        cGUIObjMessage* t1 = mpObjMsgSection03;
        setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 9u), 0u, false);
    } else {
        setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 5u), 0u, false);
        cGUIObjMessage* t2 = mpObjMsgSection03;
        setObjectMessage(static_cast<cGUIObject*>(t2), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 6u), 0u, false);
    }
}

__attribute__((weak)) void uGUIMenuAreaInfo::initScrollList() {
    DDON_STUB("uGUIMenuAreaInfo::initScrollList")
    /* stub */
}

u32 uGUIMenuAreaInfo::evCtrlDecide(cControl::Message* msg) {
    cListInfo* pInfo = getListInfo();
    if (pInfo != nullptr) {
        if (pInfo->mIsSelectEnable) {
            setInputEvent(66u);
            return 1;
        }
    }
    if (msg != nullptr) {
        msg->changeSE = 20;
    }
    return 0;
}

u32 uGUIMenuAreaInfo::evCtrlChangeList(cControl::Message* msg) {
    setInputEvent(69u);
    return 1;
}

u32 uGUIMenuAreaInfo::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 1;
}

void uGUIMenuAreaInfo::updateWait() {
    mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
    mGuide.uGUIBase::cReferenceUIBtnGuide::update();
    if ((mFlowId & 0xFFFFFFFEu) == 2) {
        mScrollList.uGUIBase::cScrollList::update(getDeltaTime());
    }
    if ((mFlowId - 4u) <= 2u) {
        updateAreaMaster();
    } else {
        if (mFlowId == 3) {
            if (mpGUIPopCmd == nullptr) {
                switch (mCmdResult) {
                    case 0:
                    {
                        setFlowId(2u);
                        break;
                    }
                    case 1:
                    {
                        setFlowId(4u);
                        break;
                    }
                    case 2:
                    {
                        setFlowId(5u);
                        break;
                    }
                    case 3:
                    {
                        setFlowId(6u);
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
            }
        }
    }
}

void uGUIMenuAreaInfo::kill() {
    if (mpGUIPopCmd != nullptr) {
        mpGUIPopCmd->kill();
        mpGUIPopCmd = nullptr;
    }
    if (mpGUIAreaMaster != nullptr) {
        mpGUIAreaMaster->kill();
        mpGUIAreaMaster = nullptr;
    }
    this->uGUIBase::kill();
}

void uGUIMenuAreaInfo::updatePtr() {
    if (mpGUIPopCmd != nullptr) {
        if (!mpGUIPopCmd->isEnable()) {
            mpGUIPopCmd = nullptr;
        }
    }
    if (mpGUIAreaMaster == nullptr) {
        return;
    }
    if (mpGUIAreaMaster->isEnable()) {
        return;
    }
    mpGUIAreaMaster = nullptr;
}

void uGUIMenuAreaInfo::moveInput() {
    if (mFlowId != 2) {
        return;
    }
    mCloseBtn.execute();
    mScrollList.executeCtrl();
    if (mpCtrl == nullptr) {
        return;
    }
    mpCtrl->execute();
}

void uGUIMenuAreaInfo::moveEvent() {
    if (mFlowId != FLOW_LIST) {
        return;
    }
    if (mScrollList.moveEvent()) {
        evAdjustCursor(false);
        mScrollList.getInputEvent();
        return;
    }
    switch (getInputEvent()) {
    case INPUTEVENT_DECIDE:
        mScrollList.setListPos(false);
        evAdjustCursor(false);
        evDecide();
        break;
    case INPUTEVENT_CANCEL:
        evCancel();
        break;
    case INPUTEVENT_CLOSE:
        evEnd();
        break;
    case INPUTEVENT_CHANGE_LIST:
        evChangeList();
        break;
    }
}

void uGUIMenuAreaInfo::updateAreaMaster() {
    if (mpGUIAreaMaster != nullptr) {
        if (mpGUIAreaMaster->mResult == RESULT_EXIT) {
            mpGUIAreaMaster->mEndType = 0;
            mpGUIAreaMaster->end();
            mpGUIAreaMaster = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
            if (mFlowId == 6) {
                mRequestFlag = mRequestFlag | 1u;
                mFlowIdNext = 2;
                setFlowId(1u);
                if ((mRequestFlag & 1u) != 0) {
                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIMenuAreaInfo::requestAreaBaseInfoList);
                        mServerCommandStatusRsv = 373;
                        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIMenuAreaInfo::callbackAreaBaseInfoList);
                        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                    } else {
                        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIMenuAreaInfo::requestAreaBaseInfoList);
                        mServerCommandStatus = 373;
                        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIMenuAreaInfo::callbackAreaBaseInfoList);
                        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                        mServerRno = 0;
                        mServerResult = 0;
                    }
                } else {
                    setFlowId(mFlowIdNext);
                }
            } else {
                setFlowId(2u);
            }
        }
    } else {
        mpGUIAreaMaster = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        if (mFlowId == 6) {
            mRequestFlag = mRequestFlag | 1u;
            mFlowIdNext = 2;
            setFlowId(1u);
            if ((mRequestFlag & 1u) != 0) {
                if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                    mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIMenuAreaInfo::requestAreaBaseInfoList);
                    mServerCommandStatusRsv = 373;
                    mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIMenuAreaInfo::callbackAreaBaseInfoList);
                    mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                } else {
                    mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIMenuAreaInfo::requestAreaBaseInfoList);
                    mServerCommandStatus = 373;
                    mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIMenuAreaInfo::callbackAreaBaseInfoList);
                    mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                    mServerRno = 0;
                    mServerResult = 0;
                }
            } else {
                setFlowId(mFlowIdNext);
            }
        } else {
            setFlowId(2u);
        }
    }
}

void uGUIMenuAreaInfo::updateExit() {
    end();
}

void uGUIMenuAreaInfo::setFlowId(u32 flow_id) {
    mFlowId = flow_id;
    if (mpCtrl != nullptr) {
        mpCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    mScrollList.setEnableKey(false);
    mGuide.clearGuide();
    switch (mFlowId) {
    case FLOW_LIST:
        if (mpCtrl != nullptr) {
            mpCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        mScrollList.setEnableKey(true);
        setupList();
        evAdjustCursor(true);
        setDraw(true);
        break;
    case FLOW_SUBMENU:
        setupSubMenu();
        setDraw(true);
        break;
    case FLOW_SPOT:
        setupAreaMaster(CMD_SPOT);
        setDraw(false);
        break;
    case FLOW_HISTORY:
        setupAreaMaster(CMD_HISTORY);
        setDraw(false);
        break;
    case FLOW_SUPPLIES:
        setupAreaMaster(CMD_SUPPLIES);
        setDraw(false);
        break;
    case FLOW_END:
        setNextFunc(&uGUIMenuAreaInfo::updateExit);
        break;
    default:
        break;
    }
}

void uGUIMenuAreaInfo::setupList() {
    const s32 old_pos = mScrollList.getListPos();
    mScrollList.clearInfo();
    const MtTypedArray<CDataAreaBaseInfo>& list = static_cast<sGUIExt*>(sGUI::getInstance())->mAreaPointList;
    MtTypedArray<cListInfo> sort_list;
    sort_list.setAutoDelete(false);
    for (u32 i = 0; i < list.length(); i++) {
        const CDataAreaBaseInfo* pData = list[i];
        if (pData == nullptr || pData->m_unAreaID == 0) {
            continue;
        }
        if (sQuestManagerExt::getInstance()->isWQUnreleasedArea(pData->m_unAreaID)) {
            continue;
        }
        bool isEnable = sGame::getInstance()->getCharData()->mCharData.mAreaMasterInfo.isAreaMasterTalked(pData->m_unAreaID);
        if (isEnable && pData->m_unAreaID == 12) {
            isEnable = sGame::getInstance()->getCharData()->isQuestEtcF(2);
        }
        cListInfo* pInfo = new (16u) cListInfo;
        pInfo->mAreaId = pData->m_unAreaID;
        pInfo->mLandId = sGame::getInstance()->getLandId(pInfo->mAreaId);
        pInfo->mRank = pData->m_unRank;
        pInfo->mIndex = sGame::getInstance()->getAreaIndexFromId(pInfo->mAreaId);
        pInfo->mCurrentPoint = pData->m_unCurrentPoint;
        pInfo->mNextPoint = pData->m_unNextPoint;
        pInfo->mWeekPoint = pData->m_unWeekPoint;
        pInfo->mClanPoint = pData->m_unClanAreaPoint;
        pInfo->mClanPointBorder = pData->m_unClanAreaPointBorder;
        pInfo->mIsCanRankUp = pData->m_bCanRankUp;
        pInfo->mIsSelectEnable = isEnable;
        pInfo->mIsReceivedSupplies = !pData->m_bCanReceiveSupply;
        sort_list.add(pInfo);
    }
    struct stSort {
        static bool sort(const cListInfo* pA, const cListInfo* pB, u32 param) {
            return pA->mIndex > pB->mIndex;
        }
    };
    sort_list.sort(stSort::sort, 0);
    s32 top = 0;
    const s32 offset = mVar.mParam_list_y;
    u32 land_id = 0;
    for (u32 i = 0; i < sort_list.length(); i++) {
        cListInfo* pInfo = sort_list[i];
        if (pInfo == nullptr) {
            continue;
        }
        s32 height = offset;
        if (pInfo->mLandId != land_id) {
            cHeaderInfo* pHeader = new (16u) cHeaderInfo;
            pHeader->mTopPos = static_cast<f32>(top);
            pHeader->mBottomPos = static_cast<f32>(top + offset);
            pHeader->mLandId = pInfo->mLandId;
            mScrollList.addVisualInfo(pHeader);
            land_id = pInfo->mLandId;
            height += offset;
        }
        pInfo->mTopPos = static_cast<f32>(top);
        top += height;
        pInfo->mBottomPos = static_cast<f32>(top);
        pInfo->mMouseBottomPos = pInfo->mBottomPos;
        pInfo->mMouseTopPos = pInfo->mBottomPos - static_cast<f32>(offset);
        mScrollList.addInfo(pInfo);
    }
    cGUIInstNull* pInstNullMask = static_cast<cGUIInstNull*>(getInstance(13, false));
    mScrollList.setupList(pInstNullMask, 2, 3, 4, old_pos, 0.0f, true);
    mScrollList.setMsgEventFunc(&uGUIMenuAreaInfo::evCtrlScrlMouseClick);
    setupSectionMessage();
    if (mMode == MODE_GAMEMENU) {
        mGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_DECIDE, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 51), nGUIExt::ICONTAGKB_2WAY, nullptr, false);
    }
    if (mMode == MODE_GAMEMENU || mMode == MODE_QUICKPARTY) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isBelongClan()) {
            mGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_X, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 49), nGUIExt::ICONTAGKB_2WAY, nullptr, false);
        }
    }
}

void uGUIMenuAreaInfo::setupSubMenu() {
    if (mpGUIPopCmd != nullptr) {
        mpGUIPopCmd->kill();
        mpGUIPopCmd = nullptr;
    }
    mpGUIPopCmd = createPopCmd01(false);
    
    if (mpGUIPopCmd != nullptr) {
        mpGUIPopCmd->addItem(this, getGMDMsg(9u, 1u), &uGUIMenuAreaInfo::callbackCmd01, nullptr, uGUIPopBase::MODE_DEFAULT, -1);
        mpGUIPopCmd->addItem(this, getGMDMsg(10u, 1u), &uGUIMenuAreaInfo::callbackCmd00, nullptr, uGUIPopBase::MODE_DEFAULT, -1);
    
        uGUIPopBase::MODE mode = uGUIPopBase::MODE_DISABLE;
        s32 error = 226;
    
        if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
            cListInfo* pInfo = getListInfo();
            if (pInfo == nullptr || pInfo->mIsReceivedSupplies) {
                error = 446;
            } else {
                mode = uGUIPopBase::MODE_DEFAULT;
            }
        }
    
        mpGUIPopCmd->addItem(this, getGMDMsg(62u, 1u), &uGUIMenuAreaInfo::callbackCmd02, nullptr, mode, error);
    }
    mCmdResult = CMD_NONE;
}

void uGUIMenuAreaInfo::setupAreaMaster(u32 mode) {
    s32 v0_0;
    if (mScrollList.mpVCtrl == nullptr) {
        v0_0 = 0;
    } else {
        v0_0 = mScrollList.mpVCtrl->getCurrentPos();
    }
    if (static_cast<unsigned int>(v0_0) < mScrollList.mInfoArray.mLength) {
        MtObject* v1_7 = mScrollList.mInfoArray.getBuffer()[v0_0];
        if (v1_7 != nullptr) {
            if (mpGUIAreaMaster != nullptr) {
                mpGUIAreaMaster->kill();
                mpGUIAreaMaster = nullptr;
            }
            uGUIAreaMaster* t0 = new (16u) uGUIAreaMaster;
            mpGUIAreaMaster = t0;
            cListInfo* pInfo = static_cast<cListInfo*>(v1_7);
            t0->setMenuMode(pInfo->mAreaId, mode);
            sUnit* t1 = sUnit::getInstance();
            t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUIAreaMaster), getUnitGroup());
            mpGUIAreaMaster->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
        }
    }
}

bool uGUIMenuAreaInfo::evCtrlScrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr && msg->reason == nGUIExt::MOUSE_LCLICK) {
        if (mFlowId == 2) {
            if (evCtrlDecide(msg) != 0) {
                return false;
            }
        }
    }
    return true;
}

u32 uGUIMenuAreaInfo::callbackCmd01(MtObject* pCaller, MtObject* pDummy) {
    mCmdResult = 2;
    return 0;
}

u32 uGUIMenuAreaInfo::callbackCmd00(MtObject* pCaller, MtObject* pDummy) {
    mCmdResult = 1;
    return 0;
}

u32 uGUIMenuAreaInfo::callbackCmd02(MtObject* pCaller, MtObject* pDummy) {
    mCmdResult = 3;
    return 0;
}

void uGUIMenuAreaInfo::evEnd() {
    setFlowId(7u);
}

__attribute__((weak)) void uGUIMenuAreaInfo::updateScrollListDisp(uGUIBase::cScrollListItemBase* pListItem, uGUIBase::cScrollListInfoBase* pListInfo, u32 Index) {
    DDON_STUB("uGUIMenuAreaInfo::updateScrollListDisp")
    /* stub */
}

void uGUIMenuAreaInfo::updateScrollListHide(uGUIBase::cScrollListItemBase* pListItem) {
    if (pListItem == nullptr) {
        return;
    }
    if (pListItem->mItemType == 2) {
        cListItem* pItem = static_cast<cListItem*>(pListItem);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgAreaName), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgAreaRank), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgAreaRankVal), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgNextPt), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgNextPtClass), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgWeeklyPt), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgWeeklyPtClass), "", 0u, false);
        if (!pItem->mCheck.mIsForbid) {
            pItem->mCheck.mCheck = false;
            pItem->mCheck.uGUIBase::cReferenceUICheckbox::_update();
        }
        if (pItem->mCheck.::uGUIBase::cSupportInstAnim::mpInstance != nullptr) {
            pItem->mCheck.::uGUIBase::cSupportInstAnim::mpInstance->cGUIInstance::setVisible(false);
        }
        cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pListItem->mpInstBase), false);
    } else {
        if (pListItem->mItemType == 1) {
            cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pListItem->mpInstBase), false);
        }
    }
}

bool uGUIMenuAreaInfo::requestAreaBaseInfoList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAreaPointList();
}

void uGUIMenuAreaInfo::callbackAreaBaseInfoList() {
    clearRequest(0u);
    requestServer(mFlowIdNext);
}

const MtDTI& uGUIMenuAreaInfo::getDTI() const {
    return uGUIMenuAreaInfo::DTI;
}

const MtDTI& uGUIMenuAreaInfo::cListInfo::getDTI() const {
    return uGUIMenuAreaInfo::cListInfo::DTI;
}

const MtDTI& uGUIMenuAreaInfo::cListItem::getDTI() const {
    return uGUIMenuAreaInfo::cListItem::DTI;
}

const MtDTI& uGUIMenuAreaInfo::cHeaderInfo::getDTI() const {
    return uGUIMenuAreaInfo::cHeaderInfo::DTI;
}

const MtDTI& uGUIMenuAreaInfo::cHeaderItem::getDTI() const {
    return uGUIMenuAreaInfo::cHeaderItem::DTI;
}

inline uGUIMenuAreaInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMenuAreaInfo::MyDTI uGUIMenuAreaInfo::DTI("uGUIMenuAreaInfo", &::uGUIBase::DTI, 7872ul, 0u, 0u);

inline uGUIMenuAreaInfo::cHeaderItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMenuAreaInfo::cHeaderItem::MyDTI uGUIMenuAreaInfo::cHeaderItem::DTI("uGUIMenuAreaInfo::cHeaderItem", &::uGUIBase::cScrollListItemBase::DTI, 96ul, 0u, 0u);

inline uGUIMenuAreaInfo::cHeaderInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMenuAreaInfo::cHeaderInfo::MyDTI uGUIMenuAreaInfo::cHeaderInfo::DTI("uGUIMenuAreaInfo::cHeaderInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

inline uGUIMenuAreaInfo::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMenuAreaInfo::cListItem::MyDTI uGUIMenuAreaInfo::cListItem::DTI("uGUIMenuAreaInfo::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 232ul, 0u, 0u);

inline uGUIMenuAreaInfo::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMenuAreaInfo::cListInfo::MyDTI uGUIMenuAreaInfo::cListInfo::DTI("uGUIMenuAreaInfo::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 80ul, 0u, 0u);

template MtTypedArray<uGUIMenuAreaInfo::cListInfo>::~MtTypedArray();

