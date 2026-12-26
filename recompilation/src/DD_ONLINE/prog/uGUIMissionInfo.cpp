// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIMissionInfo.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Quest.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cControl.h"
#include "cEndContentsManager.h"
#include "cEquipData.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "nGUIItem.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIEntryBoardInfo.h"
#include "uGUIPopDetail01.h"
#include "uGUIPopRmcQuestInfo.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIMissionInfo::getDTI() const {
    return uGUIMissionInfo::DTI;
}

void* uGUIMissionInfo::operator new(size_t sz, u32 align) {
    return uGUIMissionInfo::getAllocator()->memAlloc(sz, align, uGUIMissionInfo::DTI.getID());
}

uGUIMissionInfo::uGUIMissionInfo() : uGUIsMenuBase(1u, false) {
    mpItemHCtrl = nullptr;
    mpBtnHCtrl = nullptr;
    mpVCtrl = nullptr;
    mpButtonCtrl = nullptr;
    mpGUIRes = nullptr;
    for (u32 i = 0; i < MI_BIT_MAX; i++) {
        memset(&mTblGuide[i], 0, sizeof(mTblGuide[i]));
    }
    memset(&mDataInst, 0, sizeof(mDataInst));
    memset(&mDataObj, 0, sizeof(mDataObj));
    mpDetail = nullptr;
    mpPopBonus = nullptr;
    mItemArray.setAutoDelete(true);
    mDetailPos = MtVector4::Zero;
    mPopBonusPos = MtVector4::Zero;
    mIsCancel = false;
    mIsMemberInfo = false;
    mIsSetupComp = false;
    mIsSetupInfo = false;
    mIsLCAlignment = false;
    mIsDecide = false;
    mCaptionFrameBottom_PosY = 0.0f;
    mLv_PosY = 0.0f;
    mItemNum = 0u;
    mOldScheduleId = 0u;
    mIsEnableOrder = true;
    mIsExecuteCtrl = true;
    mIsSkipAction = false;
    mIsStandAlone = false;
    mIsGuideDetailEnable = false;
    mIsInitWindowActive = true;
    mIsSolo = false;
    mPlayType = PLAY_NONE;
    mMemberNum = 3u;
    mInvitation = false;
    clearDecideCancel();
    orBaseF(BASEF_USE_MENU_CMN | BASEF_USE_ITEM_INFO);
    setEndType(ENDTYPE_KILL);
    setArcTag(rArchiveListArray::convTagId("uGUIMissionInfo"), 0u, false);
}

