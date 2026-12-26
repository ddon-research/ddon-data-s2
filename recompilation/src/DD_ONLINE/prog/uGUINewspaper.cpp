// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <string.h>
#include <system_error>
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "nGUIItem.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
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

uGUINewspaper::~uGUINewspaper() {
    mCycleContentPhaseInfo.deleteAll(true);
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGMDQuestRes != nullptr) {
        mpGMDQuestRes->release();
        mpGMDQuestRes = nullptr;
    }
    if (mpGUIDialog != nullptr) {
        mpGUIDialog->kill();
        mpGUIDialog = nullptr;
    }
    if (mpDialog != nullptr) {
        mpDialog->kill();
        mpDialog = nullptr;
    }
    if (mpGUIPopDetail != nullptr) {
        mpGUIPopDetail->kill();
        mpGUIPopDetail = nullptr;
    }
    if (mpSubMenu != nullptr) {
        mpSubMenu->exitGUI();
    }
    mpSubMenu = nullptr;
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

u32 uGUINewspaper::evCtrlRewardCursorUD(cControl::Message* pMsg) {
    if (!isEnableRewardCmdButton()) {
        if (pMsg->pSender != nullptr) {
            pMsg->pSender->setCurrentPos(0, false);
        }
        return 0;
    }
    if (pMsg->pSender == nullptr) {
        return 0;
    }
    if (mRewardSummaryScrollbar.mInfoArray.length() != 0 && pMsg->pSender->getOldPos() == 0) {
        if (pMsg->reason == nGUIExt::TRG_DOWN) {
            uGUIBase::cVerticalList* pCtrl = mRewardSummaryScrollbar.getCtrl();
            if (pCtrl == nullptr) {
                return 0;
            }
            pCtrl->setCurrentPos(0, false);
            mRewardSummaryScrollbar.setListPos(false);
            setInputEvent(105u);
            return 1;
        }
        if (pMsg->reason == nGUIExt::TRG_UP) {
            uGUIBase::cVerticalList* pCtrl = mRewardSummaryScrollbar.getCtrl();
            if (pCtrl == nullptr) {
                return 0;
            }
            pCtrl->setCurrentPos(pCtrl->getItemNum() - 1, false);
            mRewardSummaryScrollbar.setListPos(false);
            setInputEvent(105u);
            return 1;
        }
        return 0;
    }
    pMsg->pSender->setCurrentPos(pMsg->pSender->getOldPos(), true);
    return 0;
}

u32 uGUINewspaper::evCtrlRewardCursorDecide(cControl::Message* pMsg) {
    if (pMsg->pSender != nullptr) {
        if (isEnableRewardCmdButton()) {
            if (pMsg->reason == 37) {
                setInputEvent(106);
                return 1;
            }
            if (pMsg->pSender->mCurrentPos == 0) {
                setInputEvent(107);
                return 1;
            }
        }
    }
    return 0;
}

u32 uGUINewspaper::evCtrlRewardSummaryCursorUD(cControl::Message* pMsg) {
    cControl* t1 = pMsg->pSender;
    if (t1 != nullptr && isEnableRewardCmdButton()
        && ((pMsg->reason == nGUIExt::TRG_DOWN && t1->mCurrentPos == 0)
            || (pMsg->reason == nGUIExt::TRG_UP && t1->mCurrentPos == t1->getItemNum() - 1))) {
        t1->setCurrentPos(t1->getOldPos(), false);
        mControls.setCurrentPos(5u, 0);
        setInputEvent(104u);
    } else {
        setInputEvent(108u);
    }
    return 1;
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

void uGUINewspaper::startGetQuestInfo() {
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

void uGUINewspaper::requestRanking() {
    clearRankingDisp();
    if (mpRankingTitleRank != nullptr) {
        setObjectMessage(mpRankingTitleRank, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 29u), 0u, false);
    }
    if (mpRankingTitleCharaName != nullptr) {
        setObjectMessage(mpRankingTitleCharaName, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 30u), 0u, false);
    }
    if (mRankingScrollbar.mBar.mpInstance != nullptr) {
        mRankingScrollbar.mBar.mpInstance->setVisible(false);
    }
    if (mRankingScrollbar.getInstNullScroll() != nullptr) {
        mRankingScrollbar.getInstNullScroll()->setVisible(false);
    }
    cGUIInstance* t1 = getInstance(604u, false);
    if (t1 != nullptr) {
        cGUIObject* t2 = getObjectFromId(t1, 2u);
        if (t2 != nullptr) {
            t2->setVisible(false);
        }
    }
    const nQuest::cCycleContentsInfo* t3 = sQuestManagerExt::getInstance()->getHoldingCycleContentsInfo(mNowEventNo);
    if (t3 == nullptr || t3->getCycleContentsPeriodRealTime() == 0) {
        showRankingTab();
        return;
    }
    cQuestSvReqGetRankingDataRankByQuestScheduleId* pReq = static_cast<cQuestSvReqGetRankingDataRankByQuestScheduleId*>(cQuestSvRequestManager::pushRequest(cQuestSvReqGetRankingDataRankByQuestScheduleId::DTI));
    if (pReq != nullptr) {
        pReq->setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&::uGUINewspaper::rankingCallback));
    }
    const nQuest::cCycleContentsInfo* pinfo = sQuestManagerExt::getInstance()->getHoldingCycleContentsInfo(mNowEventNo);
    if (pinfo != nullptr && pReq != nullptr) {
        pReq->setScheduleId(pinfo->getRankingScheduleId());
    }
    mStatus |= STATUS_NET_WAIT;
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

