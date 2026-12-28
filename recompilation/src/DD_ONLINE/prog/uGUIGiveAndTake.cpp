// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIGiveAndTake.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIUtility.h"
#include "cItemParam.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nCharacterData.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIPopDetail01.h"
#include "uGUIPopNumber01.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIGiveAndTake::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGiveAndTake::MyDTI uGUIGiveAndTake::DTI("uGUIGiveAndTake", &::uGUIBase::DTI, 14496ul, 0u, 0u);

inline uGUIGiveAndTake::cItemInfoList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGiveAndTake::cItemInfoList::MyDTI uGUIGiveAndTake::cItemInfoList::DTI("uGUIGiveAndTake::cItemInfoList", &::MtObject::DTI, 16ul, 0u, 0u);

inline uGUIGiveAndTake::cItemGiveList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGiveAndTake::cItemGiveList::MyDTI uGUIGiveAndTake::cItemGiveList::DTI("uGUIGiveAndTake::cItemGiveList", &::MtObject::DTI, 24ul, 0u, 0u);

inline uGUIGiveAndTake::cItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGiveAndTake::cItemList::MyDTI uGUIGiveAndTake::cItemList::DTI("uGUIGiveAndTake::cItemList", &::MtObject::DTI, 528ul, 0u, 0u);

MtObject* uGUIGiveAndTake::MyDTI::newInstance() const {
    return new (16u) uGUIGiveAndTake;
}

void* uGUIGiveAndTake::operator new(size_t sz, u32 align) {
    return uGUIGiveAndTake::getAllocator()->memAlloc(sz, align, uGUIGiveAndTake::DTI.getID());
}

MtObject* uGUIGiveAndTake::cItemInfoList::MyDTI::newInstance() const {
    return new (16u) uGUIGiveAndTake::cItemInfoList;
}

MtObject* uGUIGiveAndTake::cItemGiveList::MyDTI::newInstance() const {
    return new (16u) uGUIGiveAndTake::cItemGiveList;
}

void* uGUIGiveAndTake::cItemGiveList::operator new(size_t sz, u32 align) {
    return uGUIGiveAndTake::cItemGiveList::getAllocator()->memAlloc(sz, align, uGUIGiveAndTake::cItemGiveList::DTI.getID());
}

MtObject* uGUIGiveAndTake::cItemList::MyDTI::newInstance() const {
    return new (16u) uGUIGiveAndTake::cItemList;
}

uGUIGiveAndTake::uGUIGiveAndTake() : uGUIBase(5u, false), mpGUIRes(nullptr), mpGUIMsg(nullptr), mFlowId(FLOW_NONE), mMode(MODE_GIVE), mType(TYPE_TAKE), mBagF(BAGF_PLAYER | BAGF_WAREHOUSE), mBagRefF(BAGF_PLAYER), mCtrlFocus(CF_SELITEM), mRnoPopNumber(RNO_POPNUM_INIT), mEndParam(ENDPARAM_NONE), mPopNumberMax(0u), mSelectNum(0u), mpCtrl(nullptr), mpCtrlFoC(nullptr), mpCtrlItemList(nullptr), mpGUISystemMsg(nullptr), mpGUIPopNumber(nullptr), mpGUIPopDetail(nullptr), mSizeItemIcon(0.0f), mpInstNullSystemMsg(nullptr), mpInstNullPopNumber(nullptr), mpInstNullItemDetail(nullptr), mpInstNullBagPlayer(nullptr), mpInstNullBagWarehouse(nullptr), mpInstNullGiveWindowR(nullptr), mSleep(false) {
    mIsVisibleDetail = static_cast<sGUIExt*>(sGUI::getInstance())->isItemDetailVisibleDetail();
    mIsFirst = true;
    mItemInfoList.deleteAll(true);
    mItemInfoList.reserve(20u);
    mItemGiveList.deleteAll(true);
    orBaseF(BASEF_AAM | BASEF_WINDOW | BASEF_USE_ITEM_INFO);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIGiveAndTake"), 0u, false);
    setArcTag(rArchiveListArray::convTagId("uGUIPopNumber01"), 1u, true);
    setArcTag(rArchiveListArray::convTagId("uGUIPopDetail01"), 2u, true);
}

uGUIGiveAndTake::~uGUIGiveAndTake() {
    mItemInfoList.deleteAll(true);
    mItemGiveList.deleteAll(true);
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpGUIPopNumber != nullptr) {
        mpGUIPopNumber->kill();
        mpGUIPopNumber = nullptr;
    }
    if (mpGUIPopDetail != nullptr) {
        mpGUIPopDetail->kill();
        mpGUIPopDetail = nullptr;
    }
    if (mpGUIMsg != nullptr) {
        mpGUIMsg->release();
        mpGUIMsg = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
}

