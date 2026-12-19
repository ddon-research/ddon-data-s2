// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <string.h>
#include "uGUINewspaper.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
#include "Protocol/UserSession/S2C.h"
#include "Protocol/PacketData/Warp.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cContextInterface.h"
#include "cControl.h"
#include "cCycleQuestManagerBase.h"
#include "cGUIControlMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cMenuEntryBoard.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "cQuestSvRequest.h"
#include "cQuestSvRequestManager.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nGUIItem.h"
#include "nQuest.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "rWarpLocation.h"
#include "../../XFramework/sArea.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIPopCmd01.h"
#include "uGUIPopDetail01.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUINewspaper::getDTI() const {
    return uGUINewspaper::DTI;
}

void* uGUINewspaper::operator new(size_t sz, u32 align) {
    return uGUINewspaper::getAllocator()->memAlloc(sz, align, uGUINewspaper::DTI.getID());
}

__attribute__((noinline)) uGUINewspaper::~uGUINewspaper() {
    DDON_STUB("uGUINewspaper::~uGUINewspaper")
    /* stub */
}

bool uGUINewspaper::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_NEWS03_GUI"), 129u, 1460428396l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_NEWSPAPER_RES_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpGMDQuestRes == nullptr) && ((mpGMDQuestRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_QUEST_RES_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUINewspaper::setup() {
    // Approximate from the ELF
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    mControls.setup(static_cast<uGUIBase*>(this));
    mControls.mIsChildPosTransfar = false;
    setPlay(true);
    mClose.setup(static_cast<uGUIBase*>(this), getInstance(225u, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUINewspaper::evCtrlClose));
    uGUIPopDetail01* t0 = new (16u) uGUIPopDetail01(static_cast<uGUIBase*>(this), false);
    mpGUIPopDetail = t0;
    t0->mIsDraw = false;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 5320) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 5320)) & 254;
    sUnit* t1 = sUnit::getInstance();
    t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUIPopDetail), getUnitGroup());
    mpGUIPopDetail->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
    unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t2 & 0xFFFFBFFFu;
    if ((t2 & 18439u) == 18434) {
        callbackChangeVisibleTrueToFalse();
    }
    initNews();
    initEventPop();
    initEventCommon();
    initEvent();
    initRanking();
    initReward();
    initEventRewardSummary();
    initEventRewardDetail();
    startGetQuestInfo();
    sQuestManagerExt::getInstance()->notifyOpenNewspaper();
    sQuestManagerExt::getInstance()->setIsOpenNewspaper(true);
}

void uGUINewspaper::kill() {
    if (mpGUIPopDetail != nullptr) {
        mpGUIPopDetail->kill();
        mpGUIPopDetail = nullptr;
    }
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGMDQuestRes == nullptr) {
        return;
    }
    mpGMDQuestRes->release();
    mpGMDQuestRes = nullptr;
}

void uGUINewspaper::updatePtr() {
    if (mpGUIDialog != nullptr) {
        if (!mpGUIDialog->isEnable()) {
            mpGUIDialog = nullptr;
        }
    }
    if (mpGUIPopDetail != nullptr) {
        if (!mpGUIPopDetail->isEnable()) {
            mpGUIPopDetail = nullptr;
        }
    }
    if (mpSubMenu == nullptr) {
        return;
    }
    if (mpSubMenu->isEnable()) {
        return;
    }
    mpSubMenu = nullptr;
}

void uGUINewspaper::end() {
    sQuestManagerExt::getInstance()->setIsOpenNewspaper(false);
    this->uGUIBase::end();
}

void uGUINewspaper::moveInput() {
    if ((mStatus & 1u) != 0) {
        return;
    }
    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
        return;
    }
    if (moveWarpDialog()) {
        return;
    }
    if (mpGUIDialog != nullptr) {
        if (mpGUIDialog->mResult == RESULT_EXIT) {
            mpGUIDialog->getChoicePos(-1);
            if (mpGUIDialog != nullptr) {
                mpGUIDialog->kill();
                mpGUIDialog = nullptr;
            }
            mControls.setCategoryFocus(0u, true);
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUINewspaper::updateNews);
            mRoutine = 0;
        }
    } else {
        if (!mIsMoveQuickPartyMenu) {
            if (mpSubMenu == nullptr) {
                if (mType != 4) {
                    mClose.execute();
                    mAreaScrollbar.executeCtrl();
                    if (mType != 3) {
                        if (mType == 2) {
                            mRewardSummaryScrollbar.executeCtrl();
                            mRewardDetailScrollbar.executeCtrl();
                        } else {
                            if (mType == 0) {
                                mAreaQuestListScrollbar.executeCtrl();
                            }
                        }
                    } else {
                        if (mIsCreateRanking) {
                            mRankingScrollbar.executeCtrl();
                        }
                    }
                    mControls.moveInput();
                }
            }
        }
    }
}

__attribute__((weak)) void uGUINewspaper::moveEvent() {
    DDON_STUB("uGUINewspaper::moveEvent")
    /* stub */
}

u32 uGUINewspaper::evCtrlClose(cControl::Message* pMsg) {
    setInputEvent(16u);
    return 1;
}

u32 uGUINewspaper::evCtrlNewsCmnCancel(cControl::Message* pMsg) {
    if (mType == 0) {
        if (mMode != 0) {
            setInputEvent(70u);
        } else {
            setInputEvent(16u);
        }
        return 1;
    } else {
        return 0;
    }
}

u32 uGUINewspaper::evCtrlNewsCmnLR(cControl::Message* pMsg) {
    if (mType == 0) {
        if (mMode == 2) {
            if (pMsg->reason == nGUIExt::TRG_LB) {
                setInputEvent(83u);
                return 1;
            } else {
                if (pMsg->reason == nGUIExt::TRG_RB) {
                    setInputEvent(82u);
                    return 1;
                } else {
                    return 0;
                }
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 uGUINewspaper::evCtrlNewsCmnClick(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (pMsg->click_vol != 3) {
            if (pMsg->click_vol == 2) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isEnableQuickParty()) {
                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->mQuickMatchRno != 0) {
                        setInputEvent(95u);
                    } else {
                        setInputEvent(94u);
                    }
                } else {
                    setInputEvent(93u);
                }
                pMsg->changeSE = 4;
            } else {
                if (pMsg->click_vol == 1) {
                    if (mIsEnableQuestWarp) {
                        if (sQuestManagerExt::getInstance()->isEnableMenu_RimWarp()) {
                            if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableRimWarp(false)) {
                                if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableRimWarpDecide(false)) {
                                    if (getWarpInfo() != nullptr) {
                                        setInputEvent(89u);
                                    } else {
                                        mNoWarpType = 2;
                                        setInputEvent(90u);
                                    }
                                } else {
                                    mNoWarpType = 0;
                                    setInputEvent(90u);
                                }
                            } else {
                                mNoWarpType = static_cast<sGUIExt*>(sGUI::getInstance())->isBattle();
                                setInputEvent(90u);
                            }
                        } else {
                            mNoWarpType = 0;
                            setInputEvent(90u);
                        }
                    } else {
                        mNoWarpType = 0;
                        setInputEvent(90u);
                    }
                    pMsg->changeSE = 4;
                } else {
                    pMsg->changeSE = 0;
                }
            }
        } else {
            setInputEvent(67u);
            pMsg->changeSE = 71;
        }
        return 1;
    } else {
        return 0;
    }
}

u32 uGUINewspaper::evCtrlNewsChangeEvent(cControl::Message* pMsg) {
    if (mEventNum > 0) {
        setInputEvent(67u);
        return 1;
    } else {
        return 0;
    }
}

u32 uGUINewspaper::evCtrlSelectListDecide(cControl::Message* pMsg) {
    if (mMode == 3) {
        if (static_cast<unsigned int>(mType - 1) <= 2) {
            setInputEvent(98u);
            return 1;
        }
    } else {
        if (mMode == 0) {
            if (mType == 0) {
                if (mSelectAreaQuestNum > 0) {
                    setInputEvent(71u);
                    return 1;
                }
            }
        }
    }
    return 0;
}

u32 uGUINewspaper::evCtrlSelectListClick(cControl::Message* pMsg) {
    // Approximate from the ELF
    if (pMsg->pSender != nullptr) {
        if (static_cast<unsigned int>(mType - 1) <= 2) {
            if (pMsg->pSender->getOldPos() == pMsg->pSender->mCurrentPos) {
                setInputEvent(100u);
            } else {
                setInputEvent(99u);
            }
            return 1;
        } else {
            if (mType == 0) {
                if (pMsg->pSender->getOldPos() == pMsg->pSender->mCurrentPos) {
                    setInputEvent(74u);
                } else {
                    setInputEvent(73u);
                }
                return 1;
            } else {
                return 0;
            }
        }
    } else {
        return 0;
    }
}

u32 uGUINewspaper::evCtrlSelectListCursorLR(cControl::Message* pMsg) {
    if (mType == 0) {
        if (pMsg->reason == nGUIExt::TRG_RIGHT) {
            setInputEvent(75u);
            return 1;
        } else {
            if (pMsg->reason == nGUIExt::TRG_LEFT) {
                setInputEvent(76u);
                return 1;
            } else {
                return 0;
            }
        }
    } else {
        return 0;
    }
}

u32 uGUINewspaper::evCtrlSelectListCursorUD(cControl::Message* pMsg) {
    if (mType == 0) {
        setInputEvent(72u);
        return 1;
    } else {
        return 0;
    }
}

u32 uGUINewspaper::evCtrlDialogChangeEvent(cControl::Message* pMsg) {
    // Approximate from the ELF
    if (mType == 0) {
        if (static_cast<unsigned int>(mMode) <= 1) {
            setInputEvent(69u);
            return 1;
        }
    }
    return 0;
}

u32 uGUINewspaper::evCtrlAreaQuestDecide(cControl::Message* pMsg) {
    if (mType == 0) {
        if (mMode == 1) {
            setInputEvent(79u);
            return 1;
        }
    }
    return 0;
}

u32 uGUINewspaper::evCtrlAreaQuestClick(cControl::Message* pMsg) {
    if (mType == 0) {
        if (pMsg->pSender != nullptr) {
            if (pMsg->pSender->getOldPos() == pMsg->pSender->mCurrentPos) {
                if (mMode == 1) {
                    setInputEvent(81u);
                } else {
                    setInputEvent(80u);
                }
            } else {
                setInputEvent(80u);
            }
            return 1;
        }
    }
    return 0;
}

u32 uGUINewspaper::evCtrlQuestButtonDecide(cControl::Message* pMsg) {
    s32 t0 = mControls.getCurrentPos(1u);
    if (t0 == 1) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isEnableQuickParty()) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->mQuickMatchRno != 0) {
                setInputEvent(92u);
            } else {
                setInputEvent(91u);
            }
        } else {
            setInputEvent(93u);
        }
        return 1;
    } else {
        if (t0 == 0) {
            if (mIsEnableQuestWarp) {
                if (sQuestManagerExt::getInstance()->isEnableMenu_RimWarp()) {
                    if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableRimWarp(false)) {
                        if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableRimWarpDecide(false)) {
                            if (getWarpInfo() != nullptr) {
                                setInputEvent(87u);
                            } else {
                                mNoWarpType = 2;
                                setInputEvent(88u);
                            }
                        } else {
                            mNoWarpType = 0;
                            setInputEvent(88u);
                        }
                    } else {
                        mNoWarpType = static_cast<sGUIExt*>(sGUI::getInstance())->isBattle();
                        setInputEvent(88u);
                    }
                } else {
                    mNoWarpType = 0;
                    setInputEvent(88u);
                }
            } else {
                mNoWarpType = 0;
                setInputEvent(88u);
            }
            return 1;
        } else {
            return 0;
        }
    }
}

u32 uGUINewspaper::evCtrlQuestButtonCursorUD(cControl::Message* pMsg) {
    if (mControls.getOldPos(1u) == 0) {
        if (pMsg->reason != nGUIExt::BTN_START) {
            mQuestSelectButton = static_cast<u32>(mControls.getCurrentPos(1u));
            setInputEvent(86u);
        } else {
            setInputEvent(84u);
        }
    } else {
        mQuestSelectButton = static_cast<u32>(mControls.getCurrentPos(1u));
        setInputEvent(86u);
    }
    return 1;
}

u32 uGUINewspaper::evCtrlRewardIconCursorLR(cControl::Message* pMsg) {
    if (mType == 0) {
        if (mMode == 2) {
            setInputEvent(96u);
            return 0;
        }
    }
    return 1;
}

u32 uGUINewspaper::evCtrlRewardIconCursorUR(cControl::Message* pMsg) {
    if (pMsg->reason == nGUIExt::TRG_DOWN) {
        setInputEvent(85u);
        pMsg->changeSE = 2;
        return 1;
    } else {
        return 0;
    }
}

