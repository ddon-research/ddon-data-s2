// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uGUIQuestBoard.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Quest.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "../../XFramework/cUnit.h"
#include "nGUIExt.h"
#include "nQuest.h"
#include "../../XFramework/rGUIMessage.h"
#include "sChat.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIQuestBoardBase.h"
#include "uGUIQuestInfo.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIQuestBoard::getDTI() const {
    return uGUIQuestBoard::DTI;
}

uGUIQuestBoard::~uGUIQuestBoard() {
    // Approximate from the ELF
    if (mpGUIQuestInfo == nullptr) {
        return;
    }
    mpGUIQuestInfo->kill();
    mpGUIQuestInfo = nullptr;
}

void uGUIQuestBoard::createProperty(MtPropertyList& s) {
    this->uGUIQuestBoardBase::createProperty(s);
}

bool uGUIQuestBoard::loadResource() {
    return this->uGUIQuestBoardBase::loadResource();
}

__attribute__((weak)) void uGUIQuestBoard::setup() {
    DDON_STUB("uGUIQuestBoard::setup")
    /* stub */
}

void uGUIQuestBoard::kill() {
    this->uGUIQuestBoardBase::kill();
    if (mpGUIQuestInfo == nullptr) {
        return;
    }
    mpGUIQuestInfo->kill();
    mpGUIQuestInfo = nullptr;
}

void uGUIQuestBoard::updatePtr() {
    if (mpGUIQuestInfo != nullptr) {
        if (!mpGUIQuestInfo->isEnable()) {
            mpGUIQuestInfo = nullptr;
        }
    }
    if (mpConfirmDialog != nullptr) {
        if (!mpConfirmDialog->isEnable()) {
            mpConfirmDialog = nullptr;
        }
    }
    if (mpGpDialog == nullptr) {
        return;
    }
    if (mpGpDialog->isEnable()) {
        return;
    }
    mpGpDialog = nullptr;
}

void uGUIQuestBoard::setInfoFlow() {
    setFlowId(5u);
}

__attribute__((weak)) void uGUIQuestBoard::setFlowId(u32 flow_id) {
    DDON_STUB("uGUIQuestBoard::setFlowId")
    /* stub */
}

void uGUIQuestBoard::moveInput() {
    if (mFlowId == 5) {
        mMain.mClose.execute();
        mList.mListCtrl.executeCtrl();
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->execute();
        }
        if (mpGpCompleteCtrl != nullptr) {
            mpGpCompleteCtrl->execute();
        }
        if (mpGUIQuestInfo != nullptr) {
            if ((mpGUIQuestInfo->getQuestInfoResult() - 1u) <= 1u) {
                switch (mpGUIQuestInfo->getQuestInfoResult()) {
                    case 1:
                    {
                        setFlowId(3u);
                        setInstanceVisible(static_cast<cGUIInstance*>(mMain.mpInstAnimWindowFrame), true);
                        break;
                    }
                    case 2:
                    {
                        setFlowId(2u);
                        setInstanceVisible(static_cast<cGUIInstance*>(mMain.mpInstAnimWindowFrame), true);
                        break;
                    }
                    default:
                    {
                        setInstanceVisible(static_cast<cGUIInstance*>(mMain.mpInstAnimWindowFrame), true);
                        break;
                    }
                }
            }
        }
    } else {
        if (mFlowId == 2) {
            mMain.mClose.execute();
            mList.mListCtrl.executeCtrl();
            if (mpTabCtrl != nullptr) {
                mpTabCtrl->execute();
            }
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->execute();
            }
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->execute();
            }
            if (mpGpCompleteCtrl != nullptr) {
                mpGpCompleteCtrl->execute();
            }
        }
    }
}

__attribute__((weak)) void uGUIQuestBoard::moveEvent() {
    DDON_STUB("uGUIQuestBoard::moveEvent")
    /* stub */
}

__attribute__((weak)) void uGUIQuestBoard::updateMove() {
    DDON_STUB("uGUIQuestBoard::updateMove")
    /* stub */
}

