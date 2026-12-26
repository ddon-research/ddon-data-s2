// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIRankingBoard.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/Common.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
#include "Protocol/PacketData/Ranking.h"
#include "Protocol/UserSession/S2C.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace {
static const f32 rank_icon_frame[4] = {
    0x0p+0f,
    0x1p+0f,
    0x1p+1f,
    0x1.8p+1f,
};
}

namespace {
u32 num = 9008;
}

namespace {
static bool my_rank_debug;
}

const MtDTI& uGUIRankingBoard::getDTI() const {
    return uGUIRankingBoard::DTI;
}

uGUIRankingBoard::~uGUIRankingBoard() {
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIRankingBoard::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "my_rank_debug", &my_rank_debug, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "num", &num, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ランキング更新", static_cast<MT_MFUNC>(&::uGUIRankingBoard::createRank), 10u);
}

bool uGUIRankingBoard::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_RANKINGBOARD_GUI"), 129u, 1439278855l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_GMD", 0u);
}

__attribute__((weak)) void uGUIRankingBoard::setup() {
    DDON_STUB("uGUIRankingBoard::setup")
    /* stub */
}

void uGUIRankingBoard::kill() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearRankingBoardListPacket();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearRankingDataRankPacket();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearRankingDataCharacterIdPacket();
    this->uGUIBase::kill();
}

void uGUIRankingBoard::updatePtr() {
}

__attribute__((weak)) void uGUIRankingBoard::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIRankingBoard::setupListItem")
    /* stub */
}

void uGUIRankingBoard::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    pItem->mpInstNull->setVisible(false);
    pItem->mpInstNull->setExecute(false);
}

__attribute__((weak)) void uGUIRankingBoard::setupRankingItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIRankingBoard::setupRankingItem")
    /* stub */
}

void uGUIRankingBoard::hideRankingItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cRankingItem* pItem = static_cast<cRankingItem*>(pItemBase);
    pItem->mpInstNull->setVisible(false);
    pItem->mpInstNull->setExecute(false);
}

void uGUIRankingBoard::setFlowId(u32 flow_id) {
    mFlowId = flow_id;
    setCtrlFocus(mpDecideCtrl, false);
    setCtrlFocus(mpCancelCtrl, false);
    setCtrlFocus(mpTypeCtrl, false);
    setCtrlFocus(mpPageCtrl, false);
    setCtrlFocus(mpTabCtrl, false);
    mList.mListCtrl.setFocus(false);
    mRank.mListCtrl.setEnableKey(false);
    switch (mFlowId) {
    case FLOW_INIT:
        createList();
        mFlowId = FLOW_LIST;
    case FLOW_LIST:
        setupList();
        adjustListCursor();
        setupRankBase();
        break;
    case FLOW_GET_RANK:
        setCtrlFocus(mpCancelCtrl, true);
        break;
    case FLOW_RANK:
        setupRank();
        adjustRankCursor();
        break;
    case FLOW_STATUS:
        setupStatus();
        break;
    case FLOW_END:
        setDraw(false);
        setNextFunc(&uGUIRankingBoard::updateExit);
        break;
    }
}

void uGUIRankingBoard::moveInput() {
    if (mIsUpdateNextFrame) {
        setupPointerDefaultPos();
        adjustListCursor();
        mIsUpdateNextFrame = false;
    }
    if (mFlowId == FLOW_STATUS) {
        return;
    }
    mList.mClose.execute();
    mRank.mClose.execute();
    mRank.mListCtrl.executeCtrl();
    mList.mListCtrl.executeCtrl();
    if (mpTypeCtrl != nullptr) {
        mpTypeCtrl->execute();
    }
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->execute();
    }
    if (mFlowId == FLOW_RANK) {
        if (mReqType != TYPE_MYRANK) {
            mRank.mPage.execute();
            if (mpPageCtrl != nullptr) {
                mpPageCtrl->execute();
            }
        }
    }
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->execute();
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->execute();
    }
}

void uGUIRankingBoard::moveEvent() {
    if (mFlowId == FLOW_LIST || mFlowId == FLOW_RANK) {
        if (mList.mListCtrl.moveEvent()) {
            if (mFlowId == FLOW_RANK) {
                cancelRank();
            }
            eventAdjustCursor();
            if (mList.mListCtrl.getInputEvent() == INPUTEVENT_SCROLLLIST_MOUSE_DECIDE) {
                if (mFlowId == FLOW_LIST) {
                    decideList();
                }
            }
        } else if (mRank.mListCtrl.moveEvent()) {
            if (mFlowId == FLOW_LIST) {
                setFlowId(FLOW_RANK);
            }
            eventAdjustCursor();
            if (mRank.mListCtrl.getInputEvent() == INPUTEVENT_SCROLLLIST_MOUSE_DECIDE) {
                eventDecide();
            }
        }
    }
    switch (getInputEvent()) {
    case INPUTEVENT_DECIDE:
        eventDecide();
        break;
    case INPUTEVENT_CANCEL:
        eventCancel();
        break;
    case INPUTEVENT_CANCEL_FORCE:
        setFlowId(FLOW_END);
        break;
    case INPUTEVENT_CHANGE_TYPE:
        eventChangeType();
        break;
    case INPUTEVENT_NUMPAGER_CLICK_L:
    case INPUTEVENT_NUMPAGER_CLICK_R:
    case INPUTEVENT_PAGE:
        eventPage();
        break;
    case INPUTEVENT_ADJUST_TAB:
        eventAdjustTab();
        break;
    }
}

