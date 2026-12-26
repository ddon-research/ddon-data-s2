// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIServerSelect.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/Community.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Server.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cMenuSupport.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uGUIBase.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIServerSelect::getDTI() const {
    return uGUIServerSelect::DTI;
}

void uGUIServerSelect::updateWait() {
    mIsUpdate = true;
    this->uGUIServerSelectBase::updateWait();
}

MtObject* uGUIServerSelect::MyDTI::newInstance() const {
    return new (16u) uGUIServerSelect;
}

const MtDTI& uGUIServerSelectBase::getDTI() const {
    return uGUIServerSelectBase::DTI;
}

uGUIServerSelectBase::~uGUIServerSelectBase() {
    if (mpSE != nullptr) {
        mpSE->release();
        mpSE = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIServerSelectBase::createProperty(MtPropertyList& s) {
    this->uGUIsMenuBase::createProperty(s);
}

bool uGUIServerSelectBase::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_SERVER_SELECT_GUI"), 129u, 1448858338l))) == nullptr)) {
        return false;
    }
    if ((mpSE == nullptr) && ((mpSE = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_TITLE_SRQR"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_SERVER_SELECT_RES_GMD", 0u);
}

__attribute__((weak)) void uGUIServerSelectBase::setup() {
    DDON_STUB("uGUIServerSelectBase::setup")
    /* stub */
}

void uGUIServerSelectBase::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIServerSelectBase::changeFlow(u32 sw, bool force) {
    bool t0 = this->uGUIsMenuBase::changeFlow(sw, force);
    if (mSwitch == 2) {
        unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t1 & 0xFFFFF7FFu;
        if ((t1 & 18439u) == 18434) {
            callbackChangeVisibleTrueToFalse();
        }
        mSleep = true;
        mRefNumPager.mNum = 0;
        mRefNumPager.changeString();
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIServerSelectBase::updateSleep);
        mIsDecide = false;
        mIsCancel = false;
        return t0;
    } else {
        mIsDecide = false;
        mIsCancel = false;
        return t0;
    }
}

__attribute__((weak)) uGUIServerSelectBase::cName* uGUIServerSelectBase::addListName(MT_CTSTR str, MT_CTSTR info, u32 index, u32 nowNum, u32 maxNum) {
    DDON_STUB("uGUIServerSelectBase::addListName")
    return nullptr;
}

__attribute__((weak)) void uGUIServerSelectBase::setupArray() {
    DDON_STUB("uGUIServerSelectBase::setupArray")
    /* stub */
}

void uGUIServerSelectBase::setSleep(bool b) {
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = !b ? (t0 | 2048u) : (t0 & 0xFFFFF7FFu);
    if ((t0 & 18439u) == 18434) {
        if (((!b ? (t0 | 2048u) : (t0 & 0xFFFFF7FFu)) & 18439u) != 18434) {
            callbackChangeVisibleTrueToFalse();
        }
    }
    mSleep = b;
    if (b) {
        mRefNumPager.mNum = 0;
        mRefNumPager.changeString();
    }
    mpCurrentFunc = !b ? static_cast<void(uGUIBase::*)()>(&::uGUIServerSelectBase::updateInit) : static_cast<void(uGUIBase::*)()>(&::uGUIServerSelectBase::updateSleep);
}

void uGUIServerSelectBase::playLobbySE() {
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSE, 103u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
}

void uGUIServerSelectBase::setServerResult(uGUIBase* pBase, uGUIServerSelectBase::RESULT_SERVER result) {
    if (pBase == nullptr) {
        return;
    }
    uGUIServerSelectBase* pUnit = static_cast<uGUIServerSelectBase*>(pBase);
    pUnit->mServerResult = result;
}

void uGUIServerSelectBase::setListInfo() {
    s32 oldPos = mList.getCurrentPos();
    mList.clearInfo();
    f32 top = 0.0f;
    f32 bottom = 0.0f;
    for (u32 i = 0; i < mNameArray.length(); i++) {
        bottom = top + mData.mVAR_param_spacing;
        cName* pName = mNameArray[i];
        cScrollInfoList* pInfo = new (16u) cScrollInfoList(top, bottom, pName->mNames.elems[STR_DATA_NAME], pName->mNames.elems[STR_DATA_INFO], pName->mNames.elems[STR_DATA_NUM], i);
        mList.addInfo(pInfo);
        top = bottom;
    }
    cGUIInstNull* pMaskInst = static_cast<cGUIInstNull*>(getInstance(15, false));
    mList.setupList(pMaskInst, 4, 2, 3, oldPos, 0.0f, true);
}

__attribute__((weak)) void uGUIServerSelectBase::updateInit() {
    DDON_STUB("uGUIServerSelectBase::updateInit")
    /* stub */
}

void uGUIServerSelectBase::updateWait() {
    // Approximate from the ELF
    if (mpCtrl == nullptr) {
        return;
    }
    if (mSwitch != 0) {
        if (mpINST_Null_info != nullptr) {
            mpINST_Null_info->setVisible(false);
        }
        mRefBtnGuideMain.setVisible(true);
        mRefBtnGuideMain.uGUIBase::cReferenceUIBtnGuide::update();
        mRefBtnGuideSub.uGUIBase::cReferenceUIBtnGuide::update();
    } else {
        bool t0 = sMenu::getInstance()->mMenuServerList.isGetCommunityList();
        if (mpINST_Null_info != nullptr) {
            mpINST_Null_info->setVisible(t0);
        }
        mRefBtnGuideMain.setVisible(!t0);
        mRefBtnGuideMain.uGUIBase::cReferenceUIBtnGuide::update();
        mRefBtnGuideSub.uGUIBase::cReferenceUIBtnGuide::update();
    }
    mList.uGUIBase::cScrollList::update(getDeltaTime());
    mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
    mIsUpdate = false;
    managedMember();
}

void uGUIServerSelectBase::updateExit() {
    if (!mIsFlowEnd) {
        return;
    }
    end();
}

void uGUIServerSelectBase::updateSleep() {
}

void uGUIServerSelectBase::updateWaitServer() {
    updateWait();
    if (mServerResult != RESULT_SERVER_ERROR) {
        return;
    }
    if (mpCtrl != nullptr) {
        mpCtrl->setFocus(true);
    }
    mList.setFocus(true);
    mServerResult = RESULT_SERVER_NONE;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIServerSelectBase::updateWait);
}

