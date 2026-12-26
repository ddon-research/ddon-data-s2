// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUICaplinkTrophyTop.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cCaplinkContentAchievementListGet.h"
#include "../../XFramework/cCaplinkContentAchievementRelationGet.h"
#include "../../XFramework/cCaplinkContext.h"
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
#include "sCaplinkManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUICaplinkProfile.h"
#include "uGUICaplinkTopMenu.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUICaplinkTrophyTop::getDTI() const {
    return uGUICaplinkTrophyTop::DTI;
}

void* uGUICaplinkTrophyTop::operator new(size_t sz, u32 align) {
    return uGUICaplinkTrophyTop::getAllocator()->memAlloc(sz, align, uGUICaplinkTrophyTop::DTI.getID());
}

uGUICaplinkTrophyTop::~uGUICaplinkTrophyTop() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUICaplinkTrophyTop::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUICaplinkTrophyTop::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CAP_TROPHY_TOP_GUI"), 129u, 1475461726l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CAPLINK_RES_GMD", 0u);
}

__attribute__((weak)) void uGUICaplinkTrophyTop::setup() {
    DDON_STUB("uGUICaplinkTrophyTop::setup")
    /* stub */
}

void uGUICaplinkTrophyTop::kill() {
    this->uGUIBase::kill();
}

void uGUICaplinkTrophyTop::move() {
    this->uGUIBase::move();
}

void uGUICaplinkTrophyTop::updatePtr() {
}