void uGUIGiveAndTake::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mMode", &mMode, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSleep", &mSleep, 0u, 0u);
}

bool uGUIGiveAndTake::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_TRANSFER_GUI"), 129u, 1436265763l))) == nullptr)) {
        return false;
    }
    if ((mpGUIMsg == nullptr) && ((mpGUIMsg = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GENERAL_HANDOVER_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIGiveAndTake::setup() {
    DDON_STUB("uGUIGiveAndTake::setup")
    /* stub */
}

u32 uGUIGiveAndTake::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 10;
    }
    setInputEvent(66u);
    return 1;
}

u32 uGUIGiveAndTake::evCtrlToggle(cControl::Message* msg) {
    if (mToggleBtnBagRef.mValueForbid == 2) {
        if (msg != nullptr) {
            msg->changeSE = 2;
        }
    } else {
        if (msg != nullptr) {
            msg->changeSE = 20;
        }
    }
    setInputEvent(73u);
    return evCtrlcReferenceUIToggleBtnSwitch(msg);
}

void uGUIGiveAndTake::resetItemIcon(bool bUpdate) {
    for (u32 i = 0; i < 20; i++) {
        cItemList& item = mItemList[i];
        item.mParam.init(0);
        item.mIcon.setEmpty();
    }
    if (mMode == MODE_TAKE) {
        for (u32 i = 0; i < mItemInfoList.length(); i++) {
            if (i >= 20) {
                break;
            }
            cItemInfoList* pInfo = mItemInfoList[i];
            if (pInfo != nullptr) {
                cItemList& item = mItemList[i];
                item.mParam.setItemNo(pInfo->mItemNo);
                item.mParam.setItemNum(pInfo->mItemNum);
                item.mIcon.setIconFromParam(&item.mParam);
            }
        }
    } else {
        u32 uIdx = 0;
        for (u32 i = 0; i < mItemInfoList.length(); i++) {
            cItemInfoList* pInfo = mItemInfoList[i];
            if (pInfo != nullptr) {
                if ((mBagRefF & BAGF_PLAYER) != 0) {
                    addItemFromBag(nCharacterData::ITEM_BAG_TYPE_PL, pInfo->mItemNo, uIdx);
                } else {
                    addItemFromBag(nCharacterData::ITEM_BAG_TYPE_EX_STORAGE, pInfo->mItemNo, uIdx);
                    addItemFromBag(nCharacterData::ITEM_BAG_TYPE_STORAGE, pInfo->mItemNo, uIdx);
                }
            }
        }
        if (mIsFirst && uIdx == 0 && (mBagRefF & BAGF_PLAYER) != 0 && (mBagF & BAGF_WAREHOUSE) != 0) {
            for (u32 i = 0; i < mItemInfoList.length(); i++) {
                cItemInfoList* pInfo = mItemInfoList[i];
                if (pInfo != nullptr) {
                    addItemFromBag(nCharacterData::ITEM_BAG_TYPE_EX_STORAGE, pInfo->mItemNo, uIdx);
                    addItemFromBag(nCharacterData::ITEM_BAG_TYPE_STORAGE, pInfo->mItemNo, uIdx);
                }
            }
            if (uIdx != 0) {
                mBagRefF = BAGF_WAREHOUSE;
                mToggleBtnBagRef.setValue(1);
            }
        }
    }
    if (mpCtrlItemList != nullptr) {
        mpCtrlItemList->setCurrentPos(0, false);
    }
    if (bUpdate) {
        updateDisp();
    }
    mIsFirst = false;
}

u32 uGUIGiveAndTake::evCtrlMove(cControl::Message* msg) {
    if (msg != nullptr) {
        u32 uCtrlFocusOld = mCtrlFocus;
        switch (mCtrlFocus) {
        case 0:
            if (msg->reason == 0) {
                mCtrlFocus = 2;
            } else if (msg->reason == 1) {
                mCtrlFocus = 1;
            }
            break;
        case 1:
            if (msg->reason == 0) {
                if (mpCtrlItemList != nullptr && mpCtrlItemList->mCurrentRow <= 0) {
                    mCtrlFocus = 0;
                }
            } else if (msg->reason == 1) {
                if (mpCtrlItemList != nullptr && static_cast<u32>(mpCtrlItemList->mCurrentRow) >= 3) {
                    mCtrlFocus = 2;
                }
            }
            break;
        case 2:
            if (msg->reason == 0) {
                mCtrlFocus = 1;
            } else if (msg->reason == 1) {
                mCtrlFocus = 0;
            }
            break;
        default:
            break;
        }
        if (mCtrlFocus != uCtrlFocusOld) {
            msg->changeSE = 2;
            setInputEvent(INPUTEVENT_MOVE);
        }
    }
    return 0;
}

u32 uGUIGiveAndTake::evCtrlFoCDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->current != 0) {
            msg->changeSE = 10;
            setInputEvent(66u);
            return 1;
        } else {
            if (mMode != 0) {
                msg->changeSE = 4;
                setInputEvent(69u);
                return 1;
            } else {
                return evCtrlItemTakeAllDecide(msg);
            }
        }
    } else {
        return 0;
    }
}