void uGUIQuestBoard::updateExit() {
    end();
}

__attribute__((weak)) void uGUIQuestBoard::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIQuestBoard::setupListItem")
    /* stub */
}

void uGUIQuestBoard::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    this->uGUIQuestBoardBase::hideListItem(pItemBase);
}

__attribute__((weak)) void uGUIQuestBoard::updateInit() {
    DDON_STUB("uGUIQuestBoard::updateInit")
    /* stub */
}

__attribute__((weak)) void uGUIQuestBoard::createList() {
    DDON_STUB("uGUIQuestBoard::createList")
    /* stub */
}

__attribute__((weak)) void uGUIQuestBoard::setupDetail() {
    DDON_STUB("uGUIQuestBoard::setupDetail")
    /* stub */
}

__attribute__((weak)) void uGUIQuestBoard::adjustListCursor() {
    DDON_STUB("uGUIQuestBoard::adjustListCursor")
    /* stub */
}

void uGUIQuestBoard::setupInfo() {
    // Approximate from the ELF
    if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
        if (mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)] != nullptr) {
            unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 8);
            if (t0 != 0) {
                setSequenceId(reinterpret_cast<cGUIInstAnimation*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 104)), 5u, true);
                setSequenceId(reinterpret_cast<cGUIInstAnimation*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 96)), 5u, true);
            }
            setInstanceVisible(static_cast<cGUIInstance*>(mMain.mpInstAnimWindowFrame), false);
            if (mpGUIQuestInfo != nullptr) {
                if (mpGUIQuestInfo->isCleared()) {
                    setupDetail();
                }
                mpGUIQuestInfo->setFocus(true);
            }
        } else {
            if (mpGUIQuestInfo != nullptr) {
                if (mpGUIQuestInfo->isCleared()) {
                    setupDetail();
                }
                mpGUIQuestInfo->setFocus(true);
            }
        }
    } else {
        if (mpGUIQuestInfo != nullptr) {
            if (mpGUIQuestInfo->isCleared()) {
                setupDetail();
            }
            mpGUIQuestInfo->setFocus(true);
        }
    }
}

__attribute__((weak)) void uGUIQuestBoard::initGpComplete() {
    DDON_STUB("uGUIQuestBoard::initGpComplete")
    /* stub */
}

__attribute__((weak)) void uGUIQuestBoard::setupGpComplete() {
    DDON_STUB("uGUIQuestBoard::setupGpComplete")
    /* stub */
}

__attribute__((weak)) void uGUIQuestBoard::checkDisableFocusGpComplate(u32 inputevent) {
    DDON_STUB("uGUIQuestBoard::checkDisableFocusGpComplate")
    /* stub */
}

__attribute__((weak)) void uGUIQuestBoard::enableGpComplete() {
    // Approximate from the ELF
    if (mIsGpComplete) {
        if (mList.mCursor.mpInstance != nullptr) {
            mList.mCursor.mpInstance->setVisible(false);
        }
        if (mList.mListCtrl.length() != 0) {
            u32 v0_0 = mList.mListCtrl.length();
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(i0_3)] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(i0_3)]) + 8);
                    if (t0 == 0) {
                        v1_0 = v0_0;
                    } else {
                        setSequenceId(reinterpret_cast<cGUIInstAnimation*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 104)), 1u, true);
                        setSequenceId(reinterpret_cast<cGUIInstAnimation*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 96)), 1u, true);
                        v1_0 = mList.mListCtrl.length();
                    }
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mpGUIQuestInfo != nullptr) {
            mpGUIQuestInfo->cancelInfo();
            unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUIQuestInfo) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUIQuestInfo) + 16) = t1 & 0xFFFFF7FFu;
            if ((t1 & 18439u) == 18434) {
                mpGUIQuestInfo->callbackChangeVisibleTrueToFalse();
            }
        }
        mMain.mButton.uGUIBase::cReferenceUIButton::setFocus(true);
        mIsFocusGpComplete = true;
        mList.mListCtrl.setEnableKey(false);
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
        }
        if (mpGpCompleteCtrl != nullptr) {
            mpGpCompleteCtrl->mCtrlF = mpGpCompleteCtrl->mCtrlF & 0xFFFFFFF7u;
        }
    }
}