__attribute__((weak)) void uGUIServerSelectBase::managedMember() {
    DDON_STUB("uGUIServerSelectBase::managedMember")
    /* stub */
}

void uGUIServerSelectBase::updateScrollListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    if (Index < mNameArray.mLength) {
        if (pDispItem != nullptr) {
            if (pListItem != nullptr) {
                MtObject* t0 = mNameArray.getBuffer()[static_cast<int>(Index)];
                cScrollDistList* pDisp = static_cast<cScrollDistList*>(pDispItem);
                setObjectMessage(static_cast<cGUIObject*>(pDisp->mpMsgTitle), static_cast<cName*>(t0)->mNames.elems[0].ptr(), 0u, false);
                setObjectMessage(static_cast<cGUIObject*>(pDisp->mpMsgNum), static_cast<cName*>(t0)->mNames.elems[2].ptr(), 0u, false);
                setObjectMessage(static_cast<cGUIObject*>(pDisp->mpMsgInfo), static_cast<cName*>(t0)->mNames.elems[1].ptr(), 0u, false);
                cGUIInstance* t1 = getInstance(203u, false);
                if (t1 != nullptr) {
                    cGUIInstNull* pInstList = static_cast<cGUIInstNull*>(t1);
                    pDisp->mpInstance->setPositionY(pListItem->mTopPos + pInstList->mPosition.y);
                } else {
                    pDisp->mpInstance->setPositionY(0.0f + pListItem->mTopPos);
                }
            }
        }
    }
}

void uGUIServerSelectBase::updateScrollListHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollDistList* pDisp = static_cast<cScrollDistList*>(pDispItem);
    setObjectMessage(static_cast<cGUIObject*>(pDisp->mpMsgTitle), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pDisp->mpMsgNum), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pDisp->mpMsgInfo), "", 0u, false);
}

void uGUIServerSelectBase::moveInput() {
    if (mServerResult == RESULT_SERVER_WAIT) {
        if (!(mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIServerSelectBase::updateWaitServer))) {
            if (mpCtrl != nullptr) {
                mpCtrl->setFocus(false);
            }
            mList.setFocus(false);
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIServerSelectBase::updateWaitServer);
        }
    }
    if (mSleep) {
        return;
    }
    mList.executeCtrl();
    mpCtrl->execute();
    mCloseButton.execute();
    if (mpINST_Null_info == nullptr) {
        return;
    }
    if ((mpINST_Null_info->mAttr & 1u) == 0) {
        return;
    }
    mRefNumPager.execute();
}