void uGUIRankingBoard::updateMove() {
    // Approximate from the ELF
    if (mFlowId != 5) {
        if (mFlowId != 2) {
            if (mFlowId != 1) {
                if (mFlowId != 7) {
                    if (mFlowId == 6) {
                        mRank.mPage.uGUIBase::cReferenceUINumPager::update();
                        mRank.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                    } else {
                        if (mFlowId == 4) {
                            if (mList.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime())) {
                                if (mFlowId == 6) {
                                    adjustRankCursor();
                                } else {
                                    if (mFlowId == 4) {
                                        adjustListCursor();
                                        setupRankBase();
                                        resetList();
                                    }
                                }
                            }
                        }
                    }
                    mList.mClose.uGUIBase::cReferenceUICloseBtn::update();
                    mRank.mClose.uGUIBase::cReferenceUICloseBtn::update();
                    updateQuestName();
                    if (mFlowId != 6) {
                        if ((mFlowId - 3u) <= 1u) {
                            mList.mListCtrl.setEnableKey(true);
                            mRank.mListCtrl.setEnableKey(false);
                            setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), true);
                            setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), false);
                        }
                    } else {
                        mList.mListCtrl.setEnableKey(false);
                        mRank.mListCtrl.setEnableKey(true);
                        setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), false);
                        setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), true);
                    }
                } else {
                    mRank.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                    if (sMenu::getInstance()->mMenuDispStatus.moveDispStatus() != nMenu::MENU_RET_EXIT) {
                        mList.mClose.uGUIBase::cReferenceUICloseBtn::update();
                        mRank.mClose.uGUIBase::cReferenceUICloseBtn::update();
                        updateQuestName();
                        if (mFlowId != 6) {
                            if ((mFlowId - 3u) <= 1u) {
                                mList.mListCtrl.setEnableKey(true);
                                mRank.mListCtrl.setEnableKey(false);
                                setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), true);
                                setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), false);
                            }
                        } else {
                            mList.mListCtrl.setEnableKey(false);
                            mRank.mListCtrl.setEnableKey(true);
                            setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), false);
                            setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), true);
                        }
                    } else {
                        setFlowId(6u);
                        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
                        if ((t0 & 18439u) == 18434) {
                            if (((t0 | 2048u) & 18439u) != 18434) {
                                callbackChangeVisibleTrueToFalse();
                            }
                        }
                        mList.mClose.uGUIBase::cReferenceUICloseBtn::update();
                        mRank.mClose.uGUIBase::cReferenceUICloseBtn::update();
                        updateQuestName();
                        if (mFlowId != 6) {
                            if ((mFlowId - 3u) <= 1u) {
                                mList.mListCtrl.setEnableKey(true);
                                mRank.mListCtrl.setEnableKey(false);
                                setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), true);
                                setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), false);
                            }
                        } else {
                            mList.mListCtrl.setEnableKey(false);
                            mRank.mListCtrl.setEnableKey(true);
                            setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), false);
                            setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), true);
                        }
                    }
                }
            } else {
                if (!isCompleteRequest()) {
                    if (mFlowId != 7) {
                        if (mFlowId == 6) {
                            mRank.mPage.uGUIBase::cReferenceUINumPager::update();
                            mRank.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                        } else {
                            if (mFlowId == 4) {
                                if (mList.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime())) {
                                    if (mFlowId == 6) {
                                        adjustRankCursor();
                                    } else {
                                        if (mFlowId == 4) {
                                            adjustListCursor();
                                            setupRankBase();
                                            resetList();
                                        }
                                    }
                                }
                            }
                        }
                        mList.mClose.uGUIBase::cReferenceUICloseBtn::update();
                        mRank.mClose.uGUIBase::cReferenceUICloseBtn::update();
                        updateQuestName();
                        if (mFlowId != 6) {
                            if ((mFlowId - 3u) <= 1u) {
                                mList.mListCtrl.setEnableKey(true);
                                mRank.mListCtrl.setEnableKey(false);
                                setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), true);
                                setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), false);
                            }
                        } else {
                            mList.mListCtrl.setEnableKey(false);
                            mRank.mListCtrl.setEnableKey(true);
                            setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), false);
                            setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), true);
                        }
                    } else {
                        mRank.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                        if (sMenu::getInstance()->mMenuDispStatus.moveDispStatus() != nMenu::MENU_RET_EXIT) {
                            mList.mClose.uGUIBase::cReferenceUICloseBtn::update();
                            mRank.mClose.uGUIBase::cReferenceUICloseBtn::update();
                            updateQuestName();
                            if (mFlowId != 6) {
                                if ((mFlowId - 3u) <= 1u) {
                                    mList.mListCtrl.setEnableKey(true);
                                    mRank.mListCtrl.setEnableKey(false);
                                    setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), true);
                                    setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), false);
                                }
                            } else {
                                mList.mListCtrl.setEnableKey(false);
                                mRank.mListCtrl.setEnableKey(true);
                                setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), false);
                                setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), true);
                            }
                        } else {
                            setFlowId(6u);
                            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
                            if ((t0 & 18439u) == 18434) {
                                if (((t0 | 2048u) & 18439u) != 18434) {
                                    callbackChangeVisibleTrueToFalse();
                                }
                            }
                            mList.mClose.uGUIBase::cReferenceUICloseBtn::update();
                            mRank.mClose.uGUIBase::cReferenceUICloseBtn::update();
                            updateQuestName();
                            if (mFlowId != 6) {
                                if ((mFlowId - 3u) <= 1u) {
                                    mList.mListCtrl.setEnableKey(true);
                                    mRank.mListCtrl.setEnableKey(false);
                                    setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), true);
                                    setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), false);
                                }
                            } else {
                                mList.mListCtrl.setEnableKey(false);
                                mRank.mListCtrl.setEnableKey(true);
                                setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), false);
                                setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), true);
                            }
                        }
                    }
                } else {
                    setFlowId(3u);
                    if (mFlowId != 7) {
                        if (mFlowId != 6) {
                            if (mFlowId == 4) {
                                if (mList.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime())) {
                                    if (mFlowId != 6) {
                                        if (mFlowId == 4) {
                                            adjustListCursor();
                                            setupRankBase();
                                            resetList();
                                        }
                                    } else {
                                        adjustRankCursor();
                                    }
                                }
                            }
                        } else {
                            mRank.mPage.uGUIBase::cReferenceUINumPager::update();
                            mRank.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                        }
                        mList.mClose.uGUIBase::cReferenceUICloseBtn::update();
                        mRank.mClose.uGUIBase::cReferenceUICloseBtn::update();
                        updateQuestName();
                        if (mFlowId != 6) {
                            if ((mFlowId - 3u) <= 1u) {
                                mList.mListCtrl.setEnableKey(true);
                                mRank.mListCtrl.setEnableKey(false);
                                setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), true);
                                setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), false);
                            }
                        } else {
                            mList.mListCtrl.setEnableKey(false);
                            mRank.mListCtrl.setEnableKey(true);
                            setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), false);
                            setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), true);
                        }
                    } else {
                        mRank.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                        if (sMenu::getInstance()->mMenuDispStatus.moveDispStatus() == nMenu::MENU_RET_EXIT) {
                            setFlowId(6u);
                            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
                            if ((t0 & 18439u) == 18434) {
                                if (((t0 | 2048u) & 18439u) != 18434) {
                                    callbackChangeVisibleTrueToFalse();
                                }
                            }
                            mList.mClose.uGUIBase::cReferenceUICloseBtn::update();
                            mRank.mClose.uGUIBase::cReferenceUICloseBtn::update();
                            updateQuestName();
                            if (mFlowId != 6) {
                                if ((mFlowId - 3u) <= 1u) {
                                    mList.mListCtrl.setEnableKey(true);
                                    mRank.mListCtrl.setEnableKey(false);
                                    setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), true);
                                    setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), false);
                                }
                            } else {
                                mList.mListCtrl.setEnableKey(false);
                                mRank.mListCtrl.setEnableKey(true);
                                setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), false);
                                setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), true);
                            }
                        } else {
                            mList.mClose.uGUIBase::cReferenceUICloseBtn::update();
                            mRank.mClose.uGUIBase::cReferenceUICloseBtn::update();
                            updateQuestName();
                            if (mFlowId != 6) {
                                if ((mFlowId - 3u) <= 1u) {
                                    mList.mListCtrl.setEnableKey(true);
                                    mRank.mListCtrl.setEnableKey(false);
                                    setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), true);
                                    setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), false);
                                }
                            } else {
                                mList.mListCtrl.setEnableKey(false);
                                mRank.mListCtrl.setEnableKey(true);
                                setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), false);
                                setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), true);
                            }
                        }
                    }
                }
            }
        } else {
            if (!isCompleteRequest()) {
                if (mFlowId != 7) {
                    if (mFlowId == 6) {
                        mRank.mPage.uGUIBase::cReferenceUINumPager::update();
                        mRank.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                    } else {
                        if (mFlowId == 4) {
                            if (mList.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime())) {
                                if (mFlowId == 6) {
                                    adjustRankCursor();
                                } else {
                                    if (mFlowId == 4) {
                                        adjustListCursor();
                                        setupRankBase();
                                        resetList();
                                    }
                                }
                            }
                        }
                    }
                    mList.mClose.uGUIBase::cReferenceUICloseBtn::update();
                    mRank.mClose.uGUIBase::cReferenceUICloseBtn::update();
                    updateQuestName();
                    if (mFlowId != 6) {
                        if ((mFlowId - 3u) <= 1u) {
                            mList.mListCtrl.setEnableKey(true);
                            mRank.mListCtrl.setEnableKey(false);
                            setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), true);
                            setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), false);
                        }
                    } else {
                        mList.mListCtrl.setEnableKey(false);
                        mRank.mListCtrl.setEnableKey(true);
                        setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), false);
                        setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), true);
                    }
                } else {
                    mRank.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                    if (sMenu::getInstance()->mMenuDispStatus.moveDispStatus() != nMenu::MENU_RET_EXIT) {
                        mList.mClose.uGUIBase::cReferenceUICloseBtn::update();
                        mRank.mClose.uGUIBase::cReferenceUICloseBtn::update();
                        updateQuestName();
                        if (mFlowId != 6) {
                            if ((mFlowId - 3u) <= 1u) {
                                mList.mListCtrl.setEnableKey(true);
                                mRank.mListCtrl.setEnableKey(false);
                                setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), true);
                                setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), false);
                            }
                        } else {
                            mList.mListCtrl.setEnableKey(false);
                            mRank.mListCtrl.setEnableKey(true);
                            setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), false);
                            setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), true);
                        }
                    } else {
                        setFlowId(6u);
                        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
                        if ((t0 & 18439u) == 18434) {
                            if (((t0 | 2048u) & 18439u) != 18434) {
                                callbackChangeVisibleTrueToFalse();
                            }
                        }
                        mList.mClose.uGUIBase::cReferenceUICloseBtn::update();
                        mRank.mClose.uGUIBase::cReferenceUICloseBtn::update();
                        updateQuestName();
                        if (mFlowId != 6) {
                            if ((mFlowId - 3u) <= 1u) {
                                mList.mListCtrl.setEnableKey(true);
                                mRank.mListCtrl.setEnableKey(false);
                                setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), true);
                                setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), false);
                            }
                        } else {
                            mList.mListCtrl.setEnableKey(false);
                            mRank.mListCtrl.setEnableKey(true);
                            setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), false);
                            setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), true);
                        }
                    }
                }
            } else {
                updateList();
                u32 flow = mSaveFlowId;
                mSaveFlowId = 0;
                setFlowId(flow);
                resetList();
                if (mFlowId != 7) {
                    if (mFlowId == 6) {
                        mRank.mPage.uGUIBase::cReferenceUINumPager::update();
                        mRank.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                    } else {
                        if (mFlowId == 4) {
                            if (mList.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime())) {
                                if (mFlowId == 6) {
                                    adjustRankCursor();
                                } else {
                                    if (mFlowId == 4) {
                                        adjustListCursor();
                                        setupRankBase();
                                        resetList();
                                    }
                                }
                            }
                        }
                    }
                    mList.mClose.uGUIBase::cReferenceUICloseBtn::update();
                    mRank.mClose.uGUIBase::cReferenceUICloseBtn::update();
                    updateQuestName();
                    if (mFlowId != 6) {
                        if ((mFlowId - 3u) <= 1u) {
                            mList.mListCtrl.setEnableKey(true);
                            mRank.mListCtrl.setEnableKey(false);
                            setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), true);
                            setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), false);
                        }
                    } else {
                        mList.mListCtrl.setEnableKey(false);
                        mRank.mListCtrl.setEnableKey(true);
                        setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), false);
                        setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), true);
                    }
                } else {
                    mRank.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                    if (sMenu::getInstance()->mMenuDispStatus.moveDispStatus() != nMenu::MENU_RET_EXIT) {
                        mList.mClose.uGUIBase::cReferenceUICloseBtn::update();
                        mRank.mClose.uGUIBase::cReferenceUICloseBtn::update();
                        updateQuestName();
                        if (mFlowId != 6) {
                            if ((mFlowId - 3u) <= 1u) {
                                mList.mListCtrl.setEnableKey(true);
                                mRank.mListCtrl.setEnableKey(false);
                                setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), true);
                                setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), false);
                            }
                        } else {
                            mList.mListCtrl.setEnableKey(false);
                            mRank.mListCtrl.setEnableKey(true);
                            setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), false);
                            setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), true);
                        }
                    } else {
                        setFlowId(6u);
                        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
                        if ((t0 & 18439u) == 18434) {
                            if (((t0 | 2048u) & 18439u) != 18434) {
                                callbackChangeVisibleTrueToFalse();
                            }
                        }
                        mList.mClose.uGUIBase::cReferenceUICloseBtn::update();
                        mRank.mClose.uGUIBase::cReferenceUICloseBtn::update();
                        updateQuestName();
                        if (mFlowId != 6) {
                            if ((mFlowId - 3u) <= 1u) {
                                mList.mListCtrl.setEnableKey(true);
                                mRank.mListCtrl.setEnableKey(false);
                                setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), true);
                                setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), false);
                            }
                        } else {
                            mList.mListCtrl.setEnableKey(false);
                            mRank.mListCtrl.setEnableKey(true);
                            setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), false);
                            setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), true);
                        }
                    }
                }
            }
        }
    } else {
        if (!isCompleteRequest()) {
            if (mFlowId != 7) {
                if (mFlowId == 6) {
                    mRank.mPage.uGUIBase::cReferenceUINumPager::update();
                    mRank.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                } else {
                    if (mFlowId == 4) {
                        if (mList.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime())) {
                            if (mFlowId == 6) {
                                adjustRankCursor();
                            } else {
                                if (mFlowId == 4) {
                                    adjustListCursor();
                                    setupRankBase();
                                    resetList();
                                }
                            }
                        }
                    }
                }
                mList.mClose.uGUIBase::cReferenceUICloseBtn::update();
                mRank.mClose.uGUIBase::cReferenceUICloseBtn::update();
                updateQuestName();
                if (mFlowId != 6) {
                    if ((mFlowId - 3u) <= 1u) {
                        mList.mListCtrl.setEnableKey(true);
                        mRank.mListCtrl.setEnableKey(false);
                        setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), true);
                        setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), false);
                    }
                } else {
                    mList.mListCtrl.setEnableKey(false);
                    mRank.mListCtrl.setEnableKey(true);
                    setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), false);
                    setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), true);
                }
            } else {
                mRank.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                if (sMenu::getInstance()->mMenuDispStatus.moveDispStatus() != nMenu::MENU_RET_EXIT) {
                    mList.mClose.uGUIBase::cReferenceUICloseBtn::update();
                    mRank.mClose.uGUIBase::cReferenceUICloseBtn::update();
                    updateQuestName();
                    if (mFlowId != 6) {
                        if ((mFlowId - 3u) <= 1u) {
                            mList.mListCtrl.setEnableKey(true);
                            mRank.mListCtrl.setEnableKey(false);
                            setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), true);
                            setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), false);
                        }
                    } else {
                        mList.mListCtrl.setEnableKey(false);
                        mRank.mListCtrl.setEnableKey(true);
                        setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), false);
                        setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), true);
                    }
                } else {
                    setFlowId(6u);
                    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
                    if ((t0 & 18439u) == 18434) {
                        if (((t0 | 2048u) & 18439u) != 18434) {
                            callbackChangeVisibleTrueToFalse();
                        }
                    }
                    mList.mClose.uGUIBase::cReferenceUICloseBtn::update();
                    mRank.mClose.uGUIBase::cReferenceUICloseBtn::update();
                    updateQuestName();
                    if (mFlowId != 6) {
                        if ((mFlowId - 3u) <= 1u) {
                            mList.mListCtrl.setEnableKey(true);
                            mRank.mListCtrl.setEnableKey(false);
                            setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), true);
                            setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), false);
                        }
                    } else {
                        mList.mListCtrl.setEnableKey(false);
                        mRank.mListCtrl.setEnableKey(true);
                        setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), false);
                        setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), true);
                    }
                }
            }
        } else {
            setFlowId(6u);
            if (mFlowId != 7) {
                if (mFlowId != 6) {
                    if (mFlowId == 4) {
                        if (mList.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime())) {
                            if (mFlowId != 6) {
                                if (mFlowId == 4) {
                                    adjustListCursor();
                                    setupRankBase();
                                    resetList();
                                }
                            } else {
                                adjustRankCursor();
                            }
                        }
                    }
                } else {
                    mRank.mPage.uGUIBase::cReferenceUINumPager::update();
                    mRank.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                }
                mList.mClose.uGUIBase::cReferenceUICloseBtn::update();
                mRank.mClose.uGUIBase::cReferenceUICloseBtn::update();
                updateQuestName();
                if (mFlowId != 6) {
                    if ((mFlowId - 3u) <= 1u) {
                        mList.mListCtrl.setEnableKey(true);
                        mRank.mListCtrl.setEnableKey(false);
                        setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), true);
                        setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), false);
                    }
                } else {
                    mList.mListCtrl.setEnableKey(false);
                    mRank.mListCtrl.setEnableKey(true);
                    setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), false);
                    setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), true);
                }
            } else {
                mRank.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                if (sMenu::getInstance()->mMenuDispStatus.moveDispStatus() == nMenu::MENU_RET_EXIT) {
                    setFlowId(6u);
                    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
                    if ((t0 & 18439u) == 18434) {
                        if (((t0 | 2048u) & 18439u) != 18434) {
                            callbackChangeVisibleTrueToFalse();
                        }
                    }
                    mList.mClose.uGUIBase::cReferenceUICloseBtn::update();
                    mRank.mClose.uGUIBase::cReferenceUICloseBtn::update();
                    updateQuestName();
                    if (mFlowId != 6) {
                        if ((mFlowId - 3u) <= 1u) {
                            mList.mListCtrl.setEnableKey(true);
                            mRank.mListCtrl.setEnableKey(false);
                            setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), true);
                            setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), false);
                        }
                    } else {
                        mList.mListCtrl.setEnableKey(false);
                        mRank.mListCtrl.setEnableKey(true);
                        setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), false);
                        setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), true);
                    }
                } else {
                    mList.mClose.uGUIBase::cReferenceUICloseBtn::update();
                    mRank.mClose.uGUIBase::cReferenceUICloseBtn::update();
                    updateQuestName();
                    if (mFlowId != 6) {
                        if ((mFlowId - 3u) <= 1u) {
                            mList.mListCtrl.setEnableKey(true);
                            mRank.mListCtrl.setEnableKey(false);
                            setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), true);
                            setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), false);
                        }
                    } else {
                        mList.mListCtrl.setEnableKey(false);
                        mRank.mListCtrl.setEnableKey(true);
                        setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), false);
                        setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), true);
                    }
                }
            }
        }
    }
}