void uGUICaplinkTrophyTop::setFlowId(u32 flow_id) {
    // Approximate from the ELF
    mFlowId = flow_id;
    cControl* t0 = mpDecideCtrl;
    if (t0 != nullptr) {
        unsigned char t1 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 3132);
        t0->mCtrlF = t0->mCtrlF | 8u;
        cControl* t2 = mpCancelCtrl;
        if (t2 != nullptr) {
            unsigned char t3 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 3132);
            t2->mCtrlF = t2->mCtrlF | 8u;
            mList.mListCtrl.setEnableKey(false);
            u32 t5 = mFlowId;
            switch (t5 - 1u) {
                case 0:
                {
                    mRequestOffset = 0;
                    sCaplinkManager* t6 = sCaplinkManager::getInstance();
                    MT_CTSTR t7 = t6->getContentId();
                    s32 t9 = mRequestOffset;
                    s32 t10 = mRequestCount;
                    t6->contentAchievementListGet(t7, 0, 1, 0, t9, t10);
                    break;
                }
                case 1:
                {
                    mRequestOffset = 0;
                    sCaplinkManager* t13 = sCaplinkManager::getInstance();
                    s32 t14 = mRequestCount;
                    t13->contentAchievementRelationGet("", 0, 1, 0, 0, t14);
                    break;
                }
                case 2:
                {
                    sCaplinkManager* t17 = sCaplinkManager::getInstance();
                    MT_CTSTR t18 = t17->getContentId();
                    t17->contentAchievementGet(t18);
                    break;
                }
                case 3:
                {
                    sGUI* t20 = sGUI::getInstance();
                    static_cast<sGUIExt*>(t20)->loadCaplinkTrophyIcon();
                    break;
                }
                case 4:
                {
                    cControl* t21 = mpDecideCtrl;
                    if (t21 != nullptr) {
                        unsigned char t22 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t21) + 3132);
                        t21->mCtrlF = t21->mCtrlF & 0xFFFFFFF7u;
                        cControl* t23 = mpCancelCtrl;
                        if (t23 != nullptr) {
                            unsigned char t24 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t23) + 3132);
                            t23->mCtrlF = t23->mCtrlF & 0xFFFFFFF7u;
                        }
                    } else {
                        cControl* t23 = mpCancelCtrl;
                        if (t23 != nullptr) {
                            unsigned char t24 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t23) + 3132);
                            t23->mCtrlF = t23->mCtrlF & 0xFFFFFFF7u;
                        }
                    }
                    mList.mListCtrl.setEnableKey(true);
                    setupList();
                    break;
                }
                case 5:
                {
                    unsigned int t26 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t26 & 0xFFFFF7FFu;
                    if ((t26 & 18439u) == 18434) {
                        callbackChangeVisibleTrueToFalse();
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICaplinkTrophyTop::updateExit);
                    } else {
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICaplinkTrophyTop::updateExit);
                    }
                    break;
                }
                default:
                {
                    break;
                }
            }
        } else {
            mList.mListCtrl.setEnableKey(false);
            u32 t5 = mFlowId;
            switch (t5 - 1u) {
                case 0:
                {
                    mRequestOffset = 0;
                    sCaplinkManager* t6 = sCaplinkManager::getInstance();
                    MT_CTSTR t7 = t6->getContentId();
                    s32 t9 = mRequestOffset;
                    s32 t10 = mRequestCount;
                    t6->contentAchievementListGet(t7, 0, 1, 0, t9, t10);
                    break;
                }
                case 1:
                {
                    mRequestOffset = 0;
                    sCaplinkManager* t13 = sCaplinkManager::getInstance();
                    s32 t14 = mRequestCount;
                    t13->contentAchievementRelationGet("", 0, 1, 0, 0, t14);
                    break;
                }
                case 2:
                {
                    sCaplinkManager* t17 = sCaplinkManager::getInstance();
                    MT_CTSTR t18 = t17->getContentId();
                    t17->contentAchievementGet(t18);
                    break;
                }
                case 3:
                {
                    sGUI* t20 = sGUI::getInstance();
                    static_cast<sGUIExt*>(t20)->loadCaplinkTrophyIcon();
                    break;
                }
                case 4:
                {
                    cControl* t21 = mpDecideCtrl;
                    if (t21 != nullptr) {
                        unsigned char t22 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t21) + 3132);
                        t21->mCtrlF = t21->mCtrlF & 0xFFFFFFF7u;
                        cControl* t23 = mpCancelCtrl;
                        if (t23 != nullptr) {
                            unsigned char t24 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t23) + 3132);
                            t23->mCtrlF = t23->mCtrlF & 0xFFFFFFF7u;
                        }
                    } else {
                        cControl* t23 = mpCancelCtrl;
                        if (t23 != nullptr) {
                            unsigned char t24 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t23) + 3132);
                            t23->mCtrlF = t23->mCtrlF & 0xFFFFFFF7u;
                        }
                    }
                    mList.mListCtrl.setEnableKey(true);
                    setupList();
                    break;
                }
                case 5:
                {
                    unsigned int t26 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t26 & 0xFFFFF7FFu;
                    if ((t26 & 18439u) == 18434) {
                        callbackChangeVisibleTrueToFalse();
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICaplinkTrophyTop::updateExit);
                    } else {
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICaplinkTrophyTop::updateExit);
                    }
                    break;
                }
                default:
                {
                    break;
                }
            }
        }
    } else {
        cControl* t2 = mpCancelCtrl;
        if (t2 != nullptr) {
            unsigned char t3 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 3132);
            t2->mCtrlF = t2->mCtrlF | 8u;
            mList.mListCtrl.setEnableKey(false);
            u32 t5 = mFlowId;
            switch (t5 - 1u) {
                case 0:
                {
                    mRequestOffset = 0;
                    sCaplinkManager* t6 = sCaplinkManager::getInstance();
                    MT_CTSTR t7 = t6->getContentId();
                    s32 t9 = mRequestOffset;
                    s32 t10 = mRequestCount;
                    t6->contentAchievementListGet(t7, 0, 1, 0, t9, t10);
                    break;
                }
                case 1:
                {
                    mRequestOffset = 0;
                    sCaplinkManager* t13 = sCaplinkManager::getInstance();
                    s32 t14 = mRequestCount;
                    t13->contentAchievementRelationGet("", 0, 1, 0, 0, t14);
                    break;
                }
                case 2:
                {
                    sCaplinkManager* t17 = sCaplinkManager::getInstance();
                    MT_CTSTR t18 = t17->getContentId();
                    t17->contentAchievementGet(t18);
                    break;
                }
                case 3:
                {
                    sGUI* t20 = sGUI::getInstance();
                    static_cast<sGUIExt*>(t20)->loadCaplinkTrophyIcon();
                    break;
                }
                case 4:
                {
                    cControl* t21 = mpDecideCtrl;
                    if (t21 != nullptr) {
                        unsigned char t22 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t21) + 3132);
                        t21->mCtrlF = t21->mCtrlF & 0xFFFFFFF7u;
                        cControl* t23 = mpCancelCtrl;
                        if (t23 != nullptr) {
                            unsigned char t24 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t23) + 3132);
                            t23->mCtrlF = t23->mCtrlF & 0xFFFFFFF7u;
                        }
                    } else {
                        cControl* t23 = mpCancelCtrl;
                        if (t23 != nullptr) {
                            unsigned char t24 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t23) + 3132);
                            t23->mCtrlF = t23->mCtrlF & 0xFFFFFFF7u;
                        }
                    }
                    mList.mListCtrl.setEnableKey(true);
                    setupList();
                    break;
                }
                case 5:
                {
                    unsigned int t26 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t26 & 0xFFFFF7FFu;
                    if ((t26 & 18439u) == 18434) {
                        callbackChangeVisibleTrueToFalse();
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICaplinkTrophyTop::updateExit);
                    } else {
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICaplinkTrophyTop::updateExit);
                    }
                    break;
                }
                default:
                {
                    break;
                }
            }
        } else {
            mList.mListCtrl.setEnableKey(false);
            u32 t5 = mFlowId;
            switch (t5 - 1u) {
                case 0:
                {
                    mRequestOffset = 0;
                    sCaplinkManager* t6 = sCaplinkManager::getInstance();
                    MT_CTSTR t7 = t6->getContentId();
                    s32 t9 = mRequestOffset;
                    s32 t10 = mRequestCount;
                    t6->contentAchievementListGet(t7, 0, 1, 0, t9, t10);
                    break;
                }
                case 1:
                {
                    mRequestOffset = 0;
                    sCaplinkManager* t13 = sCaplinkManager::getInstance();
                    s32 t14 = mRequestCount;
                    t13->contentAchievementRelationGet("", 0, 1, 0, 0, t14);
                    break;
                }
                case 2:
                {
                    sCaplinkManager* t17 = sCaplinkManager::getInstance();
                    MT_CTSTR t18 = t17->getContentId();
                    t17->contentAchievementGet(t18);
                    break;
                }
                case 3:
                {
                    sGUI* t20 = sGUI::getInstance();
                    static_cast<sGUIExt*>(t20)->loadCaplinkTrophyIcon();
                    break;
                }
                case 4:
                {
                    cControl* t21 = mpDecideCtrl;
                    if (t21 != nullptr) {
                        unsigned char t22 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t21) + 3132);
                        t21->mCtrlF = t21->mCtrlF & 0xFFFFFFF7u;
                        cControl* t23 = mpCancelCtrl;
                        if (t23 != nullptr) {
                            unsigned char t24 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t23) + 3132);
                            t23->mCtrlF = t23->mCtrlF & 0xFFFFFFF7u;
                        }
                    } else {
                        cControl* t23 = mpCancelCtrl;
                        if (t23 != nullptr) {
                            unsigned char t24 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t23) + 3132);
                            t23->mCtrlF = t23->mCtrlF & 0xFFFFFFF7u;
                        }
                    }
                    mList.mListCtrl.setEnableKey(true);
                    setupList();
                    break;
                }
                case 5:
                {
                    unsigned int t26 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t26 & 0xFFFFF7FFu;
                    if ((t26 & 18439u) == 18434) {
                        callbackChangeVisibleTrueToFalse();
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICaplinkTrophyTop::updateExit);
                    } else {
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICaplinkTrophyTop::updateExit);
                    }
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

