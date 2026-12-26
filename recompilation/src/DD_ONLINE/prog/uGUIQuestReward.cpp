// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIQuestReward.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Quest.h"
#include "Protocol/UserSession/S2C.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIPopDetail01.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIQuestReward::getDTI() const {
    return uGUIQuestReward::DTI;
}

void* uGUIQuestReward::operator new(size_t sz, u32 align) {
    return uGUIQuestReward::getAllocator()->memAlloc(sz, align, uGUIQuestReward::DTI.getID());
}

uGUIQuestReward::~uGUIQuestReward() {
    if (mpSeRes != nullptr) {
        mpSeRes->release();
        mpSeRes = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (sQuestManagerExt::getInstance() == nullptr) {
        return;
    }
    sQuestManagerExt::getInstance()->releaseRewardBox();
}

void uGUIQuestReward::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIQuestReward::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_REWARD_GUI"), 129u, 1450340137l))) != nullptr) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_GMD", 0u)) {
                if (loadGMDarc(getArcTag(0u), "RES_ID_QUEST_RES_GMD", 1u)) {
                    if ((mpSeRes == nullptr) && ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_REWARD_SRQR"), 129u, 0l))) == nullptr)) {
                        return false;
                    }
                    return true;
                }
            }
        }
    } else {
        if (loadGMDarc(getArcTag(0u), "RES_ID_GMD", 0u)) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_QUEST_RES_GMD", 1u)) {
                if ((mpSeRes == nullptr) && ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_REWARD_SRQR"), 129u, 0l))) == nullptr)) {
                    return false;
                }
                return true;
            }
        }
    }
    return false;
}

__attribute__((weak)) void uGUIQuestReward::setup() {
    DDON_STUB("uGUIQuestReward::setup")
    /* stub */
}

void uGUIQuestReward::kill() {
    if (mpPopDetail != nullptr) {
        mpPopDetail->kill();
        mpPopDetail = nullptr;
    }
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->kill();
        mpSystemMsg = nullptr;
    }
    this->uGUIBase::kill();
}

void uGUIQuestReward::updatePtr() {
    if (mpPopDetail != nullptr) {
        if (!mpPopDetail->isEnable()) {
            mpPopDetail = nullptr;
        }
    }
    if (mpSystemMsg == nullptr) {
        return;
    }
    if (mpSystemMsg->isEnable()) {
        return;
    }
    mpSystemMsg = nullptr;
}

__attribute__((weak)) void uGUIQuestReward::adjustScale() {
    DDON_STUB("uGUIQuestReward::adjustScale")
    /* stub */
}

void uGUIQuestReward::moveInput() {
    if (mFlowId == 3) {
        mMain.mClose.execute();
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->execute();
        }
        if (mpRewardUDCtrl != nullptr) {
            mpRewardUDCtrl->execute();
        }
        if (mpRewardLRCtrl != nullptr) {
            mpRewardLRCtrl->execute();
        }
        if (mpButtonCtrl != nullptr) {
            mpButtonCtrl->execute();
        }
        mList.mListCtrl.executeCtrl();
        mReward.mListCtrl.executeCtrl();
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->execute();
        }
    } else {
        if (mFlowId == 2) {
            mMain.mClose.execute();
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->execute();
            }
            if (mList.mListCtrl.mInfoArray.mLength != 0) {
                if (mpRewardUDCtrl != nullptr) {
                    mpRewardUDCtrl->execute();
                }
                if (mpButtonCtrl != nullptr) {
                    mpButtonCtrl->execute();
                }
                mList.mListCtrl.executeCtrl();
                mReward.mListCtrl.executeCtrl();
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->execute();
                }
            }
        }
    }
}

