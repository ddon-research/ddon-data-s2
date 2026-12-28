// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIPopFilter.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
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
#include "../../XFramework/uCoord.h"
#include "uGUIBase.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uGUIPopFilter::MyDTI::newInstance() const {
    return new (16u) uGUIPopFilter("");
}

void* uGUIPopFilter::operator new(size_t sz, u32 align) {
    return uGUIPopFilter::getAllocator()->memAlloc(sz, align, uGUIPopFilter::DTI.getID());
}

MtObject* uGUIPopFilter::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIPopFilter::cListItem;
}

MtObject* uGUIPopFilter::cData::MyDTI::newInstance() const {
    return new (16u) cData;
}

uGUIPopFilter::uGUIPopFilter(MT_CTSTR title) : uGUIsMenuBase(0u, false) {
    mpGUIRes = nullptr;
    mpInstNull = nullptr;
    mSize = MtSize::Zero;
    mSizeOld = MtSize::Zero;
    mListSizeY = 0.0f;
    mAdjustSize = true;
    mRefresh = false;
    mBtnCtrl = false;
    mWindowTitle = title;
    mWindowTitleId = -1;
    mBtnTitle1 = "";
    mBtnTitleId1 = -1;
    mBtnTitle2 = "";
    mBtnTitleId2 = -1;
    mWarning = "";
    mWarningId = -1;
    mCheckBox.clear(true);
    mNumBox.clear(true);
    mPullDown.clear(true);
    mWaitReq = false;
    mNotClose = false;
    mpButtonCtrl = nullptr;
    mpClickCtrl = nullptr;
    mpHCtrl = nullptr;
    mDecide = false;
    mCancel = false;
    mBtnPos = 0u;
    mIsPullDownWakeup = false;
    mSelectJob = 0u;
    mPullDownOfs = 0.0f;
    mCheckNum = -1;
    for (u32 i = 0; i < BTN_NUM; i++) {
        mIsEnable[i] = true;
    }
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIPopFilter"), 0u, false);
    setOpenSE(39u);
}

uGUIPopFilter::~uGUIPopFilter() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mCheckBox.mLength != 0) {
        u32 v0_0 = mCheckBox.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mCheckBox.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mCheckBox.mpArray[i0_3];
                v1_0 = mCheckBox.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mCheckBox.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCheckBox.mpArray));
    }
    mCheckBox.mpArray = nullptr;
    mCheckBox.mBufsiz = 0;
    mCheckBox.mLength = 0;
    if (mNumBox.mLength != 0) {
        u32 v3_0 = mNumBox.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mNumBox.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mNumBox.mpArray[i3_3];
                v4_0 = mNumBox.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mNumBox.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNumBox.mpArray));
    }
    mNumBox.mpArray = nullptr;
    mNumBox.mBufsiz = 0;
    mNumBox.mLength = 0;
    if (mPullDown.mLength != 0) {
        u32 v6_0 = mPullDown.mLength;
        unsigned int i6_3 = 0;
        u32 v7_0;
        for (;;) {
            if (mPullDown.mpArray[i6_3] == nullptr) {
                v7_0 = v6_0;
            } else {
                delete mPullDown.mpArray[i6_3];
                v7_0 = mPullDown.mLength;
            }
            if ((i6_3 + 1u) < v7_0) {
                v6_0 = v7_0;
                i6_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mPullDown.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mPullDown.mpArray));
    }
    mPullDown.mpArray = nullptr;
    mPullDown.mBufsiz = 0;
    mPullDown.mLength = 0;
}

bool uGUIPopFilter::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_FILTER"), 129u, 1477029345l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_POP_FILTER_GMD", 0u);
}

__attribute__((weak)) void uGUIPopFilter::setup() {
    DDON_STUB("uGUIPopFilter::setup")
    /* stub */
}

void uGUIPopFilter::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    pInfoBase = mList.mListCtrl.getInfo(index);
    pItemBase = mList.mListCtrl.getItem(index);
    if (pItemBase == nullptr || pInfoBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    cData* pInfo = static_cast<cData*>(pInfoBase);
    setupListItem(pItem, pInfo, index, false);
}

void uGUIPopFilter::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    if (pItemBase->mpInstBase != nullptr) {
        pItemBase->mpInstBase->setVisible(false);
    }
    setVisibleRef(static_cast<cListItem*>(pItemBase), false);
}

u32 uGUIPopFilter::evCtrlDecide(cControl::Message* msg) {
    u32 input_event = INPUTEVENT_DECIDE;
    if (mpButtonCtrl != nullptr) {
        if (mBtnCtrl != true) {
            if (getRefType(-1) == REF_NUMBOX) {
                input_event = INPUTEVENT_NONE;
            }
        }
        setInputEvent(input_event);
    }
    return 0;
}