u32 uGUIGiveAndTake::evCtrlFoCMove(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 2;
    }
    setInputEvent(70u);
    return 0;
}

u32 uGUIGiveAndTake::evCtrlMouseClick(cControl::Message* msg) {
    if (msg == nullptr) {
        return 0;
    }
    if (mFlowId != 3) {
        return 0;
    }
    if (msg->pSender == mpCtrlFoC) {
        mCtrlFocus = 2;
        setupCtrl();
        updateDisp();
        return evCtrlFoCDecide(msg);
    } else if (msg->pSender == mpCtrlItemList) {
        mCtrlFocus = 1;
        setupCtrl();
        updateDisp();
        const u32 ret = evCtrlItemListDecide(msg);
        if (ret == 0) {
            if (mpCtrlItemList != nullptr && mpCtrlItemList->getCurrentPos() != mpCtrlItemList->getOldPos()) {
                evCtrlItemListMove(msg);
            }
        }
    }
    return 0;
}

u32 uGUIGiveAndTake::evCtrlItemListDecide(cControl::Message* msg) {
    if (mMode == 0 || msg == nullptr) {
        return 0;
    }
    if (msg->current >= 20) {
        return 0;
    }
    cItemList& item = mItemList[msg->current];
    const u32 id = item.mParam.getItemNo();
    const u32 num = item.mParam.getItemNum();
    if (id == 0 || num == 0) {
        return 0;
    }
    mPopNumberMax = num;
    if (mType == 1) {
        cItemInfoList* pInfo = getItemInfoFromItemId(id);
        if (pInfo != nullptr) {
            mPopNumberMax = mPopNumberMax > pInfo->mItemNum ? pInfo->mItemNum : mPopNumberMax;
        }
    }
    if (mPopNumberMax == 0) {
        return 0;
    }
    msg->changeSE = 4;
    setInputEvent(0x47);
    return 1;
}

u32 uGUIGiveAndTake::evCtrlItemListMove(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 2;
    }
    setInputEvent(72u);
    return 0;
}

void uGUIGiveAndTake::updateDisp() {
    setDraw(true);
    mGuide.setVisible(mCtrlFocus == 0);
    mToggleBtnBagRef.setFocus(mCtrlFocus == 0);
    const bool isSelectButton = mCtrlFocus == 2;
    const bool isSelectFinish = mpCtrlFoC == nullptr || mpCtrlFoC->getCurrentPos() == 0;
    mBtnFinish.setFocus(isSelectButton && isSelectFinish);
    mBtnCancel.setFocus(isSelectButton && !isSelectFinish);
    hideDetail();
    u32 uCurrentIdx = mpCtrlItemList != nullptr ? mpCtrlItemList->getCurrentPos() : 0;
    for (u32 i = 0; i < 20; i++) {
        cItemList& item = mItemList[i];
        const bool isFocus = mCtrlFocus == 1 && uCurrentIdx == i;
        const bool isEnable = item.mParam.getItemNo() != 0 && item.mParam.getItemNum() != 0;
        if (isEnable) {
            item.mIcon.setIconFromParam(&item.mParam);
            if (isFocus) {
                mSelectItem.init(0);
                mSelectItem.copyParam(&item.mParam);
                setDrawDetail(mSelectItem);
            }
        } else {
            item.mIcon.setEmpty();
        }
        item.mIcon.setFocus(isFocus);
    }
}

