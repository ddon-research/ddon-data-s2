// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uGUIQuestList.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cLightQuestManager.h"
#include "cNetGameServer.h"
#include "cQuestSvRequest.h"
#include "cQuestSvRequestManager.h"
#include "cQuestTask.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nQuest.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIMap.h"
#include "uGUIPopDetail01.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nGUIExt {
static const u32 QUEST_TYPE_MSG_ID[5] = {
    20,
    21,
    22,
    22,
    22,
};
}

const MtDTI& uGUIQuestList::getDTI() const {
    return uGUIQuestList::DTI;
}

void* uGUIQuestList::operator new(size_t sz, u32 align) {
    return uGUIQuestList::getAllocator()->memAlloc(sz, align, uGUIQuestList::DTI.getID());
}

__attribute__((noinline)) uGUIQuestList::~uGUIQuestList() {
    // Approximate from the ELF
    static_cast<sGUIExt*>(sGUI::getInstance())->setMapMapType(0u, 0u);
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

void uGUIQuestList::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mFlowId", &mFlowId, 1u, 0u);
}

bool uGUIQuestList::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_QUEST_LOG_GUI"), 129u, 1466062348l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIQuestList::setup() {
    DDON_STUB("uGUIQuestList::setup")
    /* stub */
}

void uGUIQuestList::kill() {
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteDataChargesHUD();
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->kill();
        mpSystemMsg = nullptr;
    }
    if (mpPopDetail != nullptr) {
        mpPopDetail->kill();
        mpPopDetail = nullptr;
    }
    if (mpMap != nullptr) {
        mpMap->kill();
        mpMap = nullptr;
    }
    this->uGUIBase::kill();
}

void uGUIQuestList::updatePtr() {
    if (mpSystemMsg != nullptr) {
        if (!mpSystemMsg->isEnable()) {
            mpSystemMsg = nullptr;
        }
    }
    if (mpPopDetail != nullptr) {
        if (!mpPopDetail->isEnable()) {
            mpPopDetail = nullptr;
        }
    }
    if (mpMap == nullptr) {
        return;
    }
    if (mpMap->isEnable()) {
        return;
    }
    mpMap = nullptr;
}

void uGUIQuestList::setupMenuItem(uGUIQuestList::stMenuIcon& menu, cGUIInstance* pInst, f32 frame) {
    menu.mpInstAnim = static_cast<cGUIInstAnimation*>(pInst);
    menu.mpObjTex = static_cast<cGUIObjTexture*>(getObjectFromId(pInst, 2u));
    menu.mpObjTexFocus = static_cast<cGUIObjTexture*>(getObjectFromId(pInst, 8u));
    menu.mpObjPolyMouseCollision = static_cast<cGUIObjPolygon*>(getObjectFromId(pInst, 7u));
    menu.mpObjNullPointer = static_cast<cGUIObjNull*>(getObjectFromId(pInst, 6u));
    if (menu.mpInstAnim == nullptr) {
        return;
    }
    menu.mpInstAnim->setCurrentFrame(frame, true);
    menu.mpInstAnim->setColorControl(0u);
}

void uGUIQuestList::setupProgressItem(uGUIQuestList::stProgress& progress, cGUIInstance* pInst, cGUIInstance* pInstHeader) {
    if (pInst != nullptr) {
        progress.mpInstAnim = static_cast<cGUIInstAnimation*>(pInst);
        setInstanceExecuteTree(pInst, true);
        setInstanceVisible(static_cast<cGUIInstance*>(progress.mpInstAnim), false);
        progress.mpObjMsg = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(progress.mpInstAnim), 7u));
        progress.mpObjMsgAdvance = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(progress.mpInstAnim), 10u));
        progress.mpObjNull = static_cast<cGUIObjNull*>(getObjectFromId(static_cast<cGUIInstance*>(progress.mpInstAnim), 21u));
        progress.mDefaultAdvanceColor.rgba = ((progress.mpObjMsgAdvance == nullptr) ? (&sGUIExt::FONT_COLOR_DEFAULT) : (&progress.mpObjMsgAdvance->mColor))->rgba;
    }
    if (pInstHeader == nullptr) {
        return;
    }
    progress.mpObjMsgHeader = static_cast<cGUIObjMessage*>(getObjectFromId(pInstHeader, 2u));
    progress.mpObjTexIcon = static_cast<cGUIObjTexture*>(getObjectFromId(pInstHeader, 3u));
}