u32 uGUINewspaper::evCtrlRewardIconCursorMouseOver(cControl::Message* pMsg) {
    if (static_cast<unsigned int>(mMode - 1) <= 1) {
        if (static_cast<unsigned int>(pMsg->reason - 35) <= 1) {
            setInputEvent(97u);
            return 1;
        }
    }
    return 0;
}

u32 uGUINewspaper::evCtrlRewardIconCursorMouseClick(cControl::Message* pMsg) {
    if (mType == 0) {
        if (static_cast<unsigned int>(mMode - 1) <= 1) {
            setInputEvent(84u);
            return 1;
        }
    }
    return 0;
}

u32 uGUINewspaper::evCtrlEventCmnCancel(cControl::Message* pMsg) {
    if (static_cast<unsigned int>(mType - 1) <= 2) {
        if (mMode == 4) {
            setInputEvent(101u);
            return 1;
        } else {
            if (mMode == 3) {
                setInputEvent(68u);
                return 1;
            } else {
                return 0;
            }
        }
    } else {
        return 0;
    }
}

u32 uGUINewspaper::evCtrlEventCursorUD(cControl::Message* pMsg) {
    setInputEvent(102u);
    return 1;
}

u32 uGUINewspaper::evCtrlEventCursorDecide(cControl::Message* pMsg) {
    if (pMsg->pSender != nullptr) {
        if (pMsg->pSender->mCurrentPos == 0) {
            setInputEvent(103u);
            return 1;
        }
    }
    return 0;
}

u32 uGUINewspaper::evCtrlEventChangeNews(cControl::Message* pMsg) {
    setInputEvent(68u);
    return 1;
}

__attribute__((weak)) u32 uGUINewspaper::evCtrlRewardCursorUD(cControl::Message* pMsg) {
    DDON_STUB("uGUINewspaper::evCtrlRewardCursorUD")
    return {};
}

__attribute__((weak)) u32 uGUINewspaper::evCtrlRewardCursorDecide(cControl::Message* pMsg) {
    DDON_STUB("uGUINewspaper::evCtrlRewardCursorDecide")
    return {};
}

__attribute__((weak)) u32 uGUINewspaper::evCtrlRewardSummaryCursorUD(cControl::Message* pMsg) {
    DDON_STUB("uGUINewspaper::evCtrlRewardSummaryCursorUD")
    return {};
}

u32 uGUINewspaper::evCtrlRewardSummaryCursorDecide(cControl::Message* pMsg) {
    if (pMsg->pSender != nullptr) {
        if (mRewardDetailListNum != 0) {
            setInputEvent(109u);
            return 1;
        }
    }
    return 0;
}

u32 uGUINewspaper::evCtrlRewardSummaryClick(cControl::Message* pMsg) {
    if (pMsg->pSender != nullptr) {
        setInputEvent(110u);
        return 1;
    } else {
        return 0;
    }
}

u32 uGUINewspaper::evCtrlRewardDetailCancel(cControl::Message* pMsg) {
    setInputEvent(111u);
    return 1;
}

u32 uGUINewspaper::evCtrlRewardDetailClick(cControl::Message* pMsg) {
    if (pMsg->pSender != nullptr) {
        setInputEvent(112u);
        return 1;
    } else {
        return 0;
    }
}

u32 uGUINewspaper::evCtrlRankingCursorUD(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (pMsg->pSender != nullptr) {
            pMsg->pSender->setCurrentPos(1, false);
        }
    }
    return 0;
}

u32 uGUINewspaper::evCtrlRankingCursorDecide(cControl::Message* pMsg) {
    return 0;
}

u32 uGUINewspaper::evCtrlRankingListCursorUD(cControl::Message* pMsg) {
    setInputEvent(117u);
    return 1;
}

u32 uGUINewspaper::evCtrlRankingListClick(cControl::Message* pMsg) {
    setInputEvent(118u);
    return 1;
}

__attribute__((weak)) void uGUINewspaper::startGetQuestInfo() {
    // Approximate from the ELF
    if (cQuestSvRequestManager::canRequest(true)) {
        if (mFirstOpenType != 1) {
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 16384u;
            if ((t0 & 18439u) == 18434) {
                if (((t0 | 16384u) & 18439u) != 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
            }
        }
        cQuestSvRequest* t1 = cQuestSvRequestManager::pushRequest(cQuestSvReqGetCycleContentsNewsList::DTI);
        if (t1 != nullptr) {
            t1->setFromClass(static_cast<MtObject*>(this));
        }
        cQuestSvRequest* t2 = cQuestSvRequestManager::pushRequest(cQuestSvReqGetAreaInfoList::DTI);
        if (t2 != nullptr) {
            t2->setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&::uGUINewspaper::initCallback));
        }
        mStatus = mStatus | 1u;
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUINewspaper::questwarplistRequestServer);
            mServerCommandStatusRsv = 268;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUINewspaper::questwarplistCallBack);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUINewspaper::questwarplistRequestServer);
            mServerCommandStatus = 268;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUINewspaper::questwarplistCallBack);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 2108) = 0;
        }
    } else {
        end();
    }
}

__attribute__((weak)) void uGUINewspaper::initCallback(u32 ErrorCode) {
    DDON_STUB("uGUINewspaper::initCallback")
    /* stub */
}

void uGUINewspaper::areaChangeCallBack(u32 ErrorCode) {
    mStatus = mStatus & 0xFFFFFFFEu;
    if (mpLoadIconQuestImage != nullptr) {
        mpLoadIconQuestImage->setVisible(false);
    }
    if (mpLoadIconRewardIcon != nullptr) {
        mpLoadIconRewardIcon->setVisible(false);
    }
    if (mpLoadIconQuest != nullptr) {
        mpLoadIconQuest->setVisible(false);
    }
    mIsFirstLoad = false;
    if (ErrorCode != 0) {
        end();
    } else {
        setupMode(0);
        updateQuestPage();
        updateAreaInfo();
    }
}

void uGUINewspaper::discoveredCallBack(u32 ErrorCode) {
    mStatus = mStatus & 0xFFFFFFFEu;
    if (mpLoadIconQuestImage != nullptr) {
        mpLoadIconQuestImage->setVisible(false);
    }
    if (mpLoadIconRewardIcon != nullptr) {
        mpLoadIconRewardIcon->setVisible(false);
    }
    mIsFirstLoad = false;
    if (ErrorCode != 0) {
        end();
    } else {
        updateQuestPage();
        updateDiscoverInfo();
    }
}

bool uGUINewspaper::questwarplistRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAreaWarpPointList();
}

void uGUINewspaper::questwarplistCallBack() {
    mIsEnableQuestWarp = true;
}

__attribute__((weak)) void uGUINewspaper::requestRanking() {
    DDON_STUB("uGUINewspaper::requestRanking")
    /* stub */
}

void uGUINewspaper::rankingCallback(u32 ErrorCode) {
    mStatus = mStatus & 0xFFFFFFFEu;
    showRankingTab();
}

__attribute__((weak)) void uGUINewspaper::requestReward() {
    DDON_STUB("uGUINewspaper::requestReward")
    /* stub */
}

void uGUINewspaper::rewardCallback(u32 ErrorCode) {
    mStatus = mStatus & 0xFFFFFFFEu;
    showRewardTab();
}