uGUIMissionInfo::~uGUIMissionInfo() {
    if (mpDetail != nullptr) {
        mpDetail->kill();
        mpDetail = nullptr;
    }
    if (mpPopBonus != nullptr) {
        mpPopBonus->kill();
        mpPopBonus = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIMissionInfo::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_MISSION_INFO_GUI"), 129u, 1478682932l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(rArchiveListArray::convTagId("uGUIEntryBoard"), "RES_ID_ENTRY_BOARD_GMD", 0u);
}

__attribute__((weak)) void uGUIMissionInfo::setup() {
    DDON_STUB("uGUIMissionInfo::setup")
    /* stub */
}

void uGUIMissionInfo::move() {
    this->uGUIsMenuBase::move();
}

void uGUIMissionInfo::kill() {
    this->uGUIBase::kill();
    if (mpDetail != nullptr) {
        mpDetail->kill();
        mpDetail = nullptr;
    }
    if (mpPopBonus != nullptr) {
        mpPopBonus->kill();
        mpPopBonus = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIMissionInfo::updatePtr() {
    if (mpDetail != nullptr) {
        if (!mpDetail->isEnable()) {
            mpDetail = nullptr;
        }
    }
    if (mpPopBonus == nullptr) {
        return;
    }
    if (mpPopBonus->isEnable()) {
        return;
    }
    mpPopBonus = nullptr;
}

bool uGUIMissionInfo::isSelectDecideButton() {
    if (mpVCtrl != nullptr) {
        if (mpVCtrl->mCurrentPos != 0) {
            return false;
        }
    }
    if (mpBtnHCtrl != nullptr) {
        if (mpBtnHCtrl->mCurrentPos != 0) {
            if ((sQuestManagerExt::getInstance()->mNowCallEntryBoardContentsType == nNetSv::CONTENT_TYPE_END) && (mInvitation != true)) {
                mIsSkipAction = true;
                return true;
            }
            return false;
        }
    }
    mIsSkipAction = true;
    return true;
}

void uGUIMissionInfo::initSystem(bool focus) {
    if (mpVCtrl != nullptr) {
        if (mItemNum != 0) {
            mpVCtrl->resetItemNum(2, static_cast<const u32*>(nullptr), 0);
        } else {
            mpVCtrl->resetItemNum(1, static_cast<const u32*>(nullptr), 0);
        }
        if (mpBtnHCtrl != nullptr) {
            mpBtnHCtrl->resetItemNum(2, static_cast<const u32*>(nullptr), 0);
        }
        if (sQuestManagerExt::getInstance()->mNowCallEntryBoardContentsType == nNetSv::CONTENT_TYPE_END) {
            if (mInvitation != true) {
                if ((mPlayType & 3u) != 3) {
                    if (mpBtnHCtrl != nullptr) {
                        mpBtnHCtrl->resetItemNum(1, static_cast<const u32*>(nullptr), 0);
                    }
                }
            }
        }
        if (mpItemHCtrl != nullptr) {
            mpItemHCtrl->resetItemNum(static_cast<s32>((static_cast<int>(mItemNum) <= 0) ? 1u : mItemNum), static_cast<const u32*>(nullptr), 0);
            if (mpItemHCtrl != nullptr) {
                mpItemHCtrl->mCtrlF = mpItemHCtrl->mCtrlF | 8u;
            }
        }
        if (mpVCtrl != nullptr) {
            if (mpVCtrl->getCurrentPos() == 1) {
                eventCursorItem();
            } else {
                if (mpVCtrl->getCurrentPos() == 0) {
                    eventCursorBtn(focus);
                }
            }
        } else {
            eventCursorBtn(focus);
        }
    }
    mIsDecide = false;
    mIsCancel = false;
    mIsMemberInfo = false;
}

void uGUIMissionInfo::reStartSystem(bool focus) {
    if (mpVCtrl != nullptr) {
        if (mpVCtrl->getCurrentPos() == 1) {
            eventCursorItem();
        } else {
            if (mpVCtrl->getCurrentPos() == 0) {
                eventCursorBtn(focus);
            }
        }
    } else {
        eventCursorBtn(focus);
    }
}

void uGUIMissionInfo::setupDetailPos() {
    if (mpDetail != nullptr) {
        mpDetail->setPos(MtVector3(mDetailPos) + mPos);
    }
}

void uGUIMissionInfo::setupPopBonusPos() {
    if (mpPopBonus != nullptr) {
        mpPopBonus->setPos(MtVector3(mPopBonusPos) + mPos);
    }
}

__attribute__((weak)) void uGUIMissionInfo::moveInput() {
    DDON_STUB("uGUIMissionInfo::moveInput")
    /* stub */
}

void uGUIMissionInfo::moveEvent() {
    switch (getInputEvent() - 66u) {
        case 0:
        {
            mIsDecide = true;
            break;
        }
        case 1:
        {
            mIsCancel = true;
            break;
        }
        case 2:
        {
            if (mpVCtrl != nullptr) {
                if (mpVCtrl->getCurrentPos() == 1) {
                    eventCursorItem();
                } else {
                    if (mpVCtrl->getCurrentPos() == 0) {
                        eventCursorBtn(false);
                    }
                }
            } else {
                eventCursorBtn(false);
            }
            break;
        }
        case 3:
        {
            eventCursorBtn(false);
            break;
        }
        case 4:
        {
            eventCursorItem();
            break;
        }
        case 6:
        {
            if (mIsStandAlone) {
                mIsMemberInfo = true;
            }
            break;
        }
        case 7:
        {
            if (sMenu::getInstance()->mMenuEntryBoardItem.mpGUIMenu == nullptr) {
                if (sMenu::getInstance()->mMenuEntryBoardItem.mpRefGUI != nullptr) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sMenu::getInstance()->mMenuEntryBoardItem.mpRefGUI) + 2786) = 1;
                }
            } else {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sMenu::getInstance()->mMenuEntryBoardItem.mpGUIMenu) + 2786) = 1;
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUIMissionInfo::updateInit() {
    if (sQuestManagerExt::getInstance()->mNowCallEntryBoardContentsType == nNetSv::CONTENT_TYPE_END) {
        updateEndInfo();
    } else {
        updateCycleInfo();
    }
    updateWait();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMissionInfo::updateWait);
}

void uGUIMissionInfo::updateWait() {
    if (!mIsExecuteCtrl) {
        return;
    }
    (&mRefButtonDecide)->update();
    (&mRefButtonSolo)->update();
    (&mRefButtonCancel)->update();
    if (sQuestManagerExt::getInstance()->mNowCallEntryBoardContentsType == nNetSv::CONTENT_TYPE_END) {
        updateEndInfo();
    } else {
        updateCycleInfo();
    }
    updateItem();
    updateCharges();
    updateDetail();
    if (mIsGuideDetailEnable) {
        if (mIsStandAlone) {
            mGuide.setDispBit(3u);
        } else {
            mGuide.setDispBit(2u);
        }
    } else {
        if (mIsStandAlone) {
            mGuide.setDispBit(1u);
        } else {
            mGuide.setDispBit(0u);
        }
    }
    mGuide.uGUIBase::cReferenceUIBtnGuide::update();
}

void uGUIMissionInfo::updateDetail() {
    // Approximate from the ELF
    if (mpDetail == nullptr) {
        return;
    } else {
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpDetail) + 17) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpDetail) + 17)) & 251;
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpDetail) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpDetail) + 16) = t0 & 0xFFFFBFFFu;
        if ((t0 & 18439u) == 18434) {
            mpDetail->callbackChangeVisibleTrueToFalse();
        }
    }
    if (mpItemHCtrl != nullptr) {
        if (mpItemHCtrl->isMouseOver()) {
            s32 t1 = mpItemHCtrl->getMouseOverClickVol();
            if (t1 > -1) {
                if (t1 < mpItemHCtrl->mItemNum) {
                    rItemList::rItemParam* t2 = sItemManager::getInstance()->getItemParam(mMissionInfo.mItemID[t1]);
                    if (t2 != nullptr) {
                        mpDetail->setItemParam(static_cast<cItemParam*>(nullptr), t2, nCharacterData::EQUIP_SLOT_TYPE_START);
                        unsigned int t3 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpDetail) + 16);
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpDetail) + 16) = t3 | 16384u;
                        if ((t3 & 18439u) == 18434) {
                            if (((t3 | 16384u) & 18439u) != 18434) {
                                mpDetail->callbackChangeVisibleTrueToFalse();
                            }
                        }
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpDetail) + 16) = (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpDetail) + 16)) | 1024u;
                    }
                    if (static_cast<int>(mpDetail->mRefPageDot.mDispPageNum) <= 1) {
                        goto region_b1e584;
                    } else {
                        if (mpDetail->isVisible()) {
                            mIsGuideDetailEnable = true;
                            return;
                        } else {
                            goto region_b1e584;
                        }
                    }
                }
            }
        }
    }
    s32 v4_0;
    if (mpVCtrl == nullptr) {
        v4_0 = 0;
    } else {
        v4_0 = mpVCtrl->getCurrentPos();
    }
    s32 v5_1;
    if (mpItemHCtrl == nullptr) {
        v5_1 = 0;
    } else {
        v5_1 = mpItemHCtrl->mCurrentPos;
    }
    if (v4_0 != 1) {
        return;
    }
    if (!isWindowActive()) {
        return;
    }
    rItemList::rItemParam* t4;
    t4 = sItemManager::getInstance()->getItemParam(mMissionInfo.mItemID[v5_1]);
    if (t4 != nullptr) {
        mpDetail->setItemParam(static_cast<cItemParam*>(nullptr), t4, nCharacterData::EQUIP_SLOT_TYPE_START);
        unsigned int t5 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpDetail) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpDetail) + 16) = t5 | 16384u;
        if ((t5 & 18439u) == 18434) {
            if (((t5 | 16384u) & 18439u) != 18434) {
                mpDetail->callbackChangeVisibleTrueToFalse();
            }
        }
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpDetail) + 16) = (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpDetail) + 16)) | 1024u;
    }
    if (static_cast<int>(mpDetail->mRefPageDot.mDispPageNum) > 1) {
        if (mpDetail->isVisible()) {
            mIsGuideDetailEnable = true;
            return;
        }
    }
    region_b1e584:;
    mIsGuideDetailEnable = false;
}

