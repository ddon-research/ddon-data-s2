// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uGUIWarehouseSelect.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cContextInstance.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIStorageEx.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIWarehouseSelect::getDTI() const {
    return uGUIWarehouseSelect::DTI;
}

uGUIWarehouseSelect::~uGUIWarehouseSelect() {
    // Approximate from the ELF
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

void uGUIWarehouseSelect::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIWarehouseSelect::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_TOPSEL_GUI"), 129u, 1476264485l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIWarehouseSelect::setup() {
    DDON_STUB("uGUIWarehouseSelect::setup")
    /* stub */
}

void uGUIWarehouseSelect::kill() {
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
    if (mpMenu != nullptr) {
        mpMenu->mEndType = 0;
        mpMenu->end();
    }
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->kill();
        mpSystemMsg = nullptr;
    }
    this->uGUIBase::kill();
}

void uGUIWarehouseSelect::move() {
    this->uGUIBase::move();
}

void uGUIWarehouseSelect::updatePtr() {
    if (mpMenu != nullptr) {
        if (!mpMenu->isEnable()) {
            mpMenu = nullptr;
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

__attribute__((weak)) void uGUIWarehouseSelect::setFlowId(u32 flow_id) {
    DDON_STUB("uGUIWarehouseSelect::setFlowId")
    /* stub */
}

void uGUIWarehouseSelect::moveInput() {
    if (mFlowId != 2) {
        if (mFlowId == 1) {
            mClose.execute();
            if (mpListCtrl != nullptr) {
                mpListCtrl->execute();
            }
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->execute();
            }
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->execute();
            }
        }
    } else {
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->execute();
        }
    }
}

__attribute__((weak)) void uGUIWarehouseSelect::moveEvent() {
    DDON_STUB("uGUIWarehouseSelect::moveEvent")
    /* stub */
}

__attribute__((weak)) void uGUIWarehouseSelect::updateMove() {
    DDON_STUB("uGUIWarehouseSelect::updateMove")
    /* stub */
}

void uGUIWarehouseSelect::updateExit() {
    end();
}

void uGUIWarehouseSelect::setBtnFocus(u32 index) {
    if (mMain.mButton[0].mIsEnable) {
        setSequenceId(mMain.mButton[0].mpInstAnim, static_cast<u32>((index == 0) ? 4 : 1), true);
    } else {
        setSequenceId(mMain.mButton[0].mpInstAnim, (index == 0) ? 0xF4243u : 7u, true);
    }
    if (mMain.mButton[1].mIsEnable) {
        setSequenceId(mMain.mButton[1].mpInstAnim, static_cast<u32>((index == 1) ? 4 : 1), true);
    } else {
        setSequenceId(mMain.mButton[1].mpInstAnim, (index == 1) ? 0xF4243u : 7u, true);
    }
    if (mMain.mButton[2].mIsEnable) {
        setSequenceId(mMain.mButton[2].mpInstAnim, static_cast<u32>((index == 2) ? 4 : 1), true);
    } else {
        setSequenceId(mMain.mButton[2].mpInstAnim, (index == 2) ? 0xF4243u : 7u, true);
    }
    if (mMain.mButton[3].mIsEnable) {
        setSequenceId(mMain.mButton[3].mpInstAnim, static_cast<u32>((index == 3) ? 4 : 1), true);
    } else {
        setSequenceId(mMain.mButton[3].mpInstAnim, (index == 3) ? 0xF4243u : 7u, true);
    }
}