void uGUIQuestReward::moveEvent() {
    const u32 input_event = getInputEvent();
    if (mList.mListCtrl.moveEvent()) {
        cGUIInstAnimation* t1 = mList.mListCtrl.mCursor.mpInstance;
        if (t1 != nullptr) {
            t1->setVisible(true);
            uGUIBase* t3 = mList.mListCtrl.mpOwner;
            unsigned long t4 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 14576);
            u32 t5 = t3->getBasePointerPriority();
            (&mList.mListCtrl.mCursor)->setPosPointerReqAuto(true, t5);
            createRewardList();
            u32 t8 = mList.mListCtrl.getInputEvent();
            if (t8 == 14) {
                u32 t12 = mFlowId;
                if (t12 == 3) {
                    rewardDecide();
                } else {
                    if (t12 == 2) {
                        listDecide();
                    }
                }
            }
        } else {
            uGUIBase* t3 = mList.mListCtrl.mpOwner;
            unsigned long t4 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 14576);
            u32 t5 = t3->getBasePointerPriority();
            (&mList.mListCtrl.mCursor)->setPosPointerReqAuto(true, t5);
            createRewardList();
            u32 t8 = mList.mListCtrl.getInputEvent();
            if (t8 == 14) {
                u32 t12 = mFlowId;
                if (t12 == 3) {
                    rewardDecide();
                } else {
                    if (t12 == 2) {
                        listDecide();
                    }
                }
            }
        }
    } else {
        bool t10 = mReward.mListCtrl.moveEvent();
        if (!t10) {
            switch (input_event - 66u) {
                case 0:
                {
                    u32 t12 = mFlowId;
                    if (t12 == 3) {
                        rewardDecide();
                    } else {
                        if (t12 == 2) {
                            listDecide();
                        }
                    }
                    break;
                }
                case 1:
                {
                    u32 t13 = mFlowId;
                    if (t13 == 3) {
                        createRewardList();
                        setFlowId(2u);
                    } else {
                        if (t13 == 2) {
                            setFlowId(12u);
                        }
                    }
                    break;
                }
                case 2:
                {
                    u32 t15 = mFlowId;
                    if ((mFlowId & 0xFFFFFFFEu) == 2) {
                        setFlowId(12u);
                    }
                    break;
                }
                case 3:
                {
                    u32 t16 = mFlowId;
                    if (t16 == 3) {
                        adjustRewardCursor();
                    } else {
                        if (t16 == 2) {
                            cGUIInstAnimation* t17 = mList.mListCtrl.mCursor.mpInstance;
                            if (t17 != nullptr) {
                                t17->setVisible(true);
                                uGUIBase* t19 = mList.mListCtrl.mpOwner;
                                unsigned long t20 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 14576);
                                u32 t21 = t19->getBasePointerPriority();
                                (&mList.mListCtrl.mCursor)->setPosPointerReqAuto(true, t21);
                                createRewardList();
                            } else {
                                uGUIBase* t19 = mList.mListCtrl.mpOwner;
                                unsigned long t20 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 14576);
                                u32 t21 = t19->getBasePointerPriority();
                                (&mList.mListCtrl.mCursor)->setPosPointerReqAuto(true, t21);
                                createRewardList();
                            }
                        }
                    }
                    break;
                }
                default:
                {
                    break;
                }
            }
        } else {
            adjustRewardCursor();
        }
    }
}

void uGUIQuestReward::setFlowId(u32 flow_id) {
    mFlowId = flow_id;
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF | 8u;
    }
    if (mpRewardUDCtrl != nullptr) {
        mpRewardUDCtrl->mCtrlF = mpRewardUDCtrl->mCtrlF | 8u;
    }
    if (mpRewardLRCtrl != nullptr) {
        mpRewardLRCtrl->mCtrlF = mpRewardLRCtrl->mCtrlF | 8u;
    }
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->mCtrlF = mpButtonCtrl->mCtrlF | 8u;
    }
    mList.mListCtrl.setEnableKey(false);
    mReward.mListCtrl.setEnableKey(false);
    (&mList.mListCtrl.mCursor)->setPosPointerReqAuto(false, mList.mListCtrl.mpOwner->getBasePointerPriority());
    u32 v5_0;
    if (mReward.mListCtrl.mpOwner == nullptr) {
        v5_0 = 10;
    } else {
        v5_0 = mReward.mListCtrl.mpOwner->getBasePointerPriority();
    }
    mReward.mListCtrl.mIsAutoDispPointer = false;
    mReward.mListCtrl.mPointerPrio = v5_0;
    static_cast<sGUIExt*>(sGUI::getInstance())->clearPointerGuideMsg();
    if (mpPopDetail != nullptr) {
        mpPopDetail->mIsDraw = false;
    }
    mDrawItemId = 0;
    mSelectItemId = 0;
    u32 v16_0;
    switch (mFlowId - 1u) {
        case 0:
        {
            if (mMode != 0) {
                sQuestManagerExt::getInstance()->requestGetCycleContentsRewardList();
                goto region_c0c9d1;
            } else {
                sQuestManagerExt::getInstance()->requestGetRewardBoxList();
                goto region_c0c9d1;
            }
            break;
        }
        case 1:
        {
            if (mpDecideCtrl == nullptr) {
                goto region_c0c899;
            } else {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                goto region_c0c899;
            }
            break;
        }
        case 2:
        {
            if (mpDecideCtrl == nullptr) {
                goto region_c0c94d;
            } else {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                goto region_c0c94d;
            }
            break;
        }
        case 4:
        {
            setupDialog();
            goto region_c0c9d1;
        }
        case 5:
        {
            setupDialog();
            goto region_c0c9d1;
        }
        case 6:
        {
            setupDialog();
            goto region_c0c9d1;
        }
        case 8:
        {
            setupNotice();
            goto region_c0c9d1;
        }
        case 9:
        {
            setupNotice();
            goto region_c0c9d1;
        }
        case 10:
        {
            setupNotice();
            goto region_c0c9d1;
        }
        case 11:
        {
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
            if ((t0 & 18439u) == 18434) {
                callbackChangeVisibleTrueToFalse();
            }
            break;
        }
        default:
        {
            v16_0 = mFlowId;
            goto region_c0c9d7;
        }
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQuestReward::updateExit);
    goto region_c0c9d1;
    region_c0c94d:;
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    if (mpRewardUDCtrl != nullptr) {
        mpRewardUDCtrl->mCtrlF = mpRewardUDCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    mReward.mListCtrl.setEnableKey(true);
    adjustRewardCursor();
    goto region_c0c9d1;
    region_c0c899:;
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    mList.mListCtrl.setEnableKey(true);
    (&mReward.mButton[0])->setFocus(false);
    (&mReward.mButton[1])->setFocus(false);
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->setCurrentPos(0, false);
    }
    if (mList.mListCtrl.mCursor.mpInstance != nullptr) {
        mList.mListCtrl.mCursor.mpInstance->setVisible(true);
    }
    (&mList.mListCtrl.mCursor)->setPosPointerReqAuto(true, mList.mListCtrl.mpOwner->getBasePointerPriority());
    createRewardList();
    region_c0c9d1:;
    v16_0 = mFlowId;
    region_c0c9d7:;
    if (v16_0 <= 12u) {
        if (((4103u >> (v16_0 & 31u)) & 1u) != 0) {
            mList.mListCtrl.mIsDecide = false;
            goto region_c0c9f6;
        }
    }
    mList.mListCtrl.mIsDecide = true;
    region_c0c9f6:;
    mList.mListCtrl.setListFocus(false);
}