void uGUIRankingBoard::updateExit() {
    end();
}

void uGUIRankingBoard::createList() {
    mList.mListCtrl.clearInfo();
    const nUserSession::CPacket_S2C_RANKING_BOARD_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRankingBoardListPacket();
    if (pData != nullptr) {
        const MtTypedArray<CDataRankingBoard>& list = pData->m_RankingBoardList;
        const CDataRankingBoard* pParam;
        s32 list_num = list.mLength;
        for (s32 i = 0; i < list_num; ++i) {
            pParam = list[i];
            if (pParam != nullptr) {
                cListInfo* pInfo = new (16) cListInfo();
                pInfo->mBoardId = pParam->m_unId;
                pInfo->mQuestId = pParam->m_unQuestId;
                pInfo->mState = pParam->m_ucState;
                pInfo->mRegisterdNum = pParam->m_unRegisterdNum;
                pInfo->mBeginTime = pParam->m_llBegin;
                pInfo->mEndTime = pParam->m_llEnd;
                pInfo->mExpireTime = pParam->m_llExpire;
                pInfo->mModifiedTime = pParam->m_llModified;
                pInfo->mTopPos = mList.mListOffset * i;
                pInfo->mBottomPos = pInfo->mTopPos + mList.mListOffset;
                mList.mListCtrl.addInfo(pInfo);
            }
        }
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearRankingBoardListPacket();
        if (list_num == 0) {
            setObjectMessage(mList.mpObjMsgNotice, getGMDMsg(12, 0), 0, false);
        }
    }
    const f32 disp_range = mList.mListOffset * 7.0f;
    const f32 visible_top = -cGUIUtility::getSize(mList.mpObjPolyMaskTop).y;
    const f32 visible_bottom = disp_range + cGUIUtility::getSize(mList.mpObjPolyMaskBottom).y;
    mList.mListCtrl.setupList(disp_range, disp_range, visible_top, visible_bottom, 0, 0.0f, true);
    setObjectMessage(mList.mpObjMsgTitle, getGMDMsg(17, 0), 0, false);
    setObjectMessage(mList.mpObjMsgTitleSub, getGMDMsg(16, 0), 0, false);
    setMessageHorizontalInterval(mList.mpObjMsgTitle, mList.mpObjMsgTitleSub, 8.0f, true);
    mRank.mTab.setTabMessage(0, getGMDMsg(21, 0));
    mRank.mTab.setTabMessage(1, getGMDMsg(23, 0));
    mRank.mTab.setVisible(false);
    adjustRankTab();
    resetList();
    mIsUpdateNextFrame = true;
}