void uGUIServerSelectBase::moveEvent() {
    mList.moveEvent();
    if (static_cast<int>(getInputEvent()) <= 65) {
        if (static_cast<int>(getInputEvent()) <= 51) {
            if (getInputEvent() != 4) {
                if (getInputEvent() != 5) {
                    if (getInputEvent() == 14) {
                        mIsDecide = true;
                        mIsCancel = true;
                    }
                } else {
                    mIsCancel = true;
                }
            } else {
                mIsDecide = true;
                mIsCancel = true;
            }
        } else {
            if (getInputEvent() == 52) {
                mRefNumPager.addNum(-1);
            } else {
                if (getInputEvent() == 53) {
                    mRefNumPager.addNum(1);
                }
            }
        }
    } else {
        if (getInputEvent() == 66) {
            mRefNumPager.addNum(1);
        }
    }
}

u32 uGUIServerSelectBase::evCtrlDecide(cControl::Message* msg) {
    if (mNameArray.mLength != 0) {
        setInputEvent(4u);
        mRefNumPager.mNum = 0;
        mRefNumPager.changeString();
    }
    return 0;
}

u32 uGUIServerSelectBase::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    mRefNumPager.mNum = 0;
    mRefNumPager.changeString();
    return 0;
}

u32 uGUIServerSelectBase::evCtrlTop(cControl::Message* msg) {
    if (mSwitch == 0) {
        if (!sMenu::getInstance()->mMenuServerList.isGetCommunityList()) {
            setInputEvent(7u);
        } else {
            setInputEvent(66u);
        }
    } else {
        if (mSwitch == 1) {
            setInputEvent(7u);
        } else {
            setInputEvent(66u);
        }
    }
    return 0;
}

MtObject* uGUIServerSelectBase::MyDTI::newInstance() const {
    return new (16u) uGUIServerSelectBase;
}

const MtDTI& uGUIServerSelectBase::cScrollDistList::getDTI() const {
    return uGUIServerSelectBase::cScrollDistList::DTI;
}

MtObject* uGUIServerSelectBase::cScrollDistList::MyDTI::newInstance() const {
    return new (16u) uGUIServerSelectBase::cScrollDistList;
}

const MtDTI& uGUIServerSelectBase::cGUIMember::getDTI() const {
    return uGUIServerSelectBase::cGUIMember::DTI;
}

MtObject* uGUIServerSelectBase::cGUIMember::MyDTI::newInstance() const {
    return new (16u) uGUIServerSelectBase::cGUIMember;
}

const MtDTI& uGUIServerSelectBase::cName::getDTI() const {
    return uGUIServerSelectBase::cName::DTI;
}

MtObject* uGUIServerSelectBase::cName::MyDTI::newInstance() const {
    return new (16u) uGUIServerSelectBase::cName;
}

const MtDTI& uGUIServerSelectBase::cScrollInfoList::getDTI() const {
    return uGUIServerSelectBase::cScrollInfoList::DTI;
}

uGUIServerSelectBase::cScrollInfoList::cScrollInfoList(f32 Top, f32 Bottom, MT_CTSTR Name, MT_CTSTR Info, MT_CTSTR Num, u32 Index) : uGUIBase::cScrollListInfoBase(Top, Bottom) {
    mIndex = Index;
    mNames[STR_DATA_NAME] = Name;
    mNames[STR_DATA_INFO] = Info;
    mNames[STR_DATA_NUM] = Num;
}

MtObject* uGUIServerSelectBase::cScrollInfoList::MyDTI::newInstance() const {
    void* t1 = MtMemoryAllocator::getAllocator(uGUIServerSelectBase::cScrollInfoList::DTI)->memAlloc(sizeof(uGUIServerSelectBase::cScrollInfoList), 16u, uGUIServerSelectBase::cScrollInfoList::DTI.getID());
    uGUIServerSelectBase::cScrollInfoList* t2 = static_cast<uGUIServerSelectBase::cScrollInfoList*>(t1);
    // workaround
    t2->mpItem = nullptr;
    t2->mTopPos = 0.0f;
    t2->mBottomPos = 0.0f;
    t2->mMouseTopPos = 0.0f;
    t2->mMouseBottomPos = 0.0f;
    t2->mItemType = 0;
    t2->mIsVisible = false;
    t2->mIsMouseCheck = false;
    t2->mIsCheckScroll = true;
    t2->mIsDisable = false;
    new (&t2->mNames.elems[0]) MtString();
    new (&t2->mNames.elems[1]) MtString();
    new (&t2->mNames.elems[2]) MtString();
    return new (t1) uGUIServerSelectBase::cScrollInfoList(*t2);
}