void uGUICaplinkTrophyTop::moveInput() {
    if (mFlowId != 5) {
        return;
    }
    mMain.mClose.execute();
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->execute();
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->execute();
    }
    mList.mListCtrl.executeCtrl();
}

void uGUICaplinkTrophyTop::moveEvent() {
    if (mList.mListCtrl.moveEvent()) {
        return;
    }
    switch (getInputEvent()) {
    case INPUTEVENT_DECIDE:
        if (uGUICaplinkTopMenu* t1 = mpOwner) {
            // workaround
            char* t2 = reinterpret_cast<char*>(&mList.mListCtrl);
            const u32 t3 = *reinterpret_cast<const u32*>(t2 + 0x26c);
            const cListInfo* t4 = static_cast<cListInfo*>(t3 < reinterpret_cast<MtTypedArray<cScrollListInfoBase>*>(t2 + 0x110)->length() ? (*reinterpret_cast<MtTypedArray<cScrollListInfoBase>*>(t2 + 0x110))[t3] : nullptr);
            if (t4 != nullptr) {
                const char* t5 = reinterpret_cast<const char*>(&t4->mContentId);
                char* t6 = reinterpret_cast<char*>(t1);
                // workaround
                t6 += 0xb9c;
                if (t6 != t5) {
                    MT_CTSTR t7 = reinterpret_cast<const char*>(t4) + (0x28 + 0x4);
                    char* t8 = t6 + 0x4;
                    const s32 t9 = static_cast<s32>(strlen(t7));
                    const u32 t10 = t9 <= 32 ? t9 : 32;
                    *reinterpret_cast<u32*>(t6) = t10;
                    if (t10 != 0) {
                        memcpy(t8, t7, t10);
                        t8[t10] = 0;
                    } else {
                        *t8 = 0;
                    }
                }
            }
        }
        setFlowId(FLOW_END);
        break;
    case INPUTEVENT_CANCEL:
        if (uGUICaplinkTopMenu* t11 = mpOwner) {
            char* t12 = reinterpret_cast<char*>(t11);
            // workaround
            t12 += 0xb9c;
            char* t13 = t12 + 0x4;
            if (t13 != static_cast<MT_CTSTR>("")) {
                *reinterpret_cast<u32*>(t12) = 0;
                *t13 = 0;
            }
        }
        setFlowId(FLOW_END);
        break;
    }
}