__attribute__((weak)) void uGUIQuestList::setFlowId(u32 flow_id) {
    DDON_STUB("uGUIQuestList::setFlowId")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::moveInput() {
    DDON_STUB("uGUIQuestList::moveInput")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::moveEvent() {
    DDON_STUB("uGUIQuestList::moveEvent")
    /* stub */
}

void uGUIQuestList::updateInit() {
    if (mIsOpenPartyList) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isPartyLarge()) {
            mRequestScheduleId.mScheduleId = nQuest::INVALID_SCHEDULE_ID.mScheduleId;
            mIsOpenPartyList = false;
            setFlowId(1u);
        } else {
            if (mIsOpenPartyList) {
                mList.mToggle.setValue(static_cast<u8>(1));
                setFlowId(3u);
            } else {
                setFlowId(1u);
            }
        }
    } else {
        setFlowId(1u);
    }
    mIsOpenPartyList = false;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQuestList::updateMove);
}

__attribute__((weak)) void uGUIQuestList::updateMove() {
    DDON_STUB("uGUIQuestList::updateMove")
    /* stub */
}

void uGUIQuestList::updateExit() {
    end();
}

void uGUIQuestList::initCallback(u32 ErrorCode) {
    // Approximate from the ELF
    if (ErrorCode != 0) {
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQuestList::updateExit);
    } else {
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQuestList::updateInit);
        if (mFlowId <= 15u) {
            if (((43009ul >> static_cast<unsigned long>(mFlowId & 31u)) & 1ul) == 0) {
                if (((5120ul >> static_cast<unsigned long>(mFlowId & 31u)) & 1ul) != 0) {
                    if (mpSystemMsg != nullptr) {
                        if (!mpSystemMsg->mIsWindowActive) {
                            mpSystemMsg->setWindowActive(true);
                        }
                    }
                } else {
                    if (mFlowId == 14) {
                        if (mpMap != nullptr) {
                            if (!mpMap->mIsWindowActive) {
                                mpMap->setWindowActive(true);
                            }
                        }
                    } else {
                        setWindowActive(true);
                    }
                }
            }
        } else {
            setWindowActive(true);
        }
    }
}

__attribute__((weak)) void uGUIQuestList::setActiveQuest(bool isActive) {
    DDON_STUB("uGUIQuestList::setActiveQuest")
    /* stub */
}

void uGUIQuestList::eventAdjustTab() {
    // Approximate from the ELF
    if (mList.mListCtrl.mInfoArray.mLength != 0) {
        if ((mFlowId - 6u) <= 2u) {
            if (mpTabCtrl != nullptr) {
                if (static_cast<unsigned int>(mpTabCtrl->getCurrentPos()) <= 1) {
                    mInfo.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                    initInfo();
                }
            } else {
                mInfo.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                initInfo();
            }
            setFlowId(5u);
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 3u);
        } else {
            if (mFlowId != 2) {
                if (mFlowId == 4) {
                    if (mpTabCtrl != nullptr) {
                        if (static_cast<unsigned int>(mpTabCtrl->getCurrentPos()) <= 1) {
                            mInfo.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                            initInfo();
                        }
                    } else {
                        mInfo.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                        initInfo();
                    }
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 3u);
                } else {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 20u);
                }
            } else {
                if (mpTabCtrl != nullptr) {
                    if (static_cast<unsigned int>(mpTabCtrl->getCurrentPos()) <= 1) {
                        mInfo.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                        initInfo();
                    }
                } else {
                    mInfo.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                    initInfo();
                }
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 3u);
            }
        }
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 20u);
    }
}

__attribute__((weak)) u32 uGUIQuestList::evCtrlDecide(cControl::Message* msg) {
    DDON_STUB("uGUIQuestList::evCtrlDecide")
    return {};
}

u32 uGUIQuestList::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    this->uGUIBase::setInputEvent(67u);
    return 1;
}

u32 uGUIQuestList::evCtrlClose(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    this->uGUIBase::setInputEvent(68u);
    return 1;
}

u32 uGUIQuestList::evCtrlStart(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    this->uGUIBase::setInputEvent(69u);
    return 1;
}

__attribute__((weak)) u32 uGUIQuestList::evCtrlCheck(cControl::Message* msg) {
    DDON_STUB("uGUIQuestList::evCtrlCheck")
    return {};
}

u32 uGUIQuestList::evCtrlToggle(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 2;
    }
    if (mpListCtrl != nullptr) {
        mpListCtrl->setCurrentPos(0, false);
    }
    adjustListCursor();
    this->uGUIBase::setInputEvent(72u);
    return evCtrlcReferenceUIToggleBtnSwitch(msg);
}

