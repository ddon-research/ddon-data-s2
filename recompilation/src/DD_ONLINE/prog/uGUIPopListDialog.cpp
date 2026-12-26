// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIPopListDialog.h"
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
#include "cItemParam.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIPopListDialog::getDTI() const {
    return uGUIPopListDialog::DTI;
}

void* uGUIPopListDialog::operator new(size_t sz, u32 align) {
    return uGUIPopListDialog::getAllocator()->memAlloc(sz, align, uGUIPopListDialog::DTI.getID());
}

uGUIPopListDialog::uGUIPopListDialog() : uGUIBase(1u, false), mpGUIRes(nullptr), mFlowId(FLOW_NONE), mIsDecide(false), mDefaultPos(0u), mMode(MODE_DECIDE_CANCEL), mVal0(0), mVal1(1), mMain(), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpButtonCtrl(nullptr), mpFunc(nullptr), mpFuncUnit(nullptr), mpFuncParam(nullptr), mSelect(SELECT_ID_NONE) {
    orBaseF(BASEF_WINDOW);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIPopListDialog"), 0u, false);
    mTempInfo.setAutoDelete(false);
}

uGUIPopListDialog::~uGUIPopListDialog() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
}

void uGUIPopListDialog::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIPopListDialog::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_LIST_GUI"), 129u, 1438575847l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIPopListDialog::setup() {
    DDON_STUB("uGUIPopListDialog::setup")
    /* stub */
}

void uGUIPopListDialog::kill() {
    if (mTempInfo.mLength != 0) {
        u32 v0_0 = mTempInfo.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mTempInfo.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mTempInfo.mpArray[i0_3];
                v1_0 = mTempInfo.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mTempInfo.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mTempInfo.mpArray));
    }
    mTempInfo.mpArray = nullptr;
    mTempInfo.mBufsiz = 0;
    mTempInfo.mLength = 0;
    this->uGUIBase::kill();
}

void uGUIPopListDialog::setText(MT_CTSTR pText, MT_CTSTR pAnalyze0, s32 val0, MT_CTSTR pAnalyze1, s32 val1) {
    mText = pText;
    mAnalyze0 = pAnalyze0;
    mAnalyze1 = pAnalyze1;
    mVal0 = val0;
    mVal1 = val1;
}

void uGUIPopListDialog::setItemList(const MtTypedArray<cItemParam>& item_list) {
    for (u32 i = 0; i < item_list.length(); i++) {
        const cItemParam* pParam = item_list[i];
        if (pParam != nullptr) {
            cListInfo* pInfo = new (16u) cListInfo;
            pInfo->mId = pParam->getItemNo();
            pInfo->mQuality = pParam->getCraftPlusParam();
            pInfo->mNum = pParam->getItemNum();
            mTempInfo.add(pInfo);
        }
    }
}

__attribute__((weak)) void uGUIPopListDialog::setFlowId(u32 flow_id) {
    DDON_STUB("uGUIPopListDialog::setFlowId")
    /* stub */
}

void uGUIPopListDialog::moveInput() {
    if (mFlowId != 1) {
        return;
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->execute();
    }
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->execute();
    }
    mList.mListCtrl.executeCtrl();
    if (mpDecideCtrl == nullptr) {
        return;
    }
    mpDecideCtrl->execute();
}

__attribute__((weak)) void uGUIPopListDialog::moveEvent() {
    DDON_STUB("uGUIPopListDialog::moveEvent")
    /* stub */
}

void uGUIPopListDialog::updateMove() {
    mList.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
    (&mList.mButton[0])->update();
    (&mList.mButton[1])->update();
}

void uGUIPopListDialog::updateExit() {
    end();
}

void uGUIPopListDialog::updateDecide() {
    setFlowId(3u);
}