void uGUINewspaper::initEventPop() {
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

void uGUINewspaper::initRanking() {
    cGUIInstAnimation* pinst;
    getCastInstance(pinst, 249);
    getCastObject(mpRankingTitleRank, pinst, 2);
    getCastObject(mpRankingTitleCharaName, pinst, 13);
    cGUIInstNull* pnull;
    cGUIObjMessage* pmsg;
    getCastObject(pmsg, pinst, 14);
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 31), 0, false);
    }
    getCastObject(pmsg, pinst, 22);
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 44), 0, false);
    }
    getCastInstance(mRankingList[0].mpInst, 550);
    if (mRankingList[0].mpInst != nullptr) {
        mRankingList[0].mpInst->setVisible(false);
        mRankingListBaseY = mRankingList[0].mpInst->getPositionY();
    } else {
        mRankingListBaseY = 0.0f;
    }
    getCastObject(mRankingList[0].mpRank, mRankingList[0].mpInst, 9);
    getCastObject(mRankingList[0].mpName, mRankingList[0].mpInst, 18);
    getCastObject(mRankingList[0].mpClan, mRankingList[0].mpInst, 21);
    getCastObject(mRankingList[0].mpPoint, mRankingList[0].mpInst, 25);
    getCastObject(mRankingList[0].mpPlate, mRankingList[0].mpInst, 2);
    getCastObject(mRankingList[0].mpArrow, mRankingList[0].mpInst, 40);
    getCastObject(mRankingList[0].mpIcon, mRankingList[0].mpInst, 12);
    applyCast(mRankingList[0].mpInstPointerTarget, mRankingList[0].mpInst);
    getCastObject(mRankingList[0].mpObjPointerTarget, mRankingList[0].mpInst, 58);
    applyCast(mRankingList[0].mpInstMouseCollision, mRankingList[0].mpInst);
    getCastObject(mRankingList[0].mpObjMouseCollision, mRankingList[0].mpInst, 54);
    getCastInstance(pnull, 549);
    for (u32 idx = 1; idx < RANKING_LIST_MAX; idx++) {
        applyCast(mRankingList[idx].mpInst, ManageDuplicate(mRankingList[0].mpInst, pnull));
        if (mRankingList[idx].mpInst != nullptr) {
            mRankingList[idx].mpInst->setExecute(true);
            getCastObject(mRankingList[idx].mpRank, mRankingList[idx].mpInst, 9);
            getCastObject(mRankingList[idx].mpName, mRankingList[idx].mpInst, 18);
            getCastObject(mRankingList[idx].mpClan, mRankingList[idx].mpInst, 21);
            getCastObject(mRankingList[idx].mpPoint, mRankingList[idx].mpInst, 25);
            getCastObject(mRankingList[idx].mpPlate, mRankingList[idx].mpInst, 2);
            getCastObject(mRankingList[idx].mpArrow, mRankingList[idx].mpInst, 40);
            getCastObject(mRankingList[idx].mpIcon, mRankingList[idx].mpInst, 12);
            applyCast(mRankingList[idx].mpInstPointerTarget, mRankingList[idx].mpInst);
            getCastObject(mRankingList[idx].mpObjPointerTarget, mRankingList[idx].mpInst, 58);
            applyCast(mRankingList[idx].mpInstMouseCollision, mRankingList[idx].mpInst);
            getCastObject(mRankingList[idx].mpObjMouseCollision, mRankingList[idx].mpInst, 54);
        } else {
            mRankingList[idx].mpRank = mRankingList[idx].mpName = mRankingList[idx].mpClan = mRankingList[idx].mpPoint = nullptr;
            mRankingList[idx].mpPlate = nullptr;
            mRankingList[idx].mpArrow = nullptr;
        }
    }
    mRankingListOfsY = static_cast<f32>(getVariableInitParamS32FromId(17));
    MtFloat2 size;
    size.x = static_cast<f32>(getVariableInitParamS32FromId(5));
    size.y = static_cast<f32>(getVariableInitParamS32FromId(6));
    cGUIInstance* pInstScrollBar = getInstance(254, false);
    cGUIObject* pObjWheelArea = getObjectFromId(252, 3);
    mRankingScrollbar.mpOwner = this;
    mRankingScrollbar.mpSetupFunc = static_cast<cScrollList::SetupFunc>(&uGUINewspaper::updateRankingListDisp);
    mRankingScrollbar.mpHideFunc = static_cast<cScrollList::HideFunc>(&uGUINewspaper::updateRankingListHide);
    mRankingScrollbar.cScrollCtrl::setup(this, pInstScrollBar, pnull, pObjWheelArea);
    if (pInstScrollBar != nullptr) {
        pInstScrollBar->setVisible(false);
    }
    mRankingScrollbar.setupCursor(getInstance(182, false), size, size.y);
    for (s32 idx = 0; idx < RANKING_LIST_MAX; idx++) {
        mRankingScrollbar.addItem(&mRankingList[idx]);
    }
    mControls.addControl(cGUIControlMgr::KIND_VLIST, MGR_ID_RANKING_LIST, CONTROL_CATEGORY_EVENTRANK, 2, 0);
    mControls.setEvent(MGR_ID_RANKING_LIST, &uGUINewspaper::evCtrlRankingCursorUD, nGUIExt::TRG_UP, nullptr);
    mControls.setEvent(MGR_ID_RANKING_LIST, &uGUINewspaper::evCtrlRankingCursorUD, nGUIExt::TRG_DOWN, nullptr);
    mControls.setEvent(MGR_ID_RANKING_LIST, &uGUINewspaper::evCtrlRankingCursorDecide, nGUIExt::TRG_DECIDE, nullptr);
    mControls.setEvent(MGR_ID_RANKING_LIST, &uGUINewspaper::evCtrlRankingCursorDecide, nGUIExt::MOUSE_DECIDE, nullptr);
    cControl* pCtrl = mControls.getControl(MGR_ID_RANKING_LIST);
    if (pCtrl != nullptr) {
        pCtrl->setUsePresetSE(true);
    }
}