void uGUIRankingBoard::setupList() {
    setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), true);
    setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), false);
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->setFocus(true);
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->setFocus(true);
    }
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->setFocus(false);
    }
    if (mpTypeCtrl != nullptr) {
        mpTypeCtrl->setFocus(false);
    }
    if (mpPageCtrl != nullptr) {
        mpPageCtrl->setFocus(false);
    }
    if (mList.mListCtrl.mInfoArray.mLength != 0) {
        mList.mListCtrl.setFocus(true);
    } else {
        mList.mListCtrl.setFocus(false);
    }
}

void uGUIRankingBoard::adjustListCursor() {
    for (u32 i = 0; i < mList.mListCtrl.mInfoArray.length(); i++) {
        uGUIRankingBoard::cListInfo* pInfo = static_cast<uGUIRankingBoard::cListInfo*>(mList.mListCtrl.mInfoArray[i]);
        if (pInfo == nullptr) {
            continue;
        }
        const f32 frame = (pInfo->mState == 1 || pInfo->mState == 2) ? 1.0f : (pInfo->mState == 3 ? 1.0f : 2.0f);
        uGUIRankingBoard::cListItem* pItem = static_cast<uGUIRankingBoard::cListItem*>(pInfo->mpItem);
        if (pItem == nullptr) {
            continue;
        }
        pItem->mpObjTexIcon->setCurrentFrame(frame, true);
        if (cGUIUtility::getPastTime(pInfo->mEndTime) < 1209600ull) {
            if (pItem->mpInstAnimNewIcon != nullptr) {
                pItem->mpInstAnimNewIcon->setVisible(true);
            }
        } else {
            if (pItem->mpInstAnimNewIcon != nullptr) {
                pItem->mpInstAnimNewIcon->setVisible(false);
            }
        }
    }
}