__attribute__((weak)) void uGUICaplinkTrophyTop::updateMove() {
    DDON_STUB("uGUICaplinkTrophyTop::updateMove")
    /* stub */
}

void uGUICaplinkTrophyTop::updateExit() {
    end();
}

void uGUICaplinkTrophyTop::updateGetAchieveList() {
    const nCaplink::ContentAchievementListGetAns& listener = sCaplinkManager::getInstance()->getContentAchievementListGetAns();
    switch (listener.getStatus()) {
    case nCaplink::ContextListener::STATUS_FINISH: {
        const s32 total = listener.getTotal();
        if (mpOwner != nullptr) {
            mpOwner->setupCaptrophyListInfo();
        }
        sCaplinkManager::getInstance()->initContentAchievementList();
        if (mRequestOffset + mRequestCount < total) {
            mRequestOffset += mRequestCount;
            setupGetAchieveList();
        } else {
            setFlowId(FLOW_GET_ACHIEVE_RELATION);
        }
        break;
    }
    case nCaplink::ContextListener::STATUS_NONE:
    case nCaplink::ContextListener::STATUS_ERROR:
        setFlowId(FLOW_END);
        break;
    default:
        break;
    }
}

void uGUICaplinkTrophyTop::updateGetAchieveRelation() {
    const nCaplink::ContentAchievementRelationGetAns& listener = sCaplinkManager::getInstance()->getContentAchievementRelationGetAns();
    switch (listener.getStatus()) {
    case nCaplink::ContextListener::STATUS_FINISH: {
        const s32 total = listener.getTotal();
        if (mpOwner != nullptr) {
            mpOwner->setupCaptrophyRelationInfo();
        }
        sCaplinkManager::getInstance()->initContentAchievementRelation();
        if (mRequestOffset + mRequestCount < total) {
            mRequestOffset += mRequestCount;
            setupGetAchieveRelation();
        } else {
            setFlowId(FLOW_GET_ACHIEVE);
        }
        break;
    }
    case nCaplink::ContextListener::STATUS_NONE:
    case nCaplink::ContextListener::STATUS_ERROR:
        setFlowId(FLOW_END);
        break;
    default:
        break;
    }
}