__attribute__((weak)) void uGUINewspaper::initNews() {
    DDON_STUB("uGUINewspaper::initNews")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::initEventPop() {
    // Approximate from the ELF
    cGUIInstance* t0 = getInstance(229u, false);
    if ((mpEventPop = static_cast<cGUIInstNull*>(t0)) != nullptr) {
        t0->setVisible(false);
        cGUIInstance* t1 = getInstance(228u, false);
        mpEventPopBase = static_cast<cGUIInstAnimation*>(t1);
        cGUIObject* pObj = getObjectFromId(t1, 47u);
        if (pObj != nullptr) {
            if (mpEventPopBase != nullptr) {
                mControls.addMouseTouchListLight(0u, static_cast<cGUIInstance*>(mpEventPopBase), pObj, 0, 3);
                cGUIInstance* t2 = getInstance(270u, false);
                mpEventPopImage = static_cast<cGUIInstAnimation*>(t2);
                mContentsMiniImage.setup(static_cast<uGUIBase*>(this), getObjectFromId(t2, 2u), 70u);
                cGUIInstance* t3 = getInstance(230u, false);
                mpEventPopJoin = static_cast<cGUIInstAnimation*>(t3);
                mpEventPopJoinText = static_cast<cGUIObjMessage*>(getObjectFromId(t3, 8u));
                cGUIInstance* t4 = getInstance(231u, false);
                mpEventPopInst = static_cast<cGUIInstAnimation*>(t4);
                mpEventPopTitle = static_cast<cGUIObjMessage*>(getObjectFromId(t4, 7u));
                cGUIObject* t5 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 93u);
                if (t5 != nullptr) {
                    setObjectMessage(t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 47u), 0u, false);
                    mpEventPopTimeS = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 9u));
                    mpEventPopTimeE = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 91u));
                    mpEventPopRank = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 27u));
                    cGUIObject* t6 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 105u);
                    if (t6 != nullptr) {
                        setObjectMessage(t6, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 50u), 0u, false);
                        mpEventPopPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 54u));
                        cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 29u);
                        if (t7 != nullptr) {
                            setObjectMessage(t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
                        }
                    } else {
                        mpEventPopPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 54u));
                        cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 29u);
                        if (t7 != nullptr) {
                            setObjectMessage(t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
                        }
                    }
                } else {
                    mpEventPopTimeS = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 9u));
                    mpEventPopTimeE = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 91u));
                    mpEventPopRank = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 27u));
                    cGUIObject* t6 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 105u);
                    if (t6 != nullptr) {
                        setObjectMessage(t6, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 50u), 0u, false);
                        mpEventPopPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 54u));
                        cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 29u);
                        if (t7 != nullptr) {
                            setObjectMessage(t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
                        }
                    } else {
                        mpEventPopPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 54u));
                        cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 29u);
                        if (t7 != nullptr) {
                            setObjectMessage(t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
                        }
                    }
                }
            } else {
                cGUIInstance* t2 = getInstance(270u, false);
                mpEventPopImage = static_cast<cGUIInstAnimation*>(t2);
                mContentsMiniImage.setup(static_cast<uGUIBase*>(this), getObjectFromId(t2, 2u), 70u);
                cGUIInstance* t3 = getInstance(230u, false);
                mpEventPopJoin = static_cast<cGUIInstAnimation*>(t3);
                mpEventPopJoinText = static_cast<cGUIObjMessage*>(getObjectFromId(t3, 8u));
                cGUIInstance* t4 = getInstance(231u, false);
                mpEventPopInst = static_cast<cGUIInstAnimation*>(t4);
                mpEventPopTitle = static_cast<cGUIObjMessage*>(getObjectFromId(t4, 7u));
                cGUIObject* t5 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 93u);
                if (t5 != nullptr) {
                    setObjectMessage(t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 47u), 0u, false);
                    mpEventPopTimeS = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 9u));
                    mpEventPopTimeE = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 91u));
                    mpEventPopRank = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 27u));
                    cGUIObject* t6 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 105u);
                    if (t6 != nullptr) {
                        setObjectMessage(t6, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 50u), 0u, false);
                        mpEventPopPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 54u));
                        cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 29u);
                        if (t7 != nullptr) {
                            setObjectMessage(t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
                        }
                    } else {
                        mpEventPopPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 54u));
                        cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 29u);
                        if (t7 != nullptr) {
                            setObjectMessage(t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
                        }
                    }
                } else {
                    mpEventPopTimeS = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 9u));
                    mpEventPopTimeE = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 91u));
                    mpEventPopRank = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 27u));
                    cGUIObject* t6 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 105u);
                    if (t6 != nullptr) {
                        setObjectMessage(t6, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 50u), 0u, false);
                        mpEventPopPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 54u));
                        cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 29u);
                        if (t7 != nullptr) {
                            setObjectMessage(t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
                        }
                    } else {
                        mpEventPopPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 54u));
                        cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 29u);
                        if (t7 != nullptr) {
                            setObjectMessage(t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
                        }
                    }
                }
            }
        } else {
            cGUIInstance* t2 = getInstance(270u, false);
            mpEventPopImage = static_cast<cGUIInstAnimation*>(t2);
            mContentsMiniImage.setup(static_cast<uGUIBase*>(this), getObjectFromId(t2, 2u), 70u);
            cGUIInstance* t3 = getInstance(230u, false);
            mpEventPopJoin = static_cast<cGUIInstAnimation*>(t3);
            mpEventPopJoinText = static_cast<cGUIObjMessage*>(getObjectFromId(t3, 8u));
            cGUIInstance* t4 = getInstance(231u, false);
            mpEventPopInst = static_cast<cGUIInstAnimation*>(t4);
            mpEventPopTitle = static_cast<cGUIObjMessage*>(getObjectFromId(t4, 7u));
            cGUIObject* t5 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 93u);
            if (t5 != nullptr) {
                setObjectMessage(t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 47u), 0u, false);
                mpEventPopTimeS = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 9u));
                mpEventPopTimeE = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 91u));
                mpEventPopRank = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 27u));
                cGUIObject* t6 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 105u);
                if (t6 != nullptr) {
                    setObjectMessage(t6, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 50u), 0u, false);
                    mpEventPopPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 54u));
                    cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 29u);
                    if (t7 != nullptr) {
                        setObjectMessage(t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
                    }
                } else {
                    mpEventPopPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 54u));
                    cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 29u);
                    if (t7 != nullptr) {
                        setObjectMessage(t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
                    }
                }
            } else {
                mpEventPopTimeS = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 9u));
                mpEventPopTimeE = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 91u));
                mpEventPopRank = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 27u));
                cGUIObject* t6 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 105u);
                if (t6 != nullptr) {
                    setObjectMessage(t6, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 50u), 0u, false);
                    mpEventPopPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 54u));
                    cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 29u);
                    if (t7 != nullptr) {
                        setObjectMessage(t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
                    }
                } else {
                    mpEventPopPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 54u));
                    cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 29u);
                    if (t7 != nullptr) {
                        setObjectMessage(t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
                    }
                }
            }
        }
    } else {
        cGUIInstance* t1 = getInstance(228u, false);
        mpEventPopBase = static_cast<cGUIInstAnimation*>(t1);
        cGUIObject* pObj = getObjectFromId(t1, 47u);
        if (pObj != nullptr) {
            if (mpEventPopBase != nullptr) {
                mControls.addMouseTouchListLight(0u, static_cast<cGUIInstance*>(mpEventPopBase), pObj, 0, 3);
                cGUIInstance* t2 = getInstance(270u, false);
                mpEventPopImage = static_cast<cGUIInstAnimation*>(t2);
                mContentsMiniImage.setup(static_cast<uGUIBase*>(this), getObjectFromId(t2, 2u), 70u);
                cGUIInstance* t3 = getInstance(230u, false);
                mpEventPopJoin = static_cast<cGUIInstAnimation*>(t3);
                mpEventPopJoinText = static_cast<cGUIObjMessage*>(getObjectFromId(t3, 8u));
                cGUIInstance* t4 = getInstance(231u, false);
                mpEventPopInst = static_cast<cGUIInstAnimation*>(t4);
                mpEventPopTitle = static_cast<cGUIObjMessage*>(getObjectFromId(t4, 7u));
                cGUIObject* t5 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 93u);
                if (t5 != nullptr) {
                    setObjectMessage(t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 47u), 0u, false);
                    mpEventPopTimeS = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 9u));
                    mpEventPopTimeE = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 91u));
                    mpEventPopRank = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 27u));
                    cGUIObject* t6 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 105u);
                    if (t6 != nullptr) {
                        setObjectMessage(t6, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 50u), 0u, false);
                        mpEventPopPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 54u));
                        cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 29u);
                        if (t7 != nullptr) {
                            setObjectMessage(t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
                        }
                    } else {
                        mpEventPopPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 54u));
                        cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 29u);
                        if (t7 != nullptr) {
                            setObjectMessage(t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
                        }
                    }
                } else {
                    mpEventPopTimeS = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 9u));
                    mpEventPopTimeE = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 91u));
                    mpEventPopRank = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 27u));
                    cGUIObject* t6 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 105u);
                    if (t6 != nullptr) {
                        setObjectMessage(t6, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 50u), 0u, false);
                        mpEventPopPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 54u));
                        cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 29u);
                        if (t7 != nullptr) {
                            setObjectMessage(t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
                        }
                    } else {
                        mpEventPopPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 54u));
                        cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 29u);
                        if (t7 != nullptr) {
                            setObjectMessage(t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
                        }
                    }
                }
            } else {
                cGUIInstance* t2 = getInstance(270u, false);
                mpEventPopImage = static_cast<cGUIInstAnimation*>(t2);
                mContentsMiniImage.setup(static_cast<uGUIBase*>(this), getObjectFromId(t2, 2u), 70u);
                cGUIInstance* t3 = getInstance(230u, false);
                mpEventPopJoin = static_cast<cGUIInstAnimation*>(t3);
                mpEventPopJoinText = static_cast<cGUIObjMessage*>(getObjectFromId(t3, 8u));
                cGUIInstance* t4 = getInstance(231u, false);
                mpEventPopInst = static_cast<cGUIInstAnimation*>(t4);
                mpEventPopTitle = static_cast<cGUIObjMessage*>(getObjectFromId(t4, 7u));
                cGUIObject* t5 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 93u);
                if (t5 != nullptr) {
                    setObjectMessage(t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 47u), 0u, false);
                    mpEventPopTimeS = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 9u));
                    mpEventPopTimeE = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 91u));
                    mpEventPopRank = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 27u));
                    cGUIObject* t6 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 105u);
                    if (t6 != nullptr) {
                        setObjectMessage(t6, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 50u), 0u, false);
                        mpEventPopPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 54u));
                        cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 29u);
                        if (t7 != nullptr) {
                            setObjectMessage(t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
                        }
                    } else {
                        mpEventPopPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 54u));
                        cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 29u);
                        if (t7 != nullptr) {
                            setObjectMessage(t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
                        }
                    }
                } else {
                    mpEventPopTimeS = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 9u));
                    mpEventPopTimeE = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 91u));
                    mpEventPopRank = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 27u));
                    cGUIObject* t6 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 105u);
                    if (t6 != nullptr) {
                        setObjectMessage(t6, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 50u), 0u, false);
                        mpEventPopPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 54u));
                        cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 29u);
                        if (t7 != nullptr) {
                            setObjectMessage(t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
                        }
                    } else {
                        mpEventPopPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 54u));
                        cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 29u);
                        if (t7 != nullptr) {
                            setObjectMessage(t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
                        }
                    }
                }
            }
        } else {
            cGUIInstance* t2 = getInstance(270u, false);
            mpEventPopImage = static_cast<cGUIInstAnimation*>(t2);
            mContentsMiniImage.setup(static_cast<uGUIBase*>(this), getObjectFromId(t2, 2u), 70u);
            cGUIInstance* t3 = getInstance(230u, false);
            mpEventPopJoin = static_cast<cGUIInstAnimation*>(t3);
            mpEventPopJoinText = static_cast<cGUIObjMessage*>(getObjectFromId(t3, 8u));
            cGUIInstance* t4 = getInstance(231u, false);
            mpEventPopInst = static_cast<cGUIInstAnimation*>(t4);
            mpEventPopTitle = static_cast<cGUIObjMessage*>(getObjectFromId(t4, 7u));
            cGUIObject* t5 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 93u);
            if (t5 != nullptr) {
                setObjectMessage(t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 47u), 0u, false);
                mpEventPopTimeS = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 9u));
                mpEventPopTimeE = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 91u));
                mpEventPopRank = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 27u));
                cGUIObject* t6 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 105u);
                if (t6 != nullptr) {
                    setObjectMessage(t6, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 50u), 0u, false);
                    mpEventPopPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 54u));
                    cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 29u);
                    if (t7 != nullptr) {
                        setObjectMessage(t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
                    }
                } else {
                    mpEventPopPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 54u));
                    cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 29u);
                    if (t7 != nullptr) {
                        setObjectMessage(t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
                    }
                }
            } else {
                mpEventPopTimeS = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 9u));
                mpEventPopTimeE = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 91u));
                mpEventPopRank = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 27u));
                cGUIObject* t6 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 105u);
                if (t6 != nullptr) {
                    setObjectMessage(t6, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 50u), 0u, false);
                    mpEventPopPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 54u));
                    cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 29u);
                    if (t7 != nullptr) {
                        setObjectMessage(t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
                    }
                } else {
                    mpEventPopPoint = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 54u));
                    cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpEventPopInst), 29u);
                    if (t7 != nullptr) {
                        setObjectMessage(t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void uGUINewspaper::initEventCommon() {
    DDON_STUB("uGUINewspaper::initEventCommon")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::initEvent() {
    DDON_STUB("uGUINewspaper::initEvent")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::initRanking() {
    DDON_STUB("uGUINewspaper::initRanking")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::initReward() {
    DDON_STUB("uGUINewspaper::initReward")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::initEventRewardSummary() {
    DDON_STUB("uGUINewspaper::initEventRewardSummary")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::initEventRewardDetail() {
    DDON_STUB("uGUINewspaper::initEventRewardDetail")
    /* stub */
}

void uGUINewspaper::initQuestInfo() {
    // Approximate from the ELF
    cGUIObject* t0 = getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 2u);
    mQuestList.mpQuestImage = static_cast<cGUIObjTexture*>(t0);
    mQuestList.mQuestImage.setup(static_cast<uGUIBase*>(this), t0, 5u);
    mQuestList.mpQuestNamePlate = static_cast<cGUIObjPolygon*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 3u));
    mQuestList.mpQuestName = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 4u));
    cGUIObject* t1 = getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 47u);
    if (t1 != nullptr) {
        setObjectMessage(t1, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 7u), 0u, false);
        mQuestList.mpQuestLv = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 5u));
        mQuestList.mpAreaName = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 40u));
        mQuestList.mpQuestText = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 75u));
        mQuestList.mpUnknown = static_cast<cGUIObjNull*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 66u));
        cGUIObject* t2 = getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 64u);
        if (t2 != nullptr) {
            setObjectMessage(t2, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 11u), 0u, false);
            mQuestList.mpUnknownReward = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 67u));
            mQuestList.mpUnknownRewardName = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 227u));
            mQuestList.mpUnknownUnit = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 74u));
            cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 69u);
            if (t3 != nullptr) {
                setObjectMessage(t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 9u), 0u, false);
            }
            mQuestList.mpLimitTime = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 77u));
            mQuestList.mButtonJump.pBase0 = static_cast<cGUIObjTextureSet*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 214u));
            mQuestList.mButtonJump.pBase1 = static_cast<cGUIObjTextureSet*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 222u));
            mQuestList.mButtonJump.pLocal = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 216u));
            mQuestList.mButtonJump.pPointer = static_cast<cGUIObjNull*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 11u));
            mQuestList.mButtonQuickMatch.pBase0 = static_cast<cGUIObjTextureSet*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 225u));
            mQuestList.mButtonQuickMatch.pBase1 = static_cast<cGUIObjTextureSet*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 224u));
            mQuestList.mButtonQuickMatch.pLocal = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 218u));
            mQuestList.mButtonQuickMatch.pPointer = static_cast<cGUIObjNull*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 249u));
            setVisibleRewardIcons(mQuestList, false);
        } else {
            mQuestList.mpUnknownReward = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 67u));
            mQuestList.mpUnknownRewardName = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 227u));
            mQuestList.mpUnknownUnit = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 74u));
            cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 69u);
            if (t3 != nullptr) {
                setObjectMessage(t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 9u), 0u, false);
            }
            mQuestList.mpLimitTime = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 77u));
            mQuestList.mButtonJump.pBase0 = static_cast<cGUIObjTextureSet*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 214u));
            mQuestList.mButtonJump.pBase1 = static_cast<cGUIObjTextureSet*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 222u));
            mQuestList.mButtonJump.pLocal = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 216u));
            mQuestList.mButtonJump.pPointer = static_cast<cGUIObjNull*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 11u));
            mQuestList.mButtonQuickMatch.pBase0 = static_cast<cGUIObjTextureSet*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 225u));
            mQuestList.mButtonQuickMatch.pBase1 = static_cast<cGUIObjTextureSet*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 224u));
            mQuestList.mButtonQuickMatch.pLocal = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 218u));
            mQuestList.mButtonQuickMatch.pPointer = static_cast<cGUIObjNull*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 249u));
            setVisibleRewardIcons(mQuestList, false);
        }
    } else {
        mQuestList.mpQuestLv = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 5u));
        mQuestList.mpAreaName = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 40u));
        mQuestList.mpQuestText = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 75u));
        mQuestList.mpUnknown = static_cast<cGUIObjNull*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 66u));
        cGUIObject* t2 = getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 64u);
        if (t2 != nullptr) {
            setObjectMessage(t2, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 11u), 0u, false);
            mQuestList.mpUnknownReward = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 67u));
            mQuestList.mpUnknownRewardName = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 227u));
            mQuestList.mpUnknownUnit = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 74u));
            cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 69u);
            if (t3 != nullptr) {
                setObjectMessage(t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 9u), 0u, false);
            }
            mQuestList.mpLimitTime = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 77u));
            mQuestList.mButtonJump.pBase0 = static_cast<cGUIObjTextureSet*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 214u));
            mQuestList.mButtonJump.pBase1 = static_cast<cGUIObjTextureSet*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 222u));
            mQuestList.mButtonJump.pLocal = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 216u));
            mQuestList.mButtonJump.pPointer = static_cast<cGUIObjNull*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 11u));
            mQuestList.mButtonQuickMatch.pBase0 = static_cast<cGUIObjTextureSet*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 225u));
            mQuestList.mButtonQuickMatch.pBase1 = static_cast<cGUIObjTextureSet*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 224u));
            mQuestList.mButtonQuickMatch.pLocal = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 218u));
            mQuestList.mButtonQuickMatch.pPointer = static_cast<cGUIObjNull*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 249u));
            setVisibleRewardIcons(mQuestList, false);
        } else {
            mQuestList.mpUnknownReward = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 67u));
            mQuestList.mpUnknownRewardName = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 227u));
            mQuestList.mpUnknownUnit = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 74u));
            cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 69u);
            if (t3 != nullptr) {
                setObjectMessage(t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 9u), 0u, false);
            }
            mQuestList.mpLimitTime = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 77u));
            mQuestList.mButtonJump.pBase0 = static_cast<cGUIObjTextureSet*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 214u));
            mQuestList.mButtonJump.pBase1 = static_cast<cGUIObjTextureSet*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 222u));
            mQuestList.mButtonJump.pLocal = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 216u));
            mQuestList.mButtonJump.pPointer = static_cast<cGUIObjNull*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 11u));
            mQuestList.mButtonQuickMatch.pBase0 = static_cast<cGUIObjTextureSet*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 225u));
            mQuestList.mButtonQuickMatch.pBase1 = static_cast<cGUIObjTextureSet*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 224u));
            mQuestList.mButtonQuickMatch.pLocal = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 218u));
            mQuestList.mButtonQuickMatch.pPointer = static_cast<cGUIObjNull*>(getObjectFromId(static_cast<cGUIInstance*>(mQuestList.mpInst), 249u));
            setVisibleRewardIcons(mQuestList, false);
        }
    }
}