void uGUIRankingBoard::updateList() {
    const nUserSession::CPacket_S2C_RANKING_BOARD_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRankingBoardListPacket();
    if (pData == nullptr) {
        return;
    }
    const u32 listNum = mList.mListCtrl.getInfoNum();
    const MtTypedArray<CDataRankingBoard>& rankData = pData->RankingBoardList();
    const CDataRankingBoard* pParam;
    u32 rankDataNum = rankData.length();
    for (u32 idx = 0; idx < listNum; idx++) {
        cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.getInfo(idx));
        if (pInfo == nullptr) {
            continue;
        }
        const u32 boarId = pInfo->mBoardId;
        u32 updateRegisterdNum = 0;
        s64 updateModified = 0;
        u8 updateState = 0;
        for (u32 idx_rankList = 0; idx_rankList < rankDataNum; idx_rankList++) {
            pParam = rankData[idx_rankList];
            if (pParam != nullptr && boarId == pParam->m_unId) {
                updateRegisterdNum = pParam->m_unRegisterdNum;
                updateModified = pParam->m_llModified;
                updateState = pParam->m_ucState;
            }
        }
        pInfo->mRegisterdNum = updateRegisterdNum;
        pInfo->mModifiedTime = updateModified;
        if (updateState != 0) {
            pInfo->mState = updateState;
        }
    }
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearRankingBoardListPacket();
}

void uGUIRankingBoard::setupRankBase() {
    cListInfo* pInfo = getListInfo();
    if (pInfo == nullptr) {
        return;
    }
    if (sQuestManagerExt::getInstance()->isFinishedLoadingQuestResource(nQuest::QUEST_ID(pInfo->mQuestId))) {
        mTempStr = sQuestManagerExt::getInstance()->getQuestName(nQuest::QUEST_ID(pInfo->mQuestId));
        mRank.mIsLoadQuestName = false;
        mRank.mQuestId = 0;
    } else {
        mTempStr.format("");
        sQuestManagerExt::getInstance()->loadQuestResource(nQuest::QUEST_ID(pInfo->mQuestId));
        mRank.mQuestId = pInfo->mQuestId;
        mRank.mIsLoadQuestName = true;
    }
    setObjectMessage(mRank.mpObjMsgContentsTitle, mTempStr, 0, false);
    setupTimeStr(pInfo->mBeginTime, pInfo->mEndTime);
    setObjectMessage(mRank.mpObjMsgPeriod, getGMDMsg(5, 0), 0, false);
    setupTimeStr(pInfo->mModifiedTime);
    setObjectMessage(mRank.mpObjMsgUpdate, getGMDMsg(6, 0), 0, false);
    switch (pInfo->mState) {
    case 1:
        setObjectMessage(mRank.mpObjMsgNotice, getGMDMsg(7, 0), 0, false);
        break;
    case 2:
    case 4:
        setObjectMessage(mRank.mpObjMsgNotice, getGMDMsg(8, 0), 0, false);
        break;
    default:
        setObjectMessage(mRank.mpObjMsgNotice, "", 0, false);
        break;
    }
    mRank.mTotalNum = pInfo->mRegisterdNum < 5000 ? pInfo->mRegisterdNum : 5000;
    if (mpPageCtrl != nullptr) {
        u32 page_num = mRank.mTotalNum / 50;
        if (mRank.mTotalNum % 50 != 0) {
            page_num++;
        }
        if (page_num == 0) {
            page_num++;
        }
        mpPageCtrl->resetItemNum(page_num, nullptr, 0);
        mRank.mPage.setOwnerCtrl(mpPageCtrl);
    }
    if (mRank.mTotalNum == 0 && (pInfo->mState == 3 || pInfo->mState == 5)) {
        setObjectMessage(mRank.mpObjMsgNotice, getGMDMsg(13, 0), 0, false);
    }
}