__attribute__((weak)) u32 uGUIQuestList::evCtrlAdjustCursor(cControl::Message* msg) {
    DDON_STUB("uGUIQuestList::evCtrlAdjustCursor")
    return {};
}

u32 uGUIQuestList::evCtrlAdjustTab(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 3;
    }
    this->uGUIBase::setInputEvent(74u);
    return 0;
}

__attribute__((weak)) u32 uGUIQuestList::evCtrlMouseClick(cControl::Message* msg) {
    DDON_STUB("uGUIQuestList::evCtrlMouseClick")
    return {};
}

bool uGUIQuestList::evCtrlScrl(cControl::Message* msg) {
    // Approximate from the ELF
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            nGUIExt::MSG_REASON t0 = msg->reason;
            if (static_cast<unsigned int>(t0 - 37) <= 1) {
                u32 t1 = mFlowId;
                if (mpListCtrl != nullptr) {
                    mpListCtrl->setCurrentPos(1, false);
                }
                if (t1 != 2) {
                    if (t1 != 4) {
                        if (mList.mToggle.mValue != 1) {
                            setFlowId(2u);
                        } else {
                            setFlowId(4u);
                        }
                        if (t0 == nGUIExt::MOUSE_LCLICK) {
                            if (msg->pSender != nullptr) {
                                if (msg->pSender->getCurrentPos() != msg->pSender->mOldPos) {
                                    adjustListCursor();
                                    evCtrlDecide(msg);
                                } else {
                                    evCtrlAdjustCursor(msg);
                                }
                            } else {
                                evCtrlAdjustCursor(msg);
                            }
                        } else {
                            evCtrlAdjustCursor(msg);
                        }
                        return false;
                    }
                }
                return true;
            } else {
                if (t0 == nGUIExt::TRG_DOWN) {
                    if (msg->pSender->mCurrentPos == 0) {
                        msg->pSender->setCurrentPos(msg->pSender->getOldPos(), false);
                        if (mpListCtrl != nullptr) {
                            mpListCtrl->setCurrentPos(0, false);
                        }
                    }
                    evCtrlAdjustCursor(msg);
                    return false;
                } else {
                    if (t0 == nGUIExt::BTN_START) {
                        if (msg->pSender->mCurrentPos == (msg->pSender->mItemNum - 1)) {
                            msg->pSender->setCurrentPos(msg->pSender->getOldPos(), false);
                            if (mpListCtrl != nullptr) {
                                mpListCtrl->setCurrentPos(0, false);
                            }
                        }
                        evCtrlAdjustCursor(msg);
                        return false;
                    } else {
                        return true;
                    }
                }
            }
        } else {
            return true;
        }
    } else {
        return true;
    }
}

__attribute__((weak)) bool uGUIQuestList::isReleaseAnyTask() {
    DDON_STUB("uGUIQuestList::isReleaseAnyTask")
    return {};
}