__attribute__((weak)) void uGUICaplinkTrophyTop::setupList() {
    DDON_STUB("uGUICaplinkTrophyTop::setupList")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTrophyTop::setupListItem(uGUIBase::cScrollListItemBase* pListItem, uGUIBase::cScrollListInfoBase* pListInfo, u32 index) {
    DDON_STUB("uGUICaplinkTrophyTop::setupListItem")
    /* stub */
}

void uGUICaplinkTrophyTop::hideListItem(uGUIBase::cScrollListItemBase* pListItem) {
    if (pListItem == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pListItem);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgTitle), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgComment), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgNum), "", 0u, false);
    if (pItem->mpInstAnimStamp != nullptr) {
        pItem->mpInstAnimStamp->setVisible(false);
    }
    if (pItem->mpInstAnimLoading != nullptr) {
        pItem->mpInstAnimLoading->setVisible(false);
    }
    pItem->mIcon.clear();
    cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pListItem->mpInstBase), false);
}

inline void uGUICaplinkTrophyTop::eventCancel() {
    if (mpOwner == nullptr) {
        return;
    }
    if ("" == (&mpOwner->mContentId.mStr[0])) {
        return;
    }
    mpOwner->mContentId.mLength = 0;
    mpOwner->mContentId.mStr[0] = 0;
}

u32 uGUICaplinkTrophyTop::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUICaplinkTrophyTop::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

bool uGUICaplinkTrophyTop::evCtrlScrl(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            mList.mListCtrl.setListPos(false);
            setInputEvent(66u);
            return false;
        }
    }
    return true;
}

MtObject* uGUICaplinkTrophyTop::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkTrophyTop;
}

const MtDTI& uGUICaplinkTrophyTop::cListItem::getDTI() const {
    return uGUICaplinkTrophyTop::cListItem::DTI;
}

MtObject* uGUICaplinkTrophyTop::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkTrophyTop::cListItem;
}

const MtDTI& uGUICaplinkTrophyTop::cListInfo::getDTI() const {
    return uGUICaplinkTrophyTop::cListInfo::DTI;
}

MtObject* uGUICaplinkTrophyTop::cListInfo::MyDTI::newInstance() const {
    return new (16u) cListInfo;
}

inline uGUICaplinkTrophyTop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkTrophyTop::MyDTI uGUICaplinkTrophyTop::DTI("uGUICaplinkTrophyTop", &::uGUIBase::DTI, 4544ul, 0u, 0u);

inline uGUICaplinkTrophyTop::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkTrophyTop::cListInfo::MyDTI uGUICaplinkTrophyTop::cListInfo::DTI("uGUICaplinkTrophyTop::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 80ul, 0u, 0u);

inline uGUICaplinkTrophyTop::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkTrophyTop::cListItem::MyDTI uGUICaplinkTrophyTop::cListItem::DTI("uGUICaplinkTrophyTop::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 160ul, 0u, 0u);