void uGUIRankingBoard::setPlInfoPanel(u32 period, bool isJoin) {
    if (mMyRank.mpInstAnim == nullptr) {
        return;
    }
    if (mMyRank.mpObjMsgPlInfo == nullptr) {
        return;
    }
    switch (period - 1u) {
        case 0:
        {
            mMyRank.mpInstAnim->setCurrentFrame(3.0f, true);
            cGUIObjMessage* t0 = mMyRank.mpObjMsgPlInfo;
            setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 25u), 0u, false);
            if (mMyRank.mpObjNullState != nullptr) {
                mMyRank.mpObjNullState->setVisible(true);
            }
            break;
        }
        case 1:
        {
            if (isJoin) {
                mMyRank.mpInstAnim->setCurrentFrame(1.0f, true);
                cGUIObjMessage* t1 = mMyRank.mpObjMsgPlInfo;
                setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 14u), 0u, false);
                if (mMyRank.mpObjNullState != nullptr) {
                    mMyRank.mpObjNullState->setVisible(true);
                }
            } else {
                mMyRank.mpInstAnim->setCurrentFrame(2.0f, true);
                cGUIObjMessage* t4 = mMyRank.mpObjMsgPlInfo;
                setObjectMessage(static_cast<cGUIObject*>(t4), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 28u), 0u, false);
                if (mMyRank.mpObjNullState != nullptr) {
                    mMyRank.mpObjNullState->setVisible(true);
                }
            }
            break;
        }
        case 2:
        {
            mMyRank.mpInstAnim->setCurrentFrame(4.0f, true);
            cGUIObjMessage* t2 = mMyRank.mpObjMsgPlInfo;
            setObjectMessage(static_cast<cGUIObject*>(t2), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 26u), 0u, false);
            if (mMyRank.mpObjNullState != nullptr) {
                mMyRank.mpObjNullState->setVisible(true);
            }
            break;
        }
        case 3:
        {
            mMyRank.mpInstAnim->setCurrentFrame(5.0f, true);
            cGUIObjMessage* t3 = mMyRank.mpObjMsgPlInfo;
            setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 27u), 0u, false);
            if (mMyRank.mpObjNullState != nullptr) {
                mMyRank.mpObjNullState->setVisible(true);
            }
            break;
        }
        default:
        {
            mMyRank.mpInstAnim->setCurrentFrame(0.0f, true);
            setObjectMessage(static_cast<cGUIObject*>(mMyRank.mpObjMsgPlInfo), "", 0u, false);
            if (mMyRank.mpObjNullState != nullptr) {
                mMyRank.mpObjNullState->setVisible(false);
            }
            break;
        }
    }
}

void uGUIRankingBoard::setupTimeStr(s64 in_begin, s64 in_end) {
    MtTime begin(in_begin);
    MtTime end(in_end);
    MtString sstr;
    MtString estr;
    cGUIUtility::makeDateTimeString(begin, sstr, 0x38u);
    cGUIUtility::makeDateTimeString(end, estr, 0x38u);
    setMsgAnalyzerWork(0u, sstr);
    setMsgAnalyzerWork(1u, estr);
}

void uGUIRankingBoard::clearMyRankSpace() {
    setObjectMessage(static_cast<cGUIObject*>(mMyRank.mpObjMsgSortRank), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mMyRank.mpObjMsgRanking), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mMyRank.mpObjMsgRankingUnit), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mMyRank.mpObjMsgName), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mMyRank.mpObjMsgClanName), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mMyRank.mpObjMsgPt), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mMyRank.mpObjMsgPtUnit), "", 0u, false);
    if (mMyRank.mpObjNullNotJoin != nullptr) {
        mMyRank.mpObjNullNotJoin->setVisible(false);
    }
    if (mMyRank.mpObjNullState == nullptr) {
        return;
    }
    mMyRank.mpObjNullState->setVisible(false);
}

__attribute__((weak)) void uGUIRankingBoard::createRank() {
    DDON_STUB("uGUIRankingBoard::createRank")
    /* stub */
}

void uGUIRankingBoard::setupRank() {
    setInstanceVisible(static_cast<cGUIInstance*>(mList.mpInstAnimFrame), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mRank.mpInstAnimFrame), true);
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->setFocus(true);
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->setFocus(true);
    }
    if (mpTypeCtrl != nullptr) {
        mpTypeCtrl->setFocus(true);
    }
    if (mpPageCtrl != nullptr) {
        mpPageCtrl->setFocus(true);
    }
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->setFocus(true);
    }
    mList.mListCtrl.setFocus(true);
    if (mRank.mListCtrl.mInfoArray.mLength != 0) {
        mRank.mListCtrl.setFocus(true);
        mRank.mListCtrl.setEnableKey(true);
    } else {
        mRank.mListCtrl.setFocus(false);
    }
}

void uGUIRankingBoard::adjustRankCursor() {
    // Approximate from the ELF
    u32 i = 0;
    if (mRank.mListCtrl.mInfoArray.mLength != 0) {
        do {
            MtObject* * t0 = mRank.mListCtrl.mInfoArray.mpArray;
            MtObject* t1 = t0[static_cast<int>(i)];
            if (t1 != nullptr) {
                cRankingItem* pItem = reinterpret_cast<cRankingItem*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8));
                if (pItem != nullptr) {
                    cGUIObjTexture* t2 = pItem->mpObjTexIcon;
                    cRankingInfo* pInfo = static_cast<cRankingInfo*>(t1);
                    s32 t3 = pInfo->mRank;
                    if (t3 <= 3) {
                        const float t4 = rank_icon_frame[t3];
                        if (t2 != nullptr) {
                            t2->setCurrentFrame(t4, true);
                            cGUIObjTexture* t7 = pItem->mpObjTexBase;
                            if ((i & 1u) != 0) {
                                if (t7 != nullptr) {
                                    t7->setVisible(false);
                                }
                            } else {
                                if (t7 != nullptr) {
                                    t7->setVisible(true);
                                }
                            }
                        } else {
                            cGUIObjTexture* t7 = pItem->mpObjTexBase;
                            if ((i & 1u) != 0) {
                                if (t7 != nullptr) {
                                    t7->setVisible(false);
                                }
                            } else {
                                if (t7 != nullptr) {
                                    t7->setVisible(true);
                                }
                            }
                        }
                    } else {
                        if (t2 != nullptr) {
                            t2->setCurrentFrame(0.0f, true);
                            cGUIObjTexture* t7 = pItem->mpObjTexBase;
                            if ((i & 1u) != 0) {
                                if (t7 != nullptr) {
                                    t7->setVisible(false);
                                }
                            } else {
                                if (t7 != nullptr) {
                                    t7->setVisible(true);
                                }
                            }
                        } else {
                            cGUIObjTexture* t7 = pItem->mpObjTexBase;
                            if ((i & 1u) != 0) {
                                if (t7 != nullptr) {
                                    t7->setVisible(false);
                                }
                            } else {
                                if (t7 != nullptr) {
                                    t7->setVisible(true);
                                }
                            }
                        }
                    }
                }
            }
            i += 1u;
        } while (i < mRank.mListCtrl.mInfoArray.mLength);
    }
}

void uGUIRankingBoard::cancelRank() {
    resetList();
    mRank.mListCtrl.clearCursorFocus();
    mRank.mListCtrl.setSliderPos(0.0f, true);
    mRank.mListCtrl.setListPos(true);
    setFlowId(4u);
    adjustRankCursor();
    if (mFlowId == 6) {
        adjustRankCursor();
    } else {
        if (mFlowId == 4) {
            adjustListCursor();
            setupRankBase();
            resetList();
        }
    }
}