__attribute__((weak)) void uGUIQuestReward::updateMove() {
    DDON_STUB("uGUIQuestReward::updateMove")
    /* stub */
}

void uGUIQuestReward::updateExit() {
    end();
}

__attribute__((weak)) void uGUIQuestReward::updateBoxNum() {
    DDON_STUB("uGUIQuestReward::updateBoxNum")
    /* stub */
}

__attribute__((weak)) bool uGUIQuestReward::isBoxFull(bool isAllSelect) {
    DDON_STUB("uGUIQuestReward::isBoxFull")
    return {};
}

__attribute__((weak)) void uGUIQuestReward::createItemList(MtTypedArray<sItemManager::cItemList>& list, bool isAll) {
    DDON_STUB("uGUIQuestReward::createItemList")
    /* stub */
}

__attribute__((weak)) u32 uGUIQuestReward::getNeedEmptySlotNum(sItemManager::cItemBag* pBox, sItemManager::cItemBag* pExBox, MtTypedArray<sItemManager::cItemList>& list) {
    DDON_STUB("uGUIQuestReward::getNeedEmptySlotNum")
    return {};
}

__attribute__((weak)) u32 uGUIQuestReward::getUseSlotNum() {
    DDON_STUB("uGUIQuestReward::getUseSlotNum")
    return {};
}

__attribute__((weak)) bool uGUIQuestReward::isLoadListComplete() {
    DDON_STUB("uGUIQuestReward::isLoadListComplete")
    return {};
}

__attribute__((weak)) void uGUIQuestReward::createList() {
    DDON_STUB("uGUIQuestReward::createList")
    /* stub */
}

__attribute__((weak)) void uGUIQuestReward::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIQuestReward::setupListItem")
    /* stub */
}

void uGUIQuestReward::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsg), "", 0u, false);
}

__attribute__((weak)) bool uGUIQuestReward::beginFlash() {
    DDON_STUB("uGUIQuestReward::beginFlash")
    return {};
}

void uGUIQuestReward::rewardDecide() {
    // Approximate from the ELF
    s32 v1_0;
    if (mpRewardUDCtrl != nullptr) {
        if (static_cast<unsigned int>(mpRewardUDCtrl->getCurrentPos()) >= static_cast<unsigned int>(mpRewardUDCtrl->getItemNum() - 1)) {
            if (mpButtonCtrl != nullptr) {
                if (mpButtonCtrl->mCurrentPos != 0) {
                    setFlowId(5u);
                } else {
                    setFlowId(6u);
                }
            } else {
                setFlowId(6u);
            }
            return;
        }
        v1_0 = mpRewardUDCtrl->getCurrentPos();
    } else {
        v1_0 = 0;
    }
    s32 v2_0;
    if (mpRewardLRCtrl == nullptr) {
        v2_0 = 0;
    } else {
        v2_0 = mpRewardLRCtrl->getCurrentPos();
    }
    if (static_cast<unsigned int>(v1_0) >= (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 38504))) {
        return;
    } else {
        unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 38520)) + (static_cast<long>(v1_0) * 8)) + 0);
        if (t0 == 0) {
            return;
        } else {
            if (static_cast<unsigned int>(v2_0) > 6) {
                return;
            } else {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0 + (static_cast<unsigned long>(static_cast<unsigned int>(v2_0)) * 48)) + 75)) != 0) {
                    mReward.mListCtrl.setupAllItem();
                    adjustRewardCursor();
                    updateBoxNum();
                    return;
                } else {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0 + (static_cast<unsigned long>(static_cast<unsigned int>(v2_0)) * 48)) + 73) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0 + (static_cast<unsigned long>(static_cast<unsigned int>(v2_0)) * 48)) + 73)) ^ 1;
                    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0 + (static_cast<unsigned long>(static_cast<unsigned int>(v2_0)) * 48)) + 72)) == 0) {
                        mReward.mListCtrl.setupAllItem();
                        adjustRewardCursor();
                        updateBoxNum();
                        return;
                    } else {
                        unsigned int v3_5 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 38200);
                        if (v3_5 == 0) {
                            mReward.mListCtrl.setupAllItem();
                            adjustRewardCursor();
                            updateBoxNum();
                            return;
                        } else {
                            MtObject* * v3_3 = mReward.mInfo.getBuffer();
                            for (unsigned int i3_4 = 0;;) {
                                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_3[static_cast<int>(i3_4)]) + 24)) == static_cast<unsigned int>(v2_0)) {
                                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_3[static_cast<int>(i3_4)]) + 28)) != static_cast<unsigned int>(v1_0)) {
                                        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v3_3[static_cast<int>(i3_4)]) + 32)) != 0) {
                                            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v3_3[static_cast<int>(i3_4)]) + 33) = 0;
                                        }
                                    }
                                } else {
                                    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v3_3[static_cast<int>(i3_4)]) + 32)) != 0) {
                                        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v3_3[static_cast<int>(i3_4)]) + 33) = 0;
                                    }
                                }
                                if ((i3_4 + 1u) < v3_5) {
                                    i3_4 += 1u;
                                } else {
                                    break;
                                }
                            }
                            mReward.mListCtrl.setupAllItem();
                            adjustRewardCursor();
                            updateBoxNum();
                            return;
                        }
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void uGUIQuestReward::createRewardList() {
    DDON_STUB("uGUIQuestReward::createRewardList")
    /* stub */
}