u32 uGUIPopFilter::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIPopFilter::evCtrlUp(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUIPopFilter::evCtrlDown(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

u32 uGUIPopFilter::evCtrlStart(cControl::Message* msg) {
    if (getRefType(-1) == REF_NUMBOX) {
        setInputEvent(INPUTEVENT_NUMBOX_START);
    }
    return 1;
}

u32 uGUIPopFilter::evCtrlNumBoxMoveL(cControl::Message* msg) {
    if (mBtnCtrl != true) {
        switch (getRefType(-1)) {
        case REF_NUMBOX:
        case REF_ICON:
            setInputEvent(INPUTEVENT_NUMBOX_MOVE_L);
            break;
        }
    } else {
        evCtrlAdjustCursor(msg);
    }
    return 1;
}

u32 uGUIPopFilter::evCtrlNumBoxMoveR(cControl::Message* msg) {
    if (mBtnCtrl != true) {
        switch (getRefType(-1)) {
        case REF_NUMBOX:
        case REF_ICON:
            setInputEvent(INPUTEVENT_NUMBOX_MOVE_R);
            break;
        }
    } else {
        evCtrlAdjustCursor(msg);
    }
    return 1;
}

u32 uGUIPopFilter::evCtrlBtnClick(cControl::Message* msg) {
    setWindowActive(true);
    s32 pos = -1;
    switch (msg->mouse_hit_id) {
    case CLICK_CANCEL:
        return evCtrlCancel(msg);
    case CLICK_DECIDE:
        mBtnCtrl = true;
        mpHCtrl->setCurrentPos(0, false);
        break;
    case CLICK_RESET:
        pos = getRefIndex(REF_RESET);
        if (pos < 0) {
            return 0;
        }
        break;
    case CLICK_ICON_00:
    case CLICK_ICON_01:
    case CLICK_ICON_02:
    case CLICK_ICON_03:
    case CLICK_ICON_04:
    case CLICK_ICON_05:
    case CLICK_ICON_06:
    case CLICK_ICON_07:
    case CLICK_ICON_08:
    case CLICK_ICON_09:
        mSelectJob = msg->mouse_hit_id - CLICK_ICON_00;
        pos = getRefIndex(REF_ICON);
        if (pos < 0) {
            return 0;
        }
        mBtnCtrl = false;
        break;
    default:
        if (msg->mouse_hit_id >= CLICK_REF) {
            pos = msg->mouse_hit_id - CLICK_REF;
            mBtnCtrl = false;
        }
        break;
    }
    if (pos >= 0) {
        uGUIBase::cVerticalList* pCtrl = mList.mListCtrl.getCtrl();
        if (pCtrl != nullptr) {
            pCtrl->setCurrentPos(pos, false);
        }
    }
    if (getRefType(-1) == REF_NUMBOX) {
        if (msg->click_vol == 0) {
            return evCtrlNumBoxMoveL(msg);
        } else if (msg->click_vol == 1) {
            return evCtrlNumBoxMoveR(msg);
        } else if (msg->click_vol == 2) {
            return evCtrlStart(msg);
        }
    }
    evCtrlDecide(msg);
    return 0;
}

void uGUIPopFilter::setWindowTitle(MT_CTSTR title) {
    if ((*title) == 0) {
        return;
    }
    setObjectMessage(getObjectFromId(getInstance(5u, false), 2u), title, 0u, false);
    mWindowTitle = title;
}

void uGUIPopFilter::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    mList.mListCtrl.clearInfo();
    if (mData.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mData.mpArray));
    }
    mData.mpArray = nullptr;
    mData.mLength = 0;
    mData.mBufsiz = 0;
}