__attribute__((weak)) void uGUINewspaper::setType(s32 Type) {
    DDON_STUB("uGUINewspaper::setType")
    /* stub */
}

void uGUINewspaper::setButtonGuide(s32 guideType) {
    // Approximate from the ELF
    mGuide.clearGuide();
    if (guideType != 3) {
        if (guideType != 2) {
            if (static_cast<unsigned int>(guideType) <= 1) {
                mGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_DECIDE);
                if (mEventNum > 0) {
                    mGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_X, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 20u), nGUIExt::ICONTAGKB_2WAY, static_cast<MT_CTSTR>(nullptr), false);
                }
                mGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_Y, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 61u), nGUIExt::ICONTAGKB_2WAY, static_cast<MT_CTSTR>(nullptr), false);
            }
        } else {
            mGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_DECIDE);
            if (mEventNum > 0) {
                mGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_X, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 20u), nGUIExt::ICONTAGKB_2WAY, static_cast<MT_CTSTR>(nullptr), false);
            }
            mGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_LB, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 55u), nGUIExt::ICONTAGKB_2WAY, static_cast<MT_CTSTR>(nullptr), false);
            mGuide.addBtnIcon(mGuide.getGuideNum() - 1u, nKeyCustom::KEY_CUSTOM_UI_RB);
        }
    } else {
        mGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_X, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 21u), nGUIExt::ICONTAGKB_2WAY, static_cast<MT_CTSTR>(nullptr), false);
    }
}

__attribute__((weak)) void uGUINewspaper::setupMode(s32 Mode) {
    DDON_STUB("uGUINewspaper::setupMode")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::updateAreaListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    DDON_STUB("uGUINewspaper::updateAreaListDisp")
    /* stub */
}

void uGUINewspaper::updateAreaListHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollAreaDispList* pdisp = static_cast<cScrollAreaDispList*>(pDispItem);
    if (pdisp->mpInstAnimArea == nullptr) {
        return;
    }
    if (pdisp->mpInstAnimLand == nullptr) {
        return;
    }
    pdisp->mpInstAnimArea->setVisible(false);
    pdisp->mpInstAnimLand->setVisible(false);
    pdisp->mIndex = -1;
}

__attribute__((weak)) void uGUINewspaper::updateAreaQuestListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    DDON_STUB("uGUINewspaper::updateAreaQuestListDisp")
    /* stub */
}

void uGUINewspaper::updateAreaQuestListHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    if (pDispItem->mpInstBase == nullptr) {
        return;
    }
    pDispItem->mpInstBase->setVisible(false);
}

__attribute__((weak)) void uGUINewspaper::updateWait() {
    DDON_STUB("uGUINewspaper::updateWait")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::updateNews() {
    DDON_STUB("uGUINewspaper::updateNews")
    /* stub */
}

void uGUINewspaper::updateRanking() {
    mClose.uGUIBase::cReferenceUICloseBtn::update();
    if (mMode == 4) {
        if (mAreaListCursor.mpInstance != nullptr) {
            mAreaListCursor.mpInstance->setVisible(false);
        }
        updateRewardRankingCommandButtonCursor();
    } else {
        if (mMode == 3) {
            if (mAreaListCursor.mpInstance != nullptr) {
                mAreaListCursor.mpInstance->setVisible(true);
            }
        } else {
            if (mAreaListCursor.mpInstance != nullptr) {
                mAreaListCursor.mpInstance->setVisible(false);
            }
        }
    }
    mAreaListCursor.uGUIBase::cReferenceUIVlCursor::update();
    mAreaScrollbar.uGUIBase::cScrollList::update(getDeltaTime());
    mRankingScrollbar.uGUIBase::cScrollList::update(getDeltaTime());
    updateRewardRankingCommandButton();
}

__attribute__((weak)) void uGUINewspaper::updateReward() {
    DDON_STUB("uGUINewspaper::updateReward")
    /* stub */
}

void uGUINewspaper::updateEntryQuickParty() {
    mClose.uGUIBase::cReferenceUICloseBtn::update();
    if (sMenu::getInstance()->mQuickMatch.moveQuickMatch() != nMenu::MENU_RET_CONTINUE) {
        mIsMoveQuickPartyMenu = false;
        setWindowActive(true);
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUINewspaper::updateNews);
        mRoutine = 0;
    } else {
        updateNews();
    }
}

void uGUINewspaper::updateCancelQuickParty() {
    mClose.uGUIBase::cReferenceUICloseBtn::update();
    if (sMenu::getInstance()->mQuickMatchCancel.moveQuickMatchCancel() != nMenu::MENU_RET_CONTINUE) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->mQuickMatchRno != 0) {
            mIsMoveQuickPartyMenu = false;
            setWindowActive(true);
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUINewspaper::updateNews);
            mRoutine = 0;
        } else {
            startQuickMatch();
        }
    } else {
        updateNews();
    }
}

__attribute__((weak)) void uGUINewspaper::updateMapCursor() {
    DDON_STUB("uGUINewspaper::updateMapCursor")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::updateRewardRankingCommandButton() {
    DDON_STUB("uGUINewspaper::updateRewardRankingCommandButton")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::updateRewardRankingCommandButtonCursor() {
    DDON_STUB("uGUINewspaper::updateRewardRankingCommandButtonCursor")
    /* stub */
}

void uGUINewspaper::checkStrToEnd3Dots(MtString& rStr, MT_CTSTR pStr, u32 num) {
    // Approximate from the ELF
    if (pStr != rStr.ptr()) {
        if (rStr.value != nullptr) {
            if (sceAtomicAdd32Relaxed(&rStr.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(rStr.value));
            }
            rStr.value = nullptr;
        }
        if (pStr != nullptr) {
            size_t t0 = strlen(pStr);
            if (static_cast<unsigned int>(t0) != 0) {
                void* t1 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t0)) + 12, 16u);
                rStr.value = static_cast<MtString::STRING*>(t1);
                rStr.value->ref = 1;
                rStr.value->length = static_cast<unsigned int>(t0);
                strcpy(reinterpret_cast<char*>(rStr.value->str), pStr);
                u32 charNum = cGUIUtility::getCharNum(pStr);
                if (num < charNum) {
                    cGUIUtility::TruncateStr(rStr, pStr, num, 1u, static_cast<MT_CHAR>(0));
                    rStr.concat(static_cast<MT_CHAR>(46));
                    rStr.concat(static_cast<MT_CHAR>(46));
                    rStr.concat(static_cast<MT_CHAR>(46));
                }
            } else {
                rStr.value = nullptr;
                u32 charNum = cGUIUtility::getCharNum(pStr);
                if (num < charNum) {
                    cGUIUtility::TruncateStr(rStr, pStr, num, 1u, static_cast<MT_CHAR>(0));
                    rStr.concat(static_cast<MT_CHAR>(46));
                    rStr.concat(static_cast<MT_CHAR>(46));
                    rStr.concat(static_cast<MT_CHAR>(46));
                }
            }
        } else {
            rStr.value = nullptr;
            u32 charNum = cGUIUtility::getCharNum(pStr);
            if (num < charNum) {
                cGUIUtility::TruncateStr(rStr, pStr, num, 1u, static_cast<MT_CHAR>(0));
                rStr.concat(static_cast<MT_CHAR>(46));
                rStr.concat(static_cast<MT_CHAR>(46));
                rStr.concat(static_cast<MT_CHAR>(46));
            }
        }
    } else {
        u32 charNum = cGUIUtility::getCharNum(pStr);
        if (num < charNum) {
            cGUIUtility::TruncateStr(rStr, pStr, num, 1u, static_cast<MT_CHAR>(0));
            rStr.concat(static_cast<MT_CHAR>(46));
            rStr.concat(static_cast<MT_CHAR>(46));
            rStr.concat(static_cast<MT_CHAR>(46));
        }
    }
}

__attribute__((weak)) void uGUINewspaper::setupDialog() {
    if (mpGUIDialog != nullptr) {
        mpGUIDialog->kill();
        mpGUIDialog = nullptr;
    }
    
    uGUISystemMsg* t1 = new (16u) uGUISystemMsg(uGUISystemMsg::ERRTYPE_NONE, 0u, false);
    mpGUIDialog = t1;
    if (t1 == nullptr) {
        return;
    }
    
    const u32 t2 = uGUISystemMsg::MODE_DEFAULT;
    // workaround
    memcpy(reinterpret_cast<u8*>(t1) + 0x1d64, &t2, sizeof(t2));
    t1->mMsgAnalyzeAutoClear = false;
    t1->setMsgAnalyzerWork(0u, static_cast<s32>(mPartyBonusNum));
    
    const bool t3 = sQuestManagerExt::getInstance()->isPartyBonusOrb();
    MT_CTSTR t4;
    uGUISystemMsg* t5 = mpGUIDialog;
    sGUIExt* t6 = static_cast<sGUIExt*>(sGUI::getInstance());
    const rGUIMessage* t7 = mpGMDRes;
    if (t3) {
        t4 = t6->getMsgFromIdxInfo(t7, 60u);
    } else {
        t4 = t6->getMsgFromIdxInfo(t7, 59u);
    }
    t5->setText(t4, -1);
    mpGUIDialog->setPointerPosPrio(8u);
    
    sUnit* t8 = sUnit::getInstance();
    t8->addBottom(static_cast<MOVE_LINE>(t8->getNextMoveLineId(getMoveLine())), mpGUIDialog, getUnitGroup());
    
    uGUISystemMsg* t9 = mpGUIDialog;
    t9->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
    // workaround
    u8* t10 = reinterpret_cast<u8*>(t9) + 0x10;
    u32 t11;
    memcpy(&t11, t10, sizeof(t11));
    const bool t12 = (t11 & 0x4807u) == 0x4802u;
    t11 &= ~0x4000u;
    memcpy(t10, &t11, sizeof(t11));
    if (t12) {
        t9->callbackChangeVisibleTrueToFalse();
    }
}

__attribute__((weak)) void uGUINewspaper::setVisibleRewardIcons(uGUINewspaper::_QuestInfo& QuestInfo, bool visible) {
    DDON_STUB("uGUINewspaper::setVisibleRewardIcons")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::setQuestRewardIcons(const nQuest::cGUINewspaperSetQuestInfo* pQuest, uGUINewspaper::_QuestInfo& QuestInfo, bool isLoadImage) {
    DDON_STUB("uGUINewspaper::setQuestRewardIcons")
    /* stub */
}

void uGUINewspaper::setRewardIconControl(bool isRewardIconControl, s32 buttonPos) {
    // Approximate from the ELF
    mControls.disablePadControl(1u);
    mControls.disablePadControl(2u);
    if (isRewardIconControl) {
        mControls.enablePadControl(2u);
        unFocusButton();
        updateRewardIconCursor();
    } else {
        mControls.enablePadControl(1u);
        mQuestSelectButton = static_cast<u32>(buttonPos);
        mControls.setCurrentPos(1u, buttonPos);
        if (mControls.isEnablePadControl(1u)) {
            updateJumpButton();
            updateQuickMatchButton();
        } else {
            unFocusButton();
        }
        if (mpGUIPopDetail != nullptr) {
            mpGUIPopDetail->mIsDraw = false;
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUIPopDetail) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUIPopDetail) + 16) = t0 & 0xFFFFBFFFu;
            if ((t0 & 18439u) == 18434) {
                mpGUIPopDetail->callbackChangeVisibleTrueToFalse();
            }
            updateRewardIconCursor();
        } else {
            updateRewardIconCursor();
        }
    }
}