void uGUINewspaper::initReward() {
    cControl* pCtrl;
    mControls.addControl(cGUIControlMgr::KIND_VLIST, 5, 5, 2, 0);
    mControls.setEvent(5, &uGUINewspaper::evCtrlRewardCursorUD, nGUIExt::TRG_UP, nullptr);
    mControls.setEvent(5, &uGUINewspaper::evCtrlRewardCursorUD, nGUIExt::TRG_DOWN, nullptr);
    mControls.setEvent(5, &uGUINewspaper::evCtrlRewardCursorDecide, nGUIExt::TRG_DECIDE, nullptr);
    mControls.setEvent(5, &uGUINewspaper::evCtrlRewardCursorDecide, nGUIExt::MOUSE_LCLICK, nullptr);
    pCtrl = mControls.getControl(5);
    if (pCtrl != nullptr) {
        pCtrl->setUsePresetSE(true);
    }
    cGUIInstance* pInstScrollBarSummary = getInstance(259, false);
    cGUIInstance* pInstNullScrollSummary = getInstance(332, false);
    cGUIObject* pObjWheelAreaSummary = getObjectFromId(652, 3);
    mRewardSummaryScrollbar.mpOwner = this;
    mRewardSummaryScrollbar.mpSetupFunc = static_cast<cScrollList::SetupFunc>(&uGUINewspaper::updateRewardListSummaryDisp);
    mRewardSummaryScrollbar.mpHideFunc = static_cast<cScrollList::HideFunc>(&uGUINewspaper::updateRewardListSummaryHide);
    mRewardSummaryScrollbar.cScrollCtrl::setup(this, pInstScrollBarSummary, pInstNullScrollSummary, pObjWheelAreaSummary);
    if (pInstScrollBarSummary != nullptr) {
        pInstScrollBarSummary->setVisible(false);
    }
    cGUIInstance* pInstScrollBarDetail = getInstance(254, false);
    cGUIInstance* pInstNullScrollDetail = getInstance(333, false);
    cGUIObject* pObjWheelAreaDetail = getObjectFromId(664, 3);
    mRewardDetailScrollbar.mpOwner = this;
    mRewardDetailScrollbar.mpSetupFunc = static_cast<cScrollList::SetupFunc>(&uGUINewspaper::updateRewardListDetailDisp);
    mRewardDetailScrollbar.mpHideFunc = static_cast<cScrollList::HideFunc>(&uGUINewspaper::updateRewardListDetailHide);
    mRewardDetailScrollbar.cScrollCtrl::setup(this, pInstScrollBarDetail, pInstNullScrollDetail, pObjWheelAreaDetail);
    if (pInstScrollBarDetail != nullptr) {
        pInstScrollBarDetail->setVisible(false);
    }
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

void uGUINewspaper::updateAreaQuestListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    cScrollQuestDispList* pdisp = static_cast<cScrollQuestDispList*>(pDispItem);
    cScrollQuestItemList* pinfo = static_cast<cScrollQuestItemList*>(pListItem);
    if (pdisp == nullptr || pinfo == nullptr) {
        return;
    }
    if (pdisp->mpInstBase != nullptr) {
        pdisp->mpInstBase->setVisible(true);
        pdisp->mpInstBase->setPositionY(mAreaQuestListBaseY + mAreaQuestListOfsY * Index);
    }
    if (pdisp->mpInstAnimName != nullptr && pdisp->mpObjMsgName != nullptr) {
        setObjectMessage(pdisp->mpObjMsgName, pinfo->mpQuestName, 0, false);
        pdisp->mpInstAnimName->setVisible(true);
    }
    if (pdisp->mpInstAnimLevel != nullptr && pdisp->mpObjMsgLevel != nullptr) {
        if (pinfo->mIsRecommand) {
            setSequenceId(pdisp->mpInstAnimLevel, 0xf4281, false);
        } else {
            setSequenceId(pdisp->mpInstAnimLevel, 1, false);
        }
        MtString tmpStr;
        tmpStr.format("%d", pinfo->mLevel);
        setObjectMessage(pdisp->mpObjMsgLevel, tmpStr.ptr(), 0, false);
        pdisp->mpInstAnimLevel->setVisible(true);
    }
    if (pdisp->mpInstAnimLimit != nullptr) {
        pdisp->mpInstAnimLimit->setCurrentFrame(0.0f, true);
        pdisp->mpInstAnimLimit->setVisible(pinfo->mIsLimit);
    }
    if (pdisp->mpInstAnimParty != nullptr) {
        pdisp->mpInstAnimParty->setCurrentFrame(1.0f, true);
        pdisp->mpInstAnimParty->setVisible(pinfo->mIsParty);
    }
    if (pdisp->mpInstAnimBonus != nullptr) {
        pdisp->mpInstAnimBonus->setCurrentFrame(2.0f, true);
        pdisp->mpInstAnimBonus->setVisible(pinfo->mIsBonus);
    }
    if (pdisp->mpInstAnimClear != nullptr) {
        pdisp->mpInstAnimClear->setCurrentFrame(3.0f, true);
        pdisp->mpInstAnimClear->setVisible(pinfo->mIsClear);
    }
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

void uGUINewspaper::updateRewardRankingCommandButton() {
    if (mpCommandButton == nullptr) {
        return;
    }
    bool isFocus = false;
    bool isEnable = false;
    if (mType == 2) {
        isFocus = mControls.getCurrentPos(5u) == 0;
        isEnable = isEnableRewardCmdButton();
    } else if (mType == 3) {
        isFocus = mControls.getCurrentPos(6u) == 0;
    } else {
        return;
    }
    bool isCheckFocus = isFocus && mMode == 4;
    if (isEnable) {
        mpCommandButton->setSequenceId(isCheckFocus ? 4u : 1u);
    } else {
        mpCommandButton->setSequenceId(isCheckFocus ? 1000061u : 7u);
    }
}

void uGUINewspaper::updateRewardRankingCommandButtonCursor() {
    if (mpCommandButton == nullptr) {
        return;
    }
    if (mType == 2) {
        bool isFocus = mControls.getCurrentPos(5u) == 0;
        if (isEnableRewardCmdButton() && isFocus) {
            MtVector2 pos = cGUIUtility::getScreenPos(mpCommandButton);
            u32 t1 = getBasePointerPriority();
            sGUIExt* t2 = static_cast<sGUIExt*>(sGUI::getInstance());
            t2->setPointerPosReq(this, pos, t1, t2->getPrioGrpFromIssueIdx(mPrioIssueIdx), nullptr);
        }
    } else if (mType == 3) {
        bool isFocus = mControls.getCurrentPos(6u) == 0;
        static_cast<void>(isFocus);
    }
}

void uGUINewspaper::checkStrToEnd3Dots(MtString& rStr, MT_CTSTR pStr, u32 num) {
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

void uGUINewspaper::setupDialog() {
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

void uGUINewspaper::updateDetail() {
    cControl* pCtrl = mControls.getControl(MGR_ID_NEWSICONS);
    _QuestInfo& QuestInfo = mQuestList;
    if (pCtrl != nullptr && pCtrl->isMouseOver()) {
        const s32 checkIndex = pCtrl->getMouseOverPos();
        if (checkIndex >= 0 && checkIndex < static_cast<s32>(QuestInfo.mRewardIconNumNorm + QuestInfo.mRewardIconNumRand)) {
            const u32 mouseOverItemIdx = checkIndex;
            if (mouseOverItemIdx < QuestInfo.mRewardIconNumNorm) {
                const u32 itemID = QuestInfo.mRewardIcon[mouseOverItemIdx].getItemId();
                showDetail(itemID);
            } else {
                hideDetail();
            }
            return;
        }
    }
    if (mControls.isEnablePadControl(MGR_ID_NEWSICONS)) {
        updateRewardIconCursor();
    } else {
        hideDetail();
    }
}

__attribute__((weak)) void uGUINewspaper::showDetail(u32 itemID) {
    DDON_STUB("uGUINewspaper::showDetail")
    /* stub */
}

nQuest::cCycleContentsResultRewardInfo* uGUINewspaper::getRewardTypedInfo(s32 summaryIdx, s32 detailIdx, u32 localRewardType) {
    const MtTypedArray<nQuest::cCycleContentsResultRewardInfo>* v3_0;
    MtObject* v9_0;
    if (mRewardType == 1) {
        const MtTypedArray<nQuest::cCycleContentsRankingRewardInfo>& pList = sQuestManagerExt::getInstance()->getCycleContentsRankingRewardList();
        if (summaryIdx >= static_cast<int>(pList.::MtArray::mLength)) {
            v9_0 = nullptr;
            return static_cast<nQuest::cCycleContentsResultRewardInfo*>(v9_0);
        } else {
            v3_0 = &static_cast<nQuest::cCycleContentsRankingRewardInfo*>(pList.::MtArray::mpArray[static_cast<unsigned int>(summaryIdx)])->getRewardList();
        }
    } else {
        if (mRewardType != 0) {
            v9_0 = nullptr;
            return static_cast<nQuest::cCycleContentsResultRewardInfo*>(v9_0);
        } else {
            const MtTypedArray<nQuest::cCycleContentsBorderRewardInfo>& pList = sQuestManagerExt::getInstance()->getCycleContentsBorderRewardList();
            if (summaryIdx >= static_cast<int>(pList.::MtArray::mLength)) {
                v9_0 = nullptr;
                return static_cast<nQuest::cCycleContentsResultRewardInfo*>(v9_0);
            }
            v3_0 = &static_cast<nQuest::cCycleContentsBorderRewardInfo*>(pList.::MtArray::mpArray[static_cast<unsigned int>(summaryIdx)])->getRewardList();
        }
    }
    MtObject* v4_8 = v3_0->mpArray[static_cast<unsigned int>(detailIdx)];
    if (v4_8 == nullptr) {
        v9_0 = nullptr;
        return static_cast<nQuest::cCycleContentsResultRewardInfo*>(v9_0);
    } else {
        if (localRewardType == 1) {
            nQuest::cCycleContentsResultRewardInfo::RESULT_REWARD_TYPE t0 = static_cast<nQuest::cCycleContentsResultRewardInfo*>(v4_8)->getType();
            if (static_cast<unsigned int>(t0 - 3) > 4) {
                if (t0 != nQuest::cCycleContentsResultRewardInfo::RESULT_REWARD_TYPE_ITEM) {
                    v9_0 = nullptr;
                    return static_cast<nQuest::cCycleContentsResultRewardInfo*>(v9_0);
                } else {
                    u32 t1 = static_cast<nQuest::cCycleContentsResultRewardInfo*>(v4_8)->getItemId();
                    if (static_cast<unsigned int>(sItemManager::getInstance()->isCurrency(t1) - 1) > 2) {
                        v9_0 = nullptr;
                        return static_cast<nQuest::cCycleContentsResultRewardInfo*>(v9_0);
                    }
                }
            }
        } else {
            if (localRewardType != 0) {
                v9_0 = nullptr;
                return static_cast<nQuest::cCycleContentsResultRewardInfo*>(v9_0);
            } else {
                nQuest::cCycleContentsResultRewardInfo::RESULT_REWARD_TYPE t2 = static_cast<nQuest::cCycleContentsResultRewardInfo*>(v4_8)->getType();
                if (t2 != nQuest::cCycleContentsResultRewardInfo::RESULT_REWARD_TYPE_ABILITY) {
                    if (t2 != nQuest::cCycleContentsResultRewardInfo::RESULT_REWARD_TYPE_ITEM) {
                        v9_0 = nullptr;
                        return static_cast<nQuest::cCycleContentsResultRewardInfo*>(v9_0);
                    } else {
                        u32 t3 = static_cast<nQuest::cCycleContentsResultRewardInfo*>(v4_8)->getItemId();
                        if (static_cast<unsigned int>(sItemManager::getInstance()->isCurrency(t3) - 1) <= 2) {
                            v9_0 = nullptr;
                            return static_cast<nQuest::cCycleContentsResultRewardInfo*>(v9_0);
                        }
                    }
                }
            }
        }
    }
    v9_0 = v4_8;
    return static_cast<nQuest::cCycleContentsResultRewardInfo*>(v9_0);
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

void uGUINewspaper::showSubMenu() {
    if (mpCommandButton == nullptr) {
        return;
    }
    if (mpSubMenu != nullptr) {
        mpSubMenu->exitGUI();
    }
    mpSubMenu = nullptr;
    if (mType == TYPE_REWARD) {
        mpSubMenu = createPopCmd01(false);
        if (mpSubMenu != nullptr) {
            MtVector2 pos = cGUIUtility::getScreenPos(mpCommandButton);
            MtVector3 menuPos(pos.x, pos.y, 0.0f);
            mpSubMenu->setPos(menuPos);
            if (mHasBorderReward) {
                if (mRewardType == EVENTRWD_CATE_BORDER) {
                    mpSubMenu->addItem(this, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 32u), &uGUINewspaper::submenuReqBorderReward, this, uGUIPopBase::MODE_DISABLE, -1);
                } else {
                    mpSubMenu->addItem(this, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 32u), &uGUINewspaper::submenuReqBorderReward, this, uGUIPopBase::MODE_DEFAULT, -1);
                }
            }
            if (mHasRankingReward && mIsCreateRanking) {
                if (mRewardType == EVENTRWD_CATE_RANKING) {
                    mpSubMenu->addItem(this, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 33u), &uGUINewspaper::submenuReqRankingReward, this, uGUIPopBase::MODE_DISABLE, -1);
                } else {
                    mpSubMenu->addItem(this, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 33u), &uGUINewspaper::submenuReqRankingReward, this, uGUIPopBase::MODE_DEFAULT, -1);
                }
            }
        }
    }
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

bool uGUINewspaper::isEnableJoinContents() {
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

void uGUINewspaper::updateEventInfoPopup() {
    if (mpGUIPopDetail != nullptr) {
        if ((mpGUIPopDetail->mUnitAttr & 16u) != 0) {
            goto region_b872fd;
        }
    }
    if (mQuestInfoList.mpListNull != nullptr) {
        if ((mQuestInfoList.mpListNull->mAttr & 1u) != 0) {
            goto region_b872fd;
        }
    }
    const nQuest::cCycleContentsInfo* t0;
    t0 = sQuestManagerExt::getInstance()->getHoldingCycleContentsInfo(static_cast<u32>(mNowEventNo));
    if (t0 != nullptr) {
        if (t0->getCycleContentsPeriodRealTime() != nQuest::CYCLE_CONTENTS_PERIOD_NONE) {
            if (mEventNum > 0) {
                if (mpEventPop != nullptr) {
                    if ((mpEventPop->mAttr & 1u) != 0) {
                        return;
                    }
                }
                goto region_b87387;
            }
        }
    }
    updateEventPop();
    region_b87387:;
    updateEventPop();
    return;
    region_b872fd:;
    if (mpEventPop != nullptr) {
        mpEventPop->setVisible(false);
        mpEventPop->setExecute(false);
    }
    if (mpEventPopBase != nullptr) {
        mpEventPopBase->setVisible(false);
    }
}

void uGUINewspaper::clearRankingDisp() {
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

void uGUINewspaper::updateRankingListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    cScrollRankingDispList* pdisp = static_cast<cScrollRankingDispList*>(pDispItem);
    cScrollRankingItemList* pinfo = static_cast<cScrollRankingItemList*>(pListItem);
    if (pdisp == nullptr || pinfo == nullptr) {
        return;
    }
    pdisp->mIndex = Index;
    if (pdisp->mpInst != nullptr) {
        pdisp->mpInst->setVisible(true);
        pdisp->mpInst->setPositionY(mRankingListBaseY + mRankingListOfsY * Index);
    }
    const nQuest::CycleContentsRankingList& list = sQuestManagerExt::getInstance()->getCycleContentsRankingList();
    MtString str;
    u32 rank = list[Index]->getRank();
    u32 point = list[Index]->getPoint();
    MT_CTSTR firstName = list[Index]->getFirstName();
    MT_CTSTR lastName = list[Index]->getLastName();
    MT_CTSTR clanName = list[Index]->getClanName();
    if (pdisp->mpRank != nullptr) {
        setMsgAnalyzerWork(0, rank);
        setObjectMessage(pdisp->mpRank, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 0x22), 0, false);
    }
    if (pdisp->mpName != nullptr) {
        cGUIUtility::makeCharName(str, nGUIExt::NAME_TYPE_FULL_FULL, firstName, lastName, nullptr);
        setObjectMessage(pdisp->mpName, str, 0, false);
    }
    if (pdisp->mpClan != nullptr) {
        setObjectMessage(pdisp->mpClan, clanName, 0, false);
    }
    if (pdisp->mpPoint != nullptr) {
        str.format("%d%s", point, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 0x1c));
        setObjectMessage(pdisp->mpPoint, str, 0, false);
    }
    if (pdisp->mpPlate != nullptr) {
        pdisp->mpPlate->setVisible((Index & 1) != 0);
    }
    if (pdisp->mpIcon != nullptr) {
        s32 seq = 3 - rank;
        if (seq >= 0) {
            pdisp->mpIcon->setCurrentFrame((f32)seq, true);
            pdisp->mpIcon->setVisible(true);
        } else {
            pdisp->mpIcon->setVisible(false);
        }
    }
    if (pdisp->mpArrow != nullptr) {
        pdisp->mpArrow->setVisible(false);
    }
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

void uGUINewspaper::clearRewardFocus() {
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

void uGUINewspaper::showRewardTab() {
    if (mpEventTotalPoint != nullptr) {
        const nQuest::cCycleContentsInfo* pinfo = sQuestManagerExt::getInstance()->getHoldingCycleContentsInfo(mNowEventNo);
        if (pinfo != nullptr) {
            MtString str;
            if (pinfo->isPlayContents()) {
                str.format("%d%s", pinfo->getPoint(), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28));
            } else {
                str.format("- %s", static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28));
            }
            setObjectMessage(mpEventTotalPoint, str, 0, false);
        }
    }
    mHasBorderReward = sQuestManagerExt::getInstance()->getCycleContentsBorderRewardList().length() != 0;
    mHasRankingReward = sQuestManagerExt::getInstance()->getCycleContentsRankingRewardList().length() != 0;
    if (mHasBorderReward) {
        mRewardType = 0;
    } else if (mHasRankingReward && mIsCreateRanking) {
        mRewardType = 1;
    } else {
        mRewardType = 3;
    }
    setRewardList();
}