void uGUIGiveAndTake::setFlowId(u32 uFlowId) {
    mFlowId = uFlowId;
    if (mpCtrl != nullptr) {
        mpCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpCtrlFoC != nullptr) {
        mpCtrlFoC->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpCtrlItemList != nullptr) {
        mpCtrlItemList->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    mGuide.clearGuide();
    static_cast<sGUIExt*>(sGUI::getInstance())->clearPointerGuideMsg();
    switch (mFlowId) {
    case FLOW_INIT:
        setNextFunc(&uGUIGiveAndTake::updateInit);
        break;
    case FLOW_SLEEP:
        setDraw(false);
        hideDetail();
        mGuide.setVisible(false);
        mToggleBtnBagRef.setFocus(false);
        mBtnFinish.setFocus(false);
        mBtnCancel.setFocus(false);
        for (u32 i = 0; i < 20; i++) {
            mItemList[i].mIcon.setFocus(false);
        }
        mCtrlFocus = CF_SELITEM;
        if (mpCtrlFoC != nullptr) {
            mpCtrlFoC->setCurrentPos(0, false);
        }
        if (mpCtrlItemList != nullptr) {
            mpCtrlItemList->setCurrentPos(0, false);
        }
        setNextFunc(&uGUIGiveAndTake::updateSleep);
        break;
    case FLOW_WAIT:
        checkAllDelivery();
        setupCtrl();
        updateDisp();
        setNextFunc(&uGUIGiveAndTake::updateWait);
        break;
    case FLOW_CANCEL_DIALOG:
        setNextFunc(&uGUIGiveAndTake::updateWaitCancelDialog);
        break;
    case FLOW_FINISH_DIALOG:
        setNextFunc(&uGUIGiveAndTake::updateWaitFinishDialog);
        break;
    case FLOW_POP_NUM:
        setNextFunc(&uGUIGiveAndTake::updateWaitPopNumber);
        break;
    case FLOW_END:
        setNextFunc(&uGUIGiveAndTake::updateExit);
        break;
    }
}

void uGUIGiveAndTake::kill() {
    this->uGUIBase::kill();
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpGUIPopNumber != nullptr) {
        mpGUIPopNumber->kill();
        mpGUIPopNumber = nullptr;
    }
    if (mpGUIPopDetail != nullptr) {
        mpGUIPopDetail->kill();
        mpGUIPopDetail = nullptr;
    }
    if (mpGUIMsg != nullptr) {
        mpGUIMsg->release();
        mpGUIMsg = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIGiveAndTake::updatePtr() {
    if (mpGUISystemMsg != nullptr) {
        if (!mpGUISystemMsg->isEnable()) {
            mpGUISystemMsg = nullptr;
        }
    }
    if (mpGUIPopNumber != nullptr) {
        if (!mpGUIPopNumber->isEnable()) {
            mpGUIPopNumber = nullptr;
        }
    }
    if (mpGUIPopDetail == nullptr) {
        return;
    }
    if (mpGUIPopDetail->isEnable()) {
        return;
    }
    mpGUIPopDetail = nullptr;
}

void uGUIGiveAndTake::move() {
    this->uGUIBase::move();
    if (mFlowId <= 6u) {
        if (((122u >> (mFlowId & 31u)) & 1u) != 0) {
            (&mBtnFinish)->update();
            (&mBtnCancel)->update();
            mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
            mGuide.uGUIBase::cReferenceUIBtnGuide::update();
            mItemList[0].mIcon.uGUIBase::cReferenceUIIconItem::update();
            mItemList[1].mIcon.uGUIBase::cReferenceUIIconItem::update();
            mItemList[2].mIcon.uGUIBase::cReferenceUIIconItem::update();
            mItemList[3].mIcon.uGUIBase::cReferenceUIIconItem::update();
            mItemList[4].mIcon.uGUIBase::cReferenceUIIconItem::update();
            mItemList[5].mIcon.uGUIBase::cReferenceUIIconItem::update();
            mItemList[6].mIcon.uGUIBase::cReferenceUIIconItem::update();
            mItemList[7].mIcon.uGUIBase::cReferenceUIIconItem::update();
            mItemList[8].mIcon.uGUIBase::cReferenceUIIconItem::update();
            mItemList[9].mIcon.uGUIBase::cReferenceUIIconItem::update();
            mItemList[10].mIcon.uGUIBase::cReferenceUIIconItem::update();
            mItemList[11].mIcon.uGUIBase::cReferenceUIIconItem::update();
            mItemList[12].mIcon.uGUIBase::cReferenceUIIconItem::update();
            mItemList[13].mIcon.uGUIBase::cReferenceUIIconItem::update();
            mItemList[14].mIcon.uGUIBase::cReferenceUIIconItem::update();
            mItemList[15].mIcon.uGUIBase::cReferenceUIIconItem::update();
            mItemList[16].mIcon.uGUIBase::cReferenceUIIconItem::update();
            mItemList[17].mIcon.uGUIBase::cReferenceUIIconItem::update();
            mItemList[18].mIcon.uGUIBase::cReferenceUIIconItem::update();
            mItemList[19].mIcon.uGUIBase::cReferenceUIIconItem::update();
        }
    }
    if (!mSleep) {
        return;
    }
    if (mFlowId != 2) {
        setFlowId(2u);
    }
}

void uGUIGiveAndTake::adjustScale() {
    const f32 fScaleRate = getScaleForDefaultResolution(1.0f);
    setInstanceScale(this->mpInstNullBase, fScaleRate);
    if (this->mpGUIPopDetail) {
        MtVector2 pos = getInstanceScreenPos(this->mpInstNullItemDetail, getPos());
        this->mpGUIPopDetail->setPos(MtVector3(pos, 0.0f));
    }
    if (this->mpGUIPopNumber) {
        MtVector3 pos = getInstancePositionRoot(this->mpInstNullPopNumber, nullptr);
        this->mpGUIPopNumber->setPos(pos);
    }
}

void uGUIGiveAndTake::moveInput() {
    if (mFlowId != 3) {
        return;
    }
    mCloseBtn.execute();
    if (mpCtrl != nullptr) {
        mpCtrl->execute();
    }
    if (mpCtrlFoC != nullptr) {
        mpCtrlFoC->execute();
    }
    if (mpCtrlItemList != nullptr) {
        mpCtrlItemList->execute();
    }
    mToggleBtnBagRef.execute();
}

void uGUIGiveAndTake::moveEvent() {
    switch (getInputEvent() - 66u) {
        case 0:
        {
            if (mMode != 0) {
                createDialog(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 20u));
                setFlowId(4u);
                updateDisp();
            } else {
                createDialog(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 14u));
                setFlowId(4u);
                updateDisp();
            }
            break;
        }
        case 1:
        {
            setupCtrl();
            updateDisp();
            break;
        }
        case 2:
        {
            mEndParam = 1;
            setFlowId(7u);
            break;
        }
        case 3:
        {
            if (mMode != 0) {
                if (mItemGiveList.mLength != 0) {
                    createDialog(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 21u));
                    setFlowId(5u);
                    updateDisp();
                } else {
                    createDialog(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 23u));
                    setFlowId(5u);
                    updateDisp();
                }
            } else {
                createDialog(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 18u));
                setFlowId(5u);
                updateDisp();
            }
            break;
        }
        case 4:
        {
            updateDisp();
            break;
        }
        case 5:
        {
            mRnoPopNumber = 0;
            setFlowId(6u);
            updateDisp();
            break;
        }
        case 6:
        {
            updateDisp();
            break;
        }
        case 7:
        {
            mCtrlFocus = 0;
            if (mToggleBtnBagRef.mValue != 0) {
                mBagRefF = 2;
                if (mMode == 1) {
                    resetItemIcon(false);
                    setupCtrl();
                    updateDisp();
                } else {
                    setupCtrl();
                    updateDisp();
                }
            } else {
                mBagRefF = 1;
                if (mMode == 1) {
                    resetItemIcon(false);
                    setupCtrl();
                    updateDisp();
                } else {
                    setupCtrl();
                    updateDisp();
                }
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUIGiveAndTake::createDialog(MT_CTSTR msg) {
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->exitGUI();
    }
    mpGUISystemMsg = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    mpGUISystemMsg = new (16u) uGUISystemMsg(0u, 0u, false);
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->setText(msg, -1);
        mpGUISystemMsg->setMode(2u);
        mpGUISystemMsg->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
        mpGUISystemMsg->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
        mpGUISystemMsg->setDefaultChoicePos(1, -1);
        mpGUISystemMsg->setCancelChoicePos(1, -1);
        mpGUISystemMsg->setPointerPosPrio(getNextBasePointerPriority());
        if (mpInstNullSystemMsg != nullptr) {
            mpGUISystemMsg->setPos(mpInstNullSystemMsg->mMat.pos());
        }
        sUnit* t0 = sUnit::getInstance();
        t0->addBottom(static_cast<MOVE_LINE>(t0->getNextMoveLineId(getMoveLine())), mpGUISystemMsg, getUnitGroup());
        mpGUISystemMsg->setBasePointerPriority(getNextBasePointerPriority(), 0u);
    }
}