__attribute__((weak)) void uGUINewspaper::updateRewardIconCursor() {
    DDON_STUB("uGUINewspaper::updateRewardIconCursor")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::updateDetail() {
    DDON_STUB("uGUINewspaper::updateDetail")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::showDetail(u32 itemID) {
    DDON_STUB("uGUINewspaper::showDetail")
    /* stub */
}

__attribute__((weak)) nQuest::cCycleContentsResultRewardInfo* uGUINewspaper::getRewardTypedInfo(s32 summaryIdx, s32 detailIdx, u32 localRewardType) {
    DDON_STUB("uGUINewspaper::getRewardTypedInfo")
    return nullptr;
}

__attribute__((weak)) void uGUINewspaper::setupCycleContentsInfo() {
    DDON_STUB("uGUINewspaper::setupCycleContentsInfo")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::updateEventPop() {
    DDON_STUB("uGUINewspaper::updateEventPop")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::updateEvent() {
    DDON_STUB("uGUINewspaper::updateEvent")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::updateEventMyInfo() {
    DDON_STUB("uGUINewspaper::updateEventMyInfo")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::showSubMenu() {
    DDON_STUB("uGUINewspaper::showSubMenu")
    /* stub */
}

void uGUINewspaper::updateEventJoinButton() {
    if (mControls.getCurrentPos(4u) == 0) {
        if (mMode == 4) {
            if (isEnableJoinContents()) {
                if (mButtonJoin.pBase0 != nullptr) {
                    mButtonJoin.pBase0->setCurrentFrame(1.0f, true);
                }
                if (mButtonJoin.pBase1 != nullptr) {
                    mButtonJoin.pBase1->setCurrentFrame(1.0f, true);
                }
                if (mButtonJoin.pLocal != nullptr) {
                    mButtonJoin.pLocal->setCurrentFrame(1.0f, true);
                }
            } else {
                if (mButtonJoin.pBase0 != nullptr) {
                    mButtonJoin.pBase0->setCurrentFrame(3.0f, true);
                }
                if (mButtonJoin.pBase1 != nullptr) {
                    mButtonJoin.pBase1->setCurrentFrame(3.0f, true);
                }
                if (mButtonJoin.pLocal != nullptr) {
                    mButtonJoin.pLocal->setCurrentFrame(3.0f, true);
                }
            }
        } else {
            if (isEnableJoinContents()) {
                if (mButtonJoin.pBase0 != nullptr) {
                    mButtonJoin.pBase0->setCurrentFrame(0.0f, true);
                }
                if (mButtonJoin.pBase1 != nullptr) {
                    mButtonJoin.pBase1->setCurrentFrame(0.0f, true);
                }
                if (mButtonJoin.pLocal != nullptr) {
                    mButtonJoin.pLocal->setCurrentFrame(0.0f, true);
                }
            } else {
                if (mButtonJoin.pBase0 != nullptr) {
                    mButtonJoin.pBase0->setCurrentFrame(2.0f, true);
                }
                if (mButtonJoin.pBase1 != nullptr) {
                    mButtonJoin.pBase1->setCurrentFrame(2.0f, true);
                }
                if (mButtonJoin.pLocal != nullptr) {
                    mButtonJoin.pLocal->setCurrentFrame(2.0f, true);
                }
            }
        }
    } else {
        if (isEnableJoinContents()) {
            if (mButtonJoin.pBase0 != nullptr) {
                mButtonJoin.pBase0->setCurrentFrame(0.0f, true);
            }
            if (mButtonJoin.pBase1 != nullptr) {
                mButtonJoin.pBase1->setCurrentFrame(0.0f, true);
            }
            if (mButtonJoin.pLocal != nullptr) {
                mButtonJoin.pLocal->setCurrentFrame(0.0f, true);
            }
        } else {
            if (mButtonJoin.pBase0 != nullptr) {
                mButtonJoin.pBase0->setCurrentFrame(2.0f, true);
            }
            if (mButtonJoin.pBase1 != nullptr) {
                mButtonJoin.pBase1->setCurrentFrame(2.0f, true);
            }
            if (mButtonJoin.pLocal != nullptr) {
                mButtonJoin.pLocal->setCurrentFrame(2.0f, true);
            }
        }
    }
}

__attribute__((weak)) bool uGUINewspaper::isEnableJoinContents() {
    // Approximate from the ELF
    if (sQuestManagerExt::getInstance()->isEnableCycleQuest()) {
        if (mIsEnableJoinContentsButton) {
            if (sQuestManagerExt::getInstance()->isCycleContentsPlayNow()) {
                mNoEntryType = 2;
                return false;
            } else {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isEntryBoardItem()) {
                    mNoEntryType = 0;
                    return false;
                } else {
                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true)) {
                        mNoEntryType = 1;
                        return false;
                    } else {
                        const nQuest::cCycleContentsInfo* t0 = sQuestManagerExt::getInstance()->getHoldingCycleContentsInfo(static_cast<u32>(mNowEventNo));
                        if (t0 != nullptr) {
                            if (t0->getCycleContentsPeriod() == nQuest::CYCLE_CONTENTS_PERIOD_HOLDING) {
                                const nQuest::cCycleContentsInfo* t1 = sQuestManagerExt::getInstance()->getHoldingCycleContentsInfo(static_cast<u32>(mNowEventNo));
                                if ((t1 != nullptr) && (t1->getCycleContentsPeriodRealTime() == nQuest::CYCLE_CONTENTS_PERIOD_HOLDING)) {
                                    return true;
                                }
                                mNoEntryType = 5;
                                return false;
                            }
                        }
                        mNoEntryType = 5;
                        return false;
                    }
                }
            }
        } else {
            mNoEntryType = 3;
            return false;
        }
    } else {
        mNoEntryType = 4;
        return false;
    }
}

void uGUINewspaper::updateEntryBoard() {
    // Approximate from the ELF
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
    if ((t0 & 18439u) == 18434) {
        callbackChangeVisibleTrueToFalse();
    }
    if (sMenu::getInstance()->mMenuContentsExecutor.moveContentsExecutor() != nMenu::MENU_RET_EXIT) {
        return;
    }
    unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t1 | 16384u;
    if ((t1 & 18439u) == 18434) {
        if (((t1 | 16384u) & 18439u) != 18434) {
            callbackChangeVisibleTrueToFalse();
        }
    }
    setType(1);
}

void uGUINewspaper::setNoEntryAnnounce() {
    if (mNoEntryType != 1) {
        if (mNoEntryType != 0) {
            if ((mNoEntryType - 2u) <= 3u) {
                sGUI* t0 = sGUI::getInstance();
                static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t0)->getMsgCommonDialog(), 227u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
            }
        } else {
            sGUI* t2 = sGUI::getInstance();
            static_cast<sGUIExt*>(t2)->requestAnnounce(static_cast<sGUIExt*>(t2)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t2)->getMsgCommonDialog(), 279u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
        }
    } else {
        sGUI* t1 = sGUI::getInstance();
        static_cast<sGUIExt*>(t1)->requestAnnounce(static_cast<sGUIExt*>(t1)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t1)->getMsgCommonDialog(), 280u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
    }
}

__attribute__((weak)) void uGUINewspaper::updateEventInfoPopup() {
    DDON_STUB("uGUINewspaper::updateEventInfoPopup")
    /* stub */
}

void uGUINewspaper::clearRankingDisp() {
    // Approximate from the ELF
    mRankingScrollbar.clearInfo();
    mRankingListNum = 0;
    if (mRankingList[0].mpInst != nullptr) {
        mRankingList[0].mpInst->setVisible(false);
    }
    if (mRankingList[1].mpInst != nullptr) {
        mRankingList[1].mpInst->setVisible(false);
    }
    if (mRankingList[2].mpInst != nullptr) {
        mRankingList[2].mpInst->setVisible(false);
    }
    if (mRankingList[3].mpInst != nullptr) {
        mRankingList[3].mpInst->setVisible(false);
    }
    if (mRankingList[4].mpInst != nullptr) {
        mRankingList[4].mpInst->setVisible(false);
    }
    if (mRankingList[5].mpInst != nullptr) {
        mRankingList[5].mpInst->setVisible(false);
    }
    if (mRankingList[6].mpInst != nullptr) {
        mRankingList[6].mpInst->setVisible(false);
    }
    if (mRankingList[7].mpInst != nullptr) {
        mRankingList[7].mpInst->setVisible(false);
    }
    if (mRankingList[8].mpInst != nullptr) {
        mRankingList[8].mpInst->setVisible(false);
    }
    if (mRankingList[9].mpInst != nullptr) {
        mRankingList[9].mpInst->setVisible(false);
        return;
    }
}

__attribute__((weak)) void uGUINewspaper::updateRankingCursor() {
    DDON_STUB("uGUINewspaper::updateRankingCursor")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::showRankingTab() {
    DDON_STUB("uGUINewspaper::showRankingTab")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::setRankingList() {
    DDON_STUB("uGUINewspaper::setRankingList")
    /* stub */
}

void uGUINewspaper::initRankingActiveControl() {
    // Approximate from the ELF
    mControls.setCategoryFocus(2u, true);
    mControls.setCategoryFocus(4u, true);
    mRankingMode = 9;
    mControls.disablePadControl(6u);
    mControls.setCurrentPos(6u, 1);
    mRankingScrollbar.setEnableKey(true);
    if (mRankingScrollbar.mpOwner != nullptr) {
        mRankingScrollbar.mIsAutoDispPointer = mRankingListNum != 0;
        mRankingScrollbar.mPointerPrio = mRankingScrollbar.mpOwner->getBasePointerPriority();
    } else {
        mRankingScrollbar.mIsAutoDispPointer = mRankingListNum != 0;
        mRankingScrollbar.mPointerPrio = 10;
    }
    if (mRankingScrollbar.mCursor.mpInstance != nullptr) {
        mRankingScrollbar.mCursor.mpInstance->setVisible(true);
    }
    mRankingScrollbar.setFocus(true);
    mRankingScrollbar.mCursor.mIsPosPointerReqAuto = false;
    updateRankingCursor();
}

__attribute__((weak)) void uGUINewspaper::updateRankingListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    DDON_STUB("uGUINewspaper::updateRankingListDisp")
    /* stub */
}

void uGUINewspaper::updateRankingListHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollRankingDispList* pdisp = static_cast<cScrollRankingDispList*>(pDispItem);
    if (pdisp->mpInst == nullptr) {
        return;
    }
    pdisp->mpInst->setVisible(false);
    pdisp->mIndex = -1;
}

__attribute__((weak)) void uGUINewspaper::clearRewardFocus() {
    mRewardSummaryScrollbar.setEnableKey(false);
    mRewardDetailScrollbar.setEnableKey(false);
    (&mRewardSummaryScrollbar.mCursor)->setPosPointerReqAuto(false, mRewardSummaryScrollbar.mpOwner->getBasePointerPriority());
    (&mRewardDetailScrollbar.mCursor)->setPosPointerReqAuto(false, mRewardDetailScrollbar.mpOwner->getBasePointerPriority());
    if (mRewardDetailScrollbar.mBar.mpInstance != nullptr) {
        mRewardDetailScrollbar.mBar.mpInstance->setVisible(false);
    }
    if (mRewardSummaryScrollbar.mInfoArray.mLength != 0) {
        mRewardSummaryScrollbar.mIsDecide = false;
        mRewardSummaryScrollbar.setListFocus(false);
        mRewardSummaryScrollbar.clearCursorFocus();
    }
    if (mRewardDetailScrollbar.mInfoArray.mLength == 0) {
        return;
    }
    mRewardDetailScrollbar.clearCursorFocus();
}

__attribute__((weak)) void uGUINewspaper::showRewardTab() {
    DDON_STUB("uGUINewspaper::showRewardTab")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::setRewardList() {
    DDON_STUB("uGUINewspaper::setRewardList")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::setRewardDetailList() {
    DDON_STUB("uGUINewspaper::setRewardDetailList")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::initRewardActiveControl() {
    DDON_STUB("uGUINewspaper::initRewardActiveControl")
    /* stub */
}

void uGUINewspaper::setRewardTabMode(s32 mode) {
    // Approximate from the ELF
    mRewardMode = mode;
    if (mode != 7) {
        if (mode == 6) {
            mControls.disablePadControl(5u);
            mControls.setCurrentPos(5u, 1);
            mRewardSummaryScrollbar.setEnableKey(true);
            mRewardDetailScrollbar.setEnableKey(false);
            (&mRewardSummaryScrollbar.mCursor)->setPosPointerReqAuto(true, mRewardSummaryScrollbar.mpOwner->getBasePointerPriority());
            (&mRewardDetailScrollbar.mCursor)->setPosPointerReqAuto(false, mRewardDetailScrollbar.mpOwner->getBasePointerPriority());
            mRewardSummaryScrollbar.mCursor.mIsPosPointerReqAuto = true;
            mRewardDetailScrollbar.mCursor.mIsPosPointerReqAuto = false;
            mRewardSummaryScrollbar.setFocus(true);
            if (mRewardDetailScrollbar.mInfoArray.mLength != 0) {
                mRewardDetailScrollbar.clearCursorFocus();
            }
        } else {
            if (mode == 5) {
                mControls.enablePadControl(5u);
                clearRewardFocus();
            }
        }
    } else {
        mControls.disablePadControl(5u);
        mRewardSummaryScrollbar.setEnableKey(false);
        mRewardDetailScrollbar.setEnableKey(true);
        (&mRewardSummaryScrollbar.mCursor)->setPosPointerReqAuto(false, mRewardSummaryScrollbar.mpOwner->getBasePointerPriority());
        (&mRewardDetailScrollbar.mCursor)->setPosPointerReqAuto(true, mRewardDetailScrollbar.mpOwner->getBasePointerPriority());
        mRewardSummaryScrollbar.mCursor.mIsPosPointerReqAuto = false;
        mRewardDetailScrollbar.mCursor.mIsPosPointerReqAuto = true;
        mRewardDetailScrollbar.setFocus(true);
    }
}

__attribute__((weak)) void uGUINewspaper::updateRewardTabCursor() {
    DDON_STUB("uGUINewspaper::updateRewardTabCursor")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::updateRewardTabDetailCursor() {
    DDON_STUB("uGUINewspaper::updateRewardTabDetailCursor")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::updateRewardListSummaryDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    DDON_STUB("uGUINewspaper::updateRewardListSummaryDisp")
    /* stub */
}

void uGUINewspaper::updateRewardListSummaryHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollRewardSummaryItemList* pdisp = static_cast<cScrollRewardSummaryItemList*>(pDispItem);
    if (pdisp->mpNull == nullptr) {
        return;
    }
    pdisp->mpNull->setVisible(false);
    pdisp->mIndex = -1;
}

__attribute__((weak)) void uGUINewspaper::updateRewardListDetailDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    cScrollRewardDetailItemList* pItem = static_cast<cScrollRewardDetailItemList*>(pDispItem);
    cScrollRewardDetailInfoList* pInfo = static_cast<cScrollRewardDetailInfoList*>(pListItem);
    if (pItem == nullptr || pInfo == nullptr) {
        return;
    }
    
    pItem->mIndex = Index;
    if (pItem->mpNull != nullptr) {
        f32 posY = mRewardDetailListBaseY + static_cast<f32>(Index) * mRewardDetailListOfsY;
        pItem->mpNull->setVisible(true);
        pItem->mpNull->setPositionY(posY);
    }
    
    if (pInfo->mpRewardInfo != nullptr && pItem->mpItemName != nullptr) {
        MtString tmpStr;
        createRewardItemLabel(pInfo->mpRewardInfo, tmpStr);
        setObjectMessage(pItem->mpItemName, tmpStr.ptr(), 0u, false);
    }
}

void uGUINewspaper::updateRewardListDetailHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollRewardDetailItemList* pdisp = static_cast<cScrollRewardDetailItemList*>(pDispItem);
    if (pdisp->mpNull == nullptr) {
        return;
    }
    pdisp->mpNull->setVisible(false);
    pdisp->mIndex = -1;
}

__attribute__((weak)) void uGUINewspaper::createRewardItemLabel(const nQuest::cCycleContentsResultRewardInfo* pReward, MtString& OutStr) {
    DDON_STUB("uGUINewspaper::createRewardItemLabel")
    /* stub */
}

u32 uGUINewspaper::submenuReqBorderReward(MtObject* pDummy, MtObject* pUnit) {
    mRewardType = 0;
    setRewardList();
    return 0;
}

u32 uGUINewspaper::submenuReqRankingReward(MtObject* pDummy, MtObject* pUnit) {
    mRewardType = 1;
    setRewardList();
    return 0;
}

void uGUINewspaper::requestAreaChange() {
    // Approximate from the ELF
    if (mAreaScrollbar.getCtrl() == nullptr) {
        return;
    }
    if (mAreaScrollbar.getCtrl()->mCurrentPos > -1) {
        if (mNowAreaID > -1) {
            if (static_cast<unsigned int>(mAreaScrollbar.getCtrl()->mCurrentPos) < mAreaScrollbar.mInfoArray.mLength) {
                if (mAreaScrollbar.mInfoArray.mpArray[mAreaScrollbar.getCtrl()->mCurrentPos] != nullptr) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mAreaScrollbar.mInfoArray.mpArray[mAreaScrollbar.getCtrl()->mCurrentPos]) + 48)) != 2) {
                        mSelectAreaQuestNo = -1;
                        resetQuestInfoPopup();
                        s32 t0 = mNowAreaID;
                        if (mQuestList.mpInst != nullptr) {
                            mQuestList.mpQuestImage->setVisible(false);
                            setVisibleRewardIcons(mQuestList, false);
                        }
                        if (t0 > 0) {
                            cQuestSvRequest* t1 = cQuestSvRequestManager::pushRequest(cQuestSvReqGetSetQuestInfoList::DTI);
                            if (t1 != nullptr) {
                                t1->setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&::uGUINewspaper::areaChangeCallBack));
                                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t1) + 40) = static_cast<unsigned int>(mNowAreaID);
                                mStatus = mStatus | 1u;
                                updateMapCursor();
                            } else {
                                end();
                            }
                        } else {
                            cQuestSvRequest* pReq = cQuestSvRequestManager::pushRequest(cQuestSvReqGetRecommendedQuestInfoList::DTI);
                            if (pReq != nullptr) {
                                pReq->setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&::uGUINewspaper::discoveredCallBack));
                            }
                            mStatus = mStatus | 1u;
                            updateMapCursor();
                        }
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void uGUINewspaper::setAreaSelectList() {
    DDON_STUB("uGUINewspaper::setAreaSelectList")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::setContentSelectList() {
    DDON_STUB("uGUINewspaper::setContentSelectList")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::updateAreaCursor() {
    DDON_STUB("uGUINewspaper::updateAreaCursor")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::setAreaQuestList() {
    DDON_STUB("uGUINewspaper::setAreaQuestList")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::updateQuestPage() {
    DDON_STUB("uGUINewspaper::updateQuestPage")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::setQuestInfo(s32 ArrayIndex, s32 AreaNo, uGUINewspaper::_QuestInfo& QuestInfo, bool isLoadImage) {
    DDON_STUB("uGUINewspaper::setQuestInfo")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::setAreaQuestInfo(const nQuest::cGUINewspaperSetQuestInfo* pQuest, uGUINewspaper::_QuestInfo& QuestInfo, s32 AreaNo, bool isLoadImage) {
    DDON_STUB("uGUINewspaper::setAreaQuestInfo")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::updateAreaInfo() {
    DDON_STUB("uGUINewspaper::updateAreaInfo")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::updateDiscoverInfo() {
    DDON_STUB("uGUINewspaper::updateDiscoverInfo")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::updateQuestInfo(u32 EndNum, u32 BonusNum, u32 PartyNum) {
    DDON_STUB("uGUINewspaper::updateQuestInfo")
    /* stub */
}

__attribute__((weak)) const CDataAreaWarpPoint* uGUINewspaper::getWarpInfo() {
    DDON_STUB("uGUINewspaper::getWarpInfo")
    return nullptr;
}

__attribute__((weak)) void uGUINewspaper::updateQuestPageNo() {
    if (mpQuestNum == nullptr) {
        return;
    }
    if (mType != 0) {
        mpQuestNum->setVisible(false);
        return;
    }
    
    mpQuestNum->setVisible(true);
    if (mSelectAreaQuestNum > 0) {
        MtString str;
        str.format("%d/%d", mSelectAreaQuestNo + 1, mSelectAreaQuestNum);
        setObjectMessage(mpQuestNum, str.ptr(), 0u, false);
    } else {
        setObjectMessage(mpQuestNum, "-/-", 0u, false);
    }
}

__attribute__((weak)) void uGUINewspaper::setQuestInfoPopup() {
    DDON_STUB("uGUINewspaper::setQuestInfoPopup")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::resetQuestInfoPopup() {
    DDON_STUB("uGUINewspaper::resetQuestInfoPopup")
    /* stub */
}

__attribute__((weak)) bool uGUINewspaper::isExistQuestInfoPopup() {
    DDON_STUB("uGUINewspaper::isExistQuestInfoPopup")
    return {};
}

__attribute__((weak)) void uGUINewspaper::updateQuestInfoPopup() {
    DDON_STUB("uGUINewspaper::updateQuestInfoPopup")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::unFocusButton() {
    DDON_STUB("uGUINewspaper::unFocusButton")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::updateJumpButton() {
    if (mQuestSelectButton == 0) {
        if (mMode == 2) {
            if (mIsEnableQuestWarp) {
                if (sQuestManagerExt::getInstance()->isEnableMenu_RimWarp()) {
                    if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableRimWarp(false)) {
                        if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableRimWarpDecide(false)) {
                            if (getWarpInfo() != nullptr) {
                                if (mQuestList.mButtonJump.pBase0 != nullptr) {
                                    mQuestList.mButtonJump.pBase0->setCurrentFrame(1.0f, true);
                                }
                                if (mQuestList.mButtonJump.pBase1 != nullptr) {
                                    mQuestList.mButtonJump.pBase1->setCurrentFrame(1.0f, true);
                                }
                                if (mQuestList.mButtonJump.pLocal != nullptr) {
                                    mQuestList.mButtonJump.pLocal->setCurrentFrame(1.0f, true);
                                }
                            } else {
                                mNoWarpType = 2;
                                if (mQuestList.mButtonJump.pBase0 != nullptr) {
                                    mQuestList.mButtonJump.pBase0->setCurrentFrame(3.0f, true);
                                }
                                if (mQuestList.mButtonJump.pBase1 != nullptr) {
                                    mQuestList.mButtonJump.pBase1->setCurrentFrame(3.0f, true);
                                }
                                if (mQuestList.mButtonJump.pLocal != nullptr) {
                                    mQuestList.mButtonJump.pLocal->setCurrentFrame(3.0f, true);
                                }
                            }
                        } else {
                            mNoWarpType = 0;
                            if (mQuestList.mButtonJump.pBase0 != nullptr) {
                                mQuestList.mButtonJump.pBase0->setCurrentFrame(3.0f, true);
                            }
                            if (mQuestList.mButtonJump.pBase1 != nullptr) {
                                mQuestList.mButtonJump.pBase1->setCurrentFrame(3.0f, true);
                            }
                            if (mQuestList.mButtonJump.pLocal != nullptr) {
                                mQuestList.mButtonJump.pLocal->setCurrentFrame(3.0f, true);
                            }
                        }
                    } else {
                        mNoWarpType = static_cast<sGUIExt*>(sGUI::getInstance())->isBattle();
                        if (mQuestList.mButtonJump.pBase0 != nullptr) {
                            mQuestList.mButtonJump.pBase0->setCurrentFrame(3.0f, true);
                        }
                        if (mQuestList.mButtonJump.pBase1 != nullptr) {
                            mQuestList.mButtonJump.pBase1->setCurrentFrame(3.0f, true);
                        }
                        if (mQuestList.mButtonJump.pLocal != nullptr) {
                            mQuestList.mButtonJump.pLocal->setCurrentFrame(3.0f, true);
                        }
                    }
                } else {
                    mNoWarpType = 0;
                    if (mQuestList.mButtonJump.pBase0 != nullptr) {
                        mQuestList.mButtonJump.pBase0->setCurrentFrame(3.0f, true);
                    }
                    if (mQuestList.mButtonJump.pBase1 != nullptr) {
                        mQuestList.mButtonJump.pBase1->setCurrentFrame(3.0f, true);
                    }
                    if (mQuestList.mButtonJump.pLocal != nullptr) {
                        mQuestList.mButtonJump.pLocal->setCurrentFrame(3.0f, true);
                    }
                }
            } else {
                mNoWarpType = 0;
                if (mQuestList.mButtonJump.pBase0 != nullptr) {
                    mQuestList.mButtonJump.pBase0->setCurrentFrame(3.0f, true);
                }
                if (mQuestList.mButtonJump.pBase1 != nullptr) {
                    mQuestList.mButtonJump.pBase1->setCurrentFrame(3.0f, true);
                }
                if (mQuestList.mButtonJump.pLocal != nullptr) {
                    mQuestList.mButtonJump.pLocal->setCurrentFrame(3.0f, true);
                }
            }
        } else {
            if (mIsEnableQuestWarp) {
                if (sQuestManagerExt::getInstance()->isEnableMenu_RimWarp()) {
                    if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableRimWarp(false)) {
                        if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableRimWarpDecide(false)) {
                            if (getWarpInfo() != nullptr) {
                                if (mQuestList.mButtonJump.pBase0 != nullptr) {
                                    mQuestList.mButtonJump.pBase0->setCurrentFrame(0.0f, true);
                                }
                                if (mQuestList.mButtonJump.pBase1 != nullptr) {
                                    mQuestList.mButtonJump.pBase1->setCurrentFrame(0.0f, true);
                                }
                                if (mQuestList.mButtonJump.pLocal != nullptr) {
                                    mQuestList.mButtonJump.pLocal->setCurrentFrame(0.0f, true);
                                }
                            } else {
                                mNoWarpType = 2;
                                if (mQuestList.mButtonJump.pBase0 != nullptr) {
                                    mQuestList.mButtonJump.pBase0->setCurrentFrame(2.0f, true);
                                }
                                if (mQuestList.mButtonJump.pBase1 != nullptr) {
                                    mQuestList.mButtonJump.pBase1->setCurrentFrame(2.0f, true);
                                }
                                if (mQuestList.mButtonJump.pLocal != nullptr) {
                                    mQuestList.mButtonJump.pLocal->setCurrentFrame(2.0f, true);
                                }
                            }
                        } else {
                            mNoWarpType = 0;
                            if (mQuestList.mButtonJump.pBase0 != nullptr) {
                                mQuestList.mButtonJump.pBase0->setCurrentFrame(2.0f, true);
                            }
                            if (mQuestList.mButtonJump.pBase1 != nullptr) {
                                mQuestList.mButtonJump.pBase1->setCurrentFrame(2.0f, true);
                            }
                            if (mQuestList.mButtonJump.pLocal != nullptr) {
                                mQuestList.mButtonJump.pLocal->setCurrentFrame(2.0f, true);
                            }
                        }
                    } else {
                        mNoWarpType = static_cast<sGUIExt*>(sGUI::getInstance())->isBattle();
                        if (mQuestList.mButtonJump.pBase0 != nullptr) {
                            mQuestList.mButtonJump.pBase0->setCurrentFrame(2.0f, true);
                        }
                        if (mQuestList.mButtonJump.pBase1 != nullptr) {
                            mQuestList.mButtonJump.pBase1->setCurrentFrame(2.0f, true);
                        }
                        if (mQuestList.mButtonJump.pLocal != nullptr) {
                            mQuestList.mButtonJump.pLocal->setCurrentFrame(2.0f, true);
                        }
                    }
                } else {
                    mNoWarpType = 0;
                    if (mQuestList.mButtonJump.pBase0 != nullptr) {
                        mQuestList.mButtonJump.pBase0->setCurrentFrame(2.0f, true);
                    }
                    if (mQuestList.mButtonJump.pBase1 != nullptr) {
                        mQuestList.mButtonJump.pBase1->setCurrentFrame(2.0f, true);
                    }
                    if (mQuestList.mButtonJump.pLocal != nullptr) {
                        mQuestList.mButtonJump.pLocal->setCurrentFrame(2.0f, true);
                    }
                }
            } else {
                mNoWarpType = 0;
                if (mQuestList.mButtonJump.pBase0 != nullptr) {
                    mQuestList.mButtonJump.pBase0->setCurrentFrame(2.0f, true);
                }
                if (mQuestList.mButtonJump.pBase1 != nullptr) {
                    mQuestList.mButtonJump.pBase1->setCurrentFrame(2.0f, true);
                }
                if (mQuestList.mButtonJump.pLocal != nullptr) {
                    mQuestList.mButtonJump.pLocal->setCurrentFrame(2.0f, true);
                }
            }
        }
    } else {
        if (mIsEnableQuestWarp) {
            if (sQuestManagerExt::getInstance()->isEnableMenu_RimWarp()) {
                if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableRimWarp(false)) {
                    if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableRimWarpDecide(false)) {
                        if (getWarpInfo() != nullptr) {
                            if (mQuestList.mButtonJump.pBase0 != nullptr) {
                                mQuestList.mButtonJump.pBase0->setCurrentFrame(0.0f, true);
                            }
                            if (mQuestList.mButtonJump.pBase1 != nullptr) {
                                mQuestList.mButtonJump.pBase1->setCurrentFrame(0.0f, true);
                            }
                            if (mQuestList.mButtonJump.pLocal != nullptr) {
                                mQuestList.mButtonJump.pLocal->setCurrentFrame(0.0f, true);
                            }
                        } else {
                            mNoWarpType = 2;
                            if (mQuestList.mButtonJump.pBase0 != nullptr) {
                                mQuestList.mButtonJump.pBase0->setCurrentFrame(2.0f, true);
                            }
                            if (mQuestList.mButtonJump.pBase1 != nullptr) {
                                mQuestList.mButtonJump.pBase1->setCurrentFrame(2.0f, true);
                            }
                            if (mQuestList.mButtonJump.pLocal != nullptr) {
                                mQuestList.mButtonJump.pLocal->setCurrentFrame(2.0f, true);
                            }
                        }
                    } else {
                        mNoWarpType = 0;
                        if (mQuestList.mButtonJump.pBase0 != nullptr) {
                            mQuestList.mButtonJump.pBase0->setCurrentFrame(2.0f, true);
                        }
                        if (mQuestList.mButtonJump.pBase1 != nullptr) {
                            mQuestList.mButtonJump.pBase1->setCurrentFrame(2.0f, true);
                        }
                        if (mQuestList.mButtonJump.pLocal != nullptr) {
                            mQuestList.mButtonJump.pLocal->setCurrentFrame(2.0f, true);
                        }
                    }
                } else {
                    mNoWarpType = static_cast<sGUIExt*>(sGUI::getInstance())->isBattle();
                    if (mQuestList.mButtonJump.pBase0 != nullptr) {
                        mQuestList.mButtonJump.pBase0->setCurrentFrame(2.0f, true);
                    }
                    if (mQuestList.mButtonJump.pBase1 != nullptr) {
                        mQuestList.mButtonJump.pBase1->setCurrentFrame(2.0f, true);
                    }
                    if (mQuestList.mButtonJump.pLocal != nullptr) {
                        mQuestList.mButtonJump.pLocal->setCurrentFrame(2.0f, true);
                    }
                }
            } else {
                mNoWarpType = 0;
                if (mQuestList.mButtonJump.pBase0 != nullptr) {
                    mQuestList.mButtonJump.pBase0->setCurrentFrame(2.0f, true);
                }
                if (mQuestList.mButtonJump.pBase1 != nullptr) {
                    mQuestList.mButtonJump.pBase1->setCurrentFrame(2.0f, true);
                }
                if (mQuestList.mButtonJump.pLocal != nullptr) {
                    mQuestList.mButtonJump.pLocal->setCurrentFrame(2.0f, true);
                }
            }
        } else {
            mNoWarpType = 0;
            if (mQuestList.mButtonJump.pBase0 != nullptr) {
                mQuestList.mButtonJump.pBase0->setCurrentFrame(2.0f, true);
            }
            if (mQuestList.mButtonJump.pBase1 != nullptr) {
                mQuestList.mButtonJump.pBase1->setCurrentFrame(2.0f, true);
            }
            if (mQuestList.mButtonJump.pLocal != nullptr) {
                mQuestList.mButtonJump.pLocal->setCurrentFrame(2.0f, true);
            }
        }
    }
}

__attribute__((weak)) void uGUINewspaper::updateQuickMatchButton() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isEnableQuickParty()) {
        if (mQuestSelectButton == 1) {
            if (mMode == 2) {
                if (mQuestList.mButtonQuickMatch.pBase0 != nullptr) {
                    mQuestList.mButtonQuickMatch.pBase0->setCurrentFrame(1.0f, true);
                }
                if (mQuestList.mButtonQuickMatch.pBase1 != nullptr) {
                    mQuestList.mButtonQuickMatch.pBase1->setCurrentFrame(1.0f, true);
                }
                if (mQuestList.mButtonQuickMatch.pLocal != nullptr) {
                    mQuestList.mButtonQuickMatch.pLocal->setCurrentFrame(1.0f, true);
                }
            } else {
                if (mQuestList.mButtonQuickMatch.pBase0 != nullptr) {
                    mQuestList.mButtonQuickMatch.pBase0->setCurrentFrame(0.0f, true);
                }
                if (mQuestList.mButtonQuickMatch.pBase1 != nullptr) {
                    mQuestList.mButtonQuickMatch.pBase1->setCurrentFrame(0.0f, true);
                }
                if (mQuestList.mButtonQuickMatch.pLocal != nullptr) {
                    mQuestList.mButtonQuickMatch.pLocal->setCurrentFrame(0.0f, true);
                }
            }
        } else {
            if (mQuestList.mButtonQuickMatch.pBase0 != nullptr) {
                mQuestList.mButtonQuickMatch.pBase0->setCurrentFrame(0.0f, true);
            }
            if (mQuestList.mButtonQuickMatch.pBase1 != nullptr) {
                mQuestList.mButtonQuickMatch.pBase1->setCurrentFrame(0.0f, true);
            }
            if (mQuestList.mButtonQuickMatch.pLocal != nullptr) {
                mQuestList.mButtonQuickMatch.pLocal->setCurrentFrame(0.0f, true);
            }
        }
    } else {
        if (mQuestList.mButtonQuickMatch.pBase0 != nullptr) {
            mQuestList.mButtonQuickMatch.pBase0->setCurrentFrame(3.0f, true);
        }
        if (mQuestList.mButtonQuickMatch.pBase1 != nullptr) {
            mQuestList.mButtonQuickMatch.pBase1->setCurrentFrame(3.0f, true);
        }
        if (mQuestList.mButtonQuickMatch.pLocal != nullptr) {
            mQuestList.mButtonQuickMatch.pLocal->setCurrentFrame(3.0f, true);
        }
    }
}

void uGUINewspaper::setWarpDialog() {
    // Approximate from the ELF
    if (mpDialog != nullptr) {
        mpDialog->mEndType = 0;
        mpDialog->end();
        mpDialog = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        const CDataAreaWarpPoint* pwarp = getWarpInfo();
        if (pwarp != nullptr) {
            uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
            if ((mpDialog = t0) != nullptr) {
                if (sItemManager::getInstance()->mPoint[2] < pwarp->m_unPrice) {
                    t0->setMsgAnalyzeWorkText(0u, static_cast<s32>(pwarp->m_unPrice), -1);
                    mpDialog->setMsgAnalyzeWorkText(1u, static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sItemManager::getInstance()) + 128)), -1);
                    uGUISystemMsg* t1 = mpDialog;
                    t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 17u), -1);
                    mpDialog->mMode = 0;
                    mDialogMode = 1;
                    sUnit* t6 = sUnit::getInstance();
                    t6->addBottom(static_cast<MOVE_LINE>(t6->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpDialog), getUnitGroup());
                    setWindowActive(false);
                } else {
                    t0->setMsgAnalyzeWorkText(0u, static_cast<s32>(pwarp->m_unAreaID), -1);
                    mpDialog->setMsgAnalyzeWorkText(1u, static_cast<s32>(pwarp->m_unPrice), -1);
                    mpDialog->setMsgAnalyzeWorkText(2u, static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sItemManager::getInstance()) + 128)), -1);
                    uGUISystemMsg* t2 = mpDialog;
                    t2->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 16u), -1);
                    mpDialog->setSE(nGUIExt::TRG_DECIDE, 182u, static_cast<rSoundRequest*>(nullptr));
                    mpDialog->setSE(nGUIExt::TRG_CANCEL, 5u, static_cast<rSoundRequest*>(nullptr));
                    uGUISystemMsg* t3 = mpDialog;
                    t3->mMode = 2;
                    t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 18u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    uGUISystemMsg* t4 = mpDialog;
                    t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 19u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    uGUISystemMsg* t5 = mpDialog;
                    t5->setChoiceErrorMsg(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 227u), -1);
                    mpDialog->setDefaultChoicePos(0, -1);
                    mpDialog->setCancelChoicePos(1, -1);
                    mDialogMode = 0;
                    sUnit* t6 = sUnit::getInstance();
                    t6->addBottom(static_cast<MOVE_LINE>(t6->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpDialog), getUnitGroup());
                    setWindowActive(false);
                }
            }
        }
    } else {
        mpDialog = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        const CDataAreaWarpPoint* pwarp = getWarpInfo();
        if (pwarp != nullptr) {
            uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
            if ((mpDialog = t0) != nullptr) {
                if (sItemManager::getInstance()->mPoint[2] < pwarp->m_unPrice) {
                    t0->setMsgAnalyzeWorkText(0u, static_cast<s32>(pwarp->m_unPrice), -1);
                    mpDialog->setMsgAnalyzeWorkText(1u, static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sItemManager::getInstance()) + 128)), -1);
                    uGUISystemMsg* t1 = mpDialog;
                    t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 17u), -1);
                    mpDialog->mMode = 0;
                    mDialogMode = 1;
                    sUnit* t6 = sUnit::getInstance();
                    t6->addBottom(static_cast<MOVE_LINE>(t6->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpDialog), getUnitGroup());
                    setWindowActive(false);
                } else {
                    t0->setMsgAnalyzeWorkText(0u, static_cast<s32>(pwarp->m_unAreaID), -1);
                    mpDialog->setMsgAnalyzeWorkText(1u, static_cast<s32>(pwarp->m_unPrice), -1);
                    mpDialog->setMsgAnalyzeWorkText(2u, static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sItemManager::getInstance()) + 128)), -1);
                    uGUISystemMsg* t2 = mpDialog;
                    t2->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 16u), -1);
                    mpDialog->setSE(nGUIExt::TRG_DECIDE, 182u, static_cast<rSoundRequest*>(nullptr));
                    mpDialog->setSE(nGUIExt::TRG_CANCEL, 5u, static_cast<rSoundRequest*>(nullptr));
                    uGUISystemMsg* t3 = mpDialog;
                    t3->mMode = 2;
                    t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 18u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    uGUISystemMsg* t4 = mpDialog;
                    t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 19u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    uGUISystemMsg* t5 = mpDialog;
                    t5->setChoiceErrorMsg(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 227u), -1);
                    mpDialog->setDefaultChoicePos(0, -1);
                    mpDialog->setCancelChoicePos(1, -1);
                    mDialogMode = 0;
                    sUnit* t6 = sUnit::getInstance();
                    t6->addBottom(static_cast<MOVE_LINE>(t6->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpDialog), getUnitGroup());
                    setWindowActive(false);
                }
            }
        }
    }
}