__attribute__((weak)) void uGUIQuestList::clearList() {
    DDON_STUB("uGUIQuestList::clearList")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::createMyList() {
    DDON_STUB("uGUIQuestList::createMyList")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::createPartyList() {
    DDON_STUB("uGUIQuestList::createPartyList")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::createListAfter() {
    DDON_STUB("uGUIQuestList::createListAfter")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::createPartyMemberList(const cContextInstHm* pContext, s32& list_pos, u32& header_count, u32& quest_count, u32 schedule_id) {
    DDON_STUB("uGUIQuestList::createPartyMemberList")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::updateQuestActive() {
    DDON_STUB("uGUIQuestList::updateQuestActive")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::adjustListCursor() {
    DDON_STUB("uGUIQuestList::adjustListCursor")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIQuestList::setupListItem")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    DDON_STUB("uGUIQuestList::hideListItem")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::setupQuestOrderNum() {
    DDON_STUB("uGUIQuestList::setupQuestOrderNum")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::updateInfoWait() {
    DDON_STUB("uGUIQuestList::updateInfoWait")
    /* stub */
}

void uGUIQuestList::clearInfo() {
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->setCurrentPos(0, false);
    }
    mInfo.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
    setInstanceVisible(static_cast<cGUIInstance*>(mInfo.mpInstAnimEmblem), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mInfo.mRecom.mpInstAnim), false);
    if (mInfo.mScrollCtrl.mBar.mpInstance != nullptr) {
        mInfo.mScrollCtrl.mBar.mpInstance->setVisible(false);
    }
    if (mpPopDetail != nullptr) {
        mpPopDetail->setItemParam(static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr), nCharacterData::EQUIP_SLOT_TYPE_START);
    }
    mDrawItemId = 0;
    mSelectItemId = 0;
    setObjectMessage(static_cast<cGUIObject*>(mInfo.mpObjMsgTitle), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mInfo.mpObjMsgPeriod), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mInfo.mpObjMsgId), "", 0u, false);
    if (mpInfoRewardCtrl == nullptr) {
        return;
    }
    mpInfoRewardCtrl->setFocus(false);
}

__attribute__((weak)) void uGUIQuestList::initInfo() {
    DDON_STUB("uGUIQuestList::initInfo")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::setupInfo() {
    DDON_STUB("uGUIQuestList::setupInfo")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::updateEnableChangeActive(bool isInit) {
    DDON_STUB("uGUIQuestList::updateEnableChangeActive")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::setPurposeMsg(cGUIObjMessage* pObjMsg, MT_CTSTR pMsg, nQuest::SCHEDULE_ID schedule_id) {
    DDON_STUB("uGUIQuestList::setPurposeMsg")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::setupItemIcon(u32& count, u32 id, u32 num, bool isRandom, u32 boxNo) {
    DDON_STUB("uGUIQuestList::setupItemIcon")
    /* stub */
}

void uGUIQuestList::setupBonusPos(uGUIQuestList::stBonusItem& bonus, s32& bonus_pos, s32& list_pos, s32& length) {
    // Approximate from the ELF
    u32 j0;
    setInstanceVisible(static_cast<cGUIInstance*>(bonus.mpInstNull), true);
    if (bonus.mpInstNull != nullptr) {
        bonus.mpInstNull->setPositionY(static_cast<float>(bonus_pos));
    }
    if (bonus.mpObjMsgCaption != nullptr) {
        const u32 line_num = bonus.mpObjMsgCaption->getLineNum(0u);
        j0 = line_num;
    } else {
        j0 = 0;
    }
    s32 t0 = mVar.param_bonus_line_y;
    const u32 bonus_length = mVar.param_bonus_title_y;
    bonus_pos = static_cast<s32>((bonus_length + (bonus_pos)) + (j0 * t0));
    list_pos = static_cast<s32>((bonus_length + (list_pos)) + (j0 * t0));
    if (bonus.mpObjPolyLine != nullptr) {
        bonus.mpObjPolyLine->setPositionY(static_cast<float>(bonus_length + (j0 * t0)));
    }
    addInfo(static_cast<cGUIInstance*>(bonus.mpInstNull), static_cast<cGUIObject*>(nullptr), list_pos, length, false);
    bonus_pos = mVar.param_bonus_margin + (bonus_pos);
    list_pos = mVar.param_bonus_margin + (list_pos);
}

__attribute__((weak)) void uGUIQuestList::adjustInfoCursor() {
    DDON_STUB("uGUIQuestList::adjustInfoCursor")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::addInfo(cGUIInstance* pInst, cGUIObject* pObj, s32& list_pos, s32& length, bool isReward) {
    DDON_STUB("uGUIQuestList::addInfo")
    /* stub */
}

void uGUIQuestList::setupDetailItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr) {
        return;
    }
    if (pInfoBase == nullptr) {
        return;
    }
    cDetailInfo* pInfo = static_cast<cDetailInfo*>(pInfoBase);
    pItemBase->mpObjPointerTarget = pInfo->mpObjPointerTarget;
    pItemBase->mpInstPointerTarget = pInfo->mpInstPointerTarget;
}

__attribute__((weak)) void uGUIQuestList::hideDetailItem(uGUIBase::cScrollListItemBase* pItemBase) {
}

__attribute__((weak)) void uGUIQuestList::decideMenuBtn() {
    DDON_STUB("uGUIQuestList::decideMenuBtn")
    /* stub */
}

void uGUIQuestList::setupDestroy() {
    // Approximate from the ELF
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->mEndType = 0;
        mpSystemMsg->end();
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        mpSystemMsg = t0;
        t0->mMode = 2;
        t0->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 67u), -1);
        uGUISystemMsg* t1 = mpSystemMsg;
        t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
        uGUISystemMsg* t2 = mpSystemMsg;
        t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
        mpSystemMsg->setDefaultChoicePos(1, -1);
        mpSystemMsg->setCancelChoicePos(1, -1);
        sUnit* t3 = sUnit::getInstance();
        t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
    } else {
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        mpSystemMsg = t0;
        t0->mMode = 2;
        t0->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 67u), -1);
        uGUISystemMsg* t1 = mpSystemMsg;
        t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
        uGUISystemMsg* t2 = mpSystemMsg;
        t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
        mpSystemMsg->setDefaultChoicePos(1, -1);
        mpSystemMsg->setCancelChoicePos(1, -1);
        sUnit* t3 = sUnit::getInstance();
        t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
    }
    mpSystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
}