__attribute__((weak)) void uGUIQuestBoard::updateDialog() {
    DDON_STUB("uGUIQuestBoard::updateDialog")
    /* stub */
}

__attribute__((weak)) void uGUIQuestBoard::updateGpCompleteWait() {
    DDON_STUB("uGUIQuestBoard::updateGpCompleteWait")
    /* stub */
}

void uGUIQuestBoard::eventAdjustTab() {
    if (mFlowId != 2) {
        return;
    }
    if (mIsGpComplete) {
        if (mList.mCursor.mpInstance != nullptr) {
            mList.mCursor.mpInstance->setVisible(true);
        }
        mIsFocusGpComplete = false;
        mMain.mButton.uGUIBase::cReferenceUIButton::setFocus(false);
        mList.mListCtrl.setEnableKey(true);
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
        }
        if (mpGpCompleteCtrl != nullptr) {
            mpGpCompleteCtrl->mCtrlF = mpGpCompleteCtrl->mCtrlF | 8u;
        }
    }
    if (mpTabCtrl != nullptr) {
        mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
    } else {
        mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
    }
    mList.mListCtrl.setListPos(0u, true);
    setFlowId(1u);
}

void uGUIQuestBoard::eventGpCompleteDecide() {
    // Approximate from the ELF
    if (mFlowId != 2) {
        if (mpGUIQuestInfo != nullptr) {
            mpGUIQuestInfo->cancelInfo();
        }
        setFlowId(2u);
    }
    if (mList.mListCtrl.mInfoArray.mLength != 0) {
        if (!mIsFocusGpComplete) {
            enableGpComplete();
            u64 t0 = sItemManager::getInstance()->getGp();
            u32 t1 = mCompleteGp;
            uGUISystemMsg* t2 = new (16u) uGUISystemMsg(0u, 0u, false);
            if (t0 < t1) {
                if ((mpGpDialog = t2) != nullptr) {
                    t2->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                    t2->mPointerPrioRange = 1;
                    t2->setMsgAnalyzeWorkText(0u, static_cast<s32>(mCompleteGp), -1);
                    uGUISystemMsg* t3 = mpGpDialog;
                    t3->setMsgAnalyzeWorkText(1u, static_cast<s32>(static_cast<unsigned int>(sItemManager::getInstance()->getGp())), -1);
                    uGUISystemMsg* t4 = mpGpDialog;
                    t4->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDQuest, 115u), -1);
                    mpGpDialog->setSE(nGUIExt::TRG_DECIDE, 4u, static_cast<rSoundRequest*>(nullptr));
                    mpGpDialog->setSE(nGUIExt::TRG_CANCEL, 5u, static_cast<rSoundRequest*>(nullptr));
                    uGUISystemMsg* t5 = mpGpDialog;
                    t5->mMode = 1;
                    t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDQuest, 116u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    uGUISystemMsg* t6 = mpGpDialog;
                    t6->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    mpGpDialog->setDefaultChoicePos(0, -1);
                    mpGpDialog->setCancelChoicePos(1, -1);
                    sUnit* t7 = sUnit::getInstance();
                    t7->addBottom(static_cast<MOVE_LINE>(t7->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGpDialog), getUnitGroup());
                    mpGpDialog->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                    setFlowId(6u);
                }
            } else {
                if ((mpConfirmDialog = t2) != nullptr) {
                    t2->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                    t2->mPointerPrioRange = 1;
                    t2->setMsgAnalyzeWorkText(0u, static_cast<s32>(mCompleteGp), -1);
                    uGUISystemMsg* t8 = mpConfirmDialog;
                    t8->setMsgAnalyzeWorkText(1u, static_cast<s32>(static_cast<unsigned int>(sItemManager::getInstance()->getGp())), -1);
                    uGUISystemMsg* t9 = mpConfirmDialog;
                    t9->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDQuest, 114u), -1);
                    mpConfirmDialog->setSE(nGUIExt::TRG_DECIDE, 4u, static_cast<rSoundRequest*>(nullptr));
                    mpConfirmDialog->setSE(nGUIExt::TRG_CANCEL, 5u, static_cast<rSoundRequest*>(nullptr));
                    uGUISystemMsg* t10 = mpConfirmDialog;
                    t10->mMode = 2;
                    t10->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    uGUISystemMsg* t11 = mpConfirmDialog;
                    t11->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    mpConfirmDialog->setDefaultChoicePos(1, -1);
                    mpConfirmDialog->setCancelChoicePos(1, -1);
                    sUnit* t12 = sUnit::getInstance();
                    t12->addBottom(static_cast<MOVE_LINE>(t12->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpConfirmDialog), getUnitGroup());
                    mpConfirmDialog->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                    setFlowId(6u);
                }
            }
        } else {
            u64 t0 = sItemManager::getInstance()->getGp();
            u32 t1 = mCompleteGp;
            uGUISystemMsg* t2 = new (16u) uGUISystemMsg(0u, 0u, false);
            if (t0 < t1) {
                if ((mpGpDialog = t2) != nullptr) {
                    t2->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                    t2->mPointerPrioRange = 1;
                    t2->setMsgAnalyzeWorkText(0u, static_cast<s32>(mCompleteGp), -1);
                    uGUISystemMsg* t3 = mpGpDialog;
                    t3->setMsgAnalyzeWorkText(1u, static_cast<s32>(static_cast<unsigned int>(sItemManager::getInstance()->getGp())), -1);
                    uGUISystemMsg* t4 = mpGpDialog;
                    t4->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDQuest, 115u), -1);
                    mpGpDialog->setSE(nGUIExt::TRG_DECIDE, 4u, static_cast<rSoundRequest*>(nullptr));
                    mpGpDialog->setSE(nGUIExt::TRG_CANCEL, 5u, static_cast<rSoundRequest*>(nullptr));
                    uGUISystemMsg* t5 = mpGpDialog;
                    t5->mMode = 1;
                    t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDQuest, 116u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    uGUISystemMsg* t6 = mpGpDialog;
                    t6->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    mpGpDialog->setDefaultChoicePos(0, -1);
                    mpGpDialog->setCancelChoicePos(1, -1);
                    sUnit* t7 = sUnit::getInstance();
                    t7->addBottom(static_cast<MOVE_LINE>(t7->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGpDialog), getUnitGroup());
                    mpGpDialog->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                    setFlowId(6u);
                }
            } else {
                if ((mpConfirmDialog = t2) != nullptr) {
                    t2->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                    t2->mPointerPrioRange = 1;
                    t2->setMsgAnalyzeWorkText(0u, static_cast<s32>(mCompleteGp), -1);
                    uGUISystemMsg* t8 = mpConfirmDialog;
                    t8->setMsgAnalyzeWorkText(1u, static_cast<s32>(static_cast<unsigned int>(sItemManager::getInstance()->getGp())), -1);
                    uGUISystemMsg* t9 = mpConfirmDialog;
                    t9->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDQuest, 114u), -1);
                    mpConfirmDialog->setSE(nGUIExt::TRG_DECIDE, 4u, static_cast<rSoundRequest*>(nullptr));
                    mpConfirmDialog->setSE(nGUIExt::TRG_CANCEL, 5u, static_cast<rSoundRequest*>(nullptr));
                    uGUISystemMsg* t10 = mpConfirmDialog;
                    t10->mMode = 2;
                    t10->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    uGUISystemMsg* t11 = mpConfirmDialog;
                    t11->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    mpConfirmDialog->setDefaultChoicePos(1, -1);
                    mpConfirmDialog->setCancelChoicePos(1, -1);
                    sUnit* t12 = sUnit::getInstance();
                    t12->addBottom(static_cast<MOVE_LINE>(t12->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpConfirmDialog), getUnitGroup());
                    mpConfirmDialog->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                    setFlowId(6u);
                }
            }
        }
    } else {
        u64 t0 = sItemManager::getInstance()->getGp();
        u32 t1 = mCompleteGp;
        uGUISystemMsg* t2 = new (16u) uGUISystemMsg(0u, 0u, false);
        if (t0 < t1) {
            if ((mpGpDialog = t2) != nullptr) {
                t2->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                t2->mPointerPrioRange = 1;
                t2->setMsgAnalyzeWorkText(0u, static_cast<s32>(mCompleteGp), -1);
                uGUISystemMsg* t3 = mpGpDialog;
                t3->setMsgAnalyzeWorkText(1u, static_cast<s32>(static_cast<unsigned int>(sItemManager::getInstance()->getGp())), -1);
                uGUISystemMsg* t4 = mpGpDialog;
                t4->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDQuest, 115u), -1);
                mpGpDialog->setSE(nGUIExt::TRG_DECIDE, 4u, static_cast<rSoundRequest*>(nullptr));
                mpGpDialog->setSE(nGUIExt::TRG_CANCEL, 5u, static_cast<rSoundRequest*>(nullptr));
                uGUISystemMsg* t5 = mpGpDialog;
                t5->mMode = 1;
                t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDQuest, 116u), 0u, nHuman::JOB_ID_NONE, -1, true);
                uGUISystemMsg* t6 = mpGpDialog;
                t6->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                mpGpDialog->setDefaultChoicePos(0, -1);
                mpGpDialog->setCancelChoicePos(1, -1);
                sUnit* t7 = sUnit::getInstance();
                t7->addBottom(static_cast<MOVE_LINE>(t7->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGpDialog), getUnitGroup());
                mpGpDialog->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                setFlowId(6u);
            }
        } else {
            if ((mpConfirmDialog = t2) != nullptr) {
                t2->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                t2->mPointerPrioRange = 1;
                t2->setMsgAnalyzeWorkText(0u, static_cast<s32>(mCompleteGp), -1);
                uGUISystemMsg* t8 = mpConfirmDialog;
                t8->setMsgAnalyzeWorkText(1u, static_cast<s32>(static_cast<unsigned int>(sItemManager::getInstance()->getGp())), -1);
                uGUISystemMsg* t9 = mpConfirmDialog;
                t9->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDQuest, 114u), -1);
                mpConfirmDialog->setSE(nGUIExt::TRG_DECIDE, 4u, static_cast<rSoundRequest*>(nullptr));
                mpConfirmDialog->setSE(nGUIExt::TRG_CANCEL, 5u, static_cast<rSoundRequest*>(nullptr));
                uGUISystemMsg* t10 = mpConfirmDialog;
                t10->mMode = 2;
                t10->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                uGUISystemMsg* t11 = mpConfirmDialog;
                t11->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                mpConfirmDialog->setDefaultChoicePos(1, -1);
                mpConfirmDialog->setCancelChoicePos(1, -1);
                sUnit* t12 = sUnit::getInstance();
                t12->addBottom(static_cast<MOVE_LINE>(t12->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpConfirmDialog), getUnitGroup());
                mpConfirmDialog->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                setFlowId(6u);
            }
        }
    }
}