__attribute__((weak)) void uGUIMissionInfo::settingItemInit(f32 offset) {
    DDON_STUB("uGUIMissionInfo::settingItemInit")
    /* stub */
}

void uGUIMissionInfo::updateItem() {
    if (mItemArray.mLength != 0) {
        for (unsigned int i0_8 = 0;;) {
            static_cast<cItem*>(mItemArray.getBuffer()[static_cast<int>(i0_8)])->mRefItem.uGUIBase::cReferenceUIIconItem::update();
            MtObject* t0 = mItemArray.getBuffer()[static_cast<int>(i0_8)];
            if (i0_8 < mItemNum) {
                if (static_cast<cItem*>(t0)->mRefItem.mpInstances.elems[0] != nullptr) {
                    static_cast<cItem*>(t0)->mRefItem.mpInstances.elems[0]->cGUIInstance::setVisible(true);
                }
                if (static_cast<cItem*>(t0)->mRefItem.mpInstances.elems[1] != nullptr) {
                    static_cast<cItem*>(t0)->mRefItem.mpInstances.elems[1]->cGUIInstance::setVisible(true);
                }
                if (static_cast<cItem*>(t0)->mRefItem.mpInstances.elems[2] != nullptr) {
                    static_cast<cItem*>(t0)->mRefItem.mpInstances.elems[2]->cGUIInstance::setVisible(true);
                }
            } else {
                if (static_cast<cItem*>(t0)->mRefItem.mpInstances.elems[0] != nullptr) {
                    static_cast<cItem*>(t0)->mRefItem.mpInstances.elems[0]->cGUIInstance::setVisible(false);
                }
                if (static_cast<cItem*>(t0)->mRefItem.mpInstances.elems[1] != nullptr) {
                    static_cast<cItem*>(t0)->mRefItem.mpInstances.elems[1]->cGUIInstance::setVisible(false);
                }
                if (static_cast<cItem*>(t0)->mRefItem.mpInstances.elems[2] != nullptr) {
                    static_cast<cItem*>(t0)->mRefItem.mpInstances.elems[2]->cGUIInstance::setVisible(false);
                }
            }
            if ((i0_8 + 1u) < mItemArray.mLength) {
                i0_8 += 1u;
            } else {
                break;
            }
        }
    }
}