__attribute__((weak)) void uGUINewspaper::setRewardList() {
    DDON_STUB("uGUINewspaper::setRewardList")
    /* stub */
}

__attribute__((weak)) void uGUINewspaper::setRewardDetailList() {
    DDON_STUB("uGUINewspaper::setRewardDetailList")
    /* stub */
}

void uGUINewspaper::initRewardActiveControl() {
    mControls.setCategoryFocus(2u, true);
    mControls.setCategoryFocus(5u, true);
    mControls.enablePadControl(5u);
    if (isEnableRewardCmdButton()) {
        mControls.setCurrentPos(5u, 0);
        mRewardMode = 5;
        mControls.enablePadControl(5u);
        clearRewardFocus();
    } else {
        mControls.setCurrentPos(5u, 1);
        setRewardTabMode(6);
    }
    updateRewardTabCursor();
}

void uGUINewspaper::setRewardTabMode(s32 mode) {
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

void uGUINewspaper::updateRewardTabCursor() {
    u32 currentPos = mControls.getCurrentPos(MGR_ID_REWARD_LIST);
    if (currentPos == 0) {
        if (mRewardSummaryScrollbar.getInfoNum() != 0) {
            mRewardSummaryScrollbar.setListPos(0, false);
            mRewardSummaryScrollbar.clearCursorFocus();
        }
        clearRewardDetailDisp();
    } else if (mRewardSummaryScrollbar.getInfoNum() != 0) {
        mRewardSummaryScrollbar.setListPos(false);
        setRewardDetailList();
    }
    updateRewardTabList();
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

void uGUINewspaper::updateRewardListDetailDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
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
    if (mAreaScrollbar.getCtrl() == nullptr) {
        return;
    }
    if (mAreaScrollbar.getCtrl()->mCurrentPos > -1) {
        if (mNowAreaID > -1) {
            if (static_cast<unsigned int>(mAreaScrollbar.getCtrl()->mCurrentPos) < mAreaScrollbar.mInfoArray.mLength) {
                cScrollAreaItemList* pInfo = static_cast<cScrollAreaItemList*>(mAreaScrollbar.mInfoArray.getBuffer()[mAreaScrollbar.getCtrl()->mCurrentPos]);
                if (pInfo != nullptr) {
                    if (pInfo->mListType != 2) {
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
                                cQuestSvReqGetSetQuestInfoList* pGetSetQuestInfoList = static_cast<cQuestSvReqGetSetQuestInfoList*>(t1);
                                t1->setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&::uGUINewspaper::areaChangeCallBack));
                                pGetSetQuestInfoList->mAreaNo = static_cast<u32>(mNowAreaID);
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

void uGUINewspaper::updateQuestPage() {
    if (mNowAreaID <= 0) {
        mSelectAreaQuestNum = sQuestManagerExt::getInstance()->getRecommededQuestInfoListRef().length();
    } else {
        mSelectAreaQuestNum = sQuestManagerExt::getInstance()->getSetQuestInfoListRef().length();
    }
    mSelectAreaQuestNo = 0;
    if (mSelectAreaQuestNum == 0) {
        setVisibleNoQuestMessage(true);
        if (mpAreaQuestListNull != nullptr) {
            mpAreaQuestListNull->setVisible(false);
        }
    } else {
        setVisibleNoQuestMessage(false);
        if (mpAreaQuestListNull != nullptr) {
            mpAreaQuestListNull->setVisible(true);
        }
    }
    setAreaQuestList();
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

void uGUINewspaper::updateQuestInfo(u32 EndNum, u32 BonusNum, u32 PartyNum) {
    MtString str;
    if (mAreaInfo[0].mpNum != nullptr) {
        str.format("%d", EndNum);
        setObjectMessage(mAreaInfo[0].mpNum, str, 0, false);
    }
    if (cGUIObjMessage* t0 = mAreaInfo[0].mpText) {
        setObjectMessage(t0, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 42), 0, false);
    }
    if (mAreaInfo[1].mpNum != nullptr) {
        str.format("%d", PartyNum);
        setObjectMessage(mAreaInfo[1].mpNum, str, 0, false);
    }
    if (cGUIObjMessage* t0 = mAreaInfo[1].mpText) {
        setObjectMessage(t0, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 2), 0, false);
    }
    if (mAreaInfo[2].mpNum != nullptr) {
        str.format("%d", BonusNum);
        setObjectMessage(mAreaInfo[2].mpNum, str, 0, false);
    }
    if (cGUIObjMessage* t0 = mAreaInfo[2].mpText) {
        setObjectMessage(t0, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 1), 0, false);
    }
}

const CDataAreaWarpPoint* uGUINewspaper::getWarpInfo() {
    nUserSession::CPacket_S2C_GET_AREA_WARP_POINT_LIST_RES* plist = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetAreaWarpPointListPacket();
    if (plist == nullptr) {
        return nullptr;
    }
    u32 areano = mNowAreaID;
    if (areano == 0) {
        u32 num = sQuestManagerExt::getInstance()->getRecommededQuestInfoListRef().length();
        if (num <= static_cast<u32>(mSelectAreaQuestNo)) {
            return nullptr;
        }
        areano = sQuestManagerExt::getInstance()->getRecommededQuestInfoListRef()[mSelectAreaQuestNo]->getAreaId();
    }
    MtTypedArray<CDataAreaWarpPoint>& list = plist->m_AreaWarpPointList;
    for (u32 idx = 0; idx < list.length(); idx++) {
        if (list[idx]->m_unAreaID == areano) {
            return list[idx];
        }
    }
    return nullptr;
}

void uGUINewspaper::updateQuestPageNo() {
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

void uGUINewspaper::resetQuestInfoPopup() {
    mQuestInfoList.mIsShow = false;
    for (u32 idx = 0; idx < INFO_LIST_MAX; idx++) {
        setObjectMessage(mQuestInfoList.mMonsterList[idx].mpObjLv, "", 0u, false);
        setObjectMessage(mQuestInfoList.mMonsterList[idx].mpObjLvVal, "", 0u, false);
        setObjectMessage(mQuestInfoList.mMonsterList[idx].mpObjName, "", 0u, false);
        setObjectMessage(mQuestInfoList.mItemList[idx].mpObjName, "", 0u, false);
    }
}

bool uGUINewspaper::isExistQuestInfoPopup() {
    bool isExist = true;
    const nQuest::cGUINewspaperSetQuestInfo* pInfo = nullptr;
    if (mNowAreaID == 0) {
        if (sQuestManagerExt::getInstance()->getRecommededQuestInfoListRef().length() <= mSelectAreaQuestNo) {
            return false;
        }
        pInfo = sQuestManagerExt::getInstance()->getRecommededQuestInfoListRef()[mSelectAreaQuestNo];
    } else {
        if (sQuestManagerExt::getInstance()->getSetQuestInfoListRef().length() <= mSelectAreaQuestNo) {
            return false;
        }
        pInfo = sQuestManagerExt::getInstance()->getSetQuestInfoListRef()[mSelectAreaQuestNo];
    }
    if (pInfo == nullptr) {
        return false;
    }
    if (!pInfo->isDiscover()) {
        return false;
    }
    const u32 enemyLength = pInfo->getTargetEnemyListNum();
    const u32 itemLength = pInfo->getDeliveryItemListNum();
    if (enemyLength == 0 && itemLength == 0) {
        isExist = false;
    }
    return isExist;
}

void uGUINewspaper::updateQuestInfoPopup() {
    if (isVisibleDetail()) {
        hideQuestInfoPopup();
    } else if (!isVisibleQuestInfoPopup()) {
        showQuestInfoPopup();
    } else if (!isExistQuestInfoPopup()) {
        hideQuestInfoPopup();
    }
}

void uGUINewspaper::unFocusButton() {
    cGUIObjTexture* v6_4;
    float v6_8;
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
                        if (mQuestList.mButtonJump.pLocal == nullptr) {
                            goto region_b8a888;
                        } else {
                            v6_4 = mQuestList.mButtonJump.pLocal;
                            v6_8 = 0.0f;
                            goto region_b8a87e;
                        }
                    } else {
                        mNoWarpType = 2;
                        goto region_b8a82e;
                    }
                }
            } else {
                mNoWarpType = static_cast<sGUIExt*>(sGUI::getInstance())->isBattle();
                goto region_b8a82e;
            }
        }
    }
    mNoWarpType = 0;
    region_b8a82e:;
    if (mQuestList.mButtonJump.pBase0 != nullptr) {
        mQuestList.mButtonJump.pBase0->setCurrentFrame(2.0f, true);
    }
    if (mQuestList.mButtonJump.pBase1 != nullptr) {
        mQuestList.mButtonJump.pBase1->setCurrentFrame(2.0f, true);
    }
    if (mQuestList.mButtonJump.pLocal == nullptr) {
        goto region_b8a888;
    } else {
        v6_4 = mQuestList.mButtonJump.pLocal;
        v6_8 = 2.0f;
    }
    region_b8a87e:;
    v6_4->setCurrentFrame(v6_8, true);
    region_b8a888:;
    cGUIObjTexture* v12_4;
    float v12_10;
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isEnableQuickParty()) {
        if (mQuestList.mButtonQuickMatch.pBase0 != nullptr) {
            mQuestList.mButtonQuickMatch.pBase0->setCurrentFrame(0.0f, true);
        }
        if (mQuestList.mButtonQuickMatch.pBase1 != nullptr) {
            mQuestList.mButtonQuickMatch.pBase1->setCurrentFrame(0.0f, true);
        }
        if (mQuestList.mButtonQuickMatch.pLocal == nullptr) {
            return;
        } else {
            v12_4 = mQuestList.mButtonQuickMatch.pLocal;
            v12_10 = 0.0f;
        }
    } else {
        if (mQuestList.mButtonQuickMatch.pBase0 != nullptr) {
            mQuestList.mButtonQuickMatch.pBase0->setCurrentFrame(3.0f, true);
        }
        if (mQuestList.mButtonQuickMatch.pBase1 != nullptr) {
            mQuestList.mButtonQuickMatch.pBase1->setCurrentFrame(3.0f, true);
        }
        if (mQuestList.mButtonQuickMatch.pLocal == nullptr) {
            return;
        } else {
            v12_4 = mQuestList.mButtonQuickMatch.pLocal;
            v12_10 = 3.0f;
        }
    }
    v12_4->setCurrentFrame(v12_10, true);
}