void uGUIRankingBoard::updateQuestName() {
    for (u32 i = 0; i < mList.mListCtrl.getInfoNum(); i++) {
        cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.getInfo(i));
        if (pInfo == nullptr || !pInfo->mIsLoadQuestName) {
            continue;
        }
        cListItem* pItem = static_cast<cListItem*>(pInfo->mpItem);
        if (pItem == nullptr) {
            continue;
        }
        if (sQuestManagerExt::getInstance()->isFinishedLoadingQuestResource(nQuest::QUEST_ID(pInfo->mQuestId))) {
            pInfo->mIsLoadQuestName = false;
            if (pItem->mpObjMsgTitle != nullptr) {
                setObjectMessage(pItem->mpObjMsgTitle, sQuestManagerExt::getInstance()->getQuestName(nQuest::QUEST_ID(pInfo->mQuestId)), 0, false);
            }
        }
    }
    if (mRank.mIsLoadQuestName) {
        if (sQuestManagerExt::getInstance()->isFinishedLoadingQuestResource(nQuest::QUEST_ID(mRank.mQuestId))) {
            mTempStr = sQuestManagerExt::getInstance()->getQuestName(nQuest::QUEST_ID(mRank.mQuestId));
            setObjectMessage(mRank.mpObjMsgContentsTitle, mTempStr, 0, false);
            mRank.mIsLoadQuestName = false;
            mRank.mQuestId = 0;
        }
    }
}

__attribute__((weak)) void uGUIRankingBoard::changeType(u32 in_type) {
    DDON_STUB("uGUIRankingBoard::changeType")
    /* stub */
}

__attribute__((weak)) void uGUIRankingBoard::resetList() {
    DDON_STUB("uGUIRankingBoard::resetList")
    /* stub */
}

void uGUIRankingBoard::requestServer() {
    mIsCompleteRequest = false;
    if (isRequest(1)) {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIRankingBoard::requestGetBoardList);
            mServerCommandStatusRsv = 0x1aa;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIRankingBoard::callbackGetBoardList);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIRankingBoard::requestGetBoardList);
            mServerCommandStatus = 0x1aa;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIRankingBoard::callbackGetBoardList);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(8)) {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIRankingBoard::requestGetClanMember);
            mServerCommandStatusRsv = 0x121;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIRankingBoard::callbackGetClanMember);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIRankingBoard::requestGetClanMember);
            mServerCommandStatus = 0x121;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIRankingBoard::callbackGetClanMember);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(4)) {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIRankingBoard::requestGetDataCharId);
            mServerCommandStatusRsv = 0x1ad;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIRankingBoard::callbackGetDataCharId);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIRankingBoard::requestGetDataCharId);
            mServerCommandStatus = 0x1ad;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIRankingBoard::callbackGetDataCharId);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(2)) {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIRankingBoard::requestGetDataRank);
            mServerCommandStatusRsv = 0x1ab;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIRankingBoard::callbackGetDataRank);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIRankingBoard::requestGetDataRank);
            mServerCommandStatus = 0x1ab;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIRankingBoard::callbackGetDataRank);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    } else {
        mIsCompleteRequest = true;
    }
}

bool uGUIRankingBoard::requestGetBoardList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRankingBoardList();
}

void uGUIRankingBoard::callbackGetBoardList() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFEu;
    requestServer();
}

bool uGUIRankingBoard::requestGetDataRank() {
    s32 v0_0;
    if (mList.mListCtrl.getCtrl() == nullptr) {
        v0_0 = 0;
    } else {
        v0_0 = mList.mListCtrl.getCtrl()->getCurrentPos();
    }
    bool b2_0;
    if (static_cast<unsigned int>(v0_0) < mList.mListCtrl.mInfoArray.mLength) {
        MtObject* v1_9 = mList.mListCtrl.mInfoArray.mpArray[v0_0];
        if (v1_9 == nullptr) {
            b2_0 = false;
        } else {
            mpRankList = nullptr;
            mRank.mListCtrl.clear();
            s32 v1_1 = mReqNo;
            cVerticalList* v1_0 = mList.mListCtrl.getCtrl();
            s32 v1_10;
            if (v1_0 == nullptr) {
                v1_10 = 0;
            } else {
                v1_10 = v1_0->getCurrentPos();
            }
            if (v1_1 != v1_10) {
                b2_0 = true;
            } else {
                cListInfo* pInfo = static_cast<cListInfo*>(v1_9);
                b2_0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRankingDataRank(pInfo->mBoardId, (mReqPage * 50u) | 1u, static_cast<u8>(50));
            }
        }
    } else {
        b2_0 = false;
    }
    return b2_0;
}

void uGUIRankingBoard::callbackGetDataRank() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFDu;
    requestServer();
    if (!isCompleteRequest()) {
        return;
    }
    if (!mIsRankReq) {
        return;
    }
    createRank();
    if (mReqType == 1) {
        if (mRank.mPage.mpInstance != nullptr) {
            mRank.mPage.mpInstance->setVisible(false);
        }
    } else {
        if (mpPageCtrl != nullptr) {
            mRank.mPage.mNum = mpPageCtrl->getCurrentPos();
        } else {
            mRank.mPage.mNum = 0;
        }
        mRank.mPage.changeString();
        if (mRank.mPage.mpInstance != nullptr) {
            mRank.mPage.mpInstance->setVisible(true);
        }
    }
}

bool uGUIRankingBoard::requestGetDataCharId() {
    s32 v0_0;
    if (mList.mListCtrl.getCtrl() == nullptr) {
        v0_0 = 0;
    } else {
        v0_0 = mList.mListCtrl.getCtrl()->getCurrentPos();
    }
    bool v1_0;
    if (static_cast<unsigned int>(v0_0) < mList.mListCtrl.mInfoArray.mLength) {
        MtObject* t0 = mList.mListCtrl.mInfoArray.mpArray[v0_0];
        if (t0 != nullptr) {
            mpMyRankList = nullptr;
            mpRankList = nullptr;
            mRank.mListCtrl.clear();
            cListInfo* pInfo = static_cast<cListInfo*>(t0);
            v1_0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRankingDataCharacterId(pInfo->mBoardId, mCharIdList);
        } else {
            v1_0 = false;
        }
    } else {
        v1_0 = false;
    }
    return v1_0;
}

void uGUIRankingBoard::callbackGetDataCharId() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFBu;
    requestServer();
    if (!isCompleteRequest()) {
        return;
    }
    createRank();
}

bool uGUIRankingBoard::requestGetClanMember() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isBelongClan()) {
        cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
        return t0->getClanMemberList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getMyClanId());
    } else {
        return false;
    }
}

__attribute__((weak)) void uGUIRankingBoard::callbackGetClanMember() {
    DDON_STUB("uGUIRankingBoard::callbackGetClanMember")
    /* stub */
}

__attribute__((weak)) void uGUIRankingBoard::eventChangeType() {
    DDON_STUB("uGUIRankingBoard::eventChangeType")
    /* stub */
}