void uGUIQuestBoard::eventGpCompleteNotSelect() {
    // Approximate from the ELF
    if (mFlowId != 2) {
        if (mpGUIQuestInfo != nullptr) {
            mpGUIQuestInfo->cancelInfo();
        }
        setFlowId(2u);
    }
    if (mIsListEmpty) {
        sGUI* t0 = sGUI::getInstance();
        static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGMDQuest, 113u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
    } else {
        if (mList.mListCtrl.mInfoArray.mLength != 0) {
            if (!mIsFocusGpComplete) {
                enableGpComplete();
            }
        }
    }
}

u32 uGUIQuestBoard::evCtrlDecide(cControl::Message* msg) {
    // Approximate from the ELF
    if (mFlowId == 2) {
        if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
            if (mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)] != nullptr) {
                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 40)) != 0) {
                    if (msg != nullptr) {
                        msg->changeSE = 4;
                    }
                    setInputEvent(66u);
                    return 1;
                }
            }
        }
    }
    if (msg != nullptr) {
        msg->changeSE = 20;
    }
    setInputEvent(2u);
    return 0;
}

u32 uGUIQuestBoard::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(67u);
    return 1;
}

__attribute__((weak)) u32 uGUIQuestBoard::evCtrlShortCut(cControl::Message* msg) {
    DDON_STUB("uGUIQuestBoard::evCtrlShortCut")
    return {};
}