void uGUINewspaper::updateJumpButton() {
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

void uGUINewspaper::updateQuickMatchButton() {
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

bool uGUINewspaper::moveWarpDialog() {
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

void uGUINewspaper::startQuickMatch() {
    if (mSelectAreaQuestNo >= 0) {
        sMenu::getInstance()->getMenuQuickMatch()->initQuickMatch(nNet::QUICK_MATCH_TYPE_NEWSPAPER, getQuestSId(mSelectAreaQuestNo, mNowAreaID), 0u, getQuestName(mSelectAreaQuestNo, mNowAreaID), this);
        mIsMoveQuickPartyMenu = true;
        setWindowActive(false);
        setNextFuncWithClearRoutine(&uGUINewspaper::updateEntryQuickParty);
    }
}

void uGUINewspaper::setCycleContentsPeriodPlate(nQuest::CYCLE_CONTENTS_PERIOD period, bool isPlayContents) {
    switch (static_cast<unsigned int>(period - 1)) {
        case 0:
        {
            if (mpEventPopJoin == nullptr) {
                cGUIObjMessage* t0 = mpEventPopJoinText;
                if (t0 == nullptr) {
                    if (mpEventJoin == nullptr) {
                        cGUIObjMessage* t1 = mpEventJoinText;
                        if (t1 != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 64u), 0u, false);
                        }
                    } else {
                        mpEventJoin->setCurrentFrame(2.0f, true);
                        cGUIObjMessage* t1 = mpEventJoinText;
                        if (t1 != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 64u), 0u, false);
                        }
                    }
                } else {
                    setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 64u), 0u, false);
                    if (mpEventJoin == nullptr) {
                        cGUIObjMessage* t1 = mpEventJoinText;
                        if (t1 != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 64u), 0u, false);
                        }
                    } else {
                        mpEventJoin->setCurrentFrame(2.0f, true);
                        cGUIObjMessage* t1 = mpEventJoinText;
                        if (t1 != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 64u), 0u, false);
                        }
                    }
                }
            } else {
                mpEventPopJoin->setCurrentFrame(2.0f, true);
                cGUIObjMessage* t0 = mpEventPopJoinText;
                if (t0 == nullptr) {
                    if (mpEventJoin == nullptr) {
                        cGUIObjMessage* t1 = mpEventJoinText;
                        if (t1 != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 64u), 0u, false);
                        }
                    } else {
                        mpEventJoin->setCurrentFrame(2.0f, true);
                        cGUIObjMessage* t1 = mpEventJoinText;
                        if (t1 != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 64u), 0u, false);
                        }
                    }
                } else {
                    setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 64u), 0u, false);
                    if (mpEventJoin == nullptr) {
                        cGUIObjMessage* t1 = mpEventJoinText;
                        if (t1 != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 64u), 0u, false);
                        }
                    } else {
                        mpEventJoin->setCurrentFrame(2.0f, true);
                        cGUIObjMessage* t1 = mpEventJoinText;
                        if (t1 != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 64u), 0u, false);
                        }
                    }
                }
            }
            break;
        }
        case 1:
        {
            if (isPlayContents) {
                if (mpEventPopJoin == nullptr) {
                    cGUIObjMessage* t2 = mpEventPopJoinText;
                    if (t2 == nullptr) {
                        if (mpEventJoin == nullptr) {
                            cGUIObjMessage* t3 = mpEventJoinText;
                            if (t3 != nullptr) {
                                setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 23u), 0u, false);
                            }
                        } else {
                            mpEventJoin->setCurrentFrame(0.0f, true);
                            cGUIObjMessage* t3 = mpEventJoinText;
                            if (t3 != nullptr) {
                                setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 23u), 0u, false);
                            }
                        }
                    } else {
                        setObjectMessage(static_cast<cGUIObject*>(t2), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 23u), 0u, false);
                        if (mpEventJoin == nullptr) {
                            cGUIObjMessage* t3 = mpEventJoinText;
                            if (t3 != nullptr) {
                                setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 23u), 0u, false);
                            }
                        } else {
                            mpEventJoin->setCurrentFrame(0.0f, true);
                            cGUIObjMessage* t3 = mpEventJoinText;
                            if (t3 != nullptr) {
                                setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 23u), 0u, false);
                            }
                        }
                    }
                } else {
                    mpEventPopJoin->setCurrentFrame(0.0f, true);
                    cGUIObjMessage* t2 = mpEventPopJoinText;
                    if (t2 == nullptr) {
                        if (mpEventJoin == nullptr) {
                            cGUIObjMessage* t3 = mpEventJoinText;
                            if (t3 != nullptr) {
                                setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 23u), 0u, false);
                            }
                        } else {
                            mpEventJoin->setCurrentFrame(0.0f, true);
                            cGUIObjMessage* t3 = mpEventJoinText;
                            if (t3 != nullptr) {
                                setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 23u), 0u, false);
                            }
                        }
                    } else {
                        setObjectMessage(static_cast<cGUIObject*>(t2), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 23u), 0u, false);
                        if (mpEventJoin == nullptr) {
                            cGUIObjMessage* t3 = mpEventJoinText;
                            if (t3 != nullptr) {
                                setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 23u), 0u, false);
                            }
                        } else {
                            mpEventJoin->setCurrentFrame(0.0f, true);
                            cGUIObjMessage* t3 = mpEventJoinText;
                            if (t3 != nullptr) {
                                setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 23u), 0u, false);
                            }
                        }
                    }
                }
            } else {
                if (mpEventPopJoin == nullptr) {
                    cGUIObjMessage* t8 = mpEventPopJoinText;
                    if (t8 == nullptr) {
                        if (mpEventJoin == nullptr) {
                            cGUIObjMessage* t9 = mpEventJoinText;
                            if (t9 != nullptr) {
                                setObjectMessage(static_cast<cGUIObject*>(t9), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 24u), 0u, false);
                            }
                        } else {
                            mpEventJoin->setCurrentFrame(1.0f, true);
                            cGUIObjMessage* t9 = mpEventJoinText;
                            if (t9 != nullptr) {
                                setObjectMessage(static_cast<cGUIObject*>(t9), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 24u), 0u, false);
                            }
                        }
                    } else {
                        setObjectMessage(static_cast<cGUIObject*>(t8), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 24u), 0u, false);
                        if (mpEventJoin == nullptr) {
                            cGUIObjMessage* t9 = mpEventJoinText;
                            if (t9 != nullptr) {
                                setObjectMessage(static_cast<cGUIObject*>(t9), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 24u), 0u, false);
                            }
                        } else {
                            mpEventJoin->setCurrentFrame(1.0f, true);
                            cGUIObjMessage* t9 = mpEventJoinText;
                            if (t9 != nullptr) {
                                setObjectMessage(static_cast<cGUIObject*>(t9), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 24u), 0u, false);
                            }
                        }
                    }
                } else {
                    mpEventPopJoin->setCurrentFrame(1.0f, true);
                    cGUIObjMessage* t8 = mpEventPopJoinText;
                    if (t8 == nullptr) {
                        if (mpEventJoin == nullptr) {
                            cGUIObjMessage* t9 = mpEventJoinText;
                            if (t9 != nullptr) {
                                setObjectMessage(static_cast<cGUIObject*>(t9), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 24u), 0u, false);
                            }
                        } else {
                            mpEventJoin->setCurrentFrame(1.0f, true);
                            cGUIObjMessage* t9 = mpEventJoinText;
                            if (t9 != nullptr) {
                                setObjectMessage(static_cast<cGUIObject*>(t9), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 24u), 0u, false);
                            }
                        }
                    } else {
                        setObjectMessage(static_cast<cGUIObject*>(t8), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 24u), 0u, false);
                        if (mpEventJoin == nullptr) {
                            cGUIObjMessage* t9 = mpEventJoinText;
                            if (t9 != nullptr) {
                                setObjectMessage(static_cast<cGUIObject*>(t9), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 24u), 0u, false);
                            }
                        } else {
                            mpEventJoin->setCurrentFrame(1.0f, true);
                            cGUIObjMessage* t9 = mpEventJoinText;
                            if (t9 != nullptr) {
                                setObjectMessage(static_cast<cGUIObject*>(t9), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 24u), 0u, false);
                            }
                        }
                    }
                }
            }
            break;
        }
        case 2:
        {
            if (mpEventPopJoin == nullptr) {
                cGUIObjMessage* t4 = mpEventPopJoinText;
                if (t4 == nullptr) {
                    if (mpEventJoin == nullptr) {
                        cGUIObjMessage* t5 = mpEventJoinText;
                        if (t5 != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(t5), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 65u), 0u, false);
                        }
                    } else {
                        mpEventJoin->setCurrentFrame(3.0f, true);
                        cGUIObjMessage* t5 = mpEventJoinText;
                        if (t5 != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(t5), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 65u), 0u, false);
                        }
                    }
                } else {
                    setObjectMessage(static_cast<cGUIObject*>(t4), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 65u), 0u, false);
                    if (mpEventJoin == nullptr) {
                        cGUIObjMessage* t5 = mpEventJoinText;
                        if (t5 != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(t5), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 65u), 0u, false);
                        }
                    } else {
                        mpEventJoin->setCurrentFrame(3.0f, true);
                        cGUIObjMessage* t5 = mpEventJoinText;
                        if (t5 != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(t5), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 65u), 0u, false);
                        }
                    }
                }
            } else {
                mpEventPopJoin->setCurrentFrame(3.0f, true);
                cGUIObjMessage* t4 = mpEventPopJoinText;
                if (t4 == nullptr) {
                    if (mpEventJoin == nullptr) {
                        cGUIObjMessage* t5 = mpEventJoinText;
                        if (t5 != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(t5), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 65u), 0u, false);
                        }
                    } else {
                        mpEventJoin->setCurrentFrame(3.0f, true);
                        cGUIObjMessage* t5 = mpEventJoinText;
                        if (t5 != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(t5), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 65u), 0u, false);
                        }
                    }
                } else {
                    setObjectMessage(static_cast<cGUIObject*>(t4), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 65u), 0u, false);
                    if (mpEventJoin == nullptr) {
                        cGUIObjMessage* t5 = mpEventJoinText;
                        if (t5 != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(t5), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 65u), 0u, false);
                        }
                    } else {
                        mpEventJoin->setCurrentFrame(3.0f, true);
                        cGUIObjMessage* t5 = mpEventJoinText;
                        if (t5 != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(t5), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 65u), 0u, false);
                        }
                    }
                }
            }
            break;
        }
        case 3:
        {
            if (mpEventPopJoin == nullptr) {
                cGUIObjMessage* t6 = mpEventPopJoinText;
                if (t6 == nullptr) {
                    if (mpEventJoin == nullptr) {
                        cGUIObjMessage* t7 = mpEventJoinText;
                        if (t7 != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(t7), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 66u), 0u, false);
                        }
                    } else {
                        mpEventJoin->setCurrentFrame(4.0f, true);
                        cGUIObjMessage* t7 = mpEventJoinText;
                        if (t7 != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(t7), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 66u), 0u, false);
                        }
                    }
                } else {
                    setObjectMessage(static_cast<cGUIObject*>(t6), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 66u), 0u, false);
                    if (mpEventJoin == nullptr) {
                        cGUIObjMessage* t7 = mpEventJoinText;
                        if (t7 != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(t7), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 66u), 0u, false);
                        }
                    } else {
                        mpEventJoin->setCurrentFrame(4.0f, true);
                        cGUIObjMessage* t7 = mpEventJoinText;
                        if (t7 != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(t7), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 66u), 0u, false);
                        }
                    }
                }
            } else {
                mpEventPopJoin->setCurrentFrame(4.0f, true);
                cGUIObjMessage* t6 = mpEventPopJoinText;
                if (t6 == nullptr) {
                    if (mpEventJoin == nullptr) {
                        cGUIObjMessage* t7 = mpEventJoinText;
                        if (t7 != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(t7), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 66u), 0u, false);
                        }
                    } else {
                        mpEventJoin->setCurrentFrame(4.0f, true);
                        cGUIObjMessage* t7 = mpEventJoinText;
                        if (t7 != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(t7), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 66u), 0u, false);
                        }
                    }
                } else {
                    setObjectMessage(static_cast<cGUIObject*>(t6), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 66u), 0u, false);
                    if (mpEventJoin == nullptr) {
                        cGUIObjMessage* t7 = mpEventJoinText;
                        if (t7 != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(t7), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 66u), 0u, false);
                        }
                    } else {
                        mpEventJoin->setCurrentFrame(4.0f, true);
                        cGUIObjMessage* t7 = mpEventJoinText;
                        if (t7 != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(t7), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 66u), 0u, false);
                        }
                    }
                }
            }
            break;
        }
        default:
        {
            if (mpEventPopJoin == nullptr) {
                if (mpEventPopJoinText == nullptr) {
                    if (mpEventJoin == nullptr) {
                        if (mpEventJoinText != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(mpEventJoinText), "", 0u, false);
                        }
                    } else {
                        mpEventJoin->setCurrentFrame(4.0f, true);
                        if (mpEventJoinText != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(mpEventJoinText), "", 0u, false);
                        }
                    }
                } else {
                    setObjectMessage(static_cast<cGUIObject*>(mpEventPopJoinText), "", 0u, false);
                    if (mpEventJoin == nullptr) {
                        if (mpEventJoinText != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(mpEventJoinText), "", 0u, false);
                        }
                    } else {
                        mpEventJoin->setCurrentFrame(4.0f, true);
                        if (mpEventJoinText != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(mpEventJoinText), "", 0u, false);
                        }
                    }
                }
            } else {
                mpEventPopJoin->setCurrentFrame(4.0f, true);
                if (mpEventPopJoinText == nullptr) {
                    if (mpEventJoin == nullptr) {
                        if (mpEventJoinText != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(mpEventJoinText), "", 0u, false);
                        }
                    } else {
                        mpEventJoin->setCurrentFrame(4.0f, true);
                        if (mpEventJoinText != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(mpEventJoinText), "", 0u, false);
                        }
                    }
                } else {
                    setObjectMessage(static_cast<cGUIObject*>(mpEventPopJoinText), "", 0u, false);
                    if (mpEventJoin == nullptr) {
                        if (mpEventJoinText != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(mpEventJoinText), "", 0u, false);
                        }
                    } else {
                        mpEventJoin->setCurrentFrame(4.0f, true);
                        if (mpEventJoinText != nullptr) {
                            setObjectMessage(static_cast<cGUIObject*>(mpEventJoinText), "", 0u, false);
                        }
                    }
                }
            }
            break;
        }
    }
}