void uGUIGiveAndTake::setupCtrl() {
    if (mpCtrl != nullptr) {
        mpCtrl->mCtrlF = mpCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    if (mpCtrlFoC != nullptr) {
        mpCtrlFoC->mCtrlF = mpCtrlFoC->mCtrlF | 8u;
    }
    if (mpCtrlItemList != nullptr) {
        mpCtrlItemList->mCtrlF = mpCtrlItemList->mCtrlF | 8u;
    }
    mGuide.clearGuide();
    static_cast<sGUIExt*>(sGUI::getInstance())->clearPointerGuideMsg();
    if (mCtrlFocus != 2) {
        if (mCtrlFocus != 1) {
            if (mCtrlFocus == 0) {
                if (mToggleBtnBagRef.mValueForbid > 1) {
                    mGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_TOGGLE);
                }
                if (mpCtrlItemList != nullptr) {
                    mpCtrlItemList->setCurrentPos(0, false);
                }
            }
        } else {
            if (mpGUIPopDetail != nullptr) {
                if (mpGUIPopDetail->isVisible()) {
                    if (static_cast<int>(mpGUIPopDetail->mRefPageDot.mDispPageNum) > 1) {
                        mGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_INFO_RU);
                    }
                }
            }
            if (mpCtrlItemList != nullptr) {
                mpCtrlItemList->mCtrlF = mpCtrlItemList->mCtrlF & 0xFFFFFFF7u;
            }
        }
    } else {
        if (mpCtrlFoC != nullptr) {
            mpCtrlFoC->mCtrlF = mpCtrlFoC->mCtrlF & 0xFFFFFFF7u;
        }
        if (mpCtrlItemList != nullptr) {
            mpCtrlItemList->setCurrentPos(15, false);
        }
    }
}