u32 uGUIQuestBoard::evCtrlAdjustTab(cControl::Message* msg) {
    setInputEvent(70u);
    return 1;
}

u32 uGUIQuestBoard::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        if (mFlowId != 2) {
            if (mFlowId == 5) {
                if (mpGUIQuestInfo != nullptr) {
                    mpGUIQuestInfo->cancelInfo();
                }
                setFlowId(2u);
                msg->changeSE = 5;
                setInputEvent(70u);
                return 1;
            } else {
                return 0;
            }
        } else {
            setInputEvent(70u);
            return 1;
        }
    } else {
        return 0;
    }
}

bool uGUIQuestBoard::evCtrlScrl(cControl::Message* msg) {
    // Approximate from the ELF
    if (msg != nullptr) {
        cControl* t0 = msg->pSender;
        if (t0 != nullptr) {
            nGUIExt::MSG_REASON t1 = msg->reason;
            if (static_cast<unsigned int>(t1 - 37) <= 1) {
                bool t2 = mIsFocusGpComplete;
                if (t2) {
                    bool t3 = mIsGpComplete;
                    if (t3) {
                        cGUIInstAnimation* t4 = mList.mCursor.mpInstance;
                        if (t4 != nullptr) {
                            t4->setVisible(true);
                            mIsFocusGpComplete = false;
                            mMain.mButton.uGUIBase::cReferenceUIButton::setFocus(false);
                            mList.mListCtrl.setEnableKey(true);
                            cControl* t8 = mpDecideCtrl;
                            if (t8 != nullptr) {
                                unsigned char t9 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t8) + 3132);
                                t8->mCtrlF = t8->mCtrlF & 0xFFFFFFF7u;
                                cControl* t10 = mpGpCompleteCtrl;
                                if (t10 != nullptr) {
                                    unsigned char t11 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t10) + 3132);
                                    t10->mCtrlF = t10->mCtrlF | 8u;
                                }
                            } else {
                                cControl* t10 = mpGpCompleteCtrl;
                                if (t10 != nullptr) {
                                    unsigned char t11 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t10) + 3132);
                                    t10->mCtrlF = t10->mCtrlF | 8u;
                                }
                            }
                            msg->changeSE = 1;
                            setInputEvent(69u);
                            return false;
                        } else {
                            mIsFocusGpComplete = false;
                            mMain.mButton.uGUIBase::cReferenceUIButton::setFocus(false);
                            mList.mListCtrl.setEnableKey(true);
                            cControl* t8 = mpDecideCtrl;
                            if (t8 != nullptr) {
                                unsigned char t9 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t8) + 3132);
                                t8->mCtrlF = t8->mCtrlF & 0xFFFFFFF7u;
                                cControl* t10 = mpGpCompleteCtrl;
                                if (t10 != nullptr) {
                                    unsigned char t11 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t10) + 3132);
                                    t10->mCtrlF = t10->mCtrlF | 8u;
                                }
                            } else {
                                cControl* t10 = mpGpCompleteCtrl;
                                if (t10 != nullptr) {
                                    unsigned char t11 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t10) + 3132);
                                    t10->mCtrlF = t10->mCtrlF | 8u;
                                }
                            }
                            msg->changeSE = 1;
                            setInputEvent(69u);
                            return false;
                        }
                    } else {
                        msg->changeSE = 1;
                        setInputEvent(69u);
                        return false;
                    }
                } else {
                    s32 t12 = t0->getCurrentPos();
                    s32 t13 = t0->getOldPos();
                    u32 t14 = mFlowId;
                    if (t14 == 2) {
                        if (t1 == nGUIExt::MOUSE_LCLICK) {
                            if (t12 == t13) {
                                u32 t15 = mList.mListCtrl.mListPos;
                                u32 t16 = mList.mListCtrl.mInfoArray.mLength;
                                if (t15 < t16) {
                                    MtObject* * t17 = mList.mListCtrl.mInfoArray.mpArray;
                                    MtObject* t18 = t17[static_cast<int>(t15)];
                                    if (t18 != nullptr) {
                                        unsigned long t19 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t18) + 40);
                                        if (t19 != 0) {
                                            msg->changeSE = 4;
                                            setInputEvent(66u);
                                        } else {
                                            msg->changeSE = 20;
                                            setInputEvent(2u);
                                        }
                                        return false;
                                    } else {
                                        msg->changeSE = 20;
                                        setInputEvent(2u);
                                        return false;
                                    }
                                } else {
                                    msg->changeSE = 20;
                                    setInputEvent(2u);
                                    return false;
                                }
                            } else {
                                msg->changeSE = 1;
                                setInputEvent(69u);
                                return false;
                            }
                        } else {
                            msg->changeSE = 1;
                            setInputEvent(69u);
                            return false;
                        }
                    } else {
                        uGUIQuestInfo* t20 = mpGUIQuestInfo;
                        if (t20 != nullptr) {
                            t20->cancelInfo();
                        }
                        mList.mListCtrl.setListPos(false);
                        if (t12 != t13) {
                            setFlowId(2u);
                        }
                        msg->changeSE = 1;
                        setInputEvent(69u);
                        return false;
                    }
                }
            } else {
                return true;
            }
        } else {
            return true;
        }
    } else {
        return true;
    }
}

