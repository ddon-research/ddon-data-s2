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

const MtDTI& uGUIPopFilter::getDTI() const {
    return uGUIPopFilter::DTI;
}

void* uGUIPopFilter::operator new(size_t sz, u32 align) {
    return uGUIPopFilter::getAllocator()->memAlloc(sz, align, uGUIPopFilter::DTI.getID());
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

__attribute__((weak)) void uGUIPopFilter::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIPopFilter::setupListItem")
    /* stub */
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

void uGUIPopFilter::setWindowTitle(MT_CTSTR title) {
    if ((*title) == 0) {
        return;
    }
    setObjectMessage(getObjectFromId(getInstance(5u, false), 2u), title, 0u, false);
    mWindowTitle = title;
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

bool uGUIPopFilter::addCheckBox(s32 nameid, s32 def, s32 titleid, uGUIPopFilter::TITLE_PRE style) {
    return addReference(REF_CHECKBOX, def, titleid, style, nameid, 0, 0, ATTR_NONE);
}

bool uGUIPopFilter::addCheckBox(MT_CTSTR name, s32 def, MT_CTSTR title, uGUIPopFilter::TITLE_PRE style) {
    return addReference(REF_CHECKBOX, def, title, style, 0, 0, name, ATTR_NONE);
}

void uGUIPopFilter::setCheckBoxTitle(u32 idx, s32 titleid, s32 val) {
    // Approximate from the ELF
    if (mData.mLength >= idx) {
        if (static_cast<cData*>(mData.getBuffer()[static_cast<int>(idx)])->mType == REF_CHECKBOX) {
            static_cast<cData*>(mData.getBuffer()[static_cast<int>(idx)])->mTitleId = titleid;
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mData.getBuffer()[static_cast<int>(idx)]) + 108) = static_cast<unsigned int>(val);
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

void uGUIPopFilter::setDecideEnable(bool flag) {
    mBtn[0].setEnable(flag);
    mIsEnable[0] = flag;
}

void uGUIPopFilter::setBtnDefautPos(u32 pos) {
    if (pos <= 1u) {
        mBtnPos = pos;
        if (mpHCtrl != nullptr) {
            mpHCtrl->setCurrentPos(static_cast<s32>(pos), false);
        }
    }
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

__attribute__((weak)) void uGUIPopFilter::updateWait() {
    DDON_STUB("uGUIPopFilter::updateWait")
    /* stub */
}

void uGUIPopFilter::updateNone() {
    // Approximate from the ELF
    if (mWaitReq == true) {
        return;
    }
    mDecide = false;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopFilter::updateWait);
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

void uGUIPopFilter::updateExit() {
    end();
}

void uGUIPopFilter::moveInput() {
    // Approximate from the ELF
    if (!mWaitReq) {
        if (mBtnCtrl) {
            if (mpHCtrl != nullptr) {
                mpHCtrl->mCtrlF = mpHCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            mList.mListCtrl.setEnableKey(false);
        } else {
            mList.mListCtrl.setEnableKey(true);
        }
        u32 num = mNumBox.mLength;
        if (num != 0) {
            for (unsigned int i0_3 = 0;;) {
                static_cast<uGUIBase::cReferenceUINumBox*>(mNumBox.getBuffer()[static_cast<int>(i0_3)])->moveInput();
                if (num != (i0_3 + 1u)) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
            u32 v2_0 = mNumBox.mLength;
            if (v2_0 != 0) {
                MtObject* * v2_1 = mNumBox.getBuffer();
                for (unsigned int i2_2 = 0;;) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v2_1[static_cast<int>(i2_2)]) + 232)) == 1) {
                        return;
                    } else {
                        if ((i2_2 + 1u) < v2_0) {
                            i2_2 += 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
        mIsPullDownWakeup = false;
        if (mPullDown.mLength != 0) {
            unsigned int i4_3 = 0;
            num = mPullDown.mLength;
            for (;;) {
                static_cast<uGUIBase::cReferenceUIPullDown*>(mPullDown.getBuffer()[static_cast<int>(i4_3)])->execute();
                if (static_cast<cReferenceUIPullDown*>(mPullDown.getBuffer()[static_cast<int>(i4_3)])->mState == uGUIBase::cReferenceUIPullDown::STATE_NONE) {
                    if ((i4_3 + 1u) < num) {
                        i4_3 += 1u;
                    } else {
                        break;
                    }
                } else {
                    mIsPullDownWakeup = true;
                    return;
                }
            }
        }
        mList.mListCtrl.executeCtrl();
        (&mBtn[0])->update();
        (&mBtn[1])->update();
        mResetBtn.uGUIBase::cReferenceUIIconButton::update();
        cControl* t0 = mpButtonCtrl;
        if (isWindowActive()) {
            if (t0 != nullptr) {
                t0->mCtrlF = t0->mCtrlF & 0xFFFFFFF7u;
                t0->execute();
            }
        } else {
            if (t0 != nullptr) {
                t0->execute();
            }
        }
        if (mpHCtrl != nullptr) {
            mpHCtrl->execute();
        }
        if (mpClickCtrl != nullptr) {
            mpClickCtrl->execute();
            return;
        }
    }
}

__attribute__((weak)) void uGUIPopFilter::moveEvent() {
    DDON_STUB("uGUIPopFilter::moveEvent")
    /* stub */
}

__attribute__((weak)) void uGUIPopFilter::createList() {
    DDON_STUB("uGUIPopFilter::createList")
    /* stub */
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
    // Approximate from the ELF
    if (mList.mListCtrl.getCtrl() != nullptr) {
        if (static_cast<unsigned int>(mList.mListCtrl.getCtrl()->getCurrentPos()) < mData.mLength) {
            if (static_cast<cData*>(mData.getBuffer()[mList.mListCtrl.getCtrl()->getCurrentPos()])->mType == REF_ICON) {
                mSelectJob = (mSelectJob == 0) ? 9u : (mSelectJob - 1u);
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
            } else {
                if (static_cast<cData*>(mData.getBuffer()[mList.mListCtrl.getCtrl()->getCurrentPos()])->mType == REF_NUMBOX) {
                    if (mNumBox.getBuffer()[static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mData.getBuffer()[mList.mListCtrl.getCtrl()->mCurrentPos]) + 52))] != nullptr) {
                        static_cast<uGUIBase::cReferenceUINumBox*>(mNumBox.getBuffer()[static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mData.getBuffer()[mList.mListCtrl.getCtrl()->mCurrentPos]) + 52))])->pushLArrow(-1);
                        onChangeNumBox();
                    }
                }
            }
        }
    } else {
        if (mData.mLength > 0u) {
            if (static_cast<cData*>(*mData.getBuffer())->mType == REF_ICON) {
                mSelectJob = (mSelectJob == 0) ? 9u : (mSelectJob - 1u);
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
            } else {
                if (static_cast<cData*>(*mData.getBuffer())->mType == REF_NUMBOX) {
                    if (mNumBox.getBuffer()[static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*mData.getBuffer()) + 52))] != nullptr) {
                        static_cast<uGUIBase::cReferenceUINumBox*>(mNumBox.getBuffer()[static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*mData.getBuffer()) + 52))])->pushLArrow(-1);
                        onChangeNumBox();
                    }
                }
            }
        }
    }
}