void uGUIPopFilter::updateInit() {
    cHorizontalList* t0 = mpHCtrl;
    if (t0 != nullptr) {
        s32 t1 = t0->getCurrentPos();
        if (t1 == 1) {
            (&mBtn[0])->setFocus(false);
            unsigned long t3 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 3184);
            unsigned long t7 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 3184)) + 120);
            (&mBtn[1])->setFocus(true);
            createList();
            updateWait();
            mBtnCtrl = false;
            cHorizontalList* t10 = mpHCtrl;
            if (t10 != nullptr) {
                unsigned char t11 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t10) + 3132);
                t10->mCtrlF = t10->mCtrlF & 0xFFFFFFF7u;
                mList.mListCtrl.setEnableKey(false);
                mList.mListCtrl.clearCursorFocus();
                uGUIBase* t14 = mList.mListCtrl.mpOwner;
                if (t14 != nullptr) {
                    u32 t15 = t14->getBasePointerPriority();
                    mList.mListCtrl.mIsAutoDispPointer = false;
                    mList.mListCtrl.mPointerPrio = t15;
                } else {
                    mList.mListCtrl.mIsAutoDispPointer = false;
                    mList.mListCtrl.mPointerPrio = 10;
                }
            } else {
                mList.mListCtrl.setEnableKey(false);
                mList.mListCtrl.clearCursorFocus();
                uGUIBase* t14 = mList.mListCtrl.mpOwner;
                if (t14 != nullptr) {
                    u32 t15 = t14->getBasePointerPriority();
                    mList.mListCtrl.mIsAutoDispPointer = false;
                    mList.mListCtrl.mPointerPrio = t15;
                } else {
                    mList.mListCtrl.mIsAutoDispPointer = false;
                    mList.mListCtrl.mPointerPrio = 10;
                }
            }
        } else {
            if (t1 == 0) {
                (&mBtn[0])->setFocus(true);
                unsigned long t5 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 3184);
                unsigned long t7 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 3184)) + 120);
                (&mBtn[1])->setFocus(false);
                createList();
                updateWait();
                mBtnCtrl = false;
                cHorizontalList* t10 = mpHCtrl;
                if (t10 != nullptr) {
                    unsigned char t11 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t10) + 3132);
                    t10->mCtrlF = t10->mCtrlF & 0xFFFFFFF7u;
                    mList.mListCtrl.setEnableKey(false);
                    mList.mListCtrl.clearCursorFocus();
                    uGUIBase* t14 = mList.mListCtrl.mpOwner;
                    if (t14 != nullptr) {
                        u32 t15 = t14->getBasePointerPriority();
                        mList.mListCtrl.mIsAutoDispPointer = false;
                        mList.mListCtrl.mPointerPrio = t15;
                    } else {
                        mList.mListCtrl.mIsAutoDispPointer = false;
                        mList.mListCtrl.mPointerPrio = 10;
                    }
                } else {
                    mList.mListCtrl.setEnableKey(false);
                    mList.mListCtrl.clearCursorFocus();
                    uGUIBase* t14 = mList.mListCtrl.mpOwner;
                    if (t14 != nullptr) {
                        u32 t15 = t14->getBasePointerPriority();
                        mList.mListCtrl.mIsAutoDispPointer = false;
                        mList.mListCtrl.mPointerPrio = t15;
                    } else {
                        mList.mListCtrl.mIsAutoDispPointer = false;
                        mList.mListCtrl.mPointerPrio = 10;
                    }
                }
            } else {
                createList();
                updateWait();
                mBtnCtrl = false;
                cHorizontalList* t10 = mpHCtrl;
                if (t10 != nullptr) {
                    unsigned char t11 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t10) + 3132);
                    t10->mCtrlF = t10->mCtrlF & 0xFFFFFFF7u;
                    mList.mListCtrl.setEnableKey(false);
                    mList.mListCtrl.clearCursorFocus();
                    uGUIBase* t14 = mList.mListCtrl.mpOwner;
                    if (t14 != nullptr) {
                        u32 t15 = t14->getBasePointerPriority();
                        mList.mListCtrl.mIsAutoDispPointer = false;
                        mList.mListCtrl.mPointerPrio = t15;
                    } else {
                        mList.mListCtrl.mIsAutoDispPointer = false;
                        mList.mListCtrl.mPointerPrio = 10;
                    }
                } else {
                    mList.mListCtrl.setEnableKey(false);
                    mList.mListCtrl.clearCursorFocus();
                    uGUIBase* t14 = mList.mListCtrl.mpOwner;
                    if (t14 != nullptr) {
                        u32 t15 = t14->getBasePointerPriority();
                        mList.mListCtrl.mIsAutoDispPointer = false;
                        mList.mListCtrl.mPointerPrio = t15;
                    } else {
                        mList.mListCtrl.mIsAutoDispPointer = false;
                        mList.mListCtrl.mPointerPrio = 10;
                    }
                }
            }
        }
    } else {
        (&mBtn[0])->setFocus(true);
        unsigned long t5 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 3184);
        unsigned long t7 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 3184)) + 120);
        (&mBtn[1])->setFocus(false);
        createList();
        updateWait();
        mBtnCtrl = false;
        cHorizontalList* t10 = mpHCtrl;
        if (t10 != nullptr) {
            unsigned char t11 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t10) + 3132);
            t10->mCtrlF = t10->mCtrlF & 0xFFFFFFF7u;
            mList.mListCtrl.setEnableKey(false);
            mList.mListCtrl.clearCursorFocus();
            uGUIBase* t14 = mList.mListCtrl.mpOwner;
            if (t14 != nullptr) {
                u32 t15 = t14->getBasePointerPriority();
                mList.mListCtrl.mIsAutoDispPointer = false;
                mList.mListCtrl.mPointerPrio = t15;
            } else {
                mList.mListCtrl.mIsAutoDispPointer = false;
                mList.mListCtrl.mPointerPrio = 10;
            }
        } else {
            mList.mListCtrl.setEnableKey(false);
            mList.mListCtrl.clearCursorFocus();
            uGUIBase* t14 = mList.mListCtrl.mpOwner;
            if (t14 != nullptr) {
                u32 t15 = t14->getBasePointerPriority();
                mList.mListCtrl.mIsAutoDispPointer = false;
                mList.mListCtrl.mPointerPrio = t15;
            } else {
                mList.mListCtrl.mIsAutoDispPointer = false;
                mList.mListCtrl.mPointerPrio = 10;
            }
        }
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopFilter::updateWait);
}