void uGUIGiveAndTake::addItemInfo(u32 uItemNo, u32 uItemNum) {
    if (mItemInfoList.size() >= ITEMLIST_NUM) {
        return;
    }
    
    cItemInfoList* pInfo = new (16u) cItemInfoList;
    if (pInfo != nullptr) {
        pInfo->mItemNo = uItemNo;
        pInfo->mItemNum = uItemNum;
        mItemInfoList.add(pInfo);
    }
}

void uGUIGiveAndTake::resetItemInfo() {
    mItemGiveList.deleteAll(true);
    mItemInfoList.deleteAll(true);
    for (u32 i = 0; i < 20; i++) {
        cItemList& item = mItemList[i];
        item.mParam.init(0);
        item.mIcon.setEmpty();
    }
}

void uGUIGiveAndTake::updateInit() {
    if ((mBagF & 1u) != 0) {
        mBagRefF = 1;
        mToggleBtnBagRef.setValue(static_cast<u8>(0));
    }
    mIsFirst = true;
    resetItemIcon(true);
    setFlowId(3u);
}

void uGUIGiveAndTake::updateSleep() {
    if (!mSleep) {
        mResult = RESULT_NONE;
        setFlowId(1u);
    }
}

void uGUIGiveAndTake::updateWait() {
    if (mCtrlFocus == 0) {
        mToggleBtnBagRef.uGUIBase::cReferenceUIToggleBtn::update();
    }
    updateDetail();
}

void uGUIGiveAndTake::updateWaitCancelDialog() {
    if (mpGUISystemMsg == nullptr) {
        mItemGiveList.deleteAll(true);
        mEndParam = mMode == 0 ? 2 : 4;
        setFlowId(7);
        return;
    }
    if (mpGUISystemMsg->mResult != RESULT_EXIT) {
        return;
    }
    switch (mpGUISystemMsg->getChoicePos(-1)) {
    case 0:
        mItemGiveList.deleteAll(true);
        mEndParam = mMode == 0 ? 2 : 4;
        setFlowId(7);
        break;
    case 1:
        setFlowId(3);
        break;
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->exitGUI();
    }
    mpGUISystemMsg = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
}

void uGUIGiveAndTake::updateWaitFinishDialog() {
    if (mpGUISystemMsg == nullptr) {
        mEndParam = mMode != MODE_TAKE ? 4 : 2;
        setFlowId(FLOW_END);
        return;
    }
    if (mpGUISystemMsg->getResult() != RESULT_EXIT) {
        return;
    }
    switch (mpGUISystemMsg->getChoicePos(-1)) {
    case 0:
        if (mMode == MODE_TAKE) {
            mItemInfoList.deleteAll(true);
            mEndParam = 1;
            setFlowId(FLOW_END);
        } else if (mItemGiveList.length() == 0) {
            mItemGiveList.deleteAll(true);
            mEndParam = 4;
            setFlowId(FLOW_END);
        } else {
            mEndParam = 3;
            setFlowId(FLOW_END);
        }
        break;
    case 1:
        setFlowId(FLOW_WAIT);
        break;
    default:
        break;
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->exitGUI();
    }
    mpGUISystemMsg = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
}