void uGUIMissionInfo::updateCharges() {
    if (mpPopBonus == nullptr) {
        return;
    }
    if (mpDetail != nullptr && mpDetail->isVisible()) {
        mpPopBonus->setDraw(false);
        return;
    }
    if (mpPopBonus->isAttachedResource()) {
        mpPopBonus->setDraw(true);
        if (sQuestManagerExt::getInstance()->mNowCallEntryBoardContentsType == nNetSv::CONTENT_TYPE_END) {
            mpPopBonus->setScheduleId(nQuest::SCHEDULE_ID(mOldScheduleId), nQuest::QUEST_TYPE_END_CONTENTS);
        } else {
            mpPopBonus->setScheduleId(nQuest::SCHEDULE_ID(mOldScheduleId), sQuestManagerExt::getInstance()->getCycleContentsQuestType(nQuest::SCHEDULE_ID(mOldScheduleId)));
        }
    }
}

__attribute__((weak)) void uGUIMissionInfo::updateCycleInfo() {
    DDON_STUB("uGUIMissionInfo::updateCycleInfo")
    /* stub */
}

__attribute__((weak)) void uGUIMissionInfo::updateEndInfo() {
    DDON_STUB("uGUIMissionInfo::updateEndInfo")
    /* stub */
}

void uGUIMissionInfo::addStrOrderCondition(MtString& str, MT_CTSTR addStr, bool enableCondition) {
    MtString work;
    if (enableCondition) {
        work.format("%s\n", addStr);
    } else {
        work.format("<COL %02x%02x%02x>%s</COL>\n", 170, 20, 20, addStr);
    }
    str += work;
}