__attribute__((weak)) void uGUIQuestList::updateDestroy() {
    DDON_STUB("uGUIQuestList::updateDestroy")
    /* stub */
}

void uGUIQuestList::setupOrder() {
    // Approximate from the ELF
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->mEndType = 0;
        mpSystemMsg->end();
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        mpSystemMsg = t0;
        t0->mMode = 2;
        t0->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 68u), -1);
        uGUISystemMsg* t1 = mpSystemMsg;
        t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
        uGUISystemMsg* t2 = mpSystemMsg;
        t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
        mpSystemMsg->setDefaultChoicePos(1, -1);
        mpSystemMsg->setCancelChoicePos(1, -1);
        sUnit* t3 = sUnit::getInstance();
        t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
    } else {
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        mpSystemMsg = t0;
        t0->mMode = 2;
        t0->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 68u), -1);
        uGUISystemMsg* t1 = mpSystemMsg;
        t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
        uGUISystemMsg* t2 = mpSystemMsg;
        t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
        mpSystemMsg->setDefaultChoicePos(1, -1);
        mpSystemMsg->setCancelChoicePos(1, -1);
        sUnit* t3 = sUnit::getInstance();
        t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
    }
    mpSystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
}

__attribute__((weak)) void uGUIQuestList::updateOrder() {
    DDON_STUB("uGUIQuestList::updateOrder")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::setupMap() {
    DDON_STUB("uGUIQuestList::setupMap")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::updateDetail() {
    DDON_STUB("uGUIQuestList::updateDetail")
    /* stub */
}

bool uGUIQuestList::questListSort(const nQuest::cGUIListData* pA, const nQuest::cGUIListData* pB, u32 param) {
    // Approximate from the ELF
    u32 t0 = pA->getBaseLevel();
    if (t0 == pB->getBaseLevel()) {
        nQuest::SCHEDULE_ID frame72(pA->getScheduleId());
        u32 t2 = frame72.toU32();
        nQuest::SCHEDULE_ID frame88(pB->getScheduleId());
        u32 t3 = frame88.toU32();
        return t3 < t2;
    } else {
        u32 t4 = pA->getBaseLevel();
        return pB->getBaseLevel() < t4;
    }
}

MtObject* uGUIQuestList::MyDTI::newInstance() const {
    return new (16u) uGUIQuestList;
}

uGUIQuestList::stList::stList() {
    DDON_STUB("uGUIQuestList::stList::stList")
    /* stub */
}

const MtDTI& uGUIQuestList::cListItem::getDTI() const {
    return uGUIQuestList::cListItem::DTI;
}

inline uGUIQuestList::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestList::cListItem::MyDTI uGUIQuestList::cListItem::DTI("uGUIQuestList::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 352ul, 0u, 0u);

MtObject* uGUIQuestList::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIQuestList::cListItem;
}

uGUIQuestList::stInfo::stInfo() {
    DDON_STUB("uGUIQuestList::stInfo::stInfo")
    /* stub */
}

const MtDTI& uGUIQuestList::cListInfo::getDTI() const {
    return uGUIQuestList::cListInfo::DTI;
}

inline uGUIQuestList::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestList::cListInfo::MyDTI uGUIQuestList::cListInfo::DTI("uGUIQuestList::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

MtObject* uGUIQuestList::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIQuestList::cListInfo;
}

const MtDTI& uGUIQuestList::cDetailInfo::getDTI() const {
    return uGUIQuestList::cDetailInfo::DTI;
}

inline uGUIQuestList::cDetailInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestList::cDetailInfo::MyDTI uGUIQuestList::cDetailInfo::DTI("uGUIQuestList::cDetailInfo", &::uGUIBase::cScrollListInfoBase::DTI, 64ul, 0u, 0u);

MtObject* uGUIQuestList::cDetailInfo::MyDTI::newInstance() const {
    return new (16u) uGUIQuestList::cDetailInfo;
}

template MtTypedArray<nQuest::cGUIListData>::~MtTypedArray();