void uGUIPopFilter::createList() {
    if (mWindowTitleId >= 0) {
        mWindowTitle = getGMDMsg(mWindowTitleId, 0);
    }
    setWindowTitle(mWindowTitle);
    if (mBtnTitleId1 >= 0) {
        mBtnTitle1 = getGMDMsg(mBtnTitleId1, 0);
    }
    if (mBtnTitleId2 >= 0) {
        mBtnTitle2 = getGMDMsg(mBtnTitleId2, 0);
    }
    setBtnTitle(mBtnTitleId1, mBtnTitleId2);
    mListSizeY = 0.0f;
    for (u32 i = 0; i < mData.length(); ++i) {
        cData* data = mData[i];
        if (data->mSetup != true) {
            createReference(i);
        }
        if (data->mVisible) {
            cListItem& list = mList.mList[i];
            f32 size = 0.0f;
            f32 tsize = 0.0f;
            if (list.mpInstMsgHeader != nullptr && data->mTitle == TITLE_U) {
                cGUIUtility::setPosY(list.mpInstMsgHeader, mListSizeY);
                cGUIUtility::setVisible(list.mpInstMsgHeader, true);
                tsize = static_cast<f32>(getVariableInitParamS32FromId(0xa));
            }
            size = tsize;
            switch (data->mType) {
            case REF_CHECKBOX:
                size = tsize + static_cast<f32>(getVariableInitParamS32FromId(0xd));
                mCheckBox[data->mRefIndex]->setForbid(!data->mEnable, mCheckBox[data->mRefIndex]->isCheck());
                if (data->mGrayOut && list.mpMsgObj != nullptr) {
                    const MtColor color = data->mEnable ? sGUIExt::FONT_COLOR_DEFAULT : MtColor(80, 80, 80);
                    setMessageColor(list.mpMsgObj, color);
                }
                break;
            case REF_NUMBOX:
                size = tsize + static_cast<f32>(getVariableInitParamS32FromId(0xc));
                mNumBox[data->mRefIndex]->setEnable(data->mEnable);
                break;
            case REF_ICON:
                size = tsize + static_cast<f32>(getVariableInitParamS32FromId(0xb));
                break;
            case REF_PULLDOWN:
                size = tsize + static_cast<f32>(getVariableInitParamS32FromId(0xe));
                mPullDown[data->mRefIndex]->setForbid(!data->mEnable, -1);
                break;
            case REF_RESET:
                size = tsize + static_cast<f32>(getVariableInitParamS32FromId(0xf));
                mResetBtn.setEnable(!data->mEnable);
                break;
            default:
                break;
            }
            data->mTopPos = mListSizeY;
            data->mBottomPos = mListSizeY + size;
            data->mMouseTopPos = mListSizeY + tsize;
            cGUIUtility::setPosY(list.mpInstNull, data->mMouseTopPos);
            cGUIUtility::setVisible(list.mpInstNull, true);
            mListSizeY += size;
            if (list.mpInstMsgHeader != nullptr && data->mTitle == TITLE_D) {
                cGUIUtility::setPosY(list.mpInstMsgHeader, mListSizeY);
                mListSizeY += static_cast<f32>(getVariableInitParamS32FromId(0xa));
            }
        }
    }
    mRefresh = true;
}

__attribute__((weak)) void uGUIPopFilter::updateWait() {
    DDON_STUB("uGUIPopFilter::updateWait")
    /* stub */
}

void uGUIPopFilter::updateWakeUp() {
    u32 idx = getCtrlPos(mList.mListCtrl.getCtrl());
    if (mPullDown[mData[idx]->mRefIndex]->mState == uGUIBase::cReferenceUIPullDown::STATE_NONE) {
        f32 listY = cGUIUtility::getPosY(mMain.mpInstScrool);
        listY += mPullDownOfs;
        cGUIUtility::setPosY(mMain.mpInstScrool, listY);
        mPullDownOfs = 0.0f;
        mIsPullDownWakeup = false;
        setNextFunc(&uGUIPopFilter::updateWait);
    } else {
        mList.mList[idx].mpInstNull->setPriority(1u);
    }
    mPullDown[mData[idx]->mRefIndex]->update();
}

void uGUIPopFilter::updateNone() {
    if (mWaitReq != true) {
        mDecide = false;
        setNextFunc(&uGUIPopFilter::updateWait);
    }
}

void uGUIPopFilter::updateExit() {
    end();
}