void uGUIQuestReward::setupHeader(u32& header_num, s32& list_pos, MT_CTSTR msg, u32 charge_type) {
    u32 t0 = header_num;
    if (t0 <= 5u) {
        header_num = t0 + 1u;
        setInstanceVisible(static_cast<cGUIInstance*>(mReward.mHeader[t0].mpInstNull), true);
        if (mReward.mHeader[t0].mpInstNull != nullptr) {
            mReward.mHeader[t0].mpInstNull->setPositionY(static_cast<float>(list_pos));
        }
        setObjectMessage(static_cast<cGUIObject*>(mReward.mHeader[t0].mpObjMsg), msg, 0u, false);
        if (charge_type == 2) {
            if (mReward.mQuestType == nQuest::QUEST_TYPE_END_CONTENTS) {
                mReward.mHeader[t0].mCharge.addData(41u, 96u, static_cast<MT_CTSTR>(nullptr));
            } else {
                mReward.mHeader[t0].mCharge.addData(13u, 96u, static_cast<MT_CTSTR>(nullptr));
            }
        } else {
            if (charge_type == 1) {
                mReward.mHeader[t0].mCharge.addData(12u, 96u, static_cast<MT_CTSTR>(nullptr));
            }
        }
        list_pos = mReward.mHeaderOffset + (list_pos);
    }
}

__attribute__((weak)) void uGUIQuestReward::addRewardInfo(u32& count, const CRewardBoxItem* pReward, s32& top_pos, s32& list_pos) {
    DDON_STUB("uGUIQuestReward::addRewardInfo")
    /* stub */
}

__attribute__((weak)) void uGUIQuestReward::clearRewardFocus() {
    DDON_STUB("uGUIQuestReward::clearRewardFocus")
    /* stub */
}

__attribute__((weak)) void uGUIQuestReward::setupRewardItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIQuestReward::setupRewardItem")
    /* stub */
}

void uGUIQuestReward::hideRewardItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cRewardItem* pItem = static_cast<cRewardItem*>(pItemBase);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[0].mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[0].mpInstAnimFlash), false);
    pItem->mItem[0].mIcon.uGUIBase::cReferenceUIIconItem::setEmpty();
    pItem->mItem[0].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[1].mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[1].mpInstAnimFlash), false);
    pItem->mItem[1].mIcon.uGUIBase::cReferenceUIIconItem::setEmpty();
    pItem->mItem[1].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[2].mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[2].mpInstAnimFlash), false);
    pItem->mItem[2].mIcon.uGUIBase::cReferenceUIIconItem::setEmpty();
    pItem->mItem[2].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[3].mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[3].mpInstAnimFlash), false);
    pItem->mItem[3].mIcon.uGUIBase::cReferenceUIIconItem::setEmpty();
    pItem->mItem[3].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[4].mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[4].mpInstAnimFlash), false);
    pItem->mItem[4].mIcon.uGUIBase::cReferenceUIIconItem::setEmpty();
    pItem->mItem[4].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[5].mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[5].mpInstAnimFlash), false);
    pItem->mItem[5].mIcon.uGUIBase::cReferenceUIIconItem::setEmpty();
    pItem->mItem[5].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[6].mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[6].mpInstAnimFlash), false);
    pItem->mItem[6].mIcon.uGUIBase::cReferenceUIIconItem::setEmpty();
    pItem->mItem[6].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
}