void uGUIRankingBoard::eventAdjustTab() {
    // Approximate from the ELF
    if (mFlowId != 6) {
        return;
    }
    cHorizontalList* t0 = mpTabCtrl;
    if (t0 != nullptr) {
        if (static_cast<unsigned int>(t0->getCurrentPos()) <= 1) {
            mRank.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t0->getCurrentPos()), true, true);
            if (mpTabCtrl != nullptr) {
                if (mpTabCtrl->getCurrentPos() != static_cast<int>(mReqTab)) {
                    mReqTab = static_cast<u32>(mpTabCtrl->getCurrentPos());
                    mReqPage = 0;
                    if (mpPageCtrl != nullptr) {
                        mpPageCtrl->setCurrentPos(0, false);
                    }
                    mRank.mListCtrl.setSliderPos(0.0f, true);
                    if (mReqTab == 0) {
                        mRequestFlag = mRequestFlag | 2u;
                        requestServer();
                    }
                }
            } else {
                if (mReqTab != 0) {
                    mReqTab = 0;
                    mReqPage = 0;
                    if (mpPageCtrl != nullptr) {
                        mpPageCtrl->setCurrentPos(0, false);
                    }
                    mRank.mListCtrl.setSliderPos(0.0f, true);
                    if (mReqTab == 0) {
                        mRequestFlag = mRequestFlag | 2u;
                        requestServer();
                    }
                }
            }
        } else {
            if (mpTabCtrl->getCurrentPos() != static_cast<int>(mReqTab)) {
                mReqTab = static_cast<u32>(mpTabCtrl->getCurrentPos());
                mReqPage = 0;
                if (mpPageCtrl != nullptr) {
                    mpPageCtrl->setCurrentPos(0, false);
                }
                mRank.mListCtrl.setSliderPos(0.0f, true);
                if (mReqTab == 0) {
                    mRequestFlag = mRequestFlag | 2u;
                    requestServer();
                }
            }
        }
    } else {
        mRank.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
        if (mpTabCtrl != nullptr) {
            if (mpTabCtrl->getCurrentPos() != static_cast<int>(mReqTab)) {
                mReqTab = static_cast<u32>(mpTabCtrl->getCurrentPos());
                mReqPage = 0;
                if (mpPageCtrl != nullptr) {
                    mpPageCtrl->setCurrentPos(0, false);
                }
                mRank.mListCtrl.setSliderPos(0.0f, true);
                if (mReqTab == 0) {
                    mRequestFlag = mRequestFlag | 2u;
                    requestServer();
                }
            }
        } else {
            if (mReqTab != 0) {
                mReqTab = 0;
                mReqPage = 0;
                if (mpPageCtrl != nullptr) {
                    mpPageCtrl->setCurrentPos(0, false);
                }
                mRank.mListCtrl.setSliderPos(0.0f, true);
                if (mReqTab == 0) {
                    mRequestFlag = mRequestFlag | 2u;
                    requestServer();
                }
            }
        }
    }
    setFlowId(5u);
}

u32 uGUIRankingBoard::evCtrlDecide(cControl::Message* msg) {
    if (mFlowId != 6) {
        if (mFlowId != 4) {
            return 0;
        } else {
            s32 v1_0;
            if (mList.mListCtrl.getCtrl() == nullptr) {
                v1_0 = 0;
            } else {
                v1_0 = mList.mListCtrl.getCtrl()->getCurrentPos();
            }
            if (static_cast<unsigned int>(v1_0) >= (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 3864))) {
                return 0;
            }
            unsigned long v3_0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 3880)) + (static_cast<long>(v1_0) * 8)) + 0);
            if (v3_0 == 0) {
                return 0;
            }
            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v3_0) + 48)) != 3) {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v3_0) + 48)) != 5) {
                    return 0;
                }
            }
            if (mRank.mTotalNum == 0) {
                return 0;
            }
        }
    }
    setInputEvent(66u);
    return 0;
}

u32 uGUIRankingBoard::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIRankingBoard::evCtrlCancelForce(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUIRankingBoard::evCtrlChangeType(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

u32 uGUIRankingBoard::evCtrlPage(cControl::Message* msg) {
    setInputEvent(70u);
    return 0;
}

MtObject* uGUIRankingBoard::MyDTI::newInstance() const {
    return new (16u) uGUIRankingBoard;
}

uGUIRankingBoard::stList::stList() : mpObjPolyMaskBottom(static_cast<cGUIObjPolygon*>(nullptr)), mpObjPolyMaskCenter(static_cast<cGUIObjPolygon*>(nullptr)), mpObjPolyMaskTop(static_cast<cGUIObjPolygon*>(nullptr)), mpObjMsgNotice(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgTitleSub(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgTitle(static_cast<cGUIObjMessage*>(nullptr)), mpInstAnimFrame(static_cast<cGUIInstAnimation*>(nullptr)) {
    mPointerPos.x = MtVector2::Zero.x;
    mPointerPos.y = MtVector2::Zero.y;
    mListTop = 0.0f;
    mListOffset = 0.0f;
}

const MtDTI& uGUIRankingBoard::cListItem::getDTI() const {
    return uGUIRankingBoard::cListItem::DTI;
}

MtObject* uGUIRankingBoard::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIRankingBoard::cListItem;
}

uGUIRankingBoard::stRanking::stRanking() {
    DDON_STUB("uGUIRankingBoard::stRanking::stRanking")
    /* stub */
}

const MtDTI& uGUIRankingBoard::cRankingItem::getDTI() const {
    return uGUIRankingBoard::cRankingItem::DTI;
}

MtObject* uGUIRankingBoard::cRankingItem::MyDTI::newInstance() const {
    return new (16u) uGUIRankingBoard::cRankingItem;
}

const MtDTI& uGUIRankingBoard::cListInfo::getDTI() const {
    return uGUIRankingBoard::cListInfo::DTI;
}

MtObject* uGUIRankingBoard::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIRankingBoard::cListInfo;
}

const MtDTI& uGUIRankingBoard::cRankingInfo::getDTI() const {
    return uGUIRankingBoard::cRankingInfo::DTI;
}

MtObject* uGUIRankingBoard::cRankingInfo::MyDTI::newInstance() const {
    return new (16u) uGUIRankingBoard::cRankingInfo;
}

inline uGUIRankingBoard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRankingBoard::MyDTI uGUIRankingBoard::DTI("uGUIRankingBoard", &::uGUIBase::DTI, 8912ul, 0u, 0u);

inline uGUIRankingBoard::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRankingBoard::cListItem::MyDTI uGUIRankingBoard::cListItem::DTI("uGUIRankingBoard::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 152ul, 0u, 0u);

inline uGUIRankingBoard::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRankingBoard::cListInfo::MyDTI uGUIRankingBoard::cListInfo::DTI("uGUIRankingBoard::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 96ul, 0u, 0u);

inline uGUIRankingBoard::cRankingItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRankingBoard::cRankingItem::MyDTI uGUIRankingBoard::cRankingItem::DTI("uGUIRankingBoard::cRankingItem", &::uGUIBase::cScrollListItemBase::DTI, 184ul, 0u, 0u);

inline uGUIRankingBoard::cRankingInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRankingBoard::cRankingInfo::MyDTI uGUIRankingBoard::cRankingInfo::DTI("uGUIRankingBoard::cRankingInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