__attribute__((weak)) bool uGUINewspaper::moveWarpDialog() {
    // Approximate from the ELF
    uGUISystemMsg* t0 = mpDialog;
    if (t0 != nullptr) {
        if (t0->mResult == RESULT_EXIT) {
            if (mIsEnableQuestWarp) {
                if (sQuestManagerExt::getInstance()->isEnableMenu_RimWarp()) {
                    if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableRimWarp(false)) {
                        if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableRimWarpDecide(false)) {
                            if (getWarpInfo() != nullptr) {
                                if (mpDialog->getChoicePos(-1) == 0) {
                                    if (mDialogMode == 0) {
                                        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUINewspaper::questwarpRequestServer);
                                            mServerCommandStatusRsv = 269;
                                            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUINewspaper::questwarpCallBack);
                                            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        } else {
                                            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUINewspaper::questwarpRequestServer);
                                            mServerCommandStatus = 269;
                                            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUINewspaper::questwarpCallBack);
                                            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                            mServerRno = 0;
                                            mServerResult = 0;
                                        }
                                    }
                                }
                            } else {
                                mNoWarpType = 2;
                                setInputEvent(88u);
                            }
                        } else {
                            mNoWarpType = 0;
                            setInputEvent(88u);
                        }
                    } else {
                        mNoWarpType = static_cast<sGUIExt*>(sGUI::getInstance())->isBattle();
                        setInputEvent(88u);
                    }
                } else {
                    mNoWarpType = 0;
                    setInputEvent(88u);
                }
            } else {
                mNoWarpType = 0;
                setInputEvent(88u);
            }
            if (mpDialog != nullptr) {
                mpDialog->mEndType = 0;
                mpDialog->end();
            }
            mpDialog = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
            setWindowActive(true);
        } else {
            t0->setChoiceEnable(0u, static_cast<sGUIExt*>(sGUI::getInstance())->isEnableRimWarpDecide(false), -1);
        }
        return true;
    } else {
        return false;
    }
}