void uGUIPopFilter::moveInput() {
    if (mWaitReq) {
        return;
    }
    if (mBtnCtrl) {
        if (mpHCtrl != nullptr) {
            mpHCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        mList.mListCtrl.setEnableKey(false);
    } else {
        mList.mListCtrl.setEnableKey(true);
    }
    u32 num = mNumBox.length();
    for (u32 i = 0; i < num; i++) {
        mNumBox[i]->moveInput();
    }
    if (isExistEditNumBox()) {
        return;
    }
    num = mPullDown.length();
    mIsPullDownWakeup = false;
    for (u32 i = 0; i < num; i++) {
        mPullDown[i]->execute();
        if (mPullDown[i]->isWakeup()) {
            mIsPullDownWakeup = true;
            return;
        }
    }
    mList.mListCtrl.executeCtrl();
    mBtn[0].update();
    mBtn[1].update();
    mResetBtn.update();
    if (isWindowActive()) {
        if (mpButtonCtrl != nullptr) {
            mpButtonCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
    }
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->execute();
    }
    if (mpHCtrl != nullptr) {
        mpHCtrl->execute();
    }
    if (mpClickCtrl != nullptr) {
        mpClickCtrl->execute();
    }
}

void uGUIPopFilter::moveEvent() {
    if (mWaitReq) {
        return;
    }
    if (mList.mListCtrl.moveEvent()) {
        switch (mList.mListCtrl.getInputEvent()) {
        case INPUTEVENT_SCROLLLIST_UP:
        case INPUTEVENT_SCROLLLIST_DOWN:
        case INPUTEVENT_SCROLLLIST_DECIDE_OUTSIDE:
            evAdjustCursor();
            break;
        }
    }
    for (u32 i = 0; i < mNumBox.length(); i++) {
        mNumBox[i]->moveEvent();
    }
    for (u32 i = 0; i < mPullDown.length(); i++) {
        mPullDown[i]->moveEvent();
    }
    for (u32 i = 0; i < mNumBox.length(); i++) {
        uGUIBase::cReferenceUINumBox* numbox = mNumBox[i];
        if (numbox->getMode() != numbox->getModeOld() && numbox->getModeOld() == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
            onChangeNumBox();
            break;
        }
    }
    if (mBtnCtrl) {
        uGUIBase::cVerticalList* pCtrl = mList.mListCtrl.getCtrl();
        bool toList = false;
        if (pCtrl != nullptr) {
            switch (getInputEvent()) {
            case INPUTEVENT_UP:
                pCtrl->setCurrentPos(mList.mListCtrl.length() - 1, false);
                toList = true;
                break;
            case INPUTEVENT_DOWN:
                pCtrl->setCurrentPos(0, false);
                toList = true;
                break;
            }
            if (toList) {
                mBtnCtrl = false;
                mList.mListCtrl.setListPos(false);
                mList.mListCtrl.setEnableKey(true);
                pCtrl->setTrgLoop(false);
                clearButtonCursor();
                mList.mListCtrl.setAutoDispPointer(true);
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2);
                mSelectJob = 0;
                return;
            }
        }
    } else {
        u32 nowPos = mList.mListCtrl.getCurrentPos();
        u32 oldPos = mList.mListCtrl.getOldPos();
        bool toBtn = false;
        switch (getInputEvent()) {
        case INPUTEVENT_SCROLLLIST_DOWN:
            if (nowPos == oldPos && nowPos + 1 == mList.mListCtrl.length()) {
                toBtn = true;
            }
            break;
        case INPUTEVENT_SCROLLLIST_UP:
            if (nowPos == oldPos && nowPos == 0) {
                toBtn = true;
            }
            break;
        }
        if (toBtn) {
            mBtnCtrl = true;
            mList.mListCtrl.clearCursorFocus();
            mList.mListCtrl.setEnableKey(false);
            mList.mListCtrl.setAutoDispPointer(false);
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2);
            evAdjustCursor();
            return;
        }
    }
    if (mBtnCtrl) {
        resetItemNum(mpHCtrl, 2, -1);
    } else if (getRefType(-1) == REF_ICON) {
        resetItemNum(mpHCtrl, 10, -1);
    }
    switch (getInputEvent()) {
    case INPUTEVENT_DECIDE:
        evDecide();
        break;
    case INPUTEVENT_CANCEL:
    case INPUTEVENT_START_BTN:
        evCancel();
        break;
    case INPUTEVENT_ADJUST:
        evAdjustCursor();
        break;
    case INPUTEVENT_NUMBOX_START:
        evNumBoxStart();
        break;
    case INPUTEVENT_SCROLLLIST_LEFT:
    case INPUTEVENT_NUMBOX_MOVE_L:
        evNumBoxMoveL();
        break;
    case INPUTEVENT_SCROLLLIST_RIGHT:
    case INPUTEVENT_NUMBOX_MOVE_R:
        evNumBoxMoveR();
        break;
    }
}

void uGUIPopFilter::onChangeNumBox() {
    if (getRefType(-1) == REF_NUMBOX) {
        u32 pos = getCtrlPos(mList.mListCtrl.getCtrl());
        if (mData[pos]->mAttr & ATTR_MAX) {
            u32 minindex = mData[pos]->mExtindex;
            uGUIBase::cReferenceUINumBox* numbox = mNumBox[mData[minindex]->mRefIndex];
            const s32 max = mNumBox[mData[pos]->mRefIndex]->getNum();
            const s32 min = numbox->getNum();
            if (min > max) {
                numbox->setNum(max);
            }
        }
        if (mData[pos]->mAttr & ATTR_MIN) {
            u32 maxindex = mData[pos]->mExtindex;
            uGUIBase::cReferenceUINumBox* numbox = mNumBox[mData[maxindex]->mRefIndex];
            const s32 max = numbox->getNum();
            const s32 min = mNumBox[mData[pos]->mRefIndex]->getNum();
            if (max < min) {
                numbox->setNum(min);
            }
        }
    }
}

void uGUIPopFilter::evDecide() {
    if (mBtnCtrl) {
        const u32 hCtrl = mpHCtrl != nullptr ? mpHCtrl->getCurrentPos() : 0;
        if (hCtrl == 0) {
            if (!mBtn[BTN_0].isEnable()) {
                return;
            }
            mDecide = true;
        } else {
            mCancel = true;
        }
        if (mNotClose) {
            if (mDecide) {
                setNextFunc(&uGUIPopFilter::updateNone);
                mWaitReq = true;
                return;
            }
        }
        setNextFunc(&uGUIPopFilter::updateExit);
    } else {
        const u32 pos = getCtrlPos(mList.mListCtrl.getCtrl());
        const u32 ref = mData[pos]->mRefIndex;
        switch (getRefType(-1)) {
        case REF_PULLDOWN:
            mPullDown[ref]->wakeup();
            mList.mList[pos].mpInstNull->setPriority(1);
            break;
        case REF_CHECKBOX:
            if (isCheckNum() || mCheckBox[ref]->isCheck()) {
                mCheckBox[ref]->reverseCheck();
                if (mData[pos]->mAttr & ATTR_ALL) {
                    if (mCheckBox[ref]->isCheck()) {
                        setAllJob(true, mData[pos]->mExtindex);
                    } else {
                        mData[mData[pos]->mExtindex]->mJob = 0;
                    }
                }
            }
            break;
        case REF_ICON:
            if (mData[pos]->mJob & (1 << cGUIUtility::GetValidJobId(mSelectJob))) {
                mData[pos]->mJob &= ~(1 << cGUIUtility::GetValidJobId(mSelectJob));
            } else {
                mData[pos]->mJob |= 1 << cGUIUtility::GetValidJobId(mSelectJob);
            }
            if (mData[pos]->mAttr & ATTR_ALL) {
                const u32 refindex = mData[mData[pos]->mExtindex]->mRefIndex;
                if (refindex < mCheckBox.length()) {
                    mCheckBox[refindex]->setCheck(allJobCheck(mData[pos]->mJob));
                }
            }
            break;
        case REF_RESET:
            resetParam();
            break;
        }
    }
}