MtObject* uGUINewspaper::MyDTI::newInstance() const {
    return new (16u) uGUINewspaper;
}

const MtDTI& uGUINewspaper::cCycleContentsNewsInfo::getDTI() const {
    return uGUINewspaper::cCycleContentsNewsInfo::DTI;
}

MtObject* uGUINewspaper::cCycleContentsNewsInfo::MyDTI::newInstance() const {
    return new (16u) uGUINewspaper::cCycleContentsNewsInfo;
}

const MtDTI& uGUINewspaper::cScrollAreaDispList::getDTI() const {
    return uGUINewspaper::cScrollAreaDispList::DTI;
}

MtObject* uGUINewspaper::cScrollAreaDispList::MyDTI::newInstance() const {
    return new (16u) uGUINewspaper::cScrollAreaDispList;
}

const MtDTI& uGUINewspaper::cScrollQuestDispList::getDTI() const {
    return uGUINewspaper::cScrollQuestDispList::DTI;
}

MtObject* uGUINewspaper::cScrollQuestDispList::MyDTI::newInstance() const {
    return new (16u) uGUINewspaper::cScrollQuestDispList;
}

const MtDTI& uGUINewspaper::cScrollRankingDispList::getDTI() const {
    return uGUINewspaper::cScrollRankingDispList::DTI;
}

