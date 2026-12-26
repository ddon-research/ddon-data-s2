// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUIBazaarHistory.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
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
#include "../../XFramework/rSoundRequest.h"
#include "sBazaarManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIBazaarHistory::getDTI() const {
    return uGUIBazaarHistory::DTI;
}

void* uGUIBazaarHistory::operator new(size_t sz, u32 align) {
    return uGUIBazaarHistory::getAllocator()->memAlloc(sz, align, uGUIBazaarHistory::DTI.getID());
}

uGUIBazaarHistory::uGUIBazaarHistory() : uGUIBase(0u, false) {
    mBaseF = mBaseF | 64u;
    mpSNDRes = nullptr;
    mpGMDRes = nullptr;
    mpGUIRes = nullptr;
    setArcTag(rArchiveListArray::convTagId("uGUIBazaar"), 0u, false);
    mIsBegin = false;
    mFocus = false;
    mpCtrl = nullptr;
    mStay = false;
    mpObjMsgHeader03 = nullptr;
    mpObjMsgHeader02 = nullptr;
    mpObjMsgHeader01 = nullptr;
    mpObjMsgHeader00 = nullptr;
    mpObjMsgTitle = nullptr;
    mListNum = 0;
    mItemNo = 0;
    mMode = 0;
    mListType = 0;
}

uGUIBazaarHistory::~uGUIBazaarHistory() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpSNDRes == nullptr) {
        return;
    }
    mpSNDRes->release();
    mpSNDRes = nullptr;
}

void uGUIBazaarHistory::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "開始", static_cast<MT_MFUNC>(&::uGUIBazaarHistory::begin), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "終了", static_cast<MT_MFUNC>(&::uGUIBazaarHistory::hide), 10u);
}

bool uGUIBazaarHistory::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_BAZZARINFO_GUI"), 129u, 1418994382l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_BAZAAR_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpSNDRes == nullptr) && ((mpSNDRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_BAZAAR_SRQR"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIBazaarHistory::move() {
    this->uGUIBase::move();
}

void uGUIBazaarHistory::setup() {
    // Approximate from the ELF
    this->uGUIBase::setup();
    if (mIsEndLoadResource) {
        setPlay(true);
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
        if ((t0 & 18439u) == 18434) {
            callbackChangeVisibleTrueToFalse();
        }
        mpObjMsgTitle = static_cast<cGUIObjMessage*>(getObjectFromId(getInstance(104u, false), 2u));
        cGUIInstance* t1 = getInstance(105u, false);
        mpObjMsgHeader00 = static_cast<cGUIObjMessage*>(getObjectFromId(t1, 3u));
        mpObjMsgHeader01 = static_cast<cGUIObjMessage*>(getObjectFromId(t1, 7u));
        mpObjMsgHeader02 = static_cast<cGUIObjMessage*>(getObjectFromId(t1, 10u));
        mpObjMsgHeader03 = static_cast<cGUIObjMessage*>(getObjectFromId(t1, 15u));
        s32 t2 = getVariableInitParamS32FromId(17u);
        cGUIInstance* pInstOrg = getInstance(107u, false);
        s32 i = 0;
        cGUIInstance* v2_1;
        cGUIObject* v3_0;
        cGUIInstAnimation* v3_1;
        cGUIObject* v4_0;
        cGUIInstAnimation* v4_1;
        cGUIObject* v5_0;
        cGUIInstAnimation* v5_1;
        cGUIObject* v6_0;
        cGUIInstAnimation* v6_1;
        cGUIObject* v7_0;
        cGUIInstAnimation* v7_1;
        cGUIObject* v8_0;
        for (;;) {
            cGUIInstance* t3 = getInstance(107u, false);
            if (t3 == nullptr) {
                v2_1 = nullptr;
            } else {
                v2_1 = ManageDuplicate(t3, t3->getParent());
            }
            mItemHistory[i].mpInstHistory = static_cast<cGUIInstAnimation*>(v2_1);
            copyInstanceExecuteTree(getInstance(106u, false), static_cast<cGUIInstance*>(mItemHistory[i].mpInstHistory));
            setInstanceVisibleTree(static_cast<cGUIInstance*>(mItemHistory[i].mpInstHistory), false);
            mItemHistory[i].mpInstHistory->setPositionY(static_cast<cGUIInstNull*>(pInstOrg)->mPosition.y + (static_cast<float>(i) * static_cast<float>(t2)));
            if (mItemHistory[i].mpInstHistory->mpObjRoot == nullptr) {
                v3_0 = nullptr;
            } else {
                v3_0 = mItemHistory[i].mpInstHistory->mpObjRoot->getObjectFromId(3u);
            }
            v3_1 = mItemHistory[i].mpInstHistory;
            mItemHistory[i].mpObjMsgPrice = static_cast<cGUIObjMessage*>(v3_0);
            if (v3_1->mpObjRoot == nullptr) {
                v4_0 = nullptr;
                v4_1 = v3_1;
            } else {
                v4_0 = v3_1->mpObjRoot->getObjectFromId(5u);
                v4_1 = mItemHistory[i].mpInstHistory;
            }
            mItemHistory[i].mpObjMsgPriceG = static_cast<cGUIObjMessage*>(v4_0);
            if (v4_1->mpObjRoot == nullptr) {
                v5_0 = nullptr;
                v5_1 = v4_1;
            } else {
                v5_0 = v4_1->mpObjRoot->getObjectFromId(11u);
                v5_1 = mItemHistory[i].mpInstHistory;
            }
            mItemHistory[i].mpObjMsgNum = static_cast<cGUIObjMessage*>(v5_0);
            if (v5_1->mpObjRoot == nullptr) {
                v6_0 = nullptr;
                v6_1 = v5_1;
            } else {
                v6_0 = v5_1->mpObjRoot->getObjectFromId(14u);
                v6_1 = mItemHistory[i].mpInstHistory;
            }
            mItemHistory[i].mpObjMsgDate = static_cast<cGUIObjMessage*>(v6_0);
            if (v6_1->mpObjRoot == nullptr) {
                v7_0 = nullptr;
                v7_1 = v6_1;
            } else {
                v7_0 = v6_1->mpObjRoot->getObjectFromId(16u);
                v7_1 = mItemHistory[i].mpInstHistory;
            }
            mItemHistory[i].mpObjMsgTotalPrice = static_cast<cGUIObjMessage*>(v7_0);
            if (v7_1->mpObjRoot == nullptr) {
                v8_0 = nullptr;
            } else {
                v8_0 = v7_1->mpObjRoot->getObjectFromId(17u);
            }
            mItemHistory[i].mpObjMsgTotalPriceG = static_cast<cGUIObjMessage*>(v8_0);
            if ((i + 1) != 10) {
                i = i + 1;
            } else {
                break;
            }
        }
        setInstanceVisibleTree(pInstOrg, false);
        setInstanceExecuteTree(pInstOrg, false);
        cControl* t4 = this->uGUIBase::createControl<cControl>(2, static_cast<const u32*>(nullptr), 2);
        if ((mpCtrl = t4) != nullptr) {
            t4->messageEvent[7] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBazaarHistory::evCtrlTopBtn);
            t4->mpMessageEventData[7] = nullptr;
            t4->mAutoDispatch = true;
            mpCtrl->setFocus(false);
        }
        mBtnGuide.setup(static_cast<uGUIBase*>(this), getInstance(132u, false), 0.0f);
        mBtnGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_INFO_RU);
        setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
        setPlayingFlow(getFlow(6u), true);
        play(0.0f);
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarHistory::updateInit);
    }
}