u32 uGUIQuestBoard::evCtrlGpCompleteDecide(cControl::Message* msg) {
    if (mIsListEmpty) {
        setInputEvent(72u);
        if (msg != nullptr) {
            msg->changeSE = 20;
        }
    } else {
        setInputEvent(71u);
    }
    return 0;
}

u32 uGUIQuestBoard::evCtrlGpCompleteUp(cControl::Message* msg) {
    if (mList.mListCtrl.mInfoArray.mLength != 0) {
        setInputEvent(73u);
    }
    return 0;
}

u32 uGUIQuestBoard::evCtrlGpCompleteDown(cControl::Message* msg) {
    if (mList.mListCtrl.mInfoArray.mLength != 0) {
        setInputEvent(74u);
    }
    return 0;
}

inline uGUIQuestBoard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestBoard::MyDTI uGUIQuestBoard::DTI("uGUIQuestBoard", &::uGUIQuestBoardBase::DTI, 8368ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIQuestBoard::MyDTI::newInstance() const {
    return new (16u) uGUIQuestBoard;
}

const MtDTI& uGUIQuestBoard::cListInfo::getDTI() const {
    return uGUIQuestBoard::cListInfo::DTI;
}

uGUIQuestBoard::cListInfo::~cListInfo() {
    if (mpData == nullptr) {
        return;
    }
    delete mpData;
    mpData = nullptr;
}

inline uGUIQuestBoard::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestBoard::cListInfo::MyDTI uGUIQuestBoard::cListInfo::DTI("uGUIQuestBoard::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

MtObject* uGUIQuestBoard::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIQuestBoard::cListInfo;
}

template MtTypedArray<nQuest::cGUIBoardData>::~MtTypedArray();