__attribute__((weak)) void uGUIQuestReward::adjustRewardCursor() {
    DDON_STUB("uGUIQuestReward::adjustRewardCursor")
    /* stub */
}

void uGUIQuestReward::updateItemDetail() {
    cVerticalList* t0 = mReward.mListCtrl.getCtrl();
    if (t0 != nullptr) {
        if (t0->isMouseOver()) {
            const s32 vol = t0->getMouseOverClickVol();
            if (vol > -1) {
                if (static_cast<unsigned int>(vol) <= 6) {
                    s32 t1 = t0->getMouseOverPos();
                    if (static_cast<unsigned int>(t1) < (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 38504))) {
                        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 38520)) + (static_cast<long>(t1) * 8)) + 0)) != 0) {
                            if (static_cast<unsigned int>(vol) < (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 38520)) + (static_cast<long>(t1) * 8)) + 0)) + 380))) {
                                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 38520)) + (static_cast<long>(t1) * 8)) + 0)) + (static_cast<long>(vol) * 48)) + 74)) == 0) {
                                    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 38520)) + (static_cast<long>(t1) * 8)) + 0)) + 8)) != 0) {
                                        unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 38520)) + (static_cast<long>(t1) * 8)) + 0)) + 8)) + (static_cast<long>(vol) * 416)) + 432);
                                        if (t2 != mDrawItemId) {
                                            uGUIPopDetail01* t4 = mpPopDetail;
                                            if (t4 != nullptr) {
                                                t4->setItemParam(static_cast<cItemParam*>(nullptr), sItemManager::getInstance()->getItemParam(t2), nCharacterData::EQUIP_SLOT_TYPE_START);
                                                mpPopDetail->mIsDraw = true;
                                                mDrawItemId = t2;
                                            }
                                        }
                                    } else {
                                        u32 t3 = mSelectItemId;
                                        if (t3 != 0) {
                                            if (t3 != mDrawItemId) {
                                                uGUIPopDetail01* t4 = mpPopDetail;
                                                if (t4 != nullptr) {
                                                    t4->setItemParam(static_cast<cItemParam*>(nullptr), sItemManager::getInstance()->getItemParam(t3), nCharacterData::EQUIP_SLOT_TYPE_START);
                                                    mpPopDetail->mIsDraw = true;
                                                    mDrawItemId = t3;
                                                }
                                            }
                                        } else {
                                            if (mpPopDetail != nullptr) {
                                                mpPopDetail->mIsDraw = false;
                                            }
                                            mDrawItemId = 0;
                                            mSelectItemId = 0;
                                        }
                                    }
                                } else {
                                    u32 t3 = mSelectItemId;
                                    if (t3 != 0) {
                                        if (t3 != mDrawItemId) {
                                            uGUIPopDetail01* t4 = mpPopDetail;
                                            if (t4 != nullptr) {
                                                t4->setItemParam(static_cast<cItemParam*>(nullptr), sItemManager::getInstance()->getItemParam(t3), nCharacterData::EQUIP_SLOT_TYPE_START);
                                                mpPopDetail->mIsDraw = true;
                                                mDrawItemId = t3;
                                            }
                                        }
                                    } else {
                                        if (mpPopDetail != nullptr) {
                                            mpPopDetail->mIsDraw = false;
                                        }
                                        mDrawItemId = 0;
                                        mSelectItemId = 0;
                                    }
                                }
                            } else {
                                u32 t3 = mSelectItemId;
                                if (t3 != 0) {
                                    if (t3 != mDrawItemId) {
                                        uGUIPopDetail01* t4 = mpPopDetail;
                                        if (t4 != nullptr) {
                                            t4->setItemParam(static_cast<cItemParam*>(nullptr), sItemManager::getInstance()->getItemParam(t3), nCharacterData::EQUIP_SLOT_TYPE_START);
                                            mpPopDetail->mIsDraw = true;
                                            mDrawItemId = t3;
                                        }
                                    }
                                } else {
                                    if (mpPopDetail != nullptr) {
                                        mpPopDetail->mIsDraw = false;
                                    }
                                    mDrawItemId = 0;
                                    mSelectItemId = 0;
                                }
                            }
                        } else {
                            u32 t3 = mSelectItemId;
                            if (t3 != 0) {
                                if (t3 != mDrawItemId) {
                                    uGUIPopDetail01* t4 = mpPopDetail;
                                    if (t4 != nullptr) {
                                        t4->setItemParam(static_cast<cItemParam*>(nullptr), sItemManager::getInstance()->getItemParam(t3), nCharacterData::EQUIP_SLOT_TYPE_START);
                                        mpPopDetail->mIsDraw = true;
                                        mDrawItemId = t3;
                                    }
                                }
                            } else {
                                if (mpPopDetail != nullptr) {
                                    mpPopDetail->mIsDraw = false;
                                }
                                mDrawItemId = 0;
                                mSelectItemId = 0;
                            }
                        }
                    } else {
                        u32 t3 = mSelectItemId;
                        if (t3 != 0) {
                            if (t3 != mDrawItemId) {
                                uGUIPopDetail01* t4 = mpPopDetail;
                                if (t4 != nullptr) {
                                    t4->setItemParam(static_cast<cItemParam*>(nullptr), sItemManager::getInstance()->getItemParam(t3), nCharacterData::EQUIP_SLOT_TYPE_START);
                                    mpPopDetail->mIsDraw = true;
                                    mDrawItemId = t3;
                                }
                            }
                        } else {
                            if (mpPopDetail != nullptr) {
                                mpPopDetail->mIsDraw = false;
                            }
                            mDrawItemId = 0;
                            mSelectItemId = 0;
                        }
                    }
                } else {
                    u32 t3 = mSelectItemId;
                    if (t3 != 0) {
                        if (t3 != mDrawItemId) {
                            uGUIPopDetail01* t4 = mpPopDetail;
                            if (t4 != nullptr) {
                                t4->setItemParam(static_cast<cItemParam*>(nullptr), sItemManager::getInstance()->getItemParam(t3), nCharacterData::EQUIP_SLOT_TYPE_START);
                                mpPopDetail->mIsDraw = true;
                                mDrawItemId = t3;
                            }
                        }
                    } else {
                        if (mpPopDetail != nullptr) {
                            mpPopDetail->mIsDraw = false;
                        }
                        mDrawItemId = 0;
                        mSelectItemId = 0;
                    }
                }
            } else {
                u32 t3 = mSelectItemId;
                if (t3 != 0) {
                    if (t3 != mDrawItemId) {
                        uGUIPopDetail01* t4 = mpPopDetail;
                        if (t4 != nullptr) {
                            t4->setItemParam(static_cast<cItemParam*>(nullptr), sItemManager::getInstance()->getItemParam(t3), nCharacterData::EQUIP_SLOT_TYPE_START);
                            mpPopDetail->mIsDraw = true;
                            mDrawItemId = t3;
                        }
                    }
                } else {
                    if (mpPopDetail != nullptr) {
                        mpPopDetail->mIsDraw = false;
                    }
                    mDrawItemId = 0;
                    mSelectItemId = 0;
                }
            }
        } else {
            u32 t3 = mSelectItemId;
            if (t3 != 0) {
                if (t3 != mDrawItemId) {
                    uGUIPopDetail01* t4 = mpPopDetail;
                    if (t4 != nullptr) {
                        t4->setItemParam(static_cast<cItemParam*>(nullptr), sItemManager::getInstance()->getItemParam(t3), nCharacterData::EQUIP_SLOT_TYPE_START);
                        mpPopDetail->mIsDraw = true;
                        mDrawItemId = t3;
                    }
                }
            } else {
                if (mpPopDetail != nullptr) {
                    mpPopDetail->mIsDraw = false;
                }
                mDrawItemId = 0;
                mSelectItemId = 0;
            }
        }
    } else {
        u32 t3 = mSelectItemId;
        if (t3 != 0) {
            if (t3 != mDrawItemId) {
                uGUIPopDetail01* t4 = mpPopDetail;
                if (t4 != nullptr) {
                    t4->setItemParam(static_cast<cItemParam*>(nullptr), sItemManager::getInstance()->getItemParam(t3), nCharacterData::EQUIP_SLOT_TYPE_START);
                    mpPopDetail->mIsDraw = true;
                    mDrawItemId = t3;
                }
            }
        } else {
            if (mpPopDetail != nullptr) {
                mpPopDetail->mIsDraw = false;
            }
            mDrawItemId = 0;
            mSelectItemId = 0;
        }
    }
}