void uGUIGiveAndTake::updateWaitPopNumber() {
    switch (mRnoPopNumber) {
        case RNO_POPNUM_INIT:
            static_cast<sGUIExt*>(sGUI::getInstance())->clearPointerGuideMsg();
            for (u32 i = 0; i < 20; i++) {
                mItemList[i].mIcon.setFocus(false);
            }
            mSelectNum = 0;
            if (mpGUIPopNumber != nullptr) {
                mpGUIPopNumber->exitGUI();
            }
            mpGUIPopNumber = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
            mpGUIPopNumber = new (16u) uGUIPopNumber01();
            if (mpGUIPopNumber != nullptr) {
                mpGUIPopNumber->setBasePointerPriority(getNextBasePointerPriority(), 1);
                mpGUIPopNumber->setMaxNum(mPopNumberMax);
                mpGUIPopNumber->setNum(mPopNumberMax);
                mpGUIPopNumber->setDefaultDecide(true);
                sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpGUIPopNumber, getUnitGroup());
                mpGUIPopNumber->setBasePointerPriority(getNextBasePointerPriority(), 0);
            }
            mRnoPopNumber = RNO_POPNUM_WAIT;
            break;
        case RNO_POPNUM_WAIT:
            if (mpGUIPopNumber == nullptr) {
                mRnoPopNumber = RNO_POPNUM_END;
                break;
            }
            if (mpGUIPopNumber->mResult == RESULT_EXIT) {
                mRnoPopNumber = RNO_POPNUM_END;
                mSelectNum = mpGUIPopNumber->getNum();
                if (mpGUIPopNumber->isDecideEnd() && mSelectNum != 0) {
                    const u32 index = mpCtrlItemList != nullptr ? mpCtrlItemList->getCurrentPos() : 0;
                    if (index < 20) {
                        cItemList& item = mItemList[index];
                        const u32 now_num = item.mParam.getItemNum();
                        if (now_num >= mSelectNum) {
                            item.mParam.setItemNum(now_num - mSelectNum);
                            mRnoPopNumber = RNO_POPNUM_CHKNUM;
                        }
                    }
                }
                if (mpGUIPopNumber != nullptr) {
                    mpGUIPopNumber->exitGUI();
                }
                mpGUIPopNumber = nullptr;
                static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
            }
            break;
        case RNO_POPNUM_CHKNUM: {
            const u32 index = mpCtrlItemList != nullptr ? mpCtrlItemList->getCurrentPos() : 0;
            if (index < 20) {
                cItemList& item = mItemList[index];
                if (mMode == MODE_TAKE) {
                    const nCharacterData::ITEM_BAG_TYPE bag_type = static_cast<nCharacterData::ITEM_BAG_TYPE>(mBagRefF & 1);
                    sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(bag_type);
                    if (pBag != nullptr) {
                        if (pBag->getItemAddMaxNum(item.mParam.getItemNo()) < mSelectNum) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getMsg(17), 1, nullptr, nullptr, 0, 0, true);
                        }
                    }
                } else {
                    cItemGiveList* pGive = getGiveItemFromUIDPtr(item.mParam.getUID());
                    if (pGive != nullptr) {
                        pGive->mItemNum += mSelectNum;
                    } else {
                        pGive = new (16u) cItemGiveList;
                        if (pGive != nullptr) {
                            pGive->mItemUID = item.mParam.getUID();
                            pGive->mItemNum = mSelectNum;
                            mItemGiveList.add(pGive);
                        }
                    }
                    cItemInfoList* pInfo = getItemInfoFromItemId(item.mParam.getItemNo());
                    if (pInfo != nullptr) {
                        pInfo->mItemNum -= mSelectNum;
                    }
                }
            }
            mRnoPopNumber = RNO_POPNUM_END;
            break;
        }
        case RNO_POPNUM_END:
            mRnoPopNumber = RNO_POPNUM_INIT;
            setFlowId(FLOW_WAIT);
            break;
    }
}

void uGUIGiveAndTake::updateExit() {
    end();
}

void uGUIGiveAndTake::updateDetail() {
    bool isMouseOver = false;
    if (mpCtrlItemList != nullptr && mpCtrlItemList->isMouseOver()) {
        const s32 pos = mpCtrlItemList->getMouseOverPos();
        if (pos >= 0 && pos < 20u) {
            cItemList& item = mItemList[pos];
            if (item.mParam.getItemNo() != 0) {
                if (item.mParam.getItemNo() != mDrawItem.getItemNo() || item.mParam.getUID() != mDrawItem.getUID()) {
                    setDrawDetail(item.mParam);
                }
                isMouseOver = true;
            }
        }
    }
    if (!isMouseOver) {
        if (mSelectItem.getItemNo() != 0) {
            if (mSelectItem.getItemNo() != mDrawItem.getItemNo() || mSelectItem.getUID() != mDrawItem.getUID()) {
                setDrawDetail(mSelectItem);
            }
        } else {
            hideDetail();
        }
    }
    if (mpGUIPopDetail != nullptr) {
        mpGUIPopDetail->setDraw(true);
    }
}