MtObject* uGUINewspaper::cScrollRankingDispList::MyDTI::newInstance() const {
    return new (16u) uGUINewspaper::cScrollRankingDispList;
}

const MtDTI& uGUINewspaper::cScrollRewardSummaryItemList::getDTI() const {
    return uGUINewspaper::cScrollRewardSummaryItemList::DTI;
}

MtObject* uGUINewspaper::cScrollRewardSummaryItemList::MyDTI::newInstance() const {
    return new (16u) uGUINewspaper::cScrollRewardSummaryItemList;
}

const MtDTI& uGUINewspaper::cScrollRewardDetailItemList::getDTI() const {
    return uGUINewspaper::cScrollRewardDetailItemList::DTI;
}

MtObject* uGUINewspaper::cScrollRewardDetailItemList::MyDTI::newInstance() const {
    return new (16u) uGUINewspaper::cScrollRewardDetailItemList;
}

const MtDTI& uGUINewspaper::cScrollAreaItemList::getDTI() const {
    return uGUINewspaper::cScrollAreaItemList::DTI;
}

MtObject* uGUINewspaper::cScrollAreaItemList::MyDTI::newInstance() const {
    return new (16u) uGUINewspaper::cScrollAreaItemList;
}

const MtDTI& uGUINewspaper::cScrollQuestItemList::getDTI() const {
    return uGUINewspaper::cScrollQuestItemList::DTI;
}