void uGUIPopFilter::evNumBoxMoveL() {
    switch (getRefType(-1)) {
    case REF_NUMBOX: {
        u32 pos = getCtrlPos(mList.mListCtrl.getCtrl());
        uGUIBase::cReferenceUINumBox* ref = mNumBox[mData[pos]->mRefIndex];
        if (ref != nullptr) {
            ref->pushLArrow(-1);
            onChangeNumBox();
        }
        break;
    }
    case REF_ICON:
        evJobL();
        break;
    }
}

void uGUIPopFilter::evNumBoxMoveR() {
    switch (getRefType(-1)) {
    case REF_NUMBOX: {
        u32 pos = getCtrlPos(mList.mListCtrl.getCtrl());
        uGUIBase::cReferenceUINumBox* ref = mNumBox[mData[pos]->mRefIndex];
        if (ref != nullptr) {
            ref->pushRArrow(1);
            onChangeNumBox();
        }
        break;
    }
    case REF_ICON:
        evJobR();
        break;
    }
}

__attribute__((weak)) void uGUIPopFilter::createReference(u32 idx) {
    DDON_STUB("uGUIPopFilter::createReference")
    /* stub */
}

void uGUIPopFilter::setAllJob(bool allon, u32 idx) {
    u32 bit = 0;
    if (allon) {
        for (u32 i = 0; i < 10; i++) {
            bit |= 1u << cGUIUtility::GetValidJobId(i);
        }
    }
    mData[idx]->mJob = bit;
}

void uGUIPopFilter::resetParam() {
    for (u32 i = 0; i < mData.length(); ++i) {
        cData* data = mData[i];
        const u32 refindex = data->mRefIndex;
        switch (data->mType) {
        case REF_CHECKBOX:
            if (refindex < mCheckBox.length()) {
                mCheckBox[refindex]->setCheck(data->mDefault != 0);
            }
            break;
        case REF_NUMBOX:
            if (refindex < mNumBox.length()) {
                uGUIBase::cReferenceUINumBox* ref = mNumBox[refindex];
                ref->setNum(data->mDefault);
            }
            break;
        case REF_ICON:
            data->mJob = data->mDefault;
            break;
        case REF_PULLDOWN:
            if (refindex < mPullDown.length()) {
                uGUIBase::cReferenceUIPullDown* ref = mPullDown[refindex];
                ref->setIdx(data->mDefault);
            }
            break;
        }
    }
}

void uGUIPopFilter::setVisibleRef(uGUIPopFilter::cListItem* pItem, bool visible) {
    if (pItem != nullptr) {
        switch (pItem->mType) {
        case REF_CHECKBOX:
            if (pItem->mRefIndex < mCheckBox.length()) {
                mCheckBox[pItem->mRefIndex]->setVisible(visible);
            }
            break;
        case REF_NUMBOX:
            if (pItem->mRefIndex < mNumBox.length()) {
                mNumBox[pItem->mRefIndex]->setVisible(visible);
            }
            break;
        case REF_ICON:
            for (u32 i = 0; i < 10; ++i) {
                pItem->mRefIconJob[i].setVisible(visible);
            }
            break;
        case REF_PULLDOWN:
            if (pItem->mRefIndex < mPullDown.length()) {
                mPullDown[pItem->mRefIndex]->setVisible(visible);
            }
            break;
        case REF_RESET:
            mResetBtn.setVisible(visible);
            break;
        }
    }
}

void uGUIPopFilter::setWindowTitle(s32 id) {
    mWindowTitleId = id;
    mRefresh = true;
}

void uGUIPopFilter::setBtnTitle(MT_CTSTR btitle1, MT_CTSTR btitle2) {
    if ((*btitle1) != 0) {
        mBtnTitle1 = btitle1;
        mBtn[0].setMessage(btitle1);
    }
    if ((*btitle2) == 0) {
        return;
    }
    mBtnTitle2 = btitle2;
    mBtn[1].setMessage(btitle2);
}

void uGUIPopFilter::editRefName(u32 idx, MtString str) {
    if (mData.mLength >= idx) {
        static_cast<cData*>(mData.getBuffer()[static_cast<int>(idx)])->mRefNameStr.format("%s", str.ptr());
        static_cast<cData*>(mData.getBuffer()[static_cast<int>(idx)])->mRefName = static_cast<cData*>(mData.getBuffer()[static_cast<int>(idx)])->mRefNameStr.ptr();
    }
}

bool uGUIPopFilter::addCheckBox(MT_CTSTR name, s32 def, MT_CTSTR title, uGUIPopFilter::TITLE_PRE style) {
    return addReference(REF_CHECKBOX, def, title, style, 0, 0, name, ATTR_NONE);
}