void uGUIBazaarHistory::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes == nullptr) {
        return;
    }
    mpGMDRes->release();
    mpGMDRes = nullptr;
}

void uGUIBazaarHistory::updatePtr() {
}

void uGUIBazaarHistory::begin() {
    replacePriority(11u);
    mFocus = true;
    mpCtrl->setFocus(true);
    (&mBtnGuide)->setFocus(true);
    mStay = false;
    mIsBegin = true;
    mListType = 1;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarHistory::updateInit);
}

void uGUIBazaarHistory::hide() {
    mFocus = false;
    mpCtrl->setFocus(false);
    (&mBtnGuide)->setFocus(false);
    mStay = false;
    mIsBegin = false;
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
    if ((t0 & 18439u) == 18434) {
        callbackChangeVisibleTrueToFalse();
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarHistory::updateWait);
}

void uGUIBazaarHistory::moveInput() {
    if (!mpCtrl->getFocus()) {
        return;
    }
    mpCtrl->execute();
}

void uGUIBazaarHistory::moveEvent() {
}

void uGUIBazaarHistory::updateInit() {
    if (mIsBegin) {
        setPlayingFlow(getFlow(6), true);
        play(0.0f);
        if (mMode != 0) {
            mpCtrl->setFocus(true);
        } else {
            mpCtrl->setFocus(false);
        }
        initialize();
        setVisible(true);
        setDraw(true);
        setNextFunc(&uGUIBazaarHistory::updateChange);
    }
}

void uGUIBazaarHistory::updateMove() {
    if (mListType == 1) {
        updateTradeList();
    } else {
        updateExhibitList();
    }
}

void uGUIBazaarHistory::updateWait() {
}

void uGUIBazaarHistory::updateChange() {
    // Approximate from the ELF
    if (mListType == 1) {
        if ((sBazaarManager::getInstance()->getGetAnExhibitItemHistoryReqResult() - 2u) <= 1u) {
            mListNum = -1;
            if (mMode == 0) {
                mpCtrl->setFocus(false);
            } else {
                mpCtrl->setFocus(true);
            }
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarHistory::updateMove);
        } else {
            if (sBazaarManager::getInstance()->getGetAnExhibitItemHistoryReqResult() == 0) {
                sBazaarManager::getInstance()->reqGetAnExhibitItemHistory(mItemNo);
            }
        }
    } else {
        if ((sBazaarManager::getInstance()->getResultAnExhibitItemInfo() - 2u) <= 1u) {
            mListNum = -1;
            if (mMode != 0) {
                mpCtrl->setFocus(true);
            } else {
                mpCtrl->setFocus(false);
            }
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarHistory::updateMove);
        } else {
            if (sBazaarManager::getInstance()->getResultAnExhibitItemInfo() == 0) {
                sBazaarManager::getInstance()->reqGetAnExhibitItemInfo(mItemNo);
            }
        }
    }
}