const MtDTI& uGUIServerSelectSMENU::getDTI() const {
    return uGUIServerSelectSMENU::DTI;
}

void uGUIServerSelectSMENU::setup() {
    uGUIServerSelectBase::setup();
    cGUIInstAnimation* pInst = static_cast<cGUIInstAnimation*>(getInstance(2u, false));
    if (pInst) {
        MtVector4 v = pInst->getColorScale();
        v.w = 1.0f;
        pInst->setColorScale(v);
    }
}

s32 uGUIServerSelectSMENU::getSMenuCursorX() {
    return 0;
}

s32 uGUIServerSelectSMENU::getSMenuCursorY() {
    if (mList.mpVCtrl != nullptr) {
        return mList.mpVCtrl->getCurrentPos();
    } else {
        return 0;
    }
}

MtObject* uGUIServerSelectSMENU::MyDTI::newInstance() const {
    return new (16u) uGUIServerSelectSMENU;
}

const MtDTI& uGUIServerSelectSMENUserver::getDTI() const {
    return uGUIServerSelectSMENUserver::DTI;
}

void uGUIServerSelectSMENUserver::updateInit() {
    this->uGUIServerSelectBase::updateInit();
}

__attribute__((weak)) void uGUIServerSelectSMENUserver::updateWait() {
    DDON_STUB("uGUIServerSelectSMENUserver::updateWait")
    /* stub */
}

MtObject* uGUIServerSelectSMENUserver::MyDTI::newInstance() const {
    return new (16u) uGUIServerSelectSMENUserver;
}

inline uGUIServerSelectBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIServerSelectBase::MyDTI uGUIServerSelectBase::DTI("uGUIServerSelectBase", &::uGUIsMenuBase::DTI, 5552ul, 0u, 0u);

inline uGUIServerSelectBase::cScrollDistList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIServerSelectBase::cScrollDistList::MyDTI uGUIServerSelectBase::cScrollDistList::DTI("uGUIServerSelectBase::cScrollDistList", &::uGUIBase::cScrollListItemBase::DTI, 128ul, 0u, 0u);

inline uGUIServerSelectBase::cScrollInfoList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIServerSelectBase::cScrollInfoList::MyDTI uGUIServerSelectBase::cScrollInfoList::DTI("uGUIServerSelectBase::cScrollInfoList", &::uGUIBase::cScrollListInfoBase::DTI, 72ul, 0u, 0u);

inline uGUIServerSelectBase::cGUIMember::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIServerSelectBase::cGUIMember::MyDTI uGUIServerSelectBase::cGUIMember::DTI("uGUIServerSelectBase::cGUIMember", &::MtObject::DTI, 72ul, 0u, 0u);

inline uGUIServerSelectBase::cName::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIServerSelectBase::cName::MyDTI uGUIServerSelectBase::cName::DTI("uGUIServerSelectBase::cName", &::MtObject::DTI, 40ul, 0u, 0u);

inline uGUIServerSelect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIServerSelect::MyDTI uGUIServerSelect::DTI("uGUIServerSelect", &::uGUIServerSelectBase::DTI, 5552ul, 0u, 0u);

inline uGUIServerSelectSMENU::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIServerSelectSMENU::MyDTI uGUIServerSelectSMENU::DTI("uGUIServerSelectSMENU", &::uGUIServerSelectBase::DTI, 5552ul, 0u, 0u);

inline uGUIServerSelectSMENUserver::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIServerSelectSMENUserver::MyDTI uGUIServerSelectSMENUserver::DTI("uGUIServerSelectSMENUserver", &::uGUIServerSelectSMENU::DTI, 5552ul, 0u, 0u);

template MtTypedArray<uGUIServerSelectBase::cGUIMember>::~MtTypedArray();

template MtTypedArray<uGUIServerSelectBase::cName>::~MtTypedArray();