bool uGUIPopFilter::addReference(uGUIPopFilter::REF_TYPE type, s32 def, MT_CTSTR str, uGUIPopFilter::TITLE_PRE style, s32 max, s32 min, MT_CTSTR name, uGUIPopFilter::ATTR_BIT bit) {
    if (type >= REF_MAX) {
        return false;
    }
    if (mData.length() >= 20) {
        return false;
    }
    cData* data = new (16u) cData;
    if (data != nullptr) {
        data->mAttr = bit;
        data->mDefault = def;
        data->mMax = max;
        data->mMin = min;
        data->mType = type;
        data->mTitle = style;
        data->mEnable = true;
        data->mVisible = true;
        data->mSetup = false;
        data->mJob = def;
        data->mRefId = -1;
        data->mTitleId = -1;
        data->mTitleName = str;
        data->mRefName = name;
        mData.add(data);
        mRefresh = true;
        return true;
    }
    return false;
}

bool uGUIPopFilter::addCheckBox(s32 nameid, s32 def, s32 titleid, uGUIPopFilter::TITLE_PRE style) {
    return addReference(REF_CHECKBOX, def, titleid, style, nameid, 0, 0, ATTR_NONE);
}

bool uGUIPopFilter::addReference(uGUIPopFilter::REF_TYPE type, s32 def, s32 titleid, uGUIPopFilter::TITLE_PRE style, s32 nameid, s32 max, s32 min, uGUIPopFilter::ATTR_BIT bit) {
    if (type >= REF_MAX) {
        return false;
    }
    if (mData.length() >= 20) {
        return false;
    }
    cData* data = new (16u) cData;
    if (data != nullptr) {
        data->mAttr = bit;
        data->mDefault = def;
        data->mMax = max;
        data->mMin = min;
        data->mType = type;
        data->mTitle = style;
        data->mEnable = true;
        data->mVisible = true;
        data->mSetup = false;
        data->mJob = def;
        data->mRefId = nameid;
        data->mTitleId = titleid;
        data->mTitleName = "";
        data->mRefName = "";
        mData.add(data);
        mRefresh = true;
        return true;
    }
    return false;
}

void uGUIPopFilter::setCheckBoxTitle(u32 idx, s32 titleid, s32 val) {
    if (mData.length() >= idx) {
        if (mData[idx]->mType == REF_CHECKBOX) {
            mData[idx]->mTitleId = titleid;
            mData[idx]->mTitleVal = val;
            mRefresh = true;
        }
    }
}

bool uGUIPopFilter::addNumBox(s32 def, s32 max, s32 min, MT_CTSTR name, MT_CTSTR title, uGUIPopFilter::TITLE_PRE style) {
    return addReference(REF_NUMBOX, def, title, style, max, min, name, ATTR_NONE);
}

bool uGUIPopFilter::addPullDown(s32 def, MT_CTSTR title, s32 listsize, uGUIPopFilter::TITLE_PRE style) {
    if (addReference(REF_PULLDOWN, def, title, style, 0, 0, "", ATTR_NONE)) {
        static_cast<cData*>(mData.getBuffer()[static_cast<int>(mData.mLength - 1u)])->mPullDownSize = listsize;
        return true;
    } else {
        return false;
    }
}

bool uGUIPopFilter::addJobIcon(s32 def, s32 strid, bool all, s32 checkboxnameid, uGUIPopFilter::TITLE_PRE style) {
    if (all) {
        u32 allbit = allJobCheck(def);
        if (!addReference(REF_CHECKBOX, allbit, strid, style, checkboxnameid, 0, 0, ATTR_ALL)) {
            return false;
        }
        u32 ckindex = mData.length() - 1;
        if (!addReference(REF_ICON, def, "", style, 0, 0, "", ATTR_ALL)) {
            return false;
        }
        u32 icindex = mData.length() - 1;
        mData[ckindex]->mExtindex = icindex;
        mData[icindex]->mExtindex = ckindex;
        return true;
    }
    return addReference(REF_ICON, def, strid, style, 0, 0, 0, ATTR_NONE);
}

bool uGUIPopFilter::addReferenceMaxMin(s32 defmax, s32 defmin, s32 max, s32 min, s32 titleid, s32 strmaxid, s32 strminid, uGUIPopFilter::TITLE_PRE style) {
    if (addReference(REF_NUMBOX, defmin, titleid, style, strminid, max, min, ATTR_MIN)) {
        u32 t0 = mData.mLength;
        if (addReference(REF_NUMBOX, defmax, -1, style, strmaxid, max, min, ATTR_MAX)) {
            u32 t1 = mData.mLength;
            static_cast<cData*>(mData.getBuffer()[static_cast<int>(t1 - 1u)])->mExtindex = t0 - 1u;
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mData.getBuffer()[static_cast<int>(t0 - 1u)]) + 56) = t1 - 1u;
            return true;
        } else {
            static_cast<cData*>(mData.getBuffer()[static_cast<int>(t0 - 1u)])->mVisible = false;
            return false;
        }
    } else {
        return false;
    }
}

void uGUIPopFilter::addPullDownList(u32 idx, MT_CTSTR listname) {
    if (idx < mData.length()) {
        cData* data = mData[idx];
        if (data->mType == REF_PULLDOWN && data->mPullDownNum < cData::listnum) {
            data->mPullDownlist[data->mPullDownNum] = listname;
            data->mPullDownNum++;
            if (data->mSetup) {
                if (data->mRefIndex < mPullDown.length()) {
                    mPullDown[data->mRefIndex]->addMessage(listname, false);
                    if (data->mPullDownSize <= 0) {
                        mPullDown[data->mRefIndex]->setVisibleSize(data->mPullDownNum);
                    }
                }
            } else {
                mRefresh = true;
            }
        }
    }
}