MtObject* uGUINewspaper::cScrollQuestItemList::MyDTI::newInstance() const {
    return new (16u) uGUINewspaper::cScrollQuestItemList;
}

const MtDTI& uGUINewspaper::cScrollRankingItemList::getDTI() const {
    return uGUINewspaper::cScrollRankingItemList::DTI;
}

MtObject* uGUINewspaper::cScrollRankingItemList::MyDTI::newInstance() const {
    return new (16u) uGUINewspaper::cScrollRankingItemList;
}

const MtDTI& uGUINewspaper::cScrollRewardDetailInfoList::getDTI() const {
    return uGUINewspaper::cScrollRewardDetailInfoList::DTI;
}

MtObject* uGUINewspaper::cScrollRewardDetailInfoList::MyDTI::newInstance() const {
    return new (16u) uGUINewspaper::cScrollRewardDetailInfoList;
}

const MtDTI& uGUINewspaper::cScrollRewardSummaryInfoList::getDTI() const {
    return uGUINewspaper::cScrollRewardSummaryInfoList::DTI;
}

MtObject* uGUINewspaper::cScrollRewardSummaryInfoList::MyDTI::newInstance() const {
    return new (16u) uGUINewspaper::cScrollRewardSummaryInfoList;
}

inline uGUINewspaper::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINewspaper::MyDTI uGUINewspaper::DTI("uGUINewspaper", &::uGUIBase::DTI, 25808ul, 0u, 0u);

inline uGUINewspaper::cScrollAreaItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINewspaper::cScrollAreaItemList::MyDTI uGUINewspaper::cScrollAreaItemList::DTI("uGUINewspaper::cScrollAreaItemList", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

inline uGUINewspaper::cScrollAreaDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINewspaper::cScrollAreaDispList::MyDTI uGUINewspaper::cScrollAreaDispList::DTI("uGUINewspaper::cScrollAreaDispList", &::uGUIBase::cScrollListItemBase::DTI, 128ul, 0u, 0u);

inline uGUINewspaper::cScrollQuestItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINewspaper::cScrollQuestItemList::MyDTI uGUINewspaper::cScrollQuestItemList::DTI("uGUINewspaper::cScrollQuestItemList", &::uGUIBase::cScrollListInfoBase::DTI, 64ul, 0u, 0u);

inline uGUINewspaper::cScrollQuestDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINewspaper::cScrollQuestDispList::MyDTI uGUINewspaper::cScrollQuestDispList::DTI("uGUINewspaper::cScrollQuestDispList", &::uGUIBase::cScrollListItemBase::DTI, 160ul, 0u, 0u);

inline uGUINewspaper::cScrollRankingItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINewspaper::cScrollRankingItemList::MyDTI uGUINewspaper::cScrollRankingItemList::DTI("uGUINewspaper::cScrollRankingItemList", &::uGUIBase::cScrollListInfoBase::DTI, 40ul, 0u, 0u);

inline uGUINewspaper::cScrollRankingDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINewspaper::cScrollRankingDispList::MyDTI uGUINewspaper::cScrollRankingDispList::DTI("uGUINewspaper::cScrollRankingDispList", &::uGUIBase::cScrollListItemBase::DTI, 160ul, 0u, 0u);

inline uGUINewspaper::cScrollRewardDetailItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINewspaper::cScrollRewardDetailItemList::MyDTI uGUINewspaper::cScrollRewardDetailItemList::DTI("uGUINewspaper::cScrollRewardDetailItemList", &::uGUIBase::cScrollListItemBase::DTI, 112ul, 0u, 0u);

inline uGUINewspaper::cScrollRewardDetailInfoList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINewspaper::cScrollRewardDetailInfoList::MyDTI uGUINewspaper::cScrollRewardDetailInfoList::DTI("uGUINewspaper::cScrollRewardDetailInfoList", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

inline uGUINewspaper::cScrollRewardSummaryItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINewspaper::cScrollRewardSummaryItemList::MyDTI uGUINewspaper::cScrollRewardSummaryItemList::DTI("uGUINewspaper::cScrollRewardSummaryItemList", &::uGUIBase::cScrollListItemBase::DTI, 128ul, 0u, 0u);

inline uGUINewspaper::cScrollRewardSummaryInfoList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINewspaper::cScrollRewardSummaryInfoList::MyDTI uGUINewspaper::cScrollRewardSummaryInfoList::DTI("uGUINewspaper::cScrollRewardSummaryInfoList", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

inline uGUINewspaper::cCycleContentsNewsInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINewspaper::cCycleContentsNewsInfo::MyDTI uGUINewspaper::cCycleContentsNewsInfo::DTI("uGUINewspaper::cCycleContentsNewsInfo", &::MtObject::DTI, 32ul, 0u, 0u);

template MtTypedArray<uGUINewspaper::cCycleContentsNewsInfo>::~MtTypedArray();