void uGUIWarehouseSelect::setupCharaSelect() {
    // Approximate from the ELF
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->mEndType = 0;
        mpSystemMsg->end();
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        mpSystemMsg = cGUIUtility::createPawnSelectDialog(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 5u), mPawnId);
        sUnit* t0 = sUnit::getInstance();
        t0->addBottom(static_cast<MOVE_LINE>(t0->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
    } else {
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        mpSystemMsg = cGUIUtility::createPawnSelectDialog(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 5u), mPawnId);
        sUnit* t0 = sUnit::getInstance();
        t0->addBottom(static_cast<MOVE_LINE>(t0->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
    }
    mpSystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
}

void uGUIWarehouseSelect::updateCharaSelect() {
    // Approximate from the ELF
    if (mpSystemMsg != nullptr) {
        if (mpSystemMsg->mResult == RESULT_EXIT) {
            mPawnId = 0;
            const s32 select = mpSystemMsg->getChoicePos(-1);
            if (select != 0) {
                if (select > 0) {
                    if (static_cast<unsigned int>(select - 1) < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength) {
                        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mpArray[static_cast<unsigned int>(select - 1)] != nullptr) {
                            mPawnId = static_cast<u32>(static_cast<cPawnListParam*>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mpArray[static_cast<unsigned int>(select - 1)])->m_nPawnId);
                            setFlowId(4u);
                        } else {
                            setFlowId(1u);
                        }
                    } else {
                        setFlowId(1u);
                    }
                } else {
                    setFlowId(1u);
                }
            } else {
                setFlowId(4u);
            }
            if (mpSystemMsg != nullptr) {
                mpSystemMsg->mEndType = 0;
                mpSystemMsg->end();
            }
            mpSystemMsg = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        }
    } else {
        mPawnId = 0;
        setFlowId(1u);
        if (mpSystemMsg != nullptr) {
            mpSystemMsg->mEndType = 0;
            mpSystemMsg->end();
        }
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
    }
}

__attribute__((weak)) void uGUIWarehouseSelect::setupMenu() {
    DDON_STUB("uGUIWarehouseSelect::setupMenu")
    /* stub */
}

void uGUIWarehouseSelect::updateMenu() {
    // Approximate from the ELF
    if (mpListCtrl != nullptr) {
        const u32 select = mpListCtrl->getCurrentPos();
        if (select != 3) {
            if (select <= 2u) {
                if (mpMenu != nullptr) {
                    if (mpMenu->mResult == RESULT_EXIT) {
                        mpMenu->mEndType = 0;
                        mpMenu = nullptr;
                        setFlowId(1u);
                        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
                        if ((t0 & 18439u) == 18434) {
                            if (((t0 | 2048u) & 18439u) != 18434) {
                                callbackChangeVisibleTrueToFalse();
                            }
                        }
                    }
                } else {
                    setFlowId(1u);
                    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
                    if ((t0 & 18439u) == 18434) {
                        if (((t0 | 2048u) & 18439u) != 18434) {
                            callbackChangeVisibleTrueToFalse();
                        }
                    }
                }
            }
        } else {
            if (sMenu::getInstance()->mMenuDispStatus.moveDispStatus() == nMenu::MENU_RET_EXIT) {
                setFlowId(3u);
                unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
                if ((t0 & 18439u) == 18434) {
                    if (((t0 | 2048u) & 18439u) != 18434) {
                        callbackChangeVisibleTrueToFalse();
                    }
                }
            }
        }
    } else {
        if (mpMenu != nullptr) {
            if (mpMenu->mResult == RESULT_EXIT) {
                mpMenu->mEndType = 0;
                mpMenu = nullptr;
                setFlowId(1u);
                unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
                if ((t0 & 18439u) == 18434) {
                    if (((t0 | 2048u) & 18439u) != 18434) {
                        callbackChangeVisibleTrueToFalse();
                    }
                }
            }
        } else {
            setFlowId(1u);
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
            if ((t0 & 18439u) == 18434) {
                if (((t0 | 2048u) & 18439u) != 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
            }
        }
    }
}

u32 uGUIWarehouseSelect::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(66u);
    return 1;
}

u32 uGUIWarehouseSelect::evCtrlCancel(cControl::Message* msg) {
    if (mFlowId == 1) {
        if (msg != nullptr) {
            msg->changeSE = 10;
        }
    }
    setInputEvent(67u);
    return 1;
}

u32 uGUIWarehouseSelect::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 1;
    }
    setInputEvent(68u);
    return 1;
}

u32 uGUIWarehouseSelect::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(66u);
    return 1;
}

inline uGUIWarehouseSelect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIWarehouseSelect::MyDTI uGUIWarehouseSelect::DTI("uGUIWarehouseSelect", &::uGUIBase::DTI, 2848ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIWarehouseSelect::MyDTI::newInstance() const {
    DDON_STUB("uGUIWarehouseSelect::MyDTI::newInstance")
    return nullptr;
}