void uGUIPopFilter::evNumBoxMoveR() {
    // Approximate from the ELF
    if (mList.mListCtrl.getCtrl() != nullptr) {
        if (static_cast<unsigned int>(mList.mListCtrl.getCtrl()->getCurrentPos()) < mData.mLength) {
            if (static_cast<cData*>(mData.getBuffer()[mList.mListCtrl.getCtrl()->getCurrentPos()])->mType == REF_ICON) {
                mSelectJob = (mSelectJob == 9) ? 0u : (mSelectJob + 1u);
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
            } else {
                if (static_cast<cData*>(mData.getBuffer()[mList.mListCtrl.getCtrl()->getCurrentPos()])->mType == REF_NUMBOX) {
                    if (mNumBox.getBuffer()[static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mData.getBuffer()[mList.mListCtrl.getCtrl()->mCurrentPos]) + 52))] != nullptr) {
                        static_cast<uGUIBase::cReferenceUINumBox*>(mNumBox.getBuffer()[static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mData.getBuffer()[mList.mListCtrl.getCtrl()->mCurrentPos]) + 52))])->pushRArrow(1);
                        onChangeNumBox();
                    }
                }
            }
        }
    } else {
        if (mData.mLength > 0u) {
            if (static_cast<cData*>(*mData.getBuffer())->mType == REF_ICON) {
                mSelectJob = (mSelectJob == 9) ? 0u : (mSelectJob + 1u);
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
            } else {
                if (static_cast<cData*>(*mData.getBuffer())->mType == REF_NUMBOX) {
                    if (mNumBox.getBuffer()[static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*mData.getBuffer()) + 52))] != nullptr) {
                        static_cast<uGUIBase::cReferenceUINumBox*>(mNumBox.getBuffer()[static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*mData.getBuffer()) + 52))])->pushRArrow(1);
                        onChangeNumBox();
                    }
                }
            }
        }
    }
}