void uGUIQuestReward::listDecide() {
    MtObject* v0_2;
    if (mList.mListCtrl.mListPos >= mList.mListCtrl.mInfoArray.mLength) {
        v0_2 = nullptr;
    } else {
        v0_2 = mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)];
    }
    const MtTypedArray<CDataRewardBoxRecord>* v1_0;
    if (mMode == 1) {
        v1_0 = &sQuestManagerExt::getInstance()->getCycleContentsRewardData();
    } else {
        v1_0 = &sQuestManagerExt::getInstance()->getRewardBoxData();
    }
    if (v0_2 != nullptr) {
        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_2) + 40)) < v1_0->mLength) {
            if (v1_0->mpArray[*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_2) + 40)] != nullptr) {
                if (!beginFlash()) {
                    setFlowId(3u);
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 34u);
                    return;
                } else {
                    setFlowId(4u);
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSeRes, 1u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                }
            }
        }
    }
}

__attribute__((weak)) void uGUIQuestReward::setupDialog() {
    DDON_STUB("uGUIQuestReward::setupDialog")
    /* stub */
}

void uGUIQuestReward::updateDialog() {
    // Approximate from the ELF
    if (mpSystemMsg != nullptr) {
        if (mpSystemMsg->mResult == RESULT_EXIT) {
            s32 t0 = mpSystemMsg->getChoicePos(-1);
            if (mpSystemMsg != nullptr) {
                mpSystemMsg->kill();
                mpSystemMsg = nullptr;
            }
            if (t0 != 0) {
                setFlowId(3u);
                return;
            } else {
                if (mFlowId != 5) {
                    if (mFlowId == 7) {
                        createRewardList();
                        setFlowId(2u);
                        return;
                    } else {
                        if (mFlowId != 6) {
                            return;
                        } else {
                            u32 v0_0 = mReward.mInfo.mLength;
                            if (v0_0 != 0) {
                                MtObject* * v0_1 = mReward.mInfo.getBuffer();
                                for (unsigned int i0_2 = 0;;) {
                                    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 32)) == 0) {
                                        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 33) = 1;
                                    }
                                    if ((i0_2 + 1u) < v0_0) {
                                        i0_2 += 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        } else {
            return;
        }
    } else {
        setFlowId(3u);
        return;
    }
    receiveItem();
    setFlowId(8u);
}

__attribute__((weak)) void uGUIQuestReward::receiveItem() {
    DDON_STUB("uGUIQuestReward::receiveItem")
    /* stub */
}

__attribute__((weak)) void uGUIQuestReward::setupNotice() {
    DDON_STUB("uGUIQuestReward::setupNotice")
    /* stub */
}

__attribute__((weak)) void uGUIQuestReward::updateNotice() {
    DDON_STUB("uGUIQuestReward::updateNotice")
    /* stub */
}

__attribute__((weak)) void uGUIQuestReward::addCycleContentsAddRewardText(uGUISystemMsg* pSystemMsg, u32 reward_type) {
    DDON_STUB("uGUIQuestReward::addCycleContentsAddRewardText")
    /* stub */
}

u32 uGUIQuestReward::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
    }
    if (mFlowId != 2) {
        if (mFlowId != 3) {
            return 0;
        } else {
            if (msg != nullptr) {
                msg->changeSE = 20;
            }
            MT_CTSTR v3_0;
            sGUI* v3_9;
            s32 v7_0;
            if (mpRewardUDCtrl == nullptr) {
                v7_0 = 0;
                goto region_c0c46f;
            } else {
                if (static_cast<unsigned int>(mpRewardUDCtrl->getCurrentPos()) < static_cast<unsigned int>(mpRewardUDCtrl->getItemNum() - 1)) {
                    v7_0 = mpRewardUDCtrl->getCurrentPos();
                    goto region_c0c46f;
                } else {
                    if (mpButtonCtrl != nullptr) {
                        if (mpButtonCtrl->mCurrentPos != 0) {
                            if (!isBoxFull(false)) {
                                goto region_c0c608;
                            } else {
                                sGUI* t0 = sGUI::getInstance();
                                v3_0 = static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 11u);
                                v3_9 = t0;
                                goto region_c0c55b;
                            }
                        }
                    }
                }
            }
            if (isBoxFull(true)) {
                sGUI* t1 = sGUI::getInstance();
                v3_0 = static_cast<sGUIExt*>(t1)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 11u);
                v3_9 = t1;
                goto region_c0c55b;
            } else {
                if (mReward.mChoiceNum == 0) {
                    goto region_c0c608;
                } else {
                    u32 v4_0 = mReward.mInfo.mLength;
                    if (v4_0 != 0) {
                        MtObject* * v4_1 = mReward.mInfo.getBuffer();
                        for (unsigned int i4_2 = 0;;) {
                            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v4_1[static_cast<int>(i4_2)]) + 32)) != 0) {
                                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v4_1[static_cast<int>(i4_2)]) + 33)) != 0) {
                                    goto region_c0c608;
                                }
                            }
                            if ((i4_2 + 1u) < v4_0) {
                                i4_2 += 1u;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
            sGUI* t2;
            t2 = sGUI::getInstance();
            static_cast<sGUIExt*>(t2)->requestAnnounce(static_cast<sGUIExt*>(t2)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 12u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
            return 0;
            region_c0c55b:;
            static_cast<sGUIExt*>(v3_9)->requestAnnounce(v3_0, 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
            if (msg != nullptr) {
                msg->changeSE = 211;
            }
            return 0;
            region_c0c46f:;
            s32 v8_0;
            if (mpRewardLRCtrl == nullptr) {
                v8_0 = 0;
            } else {
                v8_0 = mpRewardLRCtrl->getCurrentPos();
            }
            if (static_cast<unsigned int>(v7_0) < mReward.mListCtrl.mInfoArray.mLength) {
                cRewardInfo* pInfo = static_cast<cRewardInfo*>(mReward.mListCtrl.mInfoArray.mpArray[v7_0]);
                if (pInfo != nullptr) {
                    if (static_cast<unsigned int>(v8_0) < pInfo->mNum) {
                        if (static_cast<unsigned int>(v8_0) > 6) {
                            return 0;
                        }
                    } else {
                        return 0;
                    }
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        }
    }
    region_c0c608:;
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(66u);
    return 1;
}

u32 uGUIQuestReward::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(67u);
    return 1;
}

u32 uGUIQuestReward::evCtrlClose(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(68u);
    return 0;
}

u32 uGUIQuestReward::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 2;
    }
    setInputEvent(69u);
    return 0;
}

