// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIJobSelectCommon.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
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
#include "../../XFramework/nGUI.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIJobSelectCommon::getDTI() const {
    return uGUIJobSelectCommon::DTI;
}

void* uGUIJobSelectCommon::operator new(size_t sz, u32 align) {
    return uGUIJobSelectCommon::getAllocator()->memAlloc(sz, align, uGUIJobSelectCommon::DTI.getID());
}

uGUIJobSelectCommon::~uGUIJobSelectCommon() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpSoundRes == nullptr) {
        return;
    }
    mpSoundRes->release();
    mpSoundRes = nullptr;
}

void uGUIJobSelectCommon::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIJobSelectCommon::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_JOBSEL_ALL_GUI"), 129u, 1456383245l))) != nullptr) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_JOB_SELECT_GMD", 0u)) {
                if (mMode == 1) {
                    if ((mpSoundRes == nullptr) && ((mpSoundRes = static_cast<rSoundRequest*>(uiCreateResource(rArchiveListArray::convTagId("uGUIJobOrbTree"), rArchiveListArray::convSearchId("RES_ID_ID_ORB_SRQR"), 129u, 0l))) == nullptr)) {
                        return false;
                    }
                }
                return true;
            }
        }
    } else {
        if (loadGMDarc(getArcTag(0u), "RES_ID_JOB_SELECT_GMD", 0u)) {
            if (mMode == 1) {
                if ((mpSoundRes == nullptr) && ((mpSoundRes = static_cast<rSoundRequest*>(uiCreateResource(rArchiveListArray::convTagId("uGUIJobOrbTree"), rArchiveListArray::convSearchId("RES_ID_ID_ORB_SRQR"), 129u, 0l))) == nullptr)) {
                    return false;
                }
            }
            return true;
        }
    }
    return false;
}

__attribute__((weak)) void uGUIJobSelectCommon::setup() {
    DDON_STUB("uGUIJobSelectCommon::setup")
    /* stub */
}

void uGUIJobSelectCommon::moveInput() {
    if (mFlowId != 1) {
        return;
    }
    mList.mListCtrl.executeCtrl();
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->execute();
    }
    if (mpCancelCtrl == nullptr) {
        return;
    }
    mpCancelCtrl->execute();
}

void uGUIJobSelectCommon::moveEvent() {
    if (mList.mListCtrl.moveEvent()) {
        if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
            if (mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)] != nullptr) {
                mJobId = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 40);
            }
        }
    } else {
        if (getInputEvent() != 67) {
            if (getInputEvent() == 66) {
                mIsDecide = true;
                mFlowId = 2;
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
                }
                if (mpCancelCtrl != nullptr) {
                    mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF | 8u;
                }
                setPlayingFlow(getFlow(34u), true);
            } else {
                if (mIsOutEnd) {
                    mFlowId = 3;
                    if (mpDecideCtrl != nullptr) {
                        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
                    }
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF | 8u;
                        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
                        if ((t0 & 18439u) == 18434) {
                            callbackChangeVisibleTrueToFalse();
                        }
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIJobSelectCommon::updateExit);
                    } else {
                        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
                        if ((t0 & 18439u) == 18434) {
                            callbackChangeVisibleTrueToFalse();
                        }
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIJobSelectCommon::updateExit);
                    }
                }
            }
        } else {
            mFlowId = 2;
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
            }
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF | 8u;
            }
            setPlayingFlow(getFlow(34u), true);
        }
    }
}

void uGUIJobSelectCommon::updateMove() {
    mList.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
    (&mList.mListItem[0].mIcon)->update();
    (&mList.mListItem[1].mIcon)->update();
    (&mList.mListItem[2].mIcon)->update();
    (&mList.mListItem[3].mIcon)->update();
    (&mList.mListItem[4].mIcon)->update();
    (&mList.mListItem[5].mIcon)->update();
    (&mList.mListItem[6].mIcon)->update();
    (&mList.mListItem[7].mIcon)->update();
    (&mList.mListItem[8].mIcon)->update();
    (&mList.mListItem[9].mIcon)->update();
    (&mList.mListItem[10].mIcon)->update();
    (&mList.mListItem[11].mIcon)->update();
    (&mList.mListItem[12].mIcon)->update();
    (&mList.mListItem[13].mIcon)->update();
    (&mList.mListItem[14].mIcon)->update();
    (&mList.mListItem[15].mIcon)->update();
}

void uGUIJobSelectCommon::updateExit() {
    end();
}

__attribute__((weak)) void uGUIJobSelectCommon::setupList() {
    DDON_STUB("uGUIJobSelectCommon::setupList")
    /* stub */
}

__attribute__((weak)) void uGUIJobSelectCommon::setupListItem(uGUIBase::cScrollListItemBase* pItem, uGUIBase::cScrollListInfoBase* pInfo, u32 index) {
    DDON_STUB("uGUIJobSelectCommon::setupListItem")
    /* stub */
}