void uGUIPopListDialog::setupText() {
    if (mMain.mpObjMsgText != nullptr) {
        if (mAnalyze0.length() != 0) {
            setMsgAnalyzerWork(0u, mAnalyze0.ptr());
        } else {
            setMsgAnalyzerWork(0u, mVal0);
        }
        if (mAnalyze1.length() != 0) {
            setMsgAnalyzerWork(1u, mAnalyze1.ptr());
        } else {
            setMsgAnalyzerWork(1u, mVal1);
        }
        MtFloat2 size = mMain.mpObjMsgText->getSize();
        size.y = 1024.0f;
        mMain.mpObjMsgText->setSize(size);
        setObjectMessage(mMain.mpObjMsgText, mText.ptr(), 0u, false);
        size.y = mMain.mpObjMsgText->getLineHeight(0u, 0u) * static_cast<f32>(mMain.mpObjMsgText->getLineNum(0u));
        mMain.mpObjMsgText->setSize(size);
    }
    mText = nullptr;
    mAnalyze0 = nullptr;
    mAnalyze1 = nullptr;
    const u32 line_num = cGUIUtility::getMsgLineNum(mMain.mpObjMsgText);
    if (line_num > 1) {
        const f32 add_size = static_cast<f32>((line_num - 1) * mVar.mParam_size_h);
        const f32 half_size = add_size * 0.5f;
        if (mMain.mpInstAnimText != nullptr) {
            mMain.mpInstAnimText->setPositionY(mMain.mpInstAnimText->getPositionY() - half_size);
        }
        addPos(mMain.mpObjTexTopLeft, -half_size);
        addPos(mMain.mpObjTexTopCenter, -half_size);
        addPos(mMain.mpObjTexTopRight, -half_size);
        addSize(mMain.mpObjTexCenterLeft, add_size);
        addSize(mMain.mpObjTexCenterCenter, add_size);
        addSize(mMain.mpObjTexCenterRight, add_size);
        addPos(mMain.mpObjTexBottomLeft, half_size);
        addPos(mMain.mpObjTexBottomCenter, half_size);
        addPos(mMain.mpObjTexBottomRight, half_size);
        if (mList.mpInstNull != nullptr) {
            mList.mpInstNull->setPositionY(mList.mpInstNull->getPositionY() + half_size);
        }
    }
}

__attribute__((weak)) void uGUIPopListDialog::setupList() {
    DDON_STUB("uGUIPopListDialog::setupList")
    /* stub */
}

__attribute__((weak)) void uGUIPopListDialog::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIPopListDialog::setupListItem")
    /* stub */
}

void uGUIPopListDialog::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsg), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgSub), "", 0u, false);
}

u32 uGUIPopListDialog::evCtrlDecide(cControl::Message* msg) {
    mIsDecide = mpButtonCtrl == nullptr || mpButtonCtrl->mCurrentPos == 0;
    const u32 se_id = mIsDecide ? 4 : 5;
    if (msg != nullptr) {
        msg->changeSE = se_id;
    }
    if (mIsDecide) {
        setInputEvent(INPUTEVENT_DECIDE);
    } else {
        setInputEvent(INPUTEVENT_CANCEL);
    }
    return 0;
}

u32 uGUIPopListDialog::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIPopListDialog::evCtrlAdjustButtonCursor(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

__attribute__((weak)) u32 uGUIPopListDialog::evCtrlMouseClick(cControl::Message* msg) {
    DDON_STUB("uGUIPopListDialog::evCtrlMouseClick")
    return {};
}

void uGUIPopListDialog::_setFunc(uGUIBase* pUnit, uGUIPopListDialog::DATA_FUNC pFunc, MtObject* pParam) {
    mpFunc = pFunc;
    mpFuncUnit = pUnit;
    mpFuncParam = pParam;
}

MtObject* uGUIPopListDialog::MyDTI::newInstance() const {
    return new (16u) uGUIPopListDialog;
}

uGUIPopListDialog::stList::stList() : mpObjPolyMask(static_cast<cGUIObjPolygon*>(nullptr)), mpInstNull(static_cast<cGUIInstNull*>(nullptr)) {
}

const MtDTI& uGUIPopListDialog::cListItem::getDTI() const {
    return uGUIPopListDialog::cListItem::DTI;
}

MtObject* uGUIPopListDialog::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIPopListDialog::cListItem;
}

const MtDTI& uGUIPopListDialog::cListInfo::getDTI() const {
    return uGUIPopListDialog::cListInfo::DTI;
}

MtObject* uGUIPopListDialog::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIPopListDialog::cListInfo;
}

inline uGUIPopListDialog::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopListDialog::MyDTI uGUIPopListDialog::DTI("uGUIPopListDialog", &::uGUIBase::DTI, 4736ul, 0u, 0u);

inline uGUIPopListDialog::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopListDialog::cListInfo::MyDTI uGUIPopListDialog::cListInfo::DTI("uGUIPopListDialog::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

inline uGUIPopListDialog::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopListDialog::cListItem::MyDTI uGUIPopListDialog::cListItem::DTI("uGUIPopListDialog::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 104ul, 0u, 0u);

template MtTypedArray<uGUIPopListDialog::cListInfo>::~MtTypedArray();