u32 uGUIMissionInfo::evCtrlDecide(cControl::Message* msg) {
    if (mpVCtrl != nullptr && mpVCtrl->getCurrentPos() == 0) {
        mIsSolo = false;
        if (sQuestManagerExt::getInstance()->mNowCallEntryBoardContentsType == nNetSv::CONTENT_TYPE_END && mInvitation != true) {
            if (mpBtnHCtrl != nullptr && mpBtnHCtrl->getCurrentPos() == 1) {
                mIsSolo = true;
            } else if (!(mPlayType & 1)) {
                mIsSolo = true;
            }
        }
        if (mpBtnHCtrl == nullptr || mpBtnHCtrl->getCurrentPos() == 0 || mIsSolo) {
            if (!mIsEnableOrder) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 464), 1, nullptr, nullptr, 0, 0, true);
                return 0;
            }
        }
        setInputEvent(INPUTEVENT_START);
    } else if (msg != nullptr) {
        msg->changeSE = 0;
    }
    return 0;
}

u32 uGUIMissionInfo::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIMissionInfo::evCtrlCursorV(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUIMissionInfo::evCtrlCursorBtn(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

u32 uGUIMissionInfo::evCtrlCursorItem(cControl::Message* msg) {
    setInputEvent(70u);
    return 0;
}

u32 uGUIMissionInfo::evCtrlItemClick(cControl::Message* msg) {
    setWindowActive(true);
    if (eventCheckWindow()) {
        return 0;
    }
    if (mpVCtrl != nullptr) {
        if (mpVCtrl->getCurrentPos() == ITEM_MENU) {
            setInputEvent(INPUTEVENT_ADJUST_CURSOR_ITEM);
            if (!mpVCtrl->isDiifPos() && !mpItemHCtrl->isDiifPos() && msg != nullptr) {
                msg->changeSE = 0;
            }
            return 0;
        }
        mpVCtrl->setCurrentPos(ITEM_MENU, false);
    }
    setInputEvent(INPUTEVENT_ADJUST_CURSOR_V);
    return 0;
}

u32 uGUIMissionInfo::evCtrlOver(cControl::Message* msg) {
    return 0;
}

u32 uGUIMissionInfo::evCtrlBtnClick(cControl::Message* msg) {
    setWindowActive(true);
    if (mpVCtrl != nullptr) {
        if (mpVCtrl->mCurrentPos != 0) {
            mpVCtrl->setCurrentPos(0, false);
            if (mpVCtrl == nullptr) {
                goto region_b1c3da;
            } else {
                if (mpVCtrl->getCurrentPos() == 1) {
                    eventCursorItem();
                    goto region_b1c3e4;
                } else {
                    if (mpVCtrl->getCurrentPos() != 0) {
                        goto region_b1c3e4;
                    } else {
                        goto region_b1c3da;
                    }
                }
            }
        }
    }
    if (mpBtnHCtrl == nullptr) {
        goto region_b1c3e4;
    } else {
        if (mpBtnHCtrl->getCurrentPos() == mpBtnHCtrl->mOldPos) {
            goto region_b1c3e4;
        }
    }
    region_b1c3da:;
    eventCursorBtn(false);
    region_b1c3e4:;
    uGUIBase* v3_0;
    if (sMenu::getInstance()->mMenuEntryBoardItem.mpGUIMenu != nullptr) {
        v3_0 = sMenu::getInstance()->mMenuEntryBoardItem.mpGUIMenu;
    } else {
        if (sMenu::getInstance()->mMenuEntryBoardItem.mpRefGUI == nullptr) {
            goto region_b1c425;
        }
        v3_0 = sMenu::getInstance()->mMenuEntryBoardItem.mpRefGUI;
    }
    if (static_cast<uGUIEntryBoardInfo*>(v3_0)->getProc() != uGUIEntryBoardInfo::PR_POPUP) {
        if (static_cast<uGUIEntryBoardInfo*>(v3_0)->getProc() == uGUIEntryBoardInfo::PR_SELECT) {
            setInputEvent(73u);
            return 0;
        }
    } else {
        return 0;
    }
    region_b1c425:;
    if (static_cast<unsigned int>(msg->mouse_hit_id) <= 1) {
        evCtrlDecide(msg);
    }
    return 0;
}

u32 uGUIMissionInfo::evCtrlChkout(cControl::Message* msg) {
    if (mIsStandAlone) {
        setInputEvent(72u);
    } else {
        if (msg != nullptr) {
            msg->changeSE = 0;
        }
    }
    return 0;
}

void uGUIMissionInfo::eventCursorBtn(bool noneFocus) {
    for (u32 i = 0; i < 7; i++) {
        mItemArray.at(i)->mRefItem.setFocus(false);
    }
    mRefButtonDecide.setEnable(mIsEnableOrder);
    mRefButtonSolo.setEnable(mIsEnableOrder);
    mRefButtonDecide.setFocus(false);
    mRefButtonSolo.setFocus(false);
    mRefButtonCancel.setFocus(false);
    if (!noneFocus) {
        u32 pos = 0;
        if (mpBtnHCtrl != nullptr) {
            pos = mpBtnHCtrl->getCurrentPos();
        }
        switch (pos) {
            case 0:
                mRefButtonDecide.setFocus(true);
                setWindowActive(true);
                break;
            case 1:
                if (sQuestManagerExt::getInstance()->mNowCallEntryBoardContentsType == 4 && mInvitation != true) {
                    mRefButtonSolo.setFocus(true);
                } else {
                    mRefButtonCancel.setFocus(true);
                }
                break;
        }
        mIsSkipAction = true;
    }
}

void uGUIMissionInfo::eventCursorItem() {
    for (u32 i = 0; i < 7; i++) {
        mItemArray.at(i)->mRefItem.setFocus(false);
    }
    mRefButtonDecide.setEnable(mIsEnableOrder);
    mRefButtonSolo.setEnable(mIsEnableOrder);
    mRefButtonDecide.setFocus(false);
    mRefButtonSolo.setFocus(false);
    mRefButtonCancel.setFocus(false);
    u32 pos = 0;
    if (mpItemHCtrl != nullptr) {
        pos = mpItemHCtrl->getCurrentPos();
    }
    if (pos < 7) {
        mItemArray.at(pos)->mRefItem.setFocus(true);
    }
}

inline uGUIMissionInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMissionInfo::MyDTI uGUIMissionInfo::DTI("uGUIMissionInfo", &::uGUIsMenuBase::DTI, 5264ul, 0u, 0u);

MtObject* uGUIMissionInfo::MyDTI::newInstance() const {
    return new (16u) uGUIMissionInfo;
}

const MtDTI& uGUIMissionInfo::cItem::getDTI() const {
    return uGUIMissionInfo::cItem::DTI;
}

inline uGUIMissionInfo::cItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMissionInfo::cItem::MyDTI uGUIMissionInfo::cItem::DTI("uGUIMissionInfo::cItem", &::MtObject::DTI, 432ul, 0u, 0u);

MtObject* uGUIMissionInfo::cItem::MyDTI::newInstance() const {
    return new (16u) uGUIMissionInfo::cItem;
}

template MtTypedArray<uGUIMissionInfo::cItem>::~MtTypedArray();