u32 uGUIQuestReward::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
        if ((mFlowId & 0xFFFFFFFEu) == 2) {
            if (mFlowId == 2) {
                if (!mReward.mIsFlash) {
                    setFlowId(3u);
                }
            }
            if (mpRewardUDCtrl != nullptr) {
                mpRewardUDCtrl->setCurrentPos(mpRewardUDCtrl->getItemNum() - 1, false);
            }
            adjustRewardCursor();
            return evCtrlDecide(msg);
        }
    }
    return 0;
}

bool uGUIQuestReward::evCtrlListScrl(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            nGUIExt::MSG_REASON t0 = msg->reason;
            if (static_cast<unsigned int>(t0 - 37) <= 1) {
                if (mFlowId != 2) {
                    mList.mListCtrl.setListPos(false);
                    setFlowId(2u);
                    if (t0 == nGUIExt::MOUSE_LCLICK) {
                        if (msg->pSender != nullptr) {
                            if (msg->pSender->getCurrentPos() == msg->pSender->mOldPos) {
                                msg->changeSE = 2;
                                setInputEvent(69u);
                            } else {
                                evCtrlDecide(msg);
                            }
                        } else {
                            msg->changeSE = 2;
                            setInputEvent(69u);
                        }
                    } else {
                        msg->changeSE = 2;
                        setInputEvent(69u);
                    }
                    return false;
                }
            }
            return true;
        }
    }
    return true;
}