void uGUIBazaarHistory::initialize() {
    cGUIObjMessage* t0 = mpObjMsgTitle;
    setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 51u), 0u, false);
    cGUIObjMessage* t1 = mpObjMsgHeader00;
    setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 53u), 0u, false);
    cGUIObjMessage* t2 = mpObjMsgHeader01;
    setObjectMessage(static_cast<cGUIObject*>(t2), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 41u), 0u, false);
    cGUIObjMessage* t3 = mpObjMsgHeader02;
    setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 54u), 0u, false);
    cGUIObjMessage* t4 = mpObjMsgHeader03;
    setObjectMessage(static_cast<cGUIObject*>(t4), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 42u), 0u, false);
    mListNum = -1;
    setInstanceVisibleTree(static_cast<cGUIInstance*>(mItemHistory[0].mpInstHistory), false);
    setInstanceExecuteTree(static_cast<cGUIInstance*>(mItemHistory[0].mpInstHistory), false);
    setInstanceVisibleTree(static_cast<cGUIInstance*>(mItemHistory[1].mpInstHistory), false);
    setInstanceExecuteTree(static_cast<cGUIInstance*>(mItemHistory[1].mpInstHistory), false);
    setInstanceVisibleTree(static_cast<cGUIInstance*>(mItemHistory[2].mpInstHistory), false);
    setInstanceExecuteTree(static_cast<cGUIInstance*>(mItemHistory[2].mpInstHistory), false);
    setInstanceVisibleTree(static_cast<cGUIInstance*>(mItemHistory[3].mpInstHistory), false);
    setInstanceExecuteTree(static_cast<cGUIInstance*>(mItemHistory[3].mpInstHistory), false);
    setInstanceVisibleTree(static_cast<cGUIInstance*>(mItemHistory[4].mpInstHistory), false);
    setInstanceExecuteTree(static_cast<cGUIInstance*>(mItemHistory[4].mpInstHistory), false);
    setInstanceVisibleTree(static_cast<cGUIInstance*>(mItemHistory[5].mpInstHistory), false);
    setInstanceExecuteTree(static_cast<cGUIInstance*>(mItemHistory[5].mpInstHistory), false);
    setInstanceVisibleTree(static_cast<cGUIInstance*>(mItemHistory[6].mpInstHistory), false);
    setInstanceExecuteTree(static_cast<cGUIInstance*>(mItemHistory[6].mpInstHistory), false);
    setInstanceVisibleTree(static_cast<cGUIInstance*>(mItemHistory[7].mpInstHistory), false);
    setInstanceExecuteTree(static_cast<cGUIInstance*>(mItemHistory[7].mpInstHistory), false);
    setInstanceVisibleTree(static_cast<cGUIInstance*>(mItemHistory[8].mpInstHistory), false);
    setInstanceExecuteTree(static_cast<cGUIInstance*>(mItemHistory[8].mpInstHistory), false);
    setInstanceVisibleTree(static_cast<cGUIInstance*>(mItemHistory[9].mpInstHistory), false);
    setInstanceExecuteTree(static_cast<cGUIInstance*>(mItemHistory[9].mpInstHistory), false);
}

u32 uGUIBazaarHistory::evCtrlTopBtn(cControl::Message* msg) {
    mpCtrl->setFocus(false);
    mListType = static_cast<u32>(mListType == 0);
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSNDRes, 12u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarHistory::updateChange);
    return 0;
}

__attribute__((weak)) void uGUIBazaarHistory::updateTradeList() {
    DDON_STUB("uGUIBazaarHistory::updateTradeList")
    /* stub */
}

__attribute__((weak)) void uGUIBazaarHistory::updateExhibitList() {
    DDON_STUB("uGUIBazaarHistory::updateExhibitList")
    /* stub */
}

inline uGUIBazaarHistory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarHistory::MyDTI uGUIBazaarHistory::DTI("uGUIBazaarHistory", &::uGUIBase::DTI, 3152ul, 0u, 0u);

MtObject* uGUIBazaarHistory::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarHistory;
}

const MtDTI& uGUIBazaarHistory::cItemHistory::getDTI() const {
    return uGUIBazaarHistory::cItemHistory::DTI;
}

inline uGUIBazaarHistory::cItemHistory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarHistory::cItemHistory::MyDTI uGUIBazaarHistory::cItemHistory::DTI("uGUIBazaarHistory::cItemHistory", &::MtObject::DTI, 64ul, 0u, 0u);

MtObject* uGUIBazaarHistory::cItemHistory::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarHistory::cItemHistory;
}