bool uGUINewspaper::questwarpRequestServer() {
    const CDataAreaWarpPoint* pwarp = getWarpInfo();
    if (pwarp != nullptr) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->areaWarp(pwarp->m_unWarpPointID, pwarp->m_unPrice);
    } else {
        return false;
    }
}

void uGUINewspaper::questwarpCallBack() {
    // Approximate from the ELF
    const CDataAreaWarpPoint* pwarp = getWarpInfo();
    if (pwarp != nullptr) {
        u32 num = static_cast<sGUIExt*>(sGUI::getInstance())->getWarpInfoNum();
        if (num != 0) {
            for (unsigned int i0_3 = 0;;) {
                const cWarpLocation* t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getWarpInfo(i0_3);
                if (t0->mId == pwarp->m_unWarpPointID) {
                    sGUI* t1 = sGUI::getInstance();
                    const s32 t2 = static_cast<sGUIExt*>(t1)->getWarpInfo(i0_3)->mStageNo;
                    const u32 t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getWarpInfo(i0_3)->mPosNo;
                    static_cast<sGUIExt*>(t1)->mJumpStageNo = t2;
                    static_cast<sGUIExt*>(t1)->mJumpPosNo = static_cast<s32>(t3);
                    static_cast<aStage*>(sArea::getInstance()->mpArea[2])->requestMenuJump();
                    mBaseF = mBaseF | 8u;
                    end();
                    return;
                } else {
                    if ((i0_3 + 1u) < num) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

void uGUINewspaper::setNoWarpAnnounce() {
    if (mNoWarpType != 2) {
        if (mNoWarpType == 1) {
            sGUI* t0 = sGUI::getInstance();
            static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t0)->getMsgCommonDialog(), 142u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
        } else {
            if (mNoWarpType == 0) {
                sGUI* t2 = sGUI::getInstance();
                static_cast<sGUIExt*>(t2)->requestAnnounce(static_cast<sGUIExt*>(t2)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t2)->getMsgCommonDialog(), 227u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
            }
        }
    } else {
        sGUI* t1 = sGUI::getInstance();
        static_cast<sGUIExt*>(t1)->requestAnnounce(static_cast<sGUIExt*>(t1)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t1)->getMsgCommonDialog(), 299u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
    }
}

__attribute__((weak)) void uGUINewspaper::startQuickMatch() {
    DDON_STUB("uGUINewspaper::startQuickMatch")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::setCycleContentsPeriodPlate(nQuest::CYCLE_CONTENTS_PERIOD period, bool isPlayContents) {
    DDON_STUB("uGUINewspaper::setCycleContentsPeriodPlate")
    /* stub */
}

MtObject* uGUINewspaper::MyDTI::newInstance() const {
    return new (16u) uGUINewspaper;
}

const MtDTI& uGUINewspaper::cCycleContentsNewsInfo::getDTI() const {
    return uGUINewspaper::cCycleContentsNewsInfo::DTI;
}

inline uGUINewspaper::cCycleContentsNewsInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINewspaper::cCycleContentsNewsInfo::MyDTI uGUINewspaper::cCycleContentsNewsInfo::DTI("uGUINewspaper::cCycleContentsNewsInfo", &::MtObject::DTI, 32ul, 0u, 0u);

MtObject* uGUINewspaper::cCycleContentsNewsInfo::MyDTI::newInstance() const {
    return new (16u) uGUINewspaper::cCycleContentsNewsInfo;
}

const MtDTI& uGUINewspaper::cScrollAreaDispList::getDTI() const {
    return uGUINewspaper::cScrollAreaDispList::DTI;
}

inline uGUINewspaper::cScrollAreaDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINewspaper::cScrollAreaDispList::MyDTI uGUINewspaper::cScrollAreaDispList::DTI("uGUINewspaper::cScrollAreaDispList", &::uGUIBase::cScrollListItemBase::DTI, 128ul, 0u, 0u);

MtObject* uGUINewspaper::cScrollAreaDispList::MyDTI::newInstance() const {
    return new (16u) uGUINewspaper::cScrollAreaDispList;
}

const MtDTI& uGUINewspaper::cScrollQuestDispList::getDTI() const {
    return uGUINewspaper::cScrollQuestDispList::DTI;
}

inline uGUINewspaper::cScrollQuestDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINewspaper::cScrollQuestDispList::MyDTI uGUINewspaper::cScrollQuestDispList::DTI("uGUINewspaper::cScrollQuestDispList", &::uGUIBase::cScrollListItemBase::DTI, 160ul, 0u, 0u);

MtObject* uGUINewspaper::cScrollQuestDispList::MyDTI::newInstance() const {
    return new (16u) uGUINewspaper::cScrollQuestDispList;
}

const MtDTI& uGUINewspaper::cScrollRankingDispList::getDTI() const {
    return uGUINewspaper::cScrollRankingDispList::DTI;
}

inline uGUINewspaper::cScrollRankingDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINewspaper::cScrollRankingDispList::MyDTI uGUINewspaper::cScrollRankingDispList::DTI("uGUINewspaper::cScrollRankingDispList", &::uGUIBase::cScrollListItemBase::DTI, 160ul, 0u, 0u);

MtObject* uGUINewspaper::cScrollRankingDispList::MyDTI::newInstance() const {
    return new (16u) uGUINewspaper::cScrollRankingDispList;
}

const MtDTI& uGUINewspaper::cScrollRewardSummaryItemList::getDTI() const {
    return uGUINewspaper::cScrollRewardSummaryItemList::DTI;
}

inline uGUINewspaper::cScrollRewardSummaryItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINewspaper::cScrollRewardSummaryItemList::MyDTI uGUINewspaper::cScrollRewardSummaryItemList::DTI("uGUINewspaper::cScrollRewardSummaryItemList", &::uGUIBase::cScrollListItemBase::DTI, 128ul, 0u, 0u);

MtObject* uGUINewspaper::cScrollRewardSummaryItemList::MyDTI::newInstance() const {
    return new (16u) uGUINewspaper::cScrollRewardSummaryItemList;
}

const MtDTI& uGUINewspaper::cScrollRewardDetailItemList::getDTI() const {
    return uGUINewspaper::cScrollRewardDetailItemList::DTI;
}

inline uGUINewspaper::cScrollRewardDetailItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINewspaper::cScrollRewardDetailItemList::MyDTI uGUINewspaper::cScrollRewardDetailItemList::DTI("uGUINewspaper::cScrollRewardDetailItemList", &::uGUIBase::cScrollListItemBase::DTI, 112ul, 0u, 0u);

MtObject* uGUINewspaper::cScrollRewardDetailItemList::MyDTI::newInstance() const {
    return new (16u) uGUINewspaper::cScrollRewardDetailItemList;
}

const MtDTI& uGUINewspaper::cScrollAreaItemList::getDTI() const {
    return uGUINewspaper::cScrollAreaItemList::DTI;
}

inline uGUINewspaper::cScrollAreaItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINewspaper::cScrollAreaItemList::MyDTI uGUINewspaper::cScrollAreaItemList::DTI("uGUINewspaper::cScrollAreaItemList", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUINewspaper::cScrollAreaItemList::MyDTI::newInstance() const {
    DDON_STUB("uGUINewspaper::cScrollAreaItemList::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUINewspaper::cScrollQuestItemList::getDTI() const {
    return uGUINewspaper::cScrollQuestItemList::DTI;
}

inline uGUINewspaper::cScrollQuestItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINewspaper::cScrollQuestItemList::MyDTI uGUINewspaper::cScrollQuestItemList::DTI("uGUINewspaper::cScrollQuestItemList", &::uGUIBase::cScrollListInfoBase::DTI, 64ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUINewspaper::cScrollQuestItemList::MyDTI::newInstance() const {
    DDON_STUB("uGUINewspaper::cScrollQuestItemList::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUINewspaper::cScrollRankingItemList::getDTI() const {
    return uGUINewspaper::cScrollRankingItemList::DTI;
}

inline uGUINewspaper::cScrollRankingItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINewspaper::cScrollRankingItemList::MyDTI uGUINewspaper::cScrollRankingItemList::DTI("uGUINewspaper::cScrollRankingItemList", &::uGUIBase::cScrollListInfoBase::DTI, 40ul, 0u, 0u);

MtObject* uGUINewspaper::cScrollRankingItemList::MyDTI::newInstance() const {
    return new (16u) uGUINewspaper::cScrollRankingItemList;
}

const MtDTI& uGUINewspaper::cScrollRewardDetailInfoList::getDTI() const {
    return uGUINewspaper::cScrollRewardDetailInfoList::DTI;
}

inline uGUINewspaper::cScrollRewardDetailInfoList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINewspaper::cScrollRewardDetailInfoList::MyDTI uGUINewspaper::cScrollRewardDetailInfoList::DTI("uGUINewspaper::cScrollRewardDetailInfoList", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

MtObject* uGUINewspaper::cScrollRewardDetailInfoList::MyDTI::newInstance() const {
    return new (16u) uGUINewspaper::cScrollRewardDetailInfoList;
}

const MtDTI& uGUINewspaper::cScrollRewardSummaryInfoList::getDTI() const {
    return uGUINewspaper::cScrollRewardSummaryInfoList::DTI;
}

inline uGUINewspaper::cScrollRewardSummaryInfoList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINewspaper::cScrollRewardSummaryInfoList::MyDTI uGUINewspaper::cScrollRewardSummaryInfoList::DTI("uGUINewspaper::cScrollRewardSummaryInfoList", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

MtObject* uGUINewspaper::cScrollRewardSummaryInfoList::MyDTI::newInstance() const {
    return new (16u) uGUINewspaper::cScrollRewardSummaryInfoList;
}

template MtTypedArray<uGUINewspaper::cCycleContentsNewsInfo>::~MtTypedArray();