u32 uGUIPopFilter::evCtrlDecide(cControl::Message* msg) {
    // Approximate from the ELF
    if (mpButtonCtrl != nullptr) {
        if (mBtnCtrl != true) {
            if (mList.mListCtrl.getCtrl() != nullptr) {
                if (static_cast<unsigned int>(mList.mListCtrl.getCtrl()->getCurrentPos()) < mData.mLength) {
                    if (static_cast<cData*>(mData.getBuffer()[mList.mListCtrl.getCtrl()->getCurrentPos()])->mType != REF_NUMBOX) {
                        setInputEvent(66u);
                    } else {
                        setInputEvent(0u);
                    }
                } else {
                    setInputEvent(66u);
                }
            } else {
                if (mData.mLength > 0u) {
                    if (static_cast<cData*>(*mData.getBuffer())->mType != REF_NUMBOX) {
                        setInputEvent(66u);
                    } else {
                        setInputEvent(0u);
                    }
                } else {
                    setInputEvent(66u);
                }
            }
        } else {
            setInputEvent(66u);
        }
    }
    return 0;
}

u32 uGUIPopFilter::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIPopFilter::evCtrlStart(cControl::Message* msg) {
    // Approximate from the ELF
    if (mList.mListCtrl.getCtrl() != nullptr) {
        if (static_cast<unsigned int>(mList.mListCtrl.getCtrl()->getCurrentPos()) < mData.mLength) {
            if (static_cast<cData*>(mData.getBuffer()[mList.mListCtrl.getCtrl()->getCurrentPos()])->mType == REF_NUMBOX) {
                setInputEvent(72u);
            }
        }
    } else {
        if (mData.mLength > 0u) {
            if (static_cast<cData*>(*mData.getBuffer())->mType == REF_NUMBOX) {
                setInputEvent(72u);
            }
        }
    }
    return 1;
}

u32 uGUIPopFilter::evCtrlUp(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUIPopFilter::evCtrlDown(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

__attribute__((weak)) u32 uGUIPopFilter::evCtrlBtnClick(cControl::Message* msg) {
    DDON_STUB("uGUIPopFilter::evCtrlBtnClick")
    return {};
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

MtObject* uGUIPopFilter::MyDTI::newInstance() const {
    return new (16u) uGUIPopFilter("");
}

const MtDTI& uGUIPopFilter::cData::getDTI() const {
    return uGUIPopFilter::cData::DTI;
}

MtObject* uGUIPopFilter::cData::MyDTI::newInstance() const {
    return new (16u) cData;
}

uGUIPopFilter::stList::stList() {
    mListTop = 0.0f;
}

const MtDTI& uGUIPopFilter::cListItem::getDTI() const {
    return uGUIPopFilter::cListItem::DTI;
}

uGUIPopFilter::cListItem::cListItem() : mpMsgObj(static_cast<cGUIObject*>(nullptr)), mpInstMsgHeader(static_cast<cGUIInstAnimation*>(nullptr)), mpInstNull(static_cast<cGUIInstNull*>(nullptr)) {
    mType = uGUIPopFilter::REF_MAX;
    mRefIndex = 0;
}

MtObject* uGUIPopFilter::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIPopFilter::cListItem;
}

inline uGUIPopFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopFilter::MyDTI uGUIPopFilter::DTI("uGUIPopFilter", &::uGUIsMenuBase::DTI, 39120ul, 0u, 0u);

inline uGUIPopFilter::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopFilter::cListItem::MyDTI uGUIPopFilter::cListItem::DTI("uGUIPopFilter::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 1720ul, 0u, 0u);

inline uGUIPopFilter::cData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopFilter::cData::MyDTI uGUIPopFilter::cData::DTI("uGUIPopFilter::cData", &::uGUIBase::cScrollListInfoBase::DTI, 376ul, 0u, 0u);

template MtTypedArray<uGUIBase::cReferenceUICheckbox>::~MtTypedArray();

template MtTypedArray<uGUIBase::cReferenceUINumBox>::~MtTypedArray();

template MtTypedArray<uGUIBase::cReferenceUIPullDown>::~MtTypedArray();

template MtTypedArray<uGUIPopFilter::cData>::~MtTypedArray();