void uGUIPopFilter::addPullDownList(u32 idx, s32 id) {
    if (idx < mData.length()) {
        cData* data = mData[idx];
        if (data->mType == REF_PULLDOWN && data->mPullDownNum < cData::listnum) {
            data->mPullDownlistId[data->mPullDownNum] = id;
            data->mPullDownNum++;
            if (data->mSetup) {
                if (data->mRefIndex < mPullDown.length()) {
                    data->mPullDownlist[data->mPullDownNum - 1] = getGMDMsg(id, 0);
                    mPullDown[data->mRefIndex]->addMessage(getGMDMsg(id, 0), false);
                    if (data->mPullDownSize <= 0) {
                        mPullDown[data->mRefIndex]->setVisibleSize(data->mPullDownNum);
                    }
                }
            } else {
                mRefresh = true;
            }
        }
    }
}

bool uGUIPopFilter::setParam(u32 idx, s32 param) {
    if (idx < mData.length()) {
        const u32 refindex = mData[idx]->mRefIndex;
        switch (mData[idx]->mType) {
        case REF_CHECKBOX:
            if (refindex < mCheckBox.length()) {
                mCheckBox[refindex]->setCheck(param != 0);
                return true;
            }
            break;
        case REF_NUMBOX:
            if (refindex < mNumBox.length()) {
                if (param <= mData[idx]->mMax && param >= mData[idx]->mMin) {
                    mNumBox[refindex]->setNum(param);
                    return true;
                }
            }
            break;
        case REF_ICON:
            mData[idx]->mJob = param;
            return true;
        case REF_PULLDOWN:
            if (refindex < mPullDown.length()) {
                const u32 num = mPullDown[refindex]->mMsgArray.length();
                if (param < num) {
                    mPullDown[refindex]->setIdx(param);
                    return true;
                }
            }
            break;
        }
    }
    return false;
}

s32 uGUIPopFilter::getParam(u32 idx) {
    if (idx < mData.length()) {
        u32 refindex = mData[idx]->mRefIndex;
        switch (mData[idx]->mType) {
            case REF_CHECKBOX:
                if (refindex < mCheckBox.length()) {
                    return mCheckBox[refindex]->isCheck();
                }
                break;
            case REF_NUMBOX:
                if (refindex < mNumBox.length()) {
                    uGUIBase::cReferenceUINumBox* ref = mNumBox[refindex];
                    return ref->getNum();
                }
                break;
            case REF_ICON: {
                u32 job = mData[idx]->mJob;
                return job;
            }
            case REF_PULLDOWN:
                if (refindex < mPullDown.length()) {
                    uGUIBase::cReferenceUIPullDown* ref = mPullDown[refindex];
                    return ref->getIdx();
                }
                break;
        }
    }
    return -1;
}

void uGUIPopFilter::setBtnDefautPos(u32 pos) {
    if (pos <= 1u) {
        mBtnPos = pos;
        if (mpHCtrl != nullptr) {
            mpHCtrl->setCurrentPos(static_cast<s32>(pos), false);
        }
    }
}

void uGUIPopFilter::setReferenceEnable(u32 idx, bool enable) {
    if (idx < mData.mLength) {
        static_cast<cData*>(mData.getBuffer()[static_cast<int>(idx)])->mEnable = enable;
        mRefresh = true;
    }
}

void uGUIPopFilter::setGrayOut(u32 idx, bool flag) {
    if (idx < mData.mLength) {
        static_cast<cData*>(mData.getBuffer()[static_cast<int>(idx)])->mGrayOut = flag;
        mRefresh = true;
    }
}

void uGUIPopFilter::setDecideEnable(bool flag) {
    mBtn[0].setEnable(flag);
    mIsEnable[0] = flag;
}

const MtDTI& uGUIPopFilter::getDTI() const {
    return uGUIPopFilter::DTI;
}

const MtDTI& uGUIPopFilter::cListItem::getDTI() const {
    return uGUIPopFilter::cListItem::DTI;
}

const MtDTI& uGUIPopFilter::cData::getDTI() const {
    return uGUIPopFilter::cData::DTI;
}

uGUIPopFilter::cListItem::cListItem() : mpMsgObj(static_cast<cGUIObject*>(nullptr)), mpInstMsgHeader(static_cast<cGUIInstAnimation*>(nullptr)), mpInstNull(static_cast<cGUIInstNull*>(nullptr)) {
    mType = uGUIPopFilter::REF_MAX;
    mRefIndex = 0;
}

inline uGUIPopFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopFilter::MyDTI uGUIPopFilter::DTI("uGUIPopFilter", &::uGUIsMenuBase::DTI, 39120ul, 0u, 0u);

inline uGUIPopFilter::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopFilter::cListItem::MyDTI uGUIPopFilter::cListItem::DTI("uGUIPopFilter::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 1720ul, 0u, 0u);

inline uGUIPopFilter::cData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopFilter::cData::MyDTI uGUIPopFilter::cData::DTI("uGUIPopFilter::cData", &::uGUIBase::cScrollListInfoBase::DTI, 376ul, 0u, 0u);

template MtTypedArray<uGUIBase::cReferenceUIPullDown>::~MtTypedArray();

template MtTypedArray<uGUIBase::cReferenceUINumBox>::~MtTypedArray();

template MtTypedArray<uGUIBase::cReferenceUICheckbox>::~MtTypedArray();

template MtTypedArray<uGUIPopFilter::cData>::~MtTypedArray();

