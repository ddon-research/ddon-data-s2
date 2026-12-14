// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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
#include "nNet.h"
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

const MtDTI& uGUIInfo::getDTI() const {
    return uGUIInfo::DTI;
}

void* uGUIInfo::operator new(size_t sz, u32 align) {
    return uGUIInfo::getAllocator()->memAlloc(sz, align, uGUIInfo::DTI.getID());
}

__attribute__((noinline)) uGUIInfo::~uGUIInfo() {
    // Approximate from the ELF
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

__attribute__((weak)) void uGUIInfo::setup() {
    DDON_STUB("uGUIInfo::setup")
    /* stub */
}

void uGUIInfo::kill() {
    this->uGUIBase::kill();
}

void uGUIInfo::move() {
    this->uGUIBase::move();
}

__attribute__((weak)) void uGUIInfo::beginAnnounce(u32 flag, MT_CTSTR msg, MT_CTSTR pAnalyzerMsg0, MT_CTSTR pAnalyzerMsg1, bool isAnalyze) {
    DDON_STUB("uGUIInfo::beginAnnounce")
    /* stub */
}

bool uGUIInfo::isEnableAnnounce() {
    // Approximate from the ELF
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

__attribute__((weak)) u32 uGUIInfo::setFlagList(uGUIInfo::stList* pList) {
    DDON_STUB("uGUIInfo::setFlagList")
    return {};
}

__attribute__((weak)) void uGUIInfo::updateMove() {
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

__attribute__((weak)) void uGUIInfo::setFlowId(u32 flow_id) {
    DDON_STUB("uGUIInfo::setFlowId")
    /* stub */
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
    // Approximate from the ELF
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

__attribute__((weak)) void uGUIInfo::initAnnounce() {
    DDON_STUB("uGUIInfo::initAnnounce")
    /* stub */
}

__attribute__((weak)) void uGUIInfo::updateAnnounce() {
    DDON_STUB("uGUIInfo::updateAnnounce")
    /* stub */
}

__attribute__((weak)) void uGUIInfo::checkListUpdate() {
    DDON_STUB("uGUIInfo::checkListUpdate")
    /* stub */
}

__attribute__((weak)) void uGUIInfo::createList() {
    DDON_STUB("uGUIInfo::createList")
    /* stub */
}

void uGUIInfo::initSingle() {
    // Approximate from the ELF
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

__attribute__((weak)) void uGUIInfo::setupListMessage(cGUIObjMessage* pObj, u32 flag, u32 id) {
    DDON_STUB("uGUIInfo::setupListMessage")
    /* stub */
}

__attribute__((weak)) void uGUIInfo::initList() {
    DDON_STUB("uGUIInfo::initList")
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
        cListInfo* pInfo = static_cast<cListInfo*>(pInfoBase);
        setupListMessage(pItem->mpObjMsg, pInfo->mFlag, pInfo->mID);
    } else {
        cListInfo* pInfo = static_cast<cListInfo*>(pInfoBase);
        setupListMessage(pItem->mpObjMsg, pInfo->mFlag, pInfo->mID);
    }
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

inline uGUIInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIInfo::MyDTI uGUIInfo::DTI("uGUIInfo", &::uGUIBase::DTI, 7264ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIInfo::MyDTI::newInstance() const {
    DDON_STUB("uGUIInfo::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUIInfo::cListItem::getDTI() const {
    return uGUIInfo::cListItem::DTI;
}

inline uGUIInfo::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIInfo::cListItem::MyDTI uGUIInfo::cListItem::DTI("uGUIInfo::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 112ul, 0u, 0u);

MtObject* uGUIInfo::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIInfo::cListItem;
}

uGUIInfo::stList::stList() {
    DDON_STUB("uGUIInfo::stList::stList")
    /* stub */
}

const MtDTI& uGUIInfo::cListInfo::getDTI() const {
    return uGUIInfo::cListInfo::DTI;
}

inline uGUIInfo::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIInfo::cListInfo::MyDTI uGUIInfo::cListInfo::DTI("uGUIInfo::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIInfo::cListInfo::MyDTI::newInstance() const {
    DDON_STUB("uGUIInfo::cListInfo::MyDTI::newInstance")
    return nullptr;
}