void uGUIGiveAndTake::setDrawDetail(const cItemParam& param) {
    if (!mIsVisibleDetail) {
        return;
    }
    if (mpGUIPopDetail == nullptr) {
        if ((mpGUIPopDetail = new (16u) uGUIPopDetail01(static_cast<uGUIBase*>(this), false)) != nullptr) {
            sUnit* t1 = sUnit::getInstance();
            t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUIPopDetail), getUnitGroup());
            mpGUIPopDetail->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
            mpGUIPopDetail->mIsDraw = false;
            if (mpGUIPopDetail != nullptr) {
                mDrawItem.init(0u);
                mDrawItem.copyParam(&param);
                uGUIPopDetail01* t2 = mpGUIPopDetail;
                t2->setItemParam(&mDrawItem, sItemManager::getInstance()->getItemParam(mDrawItem.getItemNo()), nCharacterData::EQUIP_SLOT_TYPE_START);
            }
        }
    } else {
        mDrawItem.init(0u);
        mDrawItem.copyParam(&param);
        uGUIPopDetail01* t2 = mpGUIPopDetail;
        t2->setItemParam(&mDrawItem, sItemManager::getInstance()->getItemParam(mDrawItem.getItemNo()), nCharacterData::EQUIP_SLOT_TYPE_START);
    }
}

u32 uGUIGiveAndTake::evCtrlItemTakeAllDecide(cControl::Message* msg) {
    bool isEmpty = false;
    MtTypedArray<sItemManager::cItemList> list;
    MtTypedArray<sItemManager::cItemList> dummy;
    list.setAutoDelete(true);
    dummy.setAutoDelete(true);
    for (u32 i = 0; i < mItemInfoList.length(); i++) {
        cItemInfoList* pInfo = mItemInfoList[i];
        if (pInfo != nullptr && pInfo->mItemNo != 0 && pInfo->mItemNum != 0) {
            sItemManager::cItemList* pChkList = new (16u) sItemManager::cItemList;
            if (pChkList != nullptr) {
                pChkList->setItemNo(pInfo->mItemNo);
                pChkList->setItemNum(pInfo->mItemNum);
                list.add(pChkList);
            }
        }
    }
    const nCharacterData::ITEM_BAG_TYPE bag_type = static_cast<nCharacterData::ITEM_BAG_TYPE>(mBagRefF & 1);
    isEmpty = sItemManager::getInstance()->isEmptyItemAdd(bag_type, list, dummy);
    if (!isEmpty) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getMsg(17), 1, nullptr, nullptr, 0, 0, true);
        if (msg != nullptr) {
            msg->changeSE = 20;
        }
        setInputEvent(INPUTEVENT_NOT_SELECT);
        return 0;
    } else {
        if (msg != nullptr) {
            msg->changeSE = 4;
        }
        setInputEvent(INPUTEVENT_DECIDE_ALL_RECEIVE);
        return 1;
    }
}

void uGUIGiveAndTake::addItemFromBag(nCharacterData::ITEM_BAG_TYPE bagType, u32 uItemId, u32& uIndex) {
    if (uIndex >= 20) {
        return;
    }
    sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(bagType);
    if (pBag == nullptr) {
        return;
    }
    u32 uBagIndex = 0;
    while (pBag->searchItemToSetStartIndex(uItemId, &uBagIndex)) {
        cItemParam* pItemParam = pBag->getItemParam(uBagIndex++);
        if (pItemParam == nullptr) {
            continue;
        }
        if (pItemParam->getEquipCharID() != 0) {
            continue;
        }
        cItemList& item = mItemList[uIndex++];
        item.mParam.init(0);
        item.mParam.copyParam(pItemParam);
        item.mIcon.setIconFromParam(pItemParam);
        cItemGiveList* pGive = getGiveItemFromUIDPtr(item.mParam.getUID());
        if (pGive != nullptr) {
            const u32 num = item.mParam.getItemNum();
            item.mParam.setItemNum(num > pGive->mItemNum ? num - pGive->mItemNum : 0);
        }
        if (uIndex >= 20) {
            break;
        }
    }
}

const MtDTI& uGUIGiveAndTake::getDTI() const {
    return uGUIGiveAndTake::DTI;
}

const MtDTI& uGUIGiveAndTake::cItemList::getDTI() const {
    return uGUIGiveAndTake::cItemList::DTI;
}

const MtDTI& uGUIGiveAndTake::cItemGiveList::getDTI() const {
    return uGUIGiveAndTake::cItemGiveList::DTI;
}

const MtDTI& uGUIGiveAndTake::cItemInfoList::getDTI() const {
    return uGUIGiveAndTake::cItemInfoList::DTI;
}

template MtTypedArray<uGUIGiveAndTake::cItemGiveList>::~MtTypedArray();

template MtTypedArray<uGUIGiveAndTake::cItemInfoList>::~MtTypedArray();