__attribute__((weak)) bool uGUIQuestReward::evCtrlRewardScrl(cControl::Message* msg) {
    DDON_STUB("uGUIQuestReward::evCtrlRewardScrl")
    return {};
}

MtObject* uGUIQuestReward::MyDTI::newInstance() const {
    return new (16u) uGUIQuestReward(0u);
}

const MtDTI& uGUIQuestReward::cListItem::getDTI() const {
    return uGUIQuestReward::cListItem::DTI;
}

MtObject* uGUIQuestReward::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIQuestReward::cListItem;
}

uGUIQuestReward::stReward::stReward() {
    DDON_STUB("uGUIQuestReward::stReward::stReward")
    /* stub */
}

const MtDTI& uGUIQuestReward::cRewardItem::getDTI() const {
    return uGUIQuestReward::cRewardItem::DTI;
}

__attribute__((weak)) MtObject* uGUIQuestReward::cRewardItem::MyDTI::newInstance() const {
    DDON_STUB("uGUIQuestReward::cRewardItem::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUIQuestReward::cListInfo::getDTI() const {
    return uGUIQuestReward::cListInfo::DTI;
}

MtObject* uGUIQuestReward::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIQuestReward::cListInfo;
}

const MtDTI& uGUIQuestReward::cRewardInfo::getDTI() const {
    return uGUIQuestReward::cRewardInfo::DTI;
}

__attribute__((noinline)) uGUIQuestReward::cRewardInfo::~cRewardInfo() {
    DDON_STUB("uGUIQuestReward::cRewardInfo::~cRewardInfo")
    /* stub */
}

__attribute__((weak)) void uGUIQuestReward::cRewardInfo::addMouseTouchList(cControl* pCtrl, s32 pos) {
    DDON_STUB("uGUIQuestReward::cRewardInfo::addMouseTouchList")
    /* stub */
}

__attribute__((weak)) MtObject* uGUIQuestReward::cRewardInfo::MyDTI::newInstance() const {
    DDON_STUB("uGUIQuestReward::cRewardInfo::MyDTI::newInstance")
    return nullptr;
}

inline uGUIQuestReward::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestReward::MyDTI uGUIQuestReward::DTI("uGUIQuestReward", &::uGUIBase::DTI, 40048ul, 0u, 0u);

inline uGUIQuestReward::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestReward::cListItem::MyDTI uGUIQuestReward::cListItem::DTI("uGUIQuestReward::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 664ul, 0u, 0u);

inline uGUIQuestReward::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestReward::cListInfo::MyDTI uGUIQuestReward::cListInfo::DTI("uGUIQuestReward::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

inline uGUIQuestReward::cRewardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestReward::cRewardItem::MyDTI uGUIQuestReward::cRewardItem::DTI("uGUIQuestReward::cRewardItem", &::uGUIBase::cScrollListItemBase::DTI, 3008ul, 0u, 0u);

inline uGUIQuestReward::cRewardInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestReward::cRewardInfo::MyDTI uGUIQuestReward::cRewardInfo::DTI("uGUIQuestReward::cRewardInfo", &::uGUIBase::cScrollListInfoBase::DTI, 392ul, 0u, 0u);

template MtTypedArray<uGUIQuestReward::cRewardInfoSub>::~MtTypedArray();