void uGUIJobSelectCommon::hideListItem(uGUIBase::cScrollListItemBase* pItem) {
    if (pItem == nullptr) {
        return;
    }
    cListItem* pListItem = static_cast<cListItem*>(pItem);
    setObjectMessage(static_cast<cGUIObject*>(pListItem->mpObjMsgLvUnit), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pListItem->mpObjMsgLvVal), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pListItem->mpObjMsgName), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pListItem->mpObjMsgValue), "", 0u, false);
    if (pListItem->mIcon.mpInstance != nullptr) {
        pListItem->mIcon.mpInstance->setVisible(false);
    }
    cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pItem->mpInstBase), false);
}

void uGUIJobSelectCommon::evChangeFlow(const nGUI::FLOW* pNewFlow, const nGUI::FLOW* pNowFlow) {
    if (pNewFlow == nullptr) {
        return;
    }
    if (pNewFlow != getFlow(2u)) {
        return;
    }
    mIsOutEnd = true;
}

u32 uGUIJobSelectCommon::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
            cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]);
            if (pInfo != nullptr) {
                if (pInfo->mIsEnable) {
                    if (mMode == 1) {
                        msg->changeSE = 0;
                        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, 10u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                    } else {
                        msg->changeSE = 4;
                    }
                    setInputEvent(66u);
                    return 1;
                }
                if (mMode == 1) {
                    sGUI* t0 = sGUI::getInstance();
                    MT_CTSTR t1 = static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 2u);
                    static_cast<sGUIExt*>(t0)->requestAnnounce(t1, 1u, static_cast<sGUIExt*>(sGUI::getInstance())->getJobName(pInfo->mJobId), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                }
            }
        }
        msg->changeSE = 20;
    }
    setInputEvent(2u);
    return 0;
}

u32 uGUIJobSelectCommon::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 1;
}

bool uGUIJobSelectCommon::evCtrlScrl(cControl::Message* msg) {
    if (msg != nullptr) {
        if (static_cast<unsigned int>(msg->reason) > 3) {
            if (msg->reason == nGUIExt::MOUSE_MCLICK) {
                if (mMode == 1) {
                    msg->changeSE = 0;
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, 4u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                }
            } else {
                if (msg->reason == nGUIExt::MOUSE_LCLICK) {
                    if (mList.mListCtrl.getCtrl() != nullptr) {
                        if (mList.mListCtrl.getCtrl()->getCurrentPos() != mList.mListCtrl.getCtrl()->mOldPos) {
                            if (mMode == 1) {
                                static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, 4u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                            }
                        }
                    }
                    mList.mListCtrl.setListPos(false);
                    if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
                        if (mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)] != nullptr) {
                            mJobId = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 40);
                        }
                    }
                    evCtrlDecide(msg);
                    return false;
                }
            }
        } else {
            if (mMode == 1) {
                msg->changeSE = 0;
                static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, 4u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
            }
        }
    }
    return true;
}

inline uGUIJobSelectCommon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobSelectCommon::MyDTI uGUIJobSelectCommon::DTI("uGUIJobSelectCommon", &::uGUIBase::DTI, 6384ul, 0u, 0u);

MtObject* uGUIJobSelectCommon::MyDTI::newInstance() const {
    return new (16u) uGUIJobSelectCommon;
}

const MtDTI& uGUIJobSelectCommon::cListItem::getDTI() const {
    return uGUIJobSelectCommon::cListItem::DTI;
}

inline uGUIJobSelectCommon::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobSelectCommon::cListItem::MyDTI uGUIJobSelectCommon::cListItem::DTI("uGUIJobSelectCommon::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 208ul, 0u, 0u);

MtObject* uGUIJobSelectCommon::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIJobSelectCommon::cListItem;
}

const MtDTI& uGUIJobSelectCommon::cListInfo::getDTI() const {
    return uGUIJobSelectCommon::cListInfo::DTI;
}

void* uGUIJobSelectCommon::cListInfo::operator new(size_t sz, u32 align) {
    return uGUIJobSelectCommon::cListInfo::getAllocator()->memAlloc(sz, align, uGUIJobSelectCommon::cListInfo::DTI.getID());
}

void uGUIJobSelectCommon::cListInfo::operator delete(void* p_addr) {
    uGUIJobSelectCommon::cListInfo::getAllocator()->memFree(p_addr);
}

inline uGUIJobSelectCommon::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobSelectCommon::cListInfo::MyDTI uGUIJobSelectCommon::cListInfo::DTI("uGUIJobSelectCommon::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 64ul, 0u, 0u);

MtObject* uGUIJobSelectCommon::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIJobSelectCommon::cListInfo;
}

template MtTypedArray<uGUIJobSelectCommon::cListInfo>::~MtTypedArray();

