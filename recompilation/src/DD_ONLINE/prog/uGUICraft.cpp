// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUICraft.h"
#include "Protocol/PacketData/Common.h"
#include "Protocol/PacketData/Craft.h"
#include "Protocol/PacketData/Item.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Pawn.h"
#include "Protocol/UserSession/S2C.h"
#include "cCharacterData.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cControl.h"
#include "cCraftRecipe.h"
#include "cEfcHandle.h"
#include "cEquipData.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cItemParam.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../XFramework/nGUI.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "nGUIItem.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rCraftCapPass.h"
#include "rCraftRecipe.h"
#include "rEffectProvider.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "../../XFramework/rSoundRequest.h"
#include "sChat.h"
#include "sContextManager.h"
#include "sCraftManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sMain.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "sWorkRate.h"
#include "../../XFramework/uCoord.h"
#include "uEffect2DExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIAnnounce.h"
#include "uGUIBase.h"
#include "uGUIPopCmd01.h"
#include "uGUIPopCraftDetail.h"
#include "uGUIPopDetail01.h"
#include "uGUIPopFilter.h"
#include "uGUIPopNumber01.h"
#include "uGUIPopTopSel.h"
#include "uGUIQueueAnnounce.h"
#include "uGUIQueueAnnounceLvUp.h"
#include "uGUISystemMsg.h"
#include "../../XFramework/uScreenSpace.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const s32 status_frame[7] = {
    0,
    0,
    1,
    2,
    3,
    4,
    5,
};

static const u32 wep_id_table[12] = {
    1,
    2,
    7,
    11,
    4,
    5,
    6,
    12,
    9,
    3,
    8,
    13,
};

static const u32 armor_id_table[10] = {
    3,
    4,
    6,
    7,
    5,
    8,
    9,
    11,
    10,
    12,
};

static const u32 upgrade_armor_id_table[8] = {
    3,
    4,
    6,
    7,
    5,
    8,
    9,
    12,
};

static const u32 crest_wep_id_table[10] = {
    1,
    7,
    11,
    4,
    6,
    12,
    9,
    3,
    8,
    13,
};

static const u32 crest_armor_id_table[5] = {
    3,
    4,
    6,
    7,
    12,
};

static const u32 color_category_table[7] = {
    2,
    3,
    7,
    6,
    5,
    4,
    8,
};

static const s32 sv_status_frame[7] = {
    0,
    3,
    2,
    5,
    5,
    4,
    0,
};

static const u32 skill_name[5] = {
    33,
    34,
    35,
    36,
    37,
};

static const u32 color_text_table[8] = {
    186,
    187,
    188,
    189,
    190,
    191,
    192,
    185,
};

static const u32 use_item_cate_name[7] = {
    164,
    165,
    166,
    167,
    168,
    169,
    170,
};

static const u32 material_cate_name[8] = {
    171,
    172,
    173,
    174,
    175,
    176,
    214,
    206,
};

const MtDTI& uGUICraft::getDTI() const {
    return uGUICraft::DTI;
}

uGUICraft::~uGUICraft() {
    if (mpEffectRes != nullptr) {
        mpEffectRes->release();
        mpEffectRes = nullptr;
    }
    if (mpSeRes != nullptr) {
        mpSeRes->release();
        mpSeRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGMDMenuRes != nullptr) {
        mpGMDMenuRes->release();
        mpGMDMenuRes = nullptr;
    }
    if (mpGMDParamRes != nullptr) {
        mpGMDParamRes->release();
        mpGMDParamRes = nullptr;
    }
    if (mpGUIResLvUp != nullptr) {
        mpGUIResLvUp->release();
        mpGUIResLvUp = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->clearSpUIF(sGUIExt::SPUIF_CRAFT);
}

void uGUICraft::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUICraft::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CRAFT_GUI"), 129u, 1472801561l))) == nullptr) {
            return false;
        }
    }
    if (mpEffectRes == nullptr) {
        if ((mpEffectRes = static_cast<rEffectProvider*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_P_UI003_EPV"), 129u, 0l))) == nullptr) {
            return false;
        }
    }
    if (mpGUIResLvUp == nullptr) {
        if ((mpGUIResLvUp = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_JOB_LV_UP_GUI"), 129u, 0l))) == nullptr) {
            return false;
        }
    }
    if (mpGMDRes == nullptr) {
        if ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GMD"), 129u, 0l))) == nullptr) {
            return false;
        }
    }
    if (mpGMDMenuRes == nullptr) {
        if ((mpGMDMenuRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_MENU_COMMON_GMD"), 129u, 0l))) == nullptr) {
            return false;
        }
    }
    if (mpGMDParamRes == nullptr) {
        if ((mpGMDParamRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_PARAMETER_GMD"), 129u, 0l))) == nullptr) {
            return false;
        }
    }
    if (mpSeRes == nullptr) {
        if ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_CRAFT_SRQR"), 129u, 0l))) == nullptr) {
            return false;
        }
    }
    return true;
}

__attribute__((weak)) void uGUICraft::setup() {
    DDON_STUB("uGUICraft::setup")
    /* stub */
}

void uGUICraft::kill() {
    static_cast<sGUIExt*>(sGUI::getInstance())->clearRequestPawnContext();
    if (mpGUIPopCmd != nullptr) {
        mpGUIPopCmd->kill();
        mpGUIPopCmd = nullptr;
    }
    if (mpNumSelect != nullptr) {
        mpNumSelect->kill();
        mpNumSelect = nullptr;
    }
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->kill();
        mpSystemMsg = nullptr;
    }
    if (mpAnnounce != nullptr) {
        mpAnnounce->kill();
        mpAnnounce = nullptr;
    }
    if (mpLvUp != nullptr) {
        mpLvUp->kill();
        mpLvUp = nullptr;
    }
    if (mpDetail != nullptr) {
        mpDetail->kill();
        mpDetail = nullptr;
    }
    if (mpCraftDetail != nullptr) {
        mpCraftDetail->kill();
        mpCraftDetail = nullptr;
    }
    if (mpTopSel != nullptr) {
        mpTopSel->kill();
        mpTopSel = nullptr;
    }
    if (mpScreenSpace != nullptr) {
        mpScreenSpace->kill();
        mpScreenSpace = nullptr;
    }
    if (mpPopFilter != nullptr) {
        mpPopFilter->kill();
        mpPopFilter = nullptr;
    }
    this->uGUIBase::kill();
}

void uGUICraft::updatePtr() {
    if (mpGUIPopCmd != nullptr) {
        if (!mpGUIPopCmd->isEnable()) {
            mpGUIPopCmd = nullptr;
        }
    }
    if (mpNumSelect != nullptr) {
        if (!mpNumSelect->isEnable()) {
            mpNumSelect = nullptr;
        }
    }
    if (mpSystemMsg != nullptr) {
        if (!mpSystemMsg->isEnable()) {
            mpSystemMsg = nullptr;
        }
    }
    if (mpAnnounce != nullptr) {
        if (!mpAnnounce->isEnable()) {
            mpAnnounce = nullptr;
        }
    }
    if (mpLvUp != nullptr) {
        if (!mpLvUp->isEnable()) {
            mpLvUp = nullptr;
        }
    }
    if (mpDetail != nullptr) {
        if (!mpDetail->isEnable()) {
            mpDetail = nullptr;
        }
    }
    if (mpCraftDetail != nullptr) {
        if (!mpCraftDetail->isEnable()) {
            mpCraftDetail = nullptr;
        }
    }
    if (mpTopSel != nullptr) {
        if (!mpTopSel->cUnit::isEnable()) {
            mpTopSel = nullptr;
        }
    }
    if (mpScreenSpace != nullptr) {
        if (!mpScreenSpace->isEnable()) {
            mpScreenSpace = nullptr;
        }
    }
    if (mpPopFilter != nullptr) {
        if (!mpPopFilter->isEnable()) {
            mpPopFilter = nullptr;
        }
    }
}

__attribute__((weak)) void uGUICraft::setFlowId(u32 flow_id) {
    DDON_STUB("uGUICraft::setFlowId")
    /* stub */
}

void uGUICraft::setEnableOrder(bool isEnable) {
    // Approximate from the ELF
    if (mRecipeType == 0) {
        if (mpCraftDetail != nullptr) {
            if (mpCraftDetail->isEnoughGold()) {
                if (!mpCraftDetail->mIsEnoughMaterial) {
                    if (!mOrder.mIsEnoughCraftCount) {
                    }
                    if (mOrder.mButton[0].mIsEnable) {
                        mOrder.mButton[0].setEnable(false);
                        (&mOrder.mButton[0])->setFocus((&mOrder.mButton[0])->isFocus());
                    }
                } else {
                    if (!mOrder.mIsEnoughCraftCount) {
                        if (mOrder.mButton[0].mIsEnable) {
                            mOrder.mButton[0].setEnable(false);
                            (&mOrder.mButton[0])->setFocus((&mOrder.mButton[0])->isFocus());
                        }
                    } else {
                        if (mOrder.mButton[0].mIsEnable != isEnable) {
                            mOrder.mButton[0].setEnable(isEnable);
                            (&mOrder.mButton[0])->setFocus((&mOrder.mButton[0])->isFocus());
                        }
                    }
                }
            } else {
                if (!mOrder.mIsEnoughCraftCount) {
                }
                if (mOrder.mButton[0].mIsEnable) {
                    mOrder.mButton[0].setEnable(false);
                    (&mOrder.mButton[0])->setFocus((&mOrder.mButton[0])->isFocus());
                }
            }
        } else {
            if (!mOrder.mIsEnoughCraftCount) {
                if (mOrder.mButton[0].mIsEnable) {
                    mOrder.mButton[0].setEnable(false);
                    (&mOrder.mButton[0])->setFocus((&mOrder.mButton[0])->isFocus());
                }
            } else {
                if (mOrder.mButton[0].mIsEnable != isEnable) {
                    mOrder.mButton[0].setEnable(isEnable);
                    (&mOrder.mButton[0])->setFocus((&mOrder.mButton[0])->isFocus());
                }
            }
        }
    } else {
        if (mOrder.mButton[0].mIsEnable != isEnable) {
            mOrder.mButton[0].setEnable(isEnable);
            (&mOrder.mButton[0])->setFocus((&mOrder.mButton[0])->isFocus());
        }
    }
}

void uGUICraft::adjustScale() {
    // Approximate from the ELF
    float t0 = 1.0f;
    const f32 fScaleRate = getScaleForDefaultResolution(t0);
    cGUIInstNull* t1 = mpInstNullBase;
    if (t1 != nullptr) {
        t1->setScaleX(fScaleRate);
        t1->setScaleY(fScaleRate);
        t1->setScaleZ(fScaleRate);
        cGUIInstance* t3 = getInstance(5u, false);
        MtVector2 frame48(uGUIBase::getInstanceScreenPos(t3, mPos));
        f32 t5 = frame48.x;
        f32 t6 = frame48.y;
        uGUIPopCraftDetail* t7 = mpCraftDetail;
        if (t7 != nullptr) {
            t7->mPos.x = t5;
            t7->mPos.y = t6;
            t7->mPos.z = 0.0f;
            t7->mPos.pad_ = 0.0f;
            uGUIPopDetail01* t8 = mpDetail;
            if (t8 != nullptr) {
                t8->mPos.x = t5;
                t8->mPos.y = t6;
                t8->mPos.z = 0.0f;
                t8->mPos.pad_ = 0.0f;
            }
        } else {
            uGUIPopDetail01* t8 = mpDetail;
            if (t8 != nullptr) {
                t8->mPos.x = t5;
                t8->mPos.y = t6;
                t8->mPos.z = 0.0f;
                t8->mPos.pad_ = 0.0f;
            }
        }
    } else {
        cGUIInstance* t3 = getInstance(5u, false);
        MtVector2 frame48(uGUIBase::getInstanceScreenPos(t3, mPos));
        f32 t5 = frame48.x;
        f32 t6 = frame48.y;
        uGUIPopCraftDetail* t7 = mpCraftDetail;
        if (t7 != nullptr) {
            t7->mPos.x = t5;
            t7->mPos.y = t6;
            t7->mPos.z = 0.0f;
            t7->mPos.pad_ = 0.0f;
            uGUIPopDetail01* t8 = mpDetail;
            if (t8 != nullptr) {
                t8->mPos.x = t5;
                t8->mPos.y = t6;
                t8->mPos.z = 0.0f;
                t8->mPos.pad_ = 0.0f;
            }
        } else {
            uGUIPopDetail01* t8 = mpDetail;
            if (t8 != nullptr) {
                t8->mPos.x = t5;
                t8->mPos.y = t6;
                t8->mPos.z = 0.0f;
                t8->mPos.pad_ = 0.0f;
            }
        }
    }
}

void uGUICraft::moveInput() {
    if (mIsSkipExecute) {
        mIsSkipExecute = false;
        return;
    }
    switch (mFlowNow) {
    case FLOW_MAKE_CATEGORY:
    case FLOW_MAKE_ITEM:
    case FLOW_MAKE_ORDER:
    case FLOW_MAKE_ADD:
    case FLOW_MAKE_MAIN:
    case FLOW_MAKE_SUB:
    case FLOW_MAKE_PROGRESS:
    case FLOW_UPGRADE_CATEGORY:
    case FLOW_UPGRADE_ITEM:
    case FLOW_UPGRADE_ORDER:
    case FLOW_UPGRADE_MAIN:
    case FLOW_UPGRADE_SUB:
    case FLOW_CREST_CATEGORY:
    case FLOW_CREST_ITEM:
    case FLOW_CREST_ORDER:
    case FLOW_CREST_MAIN:
    case FLOW_CREST_ADD:
    case FLOW_COLOR_CATEGORY:
    case FLOW_COLOR_ITEM:
    case FLOW_COLOR_ORDER:
    case FLOW_COLOR_MAIN:
    case FLOW_COLOR_ADD_CATEGORY:
    case FLOW_COLOR_ADD_ITEM:
    case FLOW_POINT_PAWN:
    case FLOW_POINT:
        mMain.mClose.execute();
        break;
    }
    switch (mFlowNow) {
    case FLOW_TOP:
        if (mpTopSel != nullptr) {
            if (mpTopSel->isCancel()) {
                setInputEvent(INPUTEVENT_CANCEL);
            } else if (mpTopSel->isDecide()) {
                setInputEvent(INPUTEVENT_DECIDE);
            }
        }
        break;
    case FLOW_MAKE_ITEM:
    case FLOW_UPGRADE_ITEM:
        mMakeItem.mListCtrl.executeCtrl();
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->execute();
        }
        if (mpCategoryCtrl != nullptr) {
            mpCategoryCtrl->execute();
        }
        if (mpCheckCtrl != nullptr) {
            mpCheckCtrl->execute();
        }
        if (mpStartCtrl != nullptr) {
            mpStartCtrl->execute();
        }
        break;
    case FLOW_MAKE_CATEGORY:
    case FLOW_UPGRADE_CATEGORY:
    case FLOW_CREST_CATEGORY:
    case FLOW_CREST_ITEM:
    case FLOW_COLOR_CATEGORY:
    case FLOW_COLOR_ITEM:
        mMakeItem.mListCtrl.executeCtrl();
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->execute();
        }
        if (mpCategoryCtrl != nullptr) {
            mpCategoryCtrl->execute();
        }
        if (mpCheckCtrl != nullptr) {
            mpCheckCtrl->execute();
        }
        break;
    case FLOW_COLOR_ADD_CATEGORY:
    case FLOW_COLOR_ADD_ITEM:
        mMakeItem.mListCtrl.executeCtrl();
        if (mpCategoryCtrl != nullptr) {
            mpCategoryCtrl->execute();
        }
        if (mpCheckCtrl != nullptr) {
            mpCheckCtrl->execute();
        }
        break;
    case FLOW_MAKE_ORDER:
    case FLOW_UPGRADE_ORDER:
    case FLOW_CREST_ORDER:
    case FLOW_COLOR_ORDER:
        if (mpCheckCtrl != nullptr) {
            mpCheckCtrl->execute();
        }
        if (mpListCtrl != nullptr) {
            mpListCtrl->execute();
        }
        if (mpButtonCtrl != nullptr) {
            mpButtonCtrl->execute();
        }
        break;
    case FLOW_MAKE_ADD:
    case FLOW_CREST_ADD:
        mAddItem.mListCtrl.executeCtrl();
        break;
    case FLOW_MAKE_MAIN:
    case FLOW_MAKE_PROGRESS:
    case FLOW_UPGRADE_MAIN:
    case FLOW_POINT_PAWN:
        if (mpListCtrl != nullptr) {
            mpListCtrl->execute();
        }
        break;
    case FLOW_MAKE_SUB:
    case FLOW_UPGRADE_SUB:
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->execute();
        }
        if (mpListCtrl != nullptr) {
            mpListCtrl->execute();
        }
        break;
    case FLOW_MAKE_CONFIRM:
    case FLOW_MAKE_RESULT:
        if (mpButtonCtrl != nullptr) {
            mpButtonCtrl->execute();
        }
        break;
    case FLOW_POINT:
        if (mpListCtrl != nullptr) {
            mpListCtrl->execute();
        }
        if (mpLRCtrl != nullptr) {
            mpLRCtrl->execute();
        }
        if (mpButtonCtrl != nullptr) {
            mpButtonCtrl->execute();
        }
        break;
    case FLOW_POINT_INPUT: {
        const u32 select = getListPos();
        if (select < 5) {
            mPoint.mItem[select].mNumBox.moveInput();
        }
        break;
    }
    }
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->execute();
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->execute();
    }
}

__attribute__((weak)) void uGUICraft::moveEvent() {
    DDON_STUB("uGUICraft::moveEvent")
    /* stub */
}

__attribute__((weak)) void uGUICraft::updateMove() {
    DDON_STUB("uGUICraft::updateMove")
    /* stub */
}

__attribute__((weak)) void uGUICraft::updateUpGradeResult() {
    DDON_STUB("uGUICraft::updateUpGradeResult")
    /* stub */
}

void uGUICraft::setFlowIdSub(u32 flow_id) {
    setPlayingFlow(getFlow(flow_id), true);
    play(0.0f);
    mPawnSel.mBasePos = cGUIUtility::getPosY(mPawnSel.mList[0].mpInstNull);
    mPawnSel.mCraftIconPos = cGUIUtility::getPosX(mPawnSel.mList[0].mCraftLvIcon.getInstance());
    mPawnSel.mChargeIconPos = cGUIUtility::getPosX(mPawnSel.mList[0].mCharge.getInstance());
    mPawnList.mChargeIconPos = cGUIUtility::getPosX(mPawnList.mList[0].mCharge.getInstance());
    mMakeItem.mCateCursor.setPosInit(cGUIUtility::getPos(mMakeItem.mCateCursor.getInstance()));
    setInstanceVisible(mOrder.mpInstAnimLine, true);
}

__attribute__((weak)) void uGUICraft::setupTopMenu() {
    DDON_STUB("uGUICraft::setupTopMenu")
    /* stub */
}

__attribute__((weak)) void uGUICraft::setupMainPawnStatus(bool isProgress) {
    DDON_STUB("uGUICraft::setupMainPawnStatus")
    /* stub */
}

void uGUICraft::setupMakeItem() {
    mRecipeType = 0;
    cGUIObjMessage* t0 = mMain.mpObjMsgGuide;
    setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 51u), 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mMain.mpObjMsgHeader00), "", 0u, false);
    cGUIObjMessage* t1 = mMain.mpObjMsgHeader01;
    setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 151u), 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mMain.mpObjMsgHeader02), "", 0u, false);
    cGUIObjMessage* t2 = mMain.mpObjMsgHeader03;
    setObjectMessage(static_cast<cGUIObject*>(t2), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 177u), 0u, false);
    mMakeItem.mMakeTab.setTabMessage(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 48u));
    mMakeItem.mMakeTab.setTabMessage(1u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 49u));
    mMakeItem.mMakeTab.setTabMessage(2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 134u));
    mMakeItem.mMakeTab.setTabMessage(3u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 133u));
    mMakeItem.mMakeTab.setTabMessage(4u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 0u));
    mMakeItem.mMakeTab.setTabMessage(4u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 201u));
    mMakeItem.mMakeTab.setVisible(true);
    mMakeItem.mUpGradeTab.setVisible(false);
    mPawnSel.mTab.setVisible(false);
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->resetItemNum(5, static_cast<const u32*>(nullptr), static_cast<s32>(mTempTabPos));
        mMakeItem.mMakeTab.setupMouseTouchList(static_cast<cControl*>(mpTabCtrl), -1);
        cHorizontalList* t3 = mpTabCtrl;
        if (t3 != nullptr) {
            t3->mCtrlF = t3->mCtrlF & 0xFFFFFFF7u;
            s32 t4 = t3->getCurrentPos();
            if (static_cast<unsigned int>(t4) <= 4) {
                mMakeItem.mMakeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t4), true, true);
            }
            mTempTabPos = static_cast<u32>(t4);
            setObjectMessage(static_cast<cGUIObject*>(mMakeItem.mpObjMsgNotice), "", 0u, false);
            setupMakeCategory();
            setupMainPawnStatus(false);
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            if (mpCheckCtrl != nullptr) {
                mpCheckCtrl->mCtrlF = mpCheckCtrl->mCtrlF & 0xFFFFFFF7u;
            }
        } else {
            mMakeItem.mMakeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
            mTempTabPos = 0;
            setObjectMessage(static_cast<cGUIObject*>(mMakeItem.mpObjMsgNotice), "", 0u, false);
            setupMakeCategory();
            setupMainPawnStatus(false);
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            if (mpCheckCtrl != nullptr) {
                mpCheckCtrl->mCtrlF = mpCheckCtrl->mCtrlF & 0xFFFFFFF7u;
            }
        }
    } else {
        mMakeItem.mMakeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
        mTempTabPos = 0;
        setObjectMessage(static_cast<cGUIObject*>(mMakeItem.mpObjMsgNotice), "", 0u, false);
        setupMakeCategory();
        setupMainPawnStatus(false);
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
        }
        if (mpCheckCtrl != nullptr) {
            mpCheckCtrl->mCtrlF = mpCheckCtrl->mCtrlF & 0xFFFFFFF7u;
        }
    }
}

void uGUICraft::setupMakeCategory() {
    initListCategory();
    if (mpCategoryCtrl == nullptr) {
        goto region_a5fc43;
    } else {
        mpCategoryCtrl->clearMouseTouchList();
        if (mpTabCtrl != nullptr) {
            switch (mpTabCtrl->mCurrentPos) {
                case 0:
                {
                    break;
                }
                case 1:
                {
                    mpCategoryCtrl->resetItemNum(10, static_cast<const u32*>(nullptr), static_cast<s32>(mTempCategoryPos));
                    for (unsigned int i4_10 = 0; i4_10 != 10; i4_10 = i4_10 + 1u) {
                        setInstanceVisible(static_cast<cGUIInstance*>(mMakeItem.mCategory[i4_10].mpInstAnim), true);
                        cGUIObjMessage* t1 = mMakeItem.mCategory[i4_10].mpObjMsg;
                        setObjectMessage(static_cast<cGUIObject*>(t1), cGUIUtility::getEquipPartsNameFromCategory(mpGMDParamRes, armor_id_table[i4_10]), 0u, false);
                        mpCategoryCtrl->addMouseTouchListLight(static_cast<cGUIInstance*>(mMakeItem.mCategory[i4_10].mpInstAnim), static_cast<cGUIObject*>(mMakeItem.mCategory[i4_10].mpObjPolyCollision), static_cast<s32>(i4_10), -1);
                    }
                    goto region_a5fc30;
                }
                case 2:
                {
                    mpCategoryCtrl->resetItemNum(7, static_cast<const u32*>(nullptr), static_cast<s32>(mTempCategoryPos));
                    for (unsigned int i2_12 = 0; i2_12 != 7; i2_12 = i2_12 + 1u) {
                        setInstanceVisible(static_cast<cGUIInstance*>(mMakeItem.mCategory[i2_12].mpInstAnim), true);
                        cGUIObjMessage* t2 = mMakeItem.mCategory[i2_12].mpObjMsg;
                        setObjectMessage(static_cast<cGUIObject*>(t2), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, use_item_cate_name[i2_12]), 0u, false);
                        mpCategoryCtrl->addMouseTouchListLight(static_cast<cGUIInstance*>(mMakeItem.mCategory[i2_12].mpInstAnim), static_cast<cGUIObject*>(mMakeItem.mCategory[i2_12].mpObjPolyCollision), static_cast<s32>(i2_12), -1);
                    }
                    goto region_a5fc30;
                }
                case 3:
                {
                    mpCategoryCtrl->resetItemNum(8, static_cast<const u32*>(nullptr), static_cast<s32>(mTempCategoryPos));
                    for (unsigned int i0_12 = 0; i0_12 != 8; i0_12 = i0_12 + 1u) {
                        setInstanceVisible(static_cast<cGUIInstance*>(mMakeItem.mCategory[i0_12].mpInstAnim), true);
                        cGUIObjMessage* t3 = mMakeItem.mCategory[i0_12].mpObjMsg;
                        setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, material_cate_name[i0_12]), 0u, false);
                        mpCategoryCtrl->addMouseTouchListLight(static_cast<cGUIInstance*>(mMakeItem.mCategory[i0_12].mpInstAnim), static_cast<cGUIObject*>(mMakeItem.mCategory[i0_12].mpObjPolyCollision), static_cast<s32>(i0_12), -1);
                    }
                    goto region_a5fc30;
                }
                case 4:
                {
                    mpCategoryCtrl->resetItemNum(2, static_cast<const u32*>(nullptr), static_cast<s32>(mTempCategoryPos));
                    setInstanceVisible(static_cast<cGUIInstance*>(mMakeItem.mCategory[0].mpInstAnim), true);
                    cGUIObjMessage* t4 = mMakeItem.mCategory[0].mpObjMsg;
                    setObjectMessage(static_cast<cGUIObject*>(t4), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 202u), 0u, false);
                    mpCategoryCtrl->addMouseTouchListLight(static_cast<cGUIInstance*>(mMakeItem.mCategory[0].mpInstAnim), static_cast<cGUIObject*>(mMakeItem.mCategory[0].mpObjPolyCollision), 0, -1);
                    setInstanceVisible(static_cast<cGUIInstance*>(mMakeItem.mCategory[1].mpInstAnim), true);
                    cGUIObjMessage* t5 = mMakeItem.mCategory[1].mpObjMsg;
                    setObjectMessage(static_cast<cGUIObject*>(t5), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 210u), 0u, false);
                    mpCategoryCtrl->addMouseTouchListLight(static_cast<cGUIInstance*>(mMakeItem.mCategory[1].mpInstAnim), static_cast<cGUIObject*>(mMakeItem.mCategory[1].mpObjPolyCollision), 1, -1);
                    goto region_a5fc30;
                }
                default:
                {
                    goto region_a5fc30;
                }
            }
        }
    }
    mpCategoryCtrl->resetItemNum(12, static_cast<const u32*>(nullptr), static_cast<s32>(mTempCategoryPos));
    for (unsigned int i7_10 = 0; i7_10 != 12; i7_10 = i7_10 + 1u) {
        setInstanceVisible(static_cast<cGUIInstance*>(mMakeItem.mCategory[i7_10].mpInstAnim), true);
        cGUIObjMessage* t0 = mMakeItem.mCategory[i7_10].mpObjMsg;
        setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getWeaponCtgrName(wep_id_table[i7_10]), 0u, false);
        mpCategoryCtrl->addMouseTouchListLight(static_cast<cGUIInstance*>(mMakeItem.mCategory[i7_10].mpInstAnim), static_cast<cGUIObject*>(mMakeItem.mCategory[i7_10].mpObjPolyCollision), static_cast<s32>(i7_10), -1);
    }
    region_a5fc30:;
    if (mpCategoryCtrl != nullptr) {
        mpCategoryCtrl->mCtrlF = mpCategoryCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    region_a5fc43:;
    setupMakeItemRecipeList();
}

__attribute__((weak)) void uGUICraft::initListCategory() {
    DDON_STUB("uGUICraft::initListCategory")
    /* stub */
}

__attribute__((weak)) void uGUICraft::setupMakeItemRecipeList() {
    DDON_STUB("uGUICraft::setupMakeItemRecipeList")
    /* stub */
}

bool uGUICraft::checkFilter(rItemList::rItemParam* pParam) {
    if (pParam == nullptr) {
        return false;
    }
    if (mFilter.mJobBit != 0) {
        bool isEnableJob = false;
        for (u32 i = 0; i < 10; i++) {
            const u32 job_id = 1 << (i + 1);
            if ((mFilter.mJobBit & job_id) != 0 && (pParam->getUseJob() & job_id) != 0) {
                isEnableJob = true;
                break;
            }
        }
        if (!isEnableJob) {
            return false;
        }
    }
    if (mFilter.mUseItemRank) {
        if (mFilter.mItemRankMin != 0 && pParam->mRank < mFilter.mItemRankMin) {
            return false;
        }
        if (mFilter.mItemRankMax != 0 && pParam->mRank > mFilter.mItemRankMax) {
            return false;
        }
    }
    if (mFilter.mUseEquipLevel) {
        if (mFilter.mEquipLevelMin != 0 && pParam->getUseLv() < mFilter.mEquipLevelMin) {
            return false;
        }
        if (mFilter.mEquipLevelMax != 0 && pParam->getUseLv() > mFilter.mEquipLevelMax) {
            return false;
        }
    }
    if (mFilter.mSex != 0 && pParam->getSex() != 1) {
        if (mFilter.mSex == 1 && pParam->getSex() == 3) {
            return false;
        }
        if (mFilter.mSex == 2 && pParam->getSex() == 2) {
            return false;
        }
    }
    return true;
}

__attribute__((weak)) void uGUICraft::setupRequestRecipeCategory() {
    DDON_STUB("uGUICraft::setupRequestRecipeCategory")
    /* stub */
}

void uGUICraft::addListInfo(s32& pos, u32 type, u32 cate, u32 index, u32 rank, bool isHead, u32 exam_pawn_id) {
    cListInfo* pInfo = new (16u) cListInfo();
    if (isHead) {
        if (pos != 0) {
            pos += mVar.mParam_headerspace;
        }
        pInfo->mTopPos = pos;
        pos = static_cast<s32>(pInfo->mTopPos + (mVar.mParam_itemlistheader + mVar.mParam_itemlistname + mVar.mParam_headerspace));
        pInfo->mBottomPos = pos;
        pInfo->mMouseTopPos = pInfo->mBottomPos - mVar.mParam_itemlistname;
        pInfo->mMouseBottomPos = pInfo->mBottomPos;
    } else {
        pInfo->mTopPos = pos;
        pos = static_cast<s32>(mVar.mParam_itemlistname + pInfo->mTopPos);
        pInfo->mBottomPos = pos;
    }
    pInfo->mListPos = pInfo->mBottomPos - mVar.mParam_itemlistname;
    pInfo->mRank = rank;
    pInfo->mItemType = type;
    pInfo->mCategory = cate;
    pInfo->mIndex = index;
    pInfo->mIsHeader = isHead;
    pInfo->mExamPawnId = exam_pawn_id;
    if (type == ITEM_TYPE_MAKE) {
        rCraftRecipe::cCraftRecipe* pRecipe = sCraftManager::getInstance()->getCraftRecipe(mRecipeType)->getRecipeList(cate, index);
        if (pRecipe != nullptr) {
            const CommonU32Vec& list = sCraftManager::getInstance()->getCraftCreateRecipeList();
            for (u32 i = 0; i < list.length(); i++) {
                if (list[i] != nullptr && pRecipe->getRecipeId() == list[i]->m_unvalue) {
                    pInfo->mIsMake = true;
                    break;
                }
            }
        }
    }
    mMakeItem.mListCtrl.addInfo(pInfo);
}

__attribute__((weak)) void uGUICraft::setupMakeItemListControl() {
    DDON_STUB("uGUICraft::setupMakeItemListControl")
    /* stub */
}

void uGUICraft::setupMakeAddItem() {
    cGUIObjMessage* t0 = mMain.mpObjMsgGuide;
    setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 135u), 0u, false);
    cGUIObjMessage* t1 = mMain.mpObjMsgHeader00;
    setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 151u), 0u, false);
    cGUIObjMessage* t2 = mMain.mpObjMsgHeader03;
    setObjectMessage(static_cast<cGUIObject*>(t2), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 136u), 0u, false);
    if (mMain.mpObjNullHeader != nullptr) {
        mMain.mpObjNullHeader->setVisible(true);
    }
    setupMakeAddItemList();
    mAddItem.mListCtrl.setEnableKey(true);
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
        cGUIObjMessage* t3 = mStatus.mpObjMsgTitle;
        setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 17u), 0u, false);
        cGUIInstance* t4 = getInstance(340u, false);
        if (t4 != nullptr) {
            t4->setVisible(false);
        }
        adjustMakeAddItemCursor();
    } else {
        cGUIObjMessage* t3 = mStatus.mpObjMsgTitle;
        setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 17u), 0u, false);
        cGUIInstance* t4 = getInstance(340u, false);
        if (t4 != nullptr) {
            t4->setVisible(false);
        }
        adjustMakeAddItemCursor();
    }
}

__attribute__((weak)) void uGUICraft::setupMakeAddItemList() {
    DDON_STUB("uGUICraft::setupMakeAddItemList")
    /* stub */
}

bool uGUICraft::isMakedFurniture(const uGUICraft::cListInfo* pInfo) {
    if (getTabPos() == TAB_ITEM_SPECIAL && mpCategoryCtrl != nullptr) {
        if (mpCategoryCtrl->mCurrentPos != 1 || pInfo == nullptr) {
            return false;
        }
        if (pInfo->mIsMake) {
            return true;
        }
        nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCraftProgressListPacket();
        if (pData != nullptr) {
            const u32 recipe_id = sCraftManager::getInstance()->getCraftRecipe(mRecipeType)->getRecipeId(pInfo->mCategory, pInfo->mIndex);
            for (u32 i = 0; i < pData->m_CraftProgressList.length(); i++) {
                const CDataCraftProgress* pProgress = static_cast<const CDataCraftProgress*>(pData->m_CraftProgressList.MtArray::operator[](i));
                if (pProgress != nullptr && pProgress->m_unRecipeID == recipe_id) {
                    return true;
                }
            }
        }
    }
    return false;
}

void uGUICraft::setupResultExp(u32 add_exp, u32 bonus_exp) {
    const bool isBonus = add_exp > bonus_exp && bonus_exp != 0;
    const bool isDispCharge = isBonus && sGame::getInstance()->getCharData()->mCharData.mOption.mIsDispCharges;
    const MtColor color = isDispCharge ? sGUIExt::FONT_COLOR_CHARGE_COURSE : mResult.mExpDefColor;
    if (isDispCharge) {
        mTempStr.format("%s%s", getMsg(153), getMsg(208));
        setMsgAnalyzerWork(0, add_exp);
        setMsgAnalyzerWork(1, bonus_exp);
        setObjectMessageColor(mResult.mpObjMsgExpVal, mTempStr.ptr(), color, 0, false);
    } else {
        setMsgAnalyzerWork(0, add_exp);
        setObjectMessageColor(mResult.mpObjMsgExpVal, getMsg(153), color, 0, false);
    }
    setObjectMessage(mResult.mpObjMsgExp, getMsg(43), 0, false);
    setObjectMessage(mResult.mpObjMsgExpUnit, getCmnMsg(14), 0, false);
}

void uGUICraft::setupSubMenu() {
    if (mpGUIPopCmd != nullptr) {
        mpGUIPopCmd->exitGUI();
    }
    mpGUIPopCmd = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    mpGUIPopCmd = createPopCmd01(false);
    if (mpGUIPopCmd != nullptr) {
        mpGUIPopCmd->setPosReserve(MtVector3(static_cast<sGUIExt*>(sGUI::getInstance())->getPointerRequestPosPrev()));
        const uGUIPopBase::MODE mode = static_cast<uGUIPopBase::MODE>(0);
        mpGUIPopCmd->addItem(this, getMsg(204), &uGUICraft::callbackPopSel00, this, mode, -1);
        mpGUIPopCmd->addItem(this, getMenuMsg(20), &uGUICraft::callbackPopSel01, this, mode, -1);
    }
}

void uGUICraft::setupCharaSelect() {
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->mEndType = 0;
        mpSystemMsg->end();
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        mpSystemMsg = cGUIUtility::createPawnSelectDialog(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 205u), mCompPawnId);
        sUnit* t0 = sUnit::getInstance();
        t0->addBottom(static_cast<MOVE_LINE>(t0->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
    } else {
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        mpSystemMsg = cGUIUtility::createPawnSelectDialog(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 205u), mCompPawnId);
        sUnit* t0 = sUnit::getInstance();
        t0->addBottom(static_cast<MOVE_LINE>(t0->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
    }
    mpSystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
}

void uGUICraft::updateCharaSelect() {
    if (mpSystemMsg != nullptr) {
        if (mpSystemMsg->mResult == RESULT_EXIT) {
            const s32 select = mpSystemMsg->getChoicePos(-1);
            if (select == 0) {
                mCompPawnId = 0;
                setFlowId(mReturnFlowId);
                if (mpSystemMsg != nullptr) {
                    mpSystemMsg->mEndType = 0;
                    mpSystemMsg->end();
                }
                mpSystemMsg = nullptr;
                static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
            } else {
                if (select != -1) {
                    if (static_cast<unsigned int>(select - 1) < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength) {
                        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mpArray[static_cast<unsigned int>(select - 1)] != nullptr) {
                            s32 t0 = static_cast<cPawnListParam*>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mpArray[static_cast<unsigned int>(select - 1)])->m_nPawnId;
                            if (t0 != static_cast<int>(mCompPawnId)) {
                                mCompPawnId = static_cast<u32>(t0);
                                if (t0 == static_cast<int>(cContextInterface::getPawnId(&mPawnContext))) {
                                    setFlowId(mReturnFlowId);
                                } else {
                                    setFlowId(51u);
                                }
                            } else {
                                setFlowId(mReturnFlowId);
                            }
                            if (mpSystemMsg != nullptr) {
                                mpSystemMsg->mEndType = 0;
                                mpSystemMsg->end();
                            }
                            mpSystemMsg = nullptr;
                            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
                        } else {
                            setFlowId(mReturnFlowId);
                            if (mpSystemMsg != nullptr) {
                                mpSystemMsg->mEndType = 0;
                                mpSystemMsg->end();
                            }
                            mpSystemMsg = nullptr;
                            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
                        }
                    } else {
                        setFlowId(mReturnFlowId);
                        if (mpSystemMsg != nullptr) {
                            mpSystemMsg->mEndType = 0;
                            mpSystemMsg->end();
                        }
                        mpSystemMsg = nullptr;
                        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
                    }
                } else {
                    setFlowId(mReturnFlowId);
                    if (mpSystemMsg != nullptr) {
                        mpSystemMsg->mEndType = 0;
                        mpSystemMsg->end();
                    }
                    mpSystemMsg = nullptr;
                    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
                }
            }
        }
    } else {
        setFlowId(mReturnFlowId);
    }
}

void uGUICraft::setupFilter() {
    uGUIPopFilter* t0 = new (16u) uGUIPopFilter("");
    if ((mpPopFilter = t0) != nullptr) {
        t0->setWindowTitle(14);
        mpPopFilter->addJobIcon(static_cast<s32>(mFilter.mJobBit), 15, true, 19, uGUIPopFilter::TITLE_U);
        mpPopFilter->addCheckBox(20, mFilter.mUseItemRank, 16, uGUIPopFilter::TITLE_U);
        mpPopFilter->addReferenceMaxMin(static_cast<s32>(mFilter.mItemRankMax), static_cast<s32>(mFilter.mItemRankMin), 99, 1, -1, 26, 25, uGUIPopFilter::TITLE_U);
        mpPopFilter->addCheckBox(21, mFilter.mUseEquipLevel, 17, uGUIPopFilter::TITLE_U);
        mpPopFilter->addReferenceMaxMin(static_cast<s32>(mFilter.mEquipLevelMax), static_cast<s32>(mFilter.mEquipLevelMin), 99, 1, -1, 26, 25, uGUIPopFilter::TITLE_U);
        mpPopFilter->addReference(uGUIPopFilter::REF_PULLDOWN, static_cast<s32>(mFilter.mSex), 18, uGUIPopFilter::TITLE_U, 0, 0, 0, uGUIPopFilter::ATTR_NONE);
        mpPopFilter->addPullDownList(8u, 22);
        mpPopFilter->addPullDownList(8u, 23);
        mpPopFilter->addPullDownList(8u, 24);
        sUnit* t1 = sUnit::getInstance();
        t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpPopFilter), getUnitGroup());
    } else {
        sUnit* t1 = sUnit::getInstance();
        t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpPopFilter), getUnitGroup());
    }
    mpPopFilter->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
}

__attribute__((weak)) void uGUICraft::updateFilter() {
    DDON_STUB("uGUICraft::updateFilter")
    /* stub */
}

__attribute__((weak)) void uGUICraft::setupGetChest() {
    DDON_STUB("uGUICraft::setupGetChest")
    /* stub */
}

void uGUICraft::updateAnalyze() {
    unsigned int i0_8;
    cNetGameServer* v0_9;
    sCraftManager::cCraftPawnCtrl* pCtrl;
    switch (mFlowSub) {
        case 0:
        {
            mFlowSub = 4;
            if (mReturnFlowId != 33) {
                if (mReturnFlowId == 22) {
                    if (sCraftManager::getInstance()->mCraftCtrl.startCraftSkillAnalyzeReq(nCraft::CRAFT_TYPE_ELEMENT)) {
                        if (mTotal.mpInstAnimLoading != nullptr) {
                            mTotal.mpInstAnimLoading->setVisible(true);
                            mFlowSub = 1;
                            return;
                        } else {
                            mFlowSub = 1;
                            return;
                        }
                    } else {
                        return;
                    }
                } else {
                    if (mReturnFlowId == 14) {
                        if (sCraftManager::getInstance()->mCraftCtrl.startCraftSkillAnalyzeReq(nCraft::CRAFT_TYPE_UPGRADE)) {
                            if (mTotal.mpInstAnimLoading != nullptr) {
                                mTotal.mpInstAnimLoading->setVisible(true);
                                mFlowSub = 1;
                                return;
                            } else {
                                mFlowSub = 1;
                                return;
                            }
                        } else {
                            return;
                        }
                    } else {
                        if (sCraftManager::getInstance()->mCraftCtrl.startCraftSkillAnalyzeReq(nCraft::CRAFT_TYPE_CREATE)) {
                            if (mTotal.mpInstAnimLoading != nullptr) {
                                mTotal.mpInstAnimLoading->setVisible(true);
                                mFlowSub = 1;
                                return;
                            } else {
                                mFlowSub = 1;
                                return;
                            }
                        } else {
                            return;
                        }
                    }
                }
            } else {
                if (sCraftManager::getInstance()->mCraftCtrl.startCraftSkillAnalyzeReq(nCraft::CRAFT_TYPE_COLOR)) {
                    if (mTotal.mpInstAnimLoading != nullptr) {
                        mTotal.mpInstAnimLoading->setVisible(true);
                        mFlowSub = 1;
                        return;
                    } else {
                        mFlowSub = 1;
                        return;
                    }
                } else {
                    return;
                }
            }
            break;
        }
        case 1:
        {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[544] != sNetworkExt::NET_STAT_REQ) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[544] == sNetworkExt::NET_STAT_SUCCESS) {
                    mOrder.mIsAnalyzed = true;
                    mFlowSub = 2;
                    return;
                } else {
                    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                        mFlowSub = 4;
                        return;
                    } else {
                        return;
                    }
                }
            } else {
                return;
            }
            break;
        }
        case 2:
        {
            mFlowSub = 4;
            v0_9 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
            i0_8 = 1;
            pCtrl = &(sCraftManager::mpInstance)->mCraftCtrl;
            break;
        }
        case 3:
        {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[70] != sNetworkExt::NET_STAT_REQ) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[70] == sNetworkExt::NET_STAT_SUCCESS) {
                    mFlowSub = 2;
                    return;
                } else {
                    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                        mFlowSub = 4;
                        return;
                    } else {
                        return;
                    }
                }
            } else {
                return;
            }
            break;
        }
        case 4:
        {
            setFlowId(mReturnFlowId);
            return;
        }
        default:
        {
            return;
        }
    }
    unsigned int i1_4;
    for (;;) {
        const u32 pawn_id = pCtrl->getCraftPawnId(i0_8);
        if (pawn_id != 0) {
            u32 v1_1 = v0_9->mRentedPawnList.mLength;
            if (v1_1 != 0) {
                MtObject* * v1_2 = v0_9->mRentedPawnList.mpArray;
                i1_4 = 0;
                for (;;) {
                    if (v1_2[i1_4] != nullptr) {
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_2[i1_4]) + 8)) == pawn_id) {
                            if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v1_2[i1_4]) + 136)) == 0) {
                                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRentedPawnData(static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_2[i1_4]) + 12)), false);
                                mFlowSub = 3;
                                return;
                            } else {
                                break;
                            }
                        }
                    }
                    if ((i1_4 + 1u) < v1_1) {
                        i1_4 = i1_4 + 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        if ((i0_8 + 1u) <= 3u) {
            i0_8 += 1u;
        } else {
            break;
        }
    }
}

void uGUICraft::setupCreateNumSelect() {
    if (mpNumSelect != nullptr) {
        mpNumSelect->mEndType = ENDTYPE_KILL;
        mpNumSelect->end();
    }
    mpNumSelect = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    
    uGUIPopNumber01* t1 = new (alignof(uGUIPopNumber01)) uGUIPopNumber01;
    mpNumSelect = t1;
    const MtVector2 t2 = getInstanceScreenPos(mOrder.mCreateNum.mpInstAnim, MtVector3::Zero);
    t1->mPos = MtVector3(t2.x, t2.y, reinterpret_cast<const MtVector3&>(t2).z);
    
    sCraftManager::cCraftPawnCtrl* pCtrl = &sCraftManager::getInstance()->mCraftCtrl;
    mpNumSelect->setMaxNum(pCtrl->getCreateCountMax());
    mpNumSelect->setNum(pCtrl->mCreateCount);
    
    sUnit* t3 = sUnit::getInstance();
    t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(getMoveLine())), mpNumSelect, getUnitGroup());
    uGUIPopNumber01* t4 = mpNumSelect;
    t4->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
}

void uGUICraft::setupUpGradeItem() {
    mRecipeType = 1;
    switch (mFlowNow) {
    case 31:
    case 32:
        setObjectMessage(mMain.mpObjMsgGuide, getMsg(54), 0, false);
        break;
    case 20:
    case 21:
        setObjectMessage(mMain.mpObjMsgGuide, getMsg(53), 0, false);
        break;
    default:
        setObjectMessage(mMain.mpObjMsgGuide, getMsg(52), 0, false);
        break;
    }
    mOrder.mSelect = 1;
    setObjectMessage(mMain.mpObjMsgHeader00, "", 0, false);
    setObjectMessage(mMain.mpObjMsgHeader01, getMsg(151), 0, false);
    setObjectMessage(mMain.mpObjMsgHeader02, "", 0, false);
    setObjectMessage(mMain.mpObjMsgHeader03, getMsg(136), 0, false);
    const u32 tab_name[2] = {48, 49};
    for (u32 i = 0; i < 2; i++) {
        mMakeItem.mUpGradeTab.setTabMessage(i, getMsg(tab_name[i]));
    }
    mMakeItem.mUpGradeTab.setVisible(true);
    mMakeItem.mMakeTab.setVisible(false);
    mPawnSel.mTab.setVisible(false);
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->resetItemNum(2, nullptr, mTempTabPos);
        mMakeItem.mUpGradeTab.setupMouseTouchList(mpTabCtrl, -1);
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->clrCtrlF(8);
        }
    }
    adjustUpGradeCategoryTab();
    setObjectMessage(mMakeItem.mpObjMsgNotice, "", 0, false);
    setupUpGradeCategory();
    setupMainPawnStatus(false);
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->clrCtrlF(8);
    }
    if (mpCheckCtrl != nullptr) {
        mpCheckCtrl->clrCtrlF(8);
    }
}

void uGUICraft::setupUpGradeCategory() {
    // Approximate from the ELF
    initListCategory();
    u32 v3_3;
    if (mpCategoryCtrl == nullptr) {
        goto region_a60088;
    } else {
        u32 t0 = mFlowNow;
        mpCategoryCtrl->clearMouseTouchList();
        if (mpTabCtrl == nullptr) {
            v3_3 = t0 & 0xFFFFFFFEu;
        } else {
            if (mpTabCtrl->getCurrentPos() == 1) {
                if ((mFlowNow & 0xFFFFFFFEu) == 20) {
                    mpCategoryCtrl->resetItemNum(5, static_cast<const u32*>(nullptr), static_cast<s32>(mTempCategoryPos));
                    for (unsigned int i0_10 = 0; i0_10 != 5; i0_10 = i0_10 + 1u) {
                        setInstanceVisible(static_cast<cGUIInstance*>(mMakeItem.mCategory[i0_10].mpInstAnim), true);
                        cGUIObjMessage* t1 = mMakeItem.mCategory[i0_10].mpObjMsg;
                        setObjectMessage(static_cast<cGUIObject*>(t1), cGUIUtility::getEquipPartsNameFromCategory(mpGMDParamRes, crest_armor_id_table[i0_10]), 0u, false);
                        mpCategoryCtrl->addMouseTouchListLight(static_cast<cGUIInstance*>(mMakeItem.mCategory[i0_10].mpInstAnim), static_cast<cGUIObject*>(mMakeItem.mCategory[i0_10].mpObjPolyCollision), static_cast<s32>(i0_10), -1);
                    }
                    goto region_a60075;
                } else {
                    mpCategoryCtrl->resetItemNum(8, static_cast<const u32*>(nullptr), static_cast<s32>(mTempCategoryPos));
                    for (unsigned int i2_10 = 0;;) {
                        setInstanceVisible(static_cast<cGUIInstance*>(mMakeItem.mCategory[i2_10].mpInstAnim), true);
                        cGUIObjMessage* t4 = mMakeItem.mCategory[i2_10].mpObjMsg;
                        setObjectMessage(static_cast<cGUIObject*>(t4), cGUIUtility::getEquipPartsNameFromCategory(mpGMDParamRes, upgrade_armor_id_table[i2_10]), 0u, false);
                        mpCategoryCtrl->addMouseTouchListLight(static_cast<cGUIInstance*>(mMakeItem.mCategory[i2_10].mpInstAnim), static_cast<cGUIObject*>(mMakeItem.mCategory[i2_10].mpObjPolyCollision), static_cast<s32>(i2_10), -1);
                        if ((i2_10 + 1u) != 8) {
                            i2_10 = i2_10 + 1u;
                        } else {
                            goto region_a60075;
                        }
                    }
                }
            } else {
                if (mpTabCtrl->getCurrentPos() != 0) {
                    goto region_a60075;
                } else {
                    v3_3 = t0 & 0xFFFFFFFEu;
                }
            }
        }
    }
    if (v3_3 == 20) {
        mpCategoryCtrl->resetItemNum(10, static_cast<const u32*>(nullptr), static_cast<s32>(mTempCategoryPos));
        for (unsigned int i4_10 = 0; i4_10 != 10; i4_10 = i4_10 + 1u) {
            setInstanceVisible(static_cast<cGUIInstance*>(mMakeItem.mCategory[i4_10].mpInstAnim), true);
            cGUIObjMessage* t2 = mMakeItem.mCategory[i4_10].mpObjMsg;
            setObjectMessage(static_cast<cGUIObject*>(t2), static_cast<sGUIExt*>(sGUI::getInstance())->getWeaponCtgrName(crest_wep_id_table[i4_10]), 0u, false);
            mpCategoryCtrl->addMouseTouchListLight(static_cast<cGUIInstance*>(mMakeItem.mCategory[i4_10].mpInstAnim), static_cast<cGUIObject*>(mMakeItem.mCategory[i4_10].mpObjPolyCollision), static_cast<s32>(i4_10), -1);
        }
    } else {
        mpCategoryCtrl->resetItemNum(12, static_cast<const u32*>(nullptr), static_cast<s32>(mTempCategoryPos));
        for (unsigned int i6_10 = 0; i6_10 != 12; i6_10 = i6_10 + 1u) {
            setInstanceVisible(static_cast<cGUIInstance*>(mMakeItem.mCategory[i6_10].mpInstAnim), true);
            cGUIObjMessage* t3 = mMakeItem.mCategory[i6_10].mpObjMsg;
            setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getWeaponCtgrName(wep_id_table[i6_10]), 0u, false);
            mpCategoryCtrl->addMouseTouchListLight(static_cast<cGUIInstance*>(mMakeItem.mCategory[i6_10].mpInstAnim), static_cast<cGUIObject*>(mMakeItem.mCategory[i6_10].mpObjPolyCollision), static_cast<s32>(i6_10), -1);
        }
    }
    region_a60075:;
    if (mpCategoryCtrl != nullptr) {
        mpCategoryCtrl->mCtrlF = mpCategoryCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    region_a60088:;
    if (mFlowNow <= 32u) {
        if (((0x180300000ul >> (mFlowNow & 63u)) & 1ul) != 0) {
            setupCrestEquipRecipeList();
            return;
        }
    }
    setupUpGradeItemRecipeList();
}

void uGUICraft::setupUpGradeItemRecipeList() {
    mMakeItem.mListCtrl.clearInfo();
    mRecipeCategory = 0;
    mRecipeIndex = 0;
    rItemList::rItemParam* pItemParam;
    rCraftRecipe::cCraftRecipe* pRecipe;
    cCraftRecipe* pManager = sCraftManager::getInstance()->getCraftRecipe(mRecipeType);
    const u32 select = getCategoryPos();
    sCraftManager::getInstance()->clearCreateRecipeToBaggage();
    s32 pos = 0;
    switch (getTabPos()) {
    case TAB_ITEM_WEAPON:
        if (select < 12) {
            const nCharacterData::EQUIP_CATEGORY cate_type_table[] = {
                nCharacterData::EQUIP_CATEGORY_WEP_MAIN,
                nCharacterData::EQUIP_CATEGORY_WEP_SUB,
            };
            const u32 cate_type_num = sizeof(cate_type_table) / sizeof(cate_type_table[0]);
            const u32 select_cate = wep_id_table[select];
            for (u32 i = 0; i < cate_type_num; i++) {
                const nCharacterData::EQUIP_CATEGORY cate_type = cate_type_table[i];
                const u32 list_num = pManager->getEquipItemCategoyNum(cate_type);
                const u32 item_cate = pManager->convEquipCategoryToIndex(cate_type);
                for (u32 j = 0; j < list_num; j++) {
                    pRecipe = pManager->getRecipeList(item_cate, j);
                    if (pRecipe != nullptr) {
                        pItemParam = sItemManager::getInstance()->getItemParam(pRecipe->getItemId());
                        if (pItemParam != nullptr && pItemParam->isWeapon() && pItemParam->getWepCategory() == select_cate) {
                            addListInfo(pos, ITEM_TYPE_UPGRADE_EQUIP, item_cate, j, 0, false, 0);
                        }
                    }
                }
            }
        }
        break;
    case TAB_ITEM_ARMOR:
        if (select < 8) {
            const u32 select_cate = upgrade_armor_id_table[select];
            const bool isCostume = select_cate == nCharacterData::EQUIP_CATEGORY_COSTUME;
            const nCharacterData::EQUIP_CATEGORY cate_type = isCostume ? nCharacterData::EQUIP_CATEGORY_ARMOR_BODY : static_cast<nCharacterData::EQUIP_CATEGORY>(select_cate);
            const u32 list_num = pManager->getEquipItemCategoyNum(cate_type);
            const u32 item_cate = pManager->convEquipCategoryToIndex(cate_type);
            for (u32 i = 0; i < list_num; i++) {
                pRecipe = pManager->getRecipeList(item_cate, i);
                if (pRecipe != nullptr) {
                    pItemParam = sItemManager::getInstance()->getItemParam(pRecipe->getItemId());
                    if (pItemParam != nullptr && pItemParam->isCostume() == isCostume) {
                        addListInfo(pos, ITEM_TYPE_UPGRADE_EQUIP, item_cate, i, 0, false, 0);
                    }
                }
            }
        }
        break;
    }
    setupMakeItemListControl();
}

__attribute__((weak)) void uGUICraft::setupUpGradeOrder() {
    DDON_STUB("uGUICraft::setupUpGradeOrder")
    /* stub */
}

__attribute__((weak)) void uGUICraft::setupUpGradeResultWait() {
    DDON_STUB("uGUICraft::setupUpGradeResultWait")
    /* stub */
}

void uGUICraft::setupUpGradeResult() {
    mResult.mButton[0].setEnable(true);
    (&mResult.mButton[0])->setFocus(true);
    if (mpDetail != nullptr) {
        mpDetail->resetPageType();
        cItemParam* pParam = cGUIUtility::getItemParamFromUID(sCraftManager::getInstance()->mCraftCtrl.mUpGradeUID.ptr(), sItemManager::STORAGE_FILLTER_TYPE_ALL);
        if (pParam != nullptr) {
            rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(pParam->getItemNo());
            setupItemDetail(true, false, pParam, pItemParam);
            cControl* t0 = mpDecideCtrl;
            if (t0 != nullptr) {
                cGUIInstAnimation* t1 = mResult.mButton[0].mpInstance;
                t0->addMouseTouchListLight(static_cast<cGUIInstance*>(t1), static_cast<cGUIObject*>((&mResult.mButton[0])->getMouseOverObject()), 0, -1);
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                }
            }
        } else {
            setupItemDetail(true, false, pParam, static_cast<rItemList::rItemParam*>(nullptr));
            cControl* t0 = mpDecideCtrl;
            if (t0 != nullptr) {
                cGUIInstAnimation* t1 = mResult.mButton[0].mpInstance;
                t0->addMouseTouchListLight(static_cast<cGUIInstance*>(t1), static_cast<cGUIObject*>((&mResult.mButton[0])->getMouseOverObject()), 0, -1);
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                }
            }
        }
    } else {
        cItemParam* pParam = cGUIUtility::getItemParamFromUID(sCraftManager::getInstance()->mCraftCtrl.mUpGradeUID.ptr(), sItemManager::STORAGE_FILLTER_TYPE_ALL);
        if (pParam != nullptr) {
            rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(pParam->getItemNo());
            setupItemDetail(true, false, pParam, pItemParam);
            cControl* t0 = mpDecideCtrl;
            if (t0 != nullptr) {
                cGUIInstAnimation* t1 = mResult.mButton[0].mpInstance;
                t0->addMouseTouchListLight(static_cast<cGUIInstance*>(t1), static_cast<cGUIObject*>((&mResult.mButton[0])->getMouseOverObject()), 0, -1);
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                }
            }
        } else {
            setupItemDetail(true, false, pParam, static_cast<rItemList::rItemParam*>(nullptr));
            cControl* t0 = mpDecideCtrl;
            if (t0 != nullptr) {
                cGUIInstAnimation* t1 = mResult.mButton[0].mpInstance;
                t0->addMouseTouchListLight(static_cast<cGUIInstance*>(t1), static_cast<cGUIObject*>((&mResult.mButton[0])->getMouseOverObject()), 0, -1);
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                }
            }
        }
    }
}

void uGUICraft::setupUpGradeParam() {
    cCraftRecipe* pManager = sCraftManager::getInstance()->getCraftRecipe(mRecipeType);
    cItemParam* pItemParam = getItemParam(mRecipeType, mRecipeCategory, mRecipeIndex);
    if (pItemParam == nullptr) {
        return;
    }
    mResult.mTempEquipParam.copyParam(pItemParam);
    mpUpGradeEquip = pItemParam;
    mTempItemParam.copyParam(pItemParam);
    mTempItemParam.mEquipPoint = 0;
    rCraftRecipe::cCraftRecipe* pRecipe = pManager->getRecipeList(mRecipeId);
    if (pRecipe == nullptr) {
        return;
    }
    const u32 item_id = pRecipe->getCreateTime();
    mTempItemParam.mItemParam.mItemNo = item_id;
    mTempItemParam.mpItemResParam = sItemManager::getInstance()->getItemParam(item_id);
}

__attribute__((weak)) void uGUICraft::setupUpGradeResultItem(u32 item_id) {
    DDON_STUB("uGUICraft::setupUpGradeResultItem")
    /* stub */
}

void uGUICraft::popUpGradeItem() {
    mResult.mUpGradeItemId = 0;
    mResult.mUpGradeItemGrade = 0;
    if (mResult.mUpGradeItemVec.length() == 0) {
        return;
    }
    CDataCommonU32* pVal = mResult.mUpGradeItemVec[0];
    if (pVal == nullptr) {
        return;
    }
    mResult.mUpGradeItemId = pVal->m_unvalue;
    rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(mResult.mUpGradeItemId);
    if (pParam != nullptr) {
        mResult.mUpGradeItemGrade = pParam->mGrade;
    }
    mResult.mUpGradeItemVec.erase(pVal);
}

__attribute__((weak)) void uGUICraft::setupCrestEquipRecipeList() {
    DDON_STUB("uGUICraft::setupCrestEquipRecipeList")
    /* stub */
}

__attribute__((weak)) void uGUICraft::setupCrestOrder() {
    DDON_STUB("uGUICraft::setupCrestOrder")
    /* stub */
}

__attribute__((weak)) void uGUICraft::setupCrestResultWait() {
    DDON_STUB("uGUICraft::setupCrestResultWait")
    /* stub */
}

void uGUICraft::setupCrestResult() {
    mResult.mButton[0].setEnable(true);
    (&mResult.mButton[0])->setFocus(true);
    if (mpDetail != nullptr) {
        mpDetail->resetPageType();
        setupItemDetail(true, false, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
        cControl* t0 = mpDecideCtrl;
        if (t0 != nullptr) {
            cGUIInstAnimation* t1 = mResult.mButton[0].mpInstance;
            t0->addMouseTouchListLight(static_cast<cGUIInstance*>(t1), static_cast<cGUIObject*>((&mResult.mButton[0])->getMouseOverObject()), 0, -1);
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
            }
        }
    } else {
        setupItemDetail(true, false, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
        cControl* t0 = mpDecideCtrl;
        if (t0 != nullptr) {
            cGUIInstAnimation* t1 = mResult.mButton[0].mpInstance;
            t0->addMouseTouchListLight(static_cast<cGUIInstance*>(t1), static_cast<cGUIObject*>((&mResult.mButton[0])->getMouseOverObject()), 0, -1);
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
            }
        }
    }
}

__attribute__((weak)) void uGUICraft::setupColorOrder() {
    DDON_STUB("uGUICraft::setupColorOrder")
    /* stub */
}

void uGUICraft::setupColorItem() {
    cGUIObjMessage* t0 = mMain.mpObjMsgGuide;
    setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 137u), 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mMain.mpObjMsgHeader00), "", 0u, false);
    cGUIObjMessage* t1 = mMain.mpObjMsgHeader01;
    setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 151u), 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mMain.mpObjMsgHeader02), "", 0u, false);
    cGUIObjMessage* t2 = mMain.mpObjMsgHeader03;
    setObjectMessage(static_cast<cGUIObject*>(t2), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 136u), 0u, false);
    if (mMain.mpObjNullHeader != nullptr) {
        mMain.mpObjNullHeader->setVisible(false);
    }
    mMakeItem.mUpGradeTab.setVisible(false);
    mMakeItem.mMakeTab.setVisible(false);
    mPawnSel.mTab.setVisible(false);
    setObjectMessage(static_cast<cGUIObject*>(mMakeItem.mpObjMsgNotice), "", 0u, false);
    setupColorItemCategory();
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    if (mpCheckCtrl == nullptr) {
        return;
    }
    mpCheckCtrl->mCtrlF = mpCheckCtrl->mCtrlF & 0xFFFFFFF7u;
}

void uGUICraft::setupColorItemCategory() {
    initListCategory();
    if (mpCategoryCtrl != nullptr) {
        mpCategoryCtrl->resetItemNum(7, static_cast<const u32*>(nullptr), 0);
        mpCategoryCtrl->clearMouseTouchList();
        for (u32 i = 0; i != 7; i = i + 1u) {
            setInstanceVisible(static_cast<cGUIInstance*>(mMakeItem.mCategory[i].mpInstAnim), true);
            setInstanceVisible(static_cast<cGUIInstance*>(mMakeItem.mCategory[i].mpInstAnimColor), true);
            const unsigned int t0 = color_category_table[i];
            cGUIObjMessage* t1 = mMakeItem.mCategory[i].mpObjMsg;
            setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDParamRes, color_text_table[t0 - 1u]), 0u, false);
            cGUIObjTextureSet* t2 = mMakeItem.mCategory[i].mpObjTexColor;
            const MtColor& t3 = cGUIUtility::getColorFromCraftColorNo(t0);
            if (t2 != nullptr) {
                t2->setColor(t3, 0u);
                t2->setColor(t3, 1u);
                t2->setColor(t3, 2u);
                t2->setColor(t3, 3u);
            }
            mpCategoryCtrl->addMouseTouchListLight(static_cast<cGUIInstance*>(mMakeItem.mCategory[i].mpInstAnim), static_cast<cGUIObject*>(mMakeItem.mCategory[i].mpObjPolyCollision), static_cast<s32>(i), -1);
        }
        if (mpCategoryCtrl != nullptr) {
            mpCategoryCtrl->mCtrlF = mpCategoryCtrl->mCtrlF & 0xFFFFFFF7u;
        }
    }
    setupColorItemRecipeList();
}

__attribute__((weak)) void uGUICraft::setupColorItemRecipeList() {
    DDON_STUB("uGUICraft::setupColorItemRecipeList")
    /* stub */
}

__attribute__((weak)) void uGUICraft::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUICraft::setupListItem")
    /* stub */
}

void uGUICraft::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgName), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgNum), "", 0u, false);
    cGUIUtility::setupGradeIcon(pItem->mpInstAnimGradeIcon, static_cast<rItemList::rItemParam*>(nullptr));
    if (pItem->mpObjTexIconExp != nullptr) {
        pItem->mpObjTexIconExp->setVisible(false);
    }
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mHeader.mpInstAnim), false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mHeader.mpObjMsgCraft), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mHeader.mpObjMsgLvVal), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mHeader.mpObjMsgExam), "", 0u, false);
}

__attribute__((weak)) void uGUICraft::setupAddListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUICraft::setupAddListItem")
    /* stub */
}

void uGUICraft::hideAddListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cAddListItem* pItem = static_cast<cAddListItem*>(pItemBase);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgName), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgNum), "", 0u, false);
}

void uGUICraft::setupPawnSelect() {
    if (mFlowNow != 5) {
        if (mFlowNow != 15) {
            cGUIObjMessage* t1 = mMain.mpObjMsgGuide;
            setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 155u), 0u, false);
            cGUIObjMessage* t2 = mMain.mpObjMsgHeader00;
            setObjectMessage(static_cast<cGUIObject*>(t2), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
            cGUIObjMessage* t3 = mMain.mpObjMsgHeader01;
            setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 29u), 0u, false);
            cGUIObjMessage* t4 = mMain.mpObjMsgHeader02;
            setObjectMessage(static_cast<cGUIObject*>(t4), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 30u), 0u, false);
            cGUIObjMessage* t5 = mMain.mpObjMsgHeader03;
            setObjectMessage(static_cast<cGUIObject*>(t5), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 31u), 0u, false);
            if (mMain.mpObjNullHeader != nullptr) {
                mMain.mpObjNullHeader->setVisible(true);
            }
            mPawnSel.mTab.setTabMessage(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 26u));
            mPawnSel.mTab.setTabMessage(1u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 27u));
            mPawnSel.mTab.setVisible(true);
            mMakeItem.mMakeTab.setVisible(false);
            mMakeItem.mUpGradeTab.setVisible(false);
            if (mpTabCtrl != nullptr) {
                mpTabCtrl->resetItemNum(2, static_cast<const u32*>(nullptr), 0);
                mPawnSel.mTab.setupMouseTouchList(static_cast<cControl*>(mpTabCtrl), -1);
                cHorizontalList* t6 = mpTabCtrl;
                if (mFlowNow == 6) {
                    if (t6 != nullptr) {
                        t6->mCtrlF = t6->mCtrlF & 0xFFFFFFF7u;
                        if (static_cast<unsigned int>(t6->getCurrentPos()) <= 1) {
                            mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t6->getCurrentPos()), true, true);
                        }
                    } else {
                        mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                    }
                } else {
                    if (t6 != nullptr) {
                        if (static_cast<unsigned int>(t6->getCurrentPos()) <= 1) {
                            mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t6->getCurrentPos()), true, true);
                        }
                    } else {
                        mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                    }
                }
                clearPawnSelectList();
                setupItemDetail(true, true, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                }
            } else {
                mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                clearPawnSelectList();
                setupItemDetail(true, true, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                }
            }
        } else {
            cGUIObjMessage* t0 = mMain.mpObjMsgGuide;
            setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 154u), 0u, false);
            cGUIObjMessage* t2 = mMain.mpObjMsgHeader00;
            setObjectMessage(static_cast<cGUIObject*>(t2), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
            cGUIObjMessage* t3 = mMain.mpObjMsgHeader01;
            setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 29u), 0u, false);
            cGUIObjMessage* t4 = mMain.mpObjMsgHeader02;
            setObjectMessage(static_cast<cGUIObject*>(t4), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 30u), 0u, false);
            cGUIObjMessage* t5 = mMain.mpObjMsgHeader03;
            setObjectMessage(static_cast<cGUIObject*>(t5), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 31u), 0u, false);
            if (mMain.mpObjNullHeader != nullptr) {
                mMain.mpObjNullHeader->setVisible(true);
            }
            mPawnSel.mTab.setTabMessage(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 26u));
            mPawnSel.mTab.setTabMessage(1u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 27u));
            mPawnSel.mTab.setVisible(true);
            mMakeItem.mMakeTab.setVisible(false);
            mMakeItem.mUpGradeTab.setVisible(false);
            if (mpTabCtrl != nullptr) {
                mpTabCtrl->resetItemNum(2, static_cast<const u32*>(nullptr), 0);
                mPawnSel.mTab.setupMouseTouchList(static_cast<cControl*>(mpTabCtrl), -1);
                cHorizontalList* t6 = mpTabCtrl;
                if (mFlowNow == 6) {
                    if (t6 != nullptr) {
                        t6->mCtrlF = t6->mCtrlF & 0xFFFFFFF7u;
                        if (static_cast<unsigned int>(t6->getCurrentPos()) <= 1) {
                            mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t6->getCurrentPos()), true, true);
                        }
                    } else {
                        mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                    }
                } else {
                    if (t6 != nullptr) {
                        if (static_cast<unsigned int>(t6->getCurrentPos()) <= 1) {
                            mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t6->getCurrentPos()), true, true);
                        }
                    } else {
                        mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                    }
                }
                clearPawnSelectList();
                setupItemDetail(true, true, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                }
            } else {
                mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                clearPawnSelectList();
                setupItemDetail(true, true, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                }
            }
        }
    } else {
        cGUIObjMessage* t0 = mMain.mpObjMsgGuide;
        setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 154u), 0u, false);
        cGUIObjMessage* t2 = mMain.mpObjMsgHeader00;
        setObjectMessage(static_cast<cGUIObject*>(t2), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
        cGUIObjMessage* t3 = mMain.mpObjMsgHeader01;
        setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 29u), 0u, false);
        cGUIObjMessage* t4 = mMain.mpObjMsgHeader02;
        setObjectMessage(static_cast<cGUIObject*>(t4), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 30u), 0u, false);
        cGUIObjMessage* t5 = mMain.mpObjMsgHeader03;
        setObjectMessage(static_cast<cGUIObject*>(t5), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 31u), 0u, false);
        if (mMain.mpObjNullHeader != nullptr) {
            mMain.mpObjNullHeader->setVisible(true);
        }
        mPawnSel.mTab.setTabMessage(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 26u));
        mPawnSel.mTab.setTabMessage(1u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 27u));
        mPawnSel.mTab.setVisible(true);
        mMakeItem.mMakeTab.setVisible(false);
        mMakeItem.mUpGradeTab.setVisible(false);
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->resetItemNum(2, static_cast<const u32*>(nullptr), 0);
            mPawnSel.mTab.setupMouseTouchList(static_cast<cControl*>(mpTabCtrl), -1);
            cHorizontalList* t6 = mpTabCtrl;
            if (mFlowNow == 6) {
                if (t6 != nullptr) {
                    t6->mCtrlF = t6->mCtrlF & 0xFFFFFFF7u;
                    if (static_cast<unsigned int>(t6->getCurrentPos()) <= 1) {
                        mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t6->getCurrentPos()), true, true);
                    }
                } else {
                    mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                }
            } else {
                if (t6 != nullptr) {
                    if (static_cast<unsigned int>(t6->getCurrentPos()) <= 1) {
                        mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t6->getCurrentPos()), true, true);
                    }
                } else {
                    mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                }
            }
            clearPawnSelectList();
            setupItemDetail(true, true, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
            }
        } else {
            mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
            clearPawnSelectList();
            setupItemDetail(true, true, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
            }
        }
    }
}

__attribute__((weak)) void uGUICraft::setupPawnSelectList(u32 type) {
    DDON_STUB("uGUICraft::setupPawnSelectList")
    /* stub */
}

__attribute__((weak)) void uGUICraft::setupOrderCommon() {
    DDON_STUB("uGUICraft::setupOrderCommon")
    /* stub */
}

__attribute__((weak)) void uGUICraft::setupOrder() {
    DDON_STUB("uGUICraft::setupOrder")
    /* stub */
}

void uGUICraft::setupOrderListCtrl(u32 list_num) {
    mOrder.mButtonIndex = list_num;
    list_num++;
    if (mpListCtrl == nullptr) {
        return;
    }
    mpListCtrl->resetItemNum(list_num, nullptr, mOrder.mSelect);
    mpListCtrl->clearMouseTouchList();
    u32 index = 0;
    for (u32 i = 0; i < list_num; i++) {
        if (i == mOrder.mCreateNumIndex) {
            mpListCtrl->addMouseTouchListLight(mOrder.mCreateNum.mpInstAnim, mOrder.mCreateNum.mpObjPolyMouseCollision, i, 0);
            mpListCtrl->addMouseTouchListLight(mOrder.mCreateNum.mpInstAnim, mOrder.mCreateNum.mpObjTexMouseCollision, i, 1);
        } else if (i == mOrder.mAnalyzeIndex) {
            mpListCtrl->addMouseTouchListLight(mOrder.mAnalyze.mpInstAnim, nullptr, i, -1);
        } else if (i != mOrder.mButtonIndex) {
            while (index < 6) {
                if (!mOrder.mList[index++].mIsSelectable) {
                    continue;
                }
                stOrderListItem& order = mOrder.mList[index - 1];
                mpListCtrl->addMouseTouchListLight(order.mpInstAnimTextBox, order.mpObjPolyIconCollision, i, 0);
                mpListCtrl->addMouseTouchListLight(order.mpInstAnimTextBox, order.mpObjTexTextCollision, i, 1);
                mOrder.mListIndex[i] = index - 1;
                break;
            }
        }
    }
}

void uGUICraft::setupOrderPawnInfo(uGUICraft::stOrderListItem& order, u32 pawn_id) {
    setInstanceVisible(order.mpInstNull, true);
    if (pawn_id != 0) {
        setObjectMessage(order.mpObjMsgTextBox, sCraftManager::getInstance()->getPawnName(pawn_id), 0, false);
        const u32 level = sCraftManager::getInstance()->getPawnRank(pawn_id);
        mTempStr.format("%d", level);
        setObjectMessage(order.mpObjMsgLv, mTempStr.ptr(), 0, false);
        order.mCraftLvIcon.setLevel(level);
        order.mCraftLvIcon.setVisible(true);
        if (sCraftManager::getInstance()->isMyPawn(pawn_id)) {
            cGUIUtility::setVisible(order.mpObjNullCraftNum, false);
            setObjectMessage(order.mpObjMsgCraftNum, "", 0, false);
        } else {
            cGUIUtility::setVisible(order.mpObjNullCraftNum, true);
            const u32 craft_num = sCraftManager::getInstance()->getCraftCtrl()->getCraftMoreTimeSub(pawn_id);
            const bool isEnough = craft_num >= sCraftManager::getInstance()->mCraftCtrl.mCreateCount;
            const MtColor color = isEnough ? mOrder.mCraftNumDefColor : sGUIExt::FONT_COLOR_ERROR;
            mTempStr.format("%d", craft_num);
            setObjectMessageColor(order.mpObjMsgCraftNum, mTempStr.ptr(), color, 0, false);
            if (!isEnough) {
                mOrder.mIsEnoughCraftCount = false;
            }
        }
    } else {
        setObjectMessage(order.mpObjMsgTextBox, getCmnMsg(41), 0, false);
        setObjectMessage(order.mpObjMsgLv, "", 0, false);
        order.mCraftLvIcon.setVisible(false);
        cGUIUtility::setVisible(order.mpObjNullCraftNum, false);
    }
}

__attribute__((weak)) void uGUICraft::setupTotal() {
    DDON_STUB("uGUICraft::setupTotal")
    /* stub */
}

void uGUICraft::setupStatus(u32 pawn_id) {
    if (pawn_id == 0) {
        return;
    }
    setObjectMessage(mStatus.mpObjMsgTitle, getMsg(30), 0, false);
    setObjectMessage(mStatus.mpObjMsgName, sCraftManager::getInstance()->getPawnName(pawn_id), 0, false);
    const u32 level = sCraftManager::getInstance()->getPawnRank(pawn_id);
    mTempStr.format("%d", level);
    setObjectMessage(mStatus.mpObjMsgLevelVal, mTempStr, 0, false);
    mStatus.mCraftLvIcon.setLevel(level);
    mStatus.mCraftLvIcon.setVisible(true);
    const u32 now_rank = sCraftManager::getInstance()->getPawnRank(pawn_id);
    const u32 now_rank_limit = sCraftManager::getInstance()->getPawnRankLimit(pawn_id);
    const u32 base_exp = now_rank > 1 ? sCraftManager::getInstance()->getPawnCraftNextExp(now_rank - 1) : 0;
    const u32 now_exp = sCraftManager::getInstance()->getPawnCraftExp(pawn_id) - base_exp;
    const u32 next_exp = sCraftManager::getInstance()->getPawnCraftNextExp(now_rank) - base_exp;
    setStatusGauge(mStatus.mpObjTexExpGauge, nullptr, now_exp, next_exp, true);
    cGUIUtility::setVisible(mStatus.mpObjTexExpGauge, true);
    if (now_rank < now_rank_limit) {
        setMsgAnalyzerWork(0, static_cast<s32>(now_exp));
        setMsgAnalyzerWork(1, static_cast<s32>(next_exp));
    } else {
        mTempStr.format("%s%s", getCmnMsg(41), getCmnMsg(41));
        setMsgAnalyzerWork(0, mTempStr);
        setMsgAnalyzerWork(1, mTempStr);
    }
    setObjectMessage(mStatus.mpObjMsgExp, getMenuMsg(18), 0, false);
    for (u32 i = 0; i < 5; i++) {
        setObjectMessage(mStatus.mParam[i].mpObjMsg, getMsg(skill_name[i]), 0, false);
        mTempStr.format("%d", sCraftManager::getInstance()->getPawnSkillLv(pawn_id, i));
        setObjectMessage(mStatus.mParam[i].mpObjMsgVal, mTempStr, 0, false);
    }
}

void uGUICraft::setupProgress() {
    setObjectMessage(static_cast<cGUIObject*>(mMain.mpObjMsgGuide), "", 0u, false);
    cGUIObjMessage* t0 = mMain.mpObjMsgHeader00;
    setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
    cGUIObjMessage* t1 = mMain.mpObjMsgHeader01;
    setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 29u), 0u, false);
    cGUIObjMessage* t2 = mMain.mpObjMsgHeader02;
    setObjectMessage(static_cast<cGUIObject*>(t2), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 151u), 0u, false);
    cGUIObjMessage* t3 = mMain.mpObjMsgHeader03;
    setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 150u), 0u, false);
    if (mMain.mpObjNullHeader != nullptr) {
        mMain.mpObjNullHeader->setVisible(true);
    }
    clearPawnSelectList();
    setInstanceVisible(static_cast<cGUIInstance*>(mPawnList.mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mTotal.mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mStatus.mpInstNull), false);
}

__attribute__((weak)) void uGUICraft::setupProgressPawnList() {
    DDON_STUB("uGUICraft::setupProgressPawnList")
    /* stub */
}

__attribute__((weak)) void uGUICraft::setupProgressDetail() {
    DDON_STUB("uGUICraft::setupProgressDetail")
    /* stub */
}

__attribute__((weak)) void uGUICraft::setupMakeResultWait() {
    DDON_STUB("uGUICraft::setupMakeResultWait")
    /* stub */
}

void uGUICraft::setupMakeResult() {
    // Approximate from the ELF
    if (mIsFurniture) {
        if (mpButtonCtrl != nullptr) {
            mpButtonCtrl->resetItemNum(1, static_cast<const u32*>(nullptr), 0);
            mpButtonCtrl->clearMouseTouchList();
            cHorizontalList* t0 = mpButtonCtrl;
            if (t0 != nullptr) {
                cGUIInstAnimation* t1 = mResult.mButton[0].mpInstance;
                t0->addMouseTouchListLight(static_cast<cGUIInstance*>(t1), static_cast<cGUIObject*>((&mResult.mButton[0])->getMouseOverObject()), 0, -1);
                mResult.mButton[0].setEnable(true);
                cHorizontalList* t6 = mpButtonCtrl;
                if (t6 != nullptr) {
                    t6->mCtrlF = t6->mCtrlF & 0xFFFFFFF7u;
                    if (mpDecideCtrl != nullptr) {
                        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                        bool t7 = t6->getFocus();
                        s32 t8 = t6->getCurrentPos();
                        (&mResult.mButton[0])->setFocus(t7 && (t8 == 0));
                        (&mResult.mButton[1])->setFocus(t7 && (t8 == 1));
                        if (mpDetail != nullptr) {
                            mpDetail->resetPageType();
                        }
                        setupItemDetail(true, false, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                    } else {
                        bool t7 = t6->getFocus();
                        s32 t8 = t6->getCurrentPos();
                        (&mResult.mButton[0])->setFocus(t7 && (t8 == 0));
                        (&mResult.mButton[1])->setFocus(t7 && (t8 == 1));
                        if (mpDetail != nullptr) {
                            mpDetail->resetPageType();
                        }
                        setupItemDetail(true, false, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                    }
                } else {
                    if (mpDecideCtrl != nullptr) {
                        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                    }
                    (&mResult.mButton[0])->setFocus(false);
                    (&mResult.mButton[1])->setFocus(false);
                    if (mpDetail != nullptr) {
                        mpDetail->resetPageType();
                    }
                    setupItemDetail(true, false, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                }
            } else {
                mResult.mButton[0].setEnable(true);
                cHorizontalList* t6 = mpButtonCtrl;
                if (t6 != nullptr) {
                    t6->mCtrlF = t6->mCtrlF & 0xFFFFFFF7u;
                    if (mpDecideCtrl != nullptr) {
                        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                        bool t7 = t6->getFocus();
                        s32 t8 = t6->getCurrentPos();
                        (&mResult.mButton[0])->setFocus(t7 && (t8 == 0));
                        (&mResult.mButton[1])->setFocus(t7 && (t8 == 1));
                        if (mpDetail != nullptr) {
                            mpDetail->resetPageType();
                        }
                        setupItemDetail(true, false, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                    } else {
                        bool t7 = t6->getFocus();
                        s32 t8 = t6->getCurrentPos();
                        (&mResult.mButton[0])->setFocus(t7 && (t8 == 0));
                        (&mResult.mButton[1])->setFocus(t7 && (t8 == 1));
                        if (mpDetail != nullptr) {
                            mpDetail->resetPageType();
                        }
                        setupItemDetail(true, false, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                    }
                } else {
                    if (mpDecideCtrl != nullptr) {
                        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                    }
                    (&mResult.mButton[0])->setFocus(false);
                    (&mResult.mButton[1])->setFocus(false);
                    if (mpDetail != nullptr) {
                        mpDetail->resetPageType();
                    }
                    setupItemDetail(true, false, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                }
            }
        } else {
            mResult.mButton[0].setEnable(true);
            cHorizontalList* t6 = mpButtonCtrl;
            if (t6 != nullptr) {
                t6->mCtrlF = t6->mCtrlF & 0xFFFFFFF7u;
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                    bool t7 = t6->getFocus();
                    s32 t8 = t6->getCurrentPos();
                    (&mResult.mButton[0])->setFocus(t7 && (t8 == 0));
                    (&mResult.mButton[1])->setFocus(t7 && (t8 == 1));
                    if (mpDetail != nullptr) {
                        mpDetail->resetPageType();
                    }
                    setupItemDetail(true, false, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                } else {
                    bool t7 = t6->getFocus();
                    s32 t8 = t6->getCurrentPos();
                    (&mResult.mButton[0])->setFocus(t7 && (t8 == 0));
                    (&mResult.mButton[1])->setFocus(t7 && (t8 == 1));
                    if (mpDetail != nullptr) {
                        mpDetail->resetPageType();
                    }
                    setupItemDetail(true, false, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                }
            } else {
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                }
                (&mResult.mButton[0])->setFocus(false);
                (&mResult.mButton[1])->setFocus(false);
                if (mpDetail != nullptr) {
                    mpDetail->resetPageType();
                }
                setupItemDetail(true, false, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
            }
        }
    } else {
        if (mpButtonCtrl != nullptr) {
            mpButtonCtrl->resetItemNum(2, static_cast<const u32*>(nullptr), 1);
            mpButtonCtrl->clearMouseTouchList();
            cHorizontalList* t2 = mpButtonCtrl;
            if (t2 != nullptr) {
                cGUIInstAnimation* t3 = mResult.mButton[0].mpInstance;
                t2->addMouseTouchListLight(static_cast<cGUIInstance*>(t3), static_cast<cGUIObject*>((&mResult.mButton[0])->getMouseOverObject()), 0, -1);
                cHorizontalList* t4 = mpButtonCtrl;
                if (t4 != nullptr) {
                    cGUIInstAnimation* t5 = mResult.mButton[1].mpInstance;
                    t4->addMouseTouchListLight(static_cast<cGUIInstance*>(t5), static_cast<cGUIObject*>((&mResult.mButton[1])->getMouseOverObject()), 1, -1);
                    mResult.mButton[0].setEnable(mIsEnableReceiveBag);
                    mResult.mButton[1].setEnable(mIsEnableReceiveBox);
                    cHorizontalList* t6 = mpButtonCtrl;
                    if (t6 != nullptr) {
                        t6->mCtrlF = t6->mCtrlF & 0xFFFFFFF7u;
                        if (mpDecideCtrl != nullptr) {
                            mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                            bool t7 = t6->getFocus();
                            s32 t8 = t6->getCurrentPos();
                            (&mResult.mButton[0])->setFocus(t7 && (t8 == 0));
                            (&mResult.mButton[1])->setFocus(t7 && (t8 == 1));
                            if (mpDetail != nullptr) {
                                mpDetail->resetPageType();
                            }
                            setupItemDetail(true, false, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                        } else {
                            bool t7 = t6->getFocus();
                            s32 t8 = t6->getCurrentPos();
                            (&mResult.mButton[0])->setFocus(t7 && (t8 == 0));
                            (&mResult.mButton[1])->setFocus(t7 && (t8 == 1));
                            if (mpDetail != nullptr) {
                                mpDetail->resetPageType();
                            }
                            setupItemDetail(true, false, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                        }
                    } else {
                        if (mpDecideCtrl != nullptr) {
                            mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                        }
                        (&mResult.mButton[0])->setFocus(false);
                        (&mResult.mButton[1])->setFocus(false);
                        if (mpDetail != nullptr) {
                            mpDetail->resetPageType();
                        }
                        setupItemDetail(true, false, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                    }
                } else {
                    mResult.mButton[0].setEnable(mIsEnableReceiveBag);
                    mResult.mButton[1].setEnable(mIsEnableReceiveBox);
                    cHorizontalList* t6 = mpButtonCtrl;
                    if (t6 != nullptr) {
                        t6->mCtrlF = t6->mCtrlF & 0xFFFFFFF7u;
                        if (mpDecideCtrl != nullptr) {
                            mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                            bool t7 = t6->getFocus();
                            s32 t8 = t6->getCurrentPos();
                            (&mResult.mButton[0])->setFocus(t7 && (t8 == 0));
                            (&mResult.mButton[1])->setFocus(t7 && (t8 == 1));
                            if (mpDetail != nullptr) {
                                mpDetail->resetPageType();
                            }
                            setupItemDetail(true, false, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                        } else {
                            bool t7 = t6->getFocus();
                            s32 t8 = t6->getCurrentPos();
                            (&mResult.mButton[0])->setFocus(t7 && (t8 == 0));
                            (&mResult.mButton[1])->setFocus(t7 && (t8 == 1));
                            if (mpDetail != nullptr) {
                                mpDetail->resetPageType();
                            }
                            setupItemDetail(true, false, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                        }
                    } else {
                        if (mpDecideCtrl != nullptr) {
                            mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                        }
                        (&mResult.mButton[0])->setFocus(false);
                        (&mResult.mButton[1])->setFocus(false);
                        if (mpDetail != nullptr) {
                            mpDetail->resetPageType();
                        }
                        setupItemDetail(true, false, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                    }
                }
            } else {
                mResult.mButton[0].setEnable(mIsEnableReceiveBag);
                mResult.mButton[1].setEnable(mIsEnableReceiveBox);
                cHorizontalList* t6 = mpButtonCtrl;
                if (t6 != nullptr) {
                    t6->mCtrlF = t6->mCtrlF & 0xFFFFFFF7u;
                    if (mpDecideCtrl != nullptr) {
                        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                        bool t7 = t6->getFocus();
                        s32 t8 = t6->getCurrentPos();
                        (&mResult.mButton[0])->setFocus(t7 && (t8 == 0));
                        (&mResult.mButton[1])->setFocus(t7 && (t8 == 1));
                        if (mpDetail != nullptr) {
                            mpDetail->resetPageType();
                        }
                        setupItemDetail(true, false, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                    } else {
                        bool t7 = t6->getFocus();
                        s32 t8 = t6->getCurrentPos();
                        (&mResult.mButton[0])->setFocus(t7 && (t8 == 0));
                        (&mResult.mButton[1])->setFocus(t7 && (t8 == 1));
                        if (mpDetail != nullptr) {
                            mpDetail->resetPageType();
                        }
                        setupItemDetail(true, false, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                    }
                } else {
                    if (mpDecideCtrl != nullptr) {
                        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                    }
                    (&mResult.mButton[0])->setFocus(false);
                    (&mResult.mButton[1])->setFocus(false);
                    if (mpDetail != nullptr) {
                        mpDetail->resetPageType();
                    }
                    setupItemDetail(true, false, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                }
            }
        } else {
            mResult.mButton[0].setEnable(mIsEnableReceiveBag);
            mResult.mButton[1].setEnable(mIsEnableReceiveBox);
            cHorizontalList* t6 = mpButtonCtrl;
            if (t6 != nullptr) {
                t6->mCtrlF = t6->mCtrlF & 0xFFFFFFF7u;
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                    bool t7 = t6->getFocus();
                    s32 t8 = t6->getCurrentPos();
                    (&mResult.mButton[0])->setFocus(t7 && (t8 == 0));
                    (&mResult.mButton[1])->setFocus(t7 && (t8 == 1));
                    if (mpDetail != nullptr) {
                        mpDetail->resetPageType();
                    }
                    setupItemDetail(true, false, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                } else {
                    bool t7 = t6->getFocus();
                    s32 t8 = t6->getCurrentPos();
                    (&mResult.mButton[0])->setFocus(t7 && (t8 == 0));
                    (&mResult.mButton[1])->setFocus(t7 && (t8 == 1));
                    if (mpDetail != nullptr) {
                        mpDetail->resetPageType();
                    }
                    setupItemDetail(true, false, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                }
            } else {
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                }
                (&mResult.mButton[0])->setFocus(false);
                (&mResult.mButton[1])->setFocus(false);
                if (mpDetail != nullptr) {
                    mpDetail->resetPageType();
                }
                setupItemDetail(true, false, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
            }
        }
    }
}

__attribute__((weak)) void uGUICraft::setupLvUp() {
    DDON_STUB("uGUICraft::setupLvUp")
    /* stub */
}

void uGUICraft::setupExam() {
    // Approximate from the ELF
    setSequenceId(mExam.mpInstAnim, 2u, true);
    setupExamSub(sCraftManager::getInstance()->mCraftRankUp.getPawnId(), false);
    mExam.mButton.setMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 141u));
    (&mExam.mButton)->setFocus(true);
    if (mExam.mButton.mpInstance != nullptr) {
        mExam.mButton.mpInstance->setVisible(true);
        cControl* t0 = mpDecideCtrl;
        if (t0 != nullptr) {
            cGUIInstAnimation* t1 = mExam.mButton.mpInstance;
            t0->addMouseTouchListLight(static_cast<cGUIInstance*>(t1), static_cast<cGUIObject*>((&mExam.mButton)->getMouseOverObject()), 0, -1);
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 34u);
            sQuestManagerExt::getInstance()->notifyOpenCraftExam();
        } else {
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 34u);
            sQuestManagerExt::getInstance()->notifyOpenCraftExam();
        }
    } else {
        cControl* t0 = mpDecideCtrl;
        if (t0 != nullptr) {
            cGUIInstAnimation* t1 = mExam.mButton.mpInstance;
            t0->addMouseTouchListLight(static_cast<cGUIInstance*>(t1), static_cast<cGUIObject*>((&mExam.mButton)->getMouseOverObject()), 0, -1);
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 34u);
            sQuestManagerExt::getInstance()->notifyOpenCraftExam();
        } else {
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 34u);
            sQuestManagerExt::getInstance()->notifyOpenCraftExam();
        }
    }
}

__attribute__((weak)) void uGUICraft::setupExamSub(u32 pawn_id, bool isCleared) {
    DDON_STUB("uGUICraft::setupExamSub")
    /* stub */
}

void uGUICraft::setupExamClear() {
    // Approximate from the ELF
    setInstanceVisible(static_cast<cGUIInstance*>(mExam.mpInstNull), true);
    setInstanceVisible(static_cast<cGUIInstance*>(mPoint.mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mPawnList.mpInstNull), false);
    mExam.mButton.setMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 139u));
    (&mExam.mButton)->setFocus(true);
    if (mExam.mButton.mpInstance != nullptr) {
        mExam.mButton.mpInstance->setVisible(true);
        cControl* t0 = mpDecideCtrl;
        if (t0 != nullptr) {
            cGUIInstAnimation* t1 = mExam.mButton.mpInstance;
            t0->addMouseTouchListLight(static_cast<cGUIInstance*>(t1), static_cast<cGUIObject*>((&mExam.mButton)->getMouseOverObject()), 0, -1);
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
            }
        } else {
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
            }
        }
    } else {
        cControl* t0 = mpDecideCtrl;
        if (t0 != nullptr) {
            cGUIInstAnimation* t1 = mExam.mButton.mpInstance;
            t0->addMouseTouchListLight(static_cast<cGUIInstance*>(t1), static_cast<cGUIObject*>((&mExam.mButton)->getMouseOverObject()), 0, -1);
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
            }
        } else {
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
            }
        }
    }
}

void uGUICraft::setupPointPawnSelect() {
    setInstanceVisible(static_cast<cGUIInstance*>(mPawnList.mpInstNull), false);
    cGUIObjMessage* t0 = mMain.mpObjMsgGuide;
    setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 156u), 0u, false);
    cGUIObjMessage* t1 = mMain.mpObjMsgHeader00;
    setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 28u), 0u, false);
    cGUIObjMessage* t2 = mMain.mpObjMsgHeader01;
    setObjectMessage(static_cast<cGUIObject*>(t2), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 29u), 0u, false);
    cGUIObjMessage* t3 = mMain.mpObjMsgHeader02;
    setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 30u), 0u, false);
    cGUIObjMessage* t4 = mMain.mpObjMsgHeader03;
    setObjectMessage(static_cast<cGUIObject*>(t4), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 142u), 0u, false);
    if (mMain.mpObjNullHeader != nullptr) {
        mMain.mpObjNullHeader->setVisible(true);
    }
    mPawnSel.mTab.setTabMessage(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 26u));
    mPawnSel.mTab.setTabMessage(1u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 27u));
    mPawnSel.mTab.setVisible(true);
    mMakeItem.mMakeTab.setVisible(false);
    mMakeItem.mUpGradeTab.setVisible(false);
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->resetItemNum(2, static_cast<const u32*>(nullptr), 0);
        mPawnSel.mTab.setupMouseTouchList(static_cast<cControl*>(mpTabCtrl), -1);
        if (mpTabCtrl != nullptr) {
            if (static_cast<unsigned int>(mpTabCtrl->getCurrentPos()) <= 1) {
                mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
            }
        } else {
            mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
        }
    } else {
        mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
    }
    clearPawnSelectList();
    if (mpDecideCtrl == nullptr) {
        return;
    }
    mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
}

__attribute__((weak)) void uGUICraft::setupPointPawnSelectList() {
    DDON_STUB("uGUICraft::setupPointPawnSelectList")
    /* stub */
}

__attribute__((weak)) void uGUICraft::setupPawnPoint() {
    DDON_STUB("uGUICraft::setupPawnPoint")
    /* stub */
}

void uGUICraft::setupPointInput() {
    setInstanceVisible(mMain.mpInstNull, false);
    setInstanceVisible(mPawnSel.mpInstNull, false);
    setInstanceVisible(mPoint.mpInstNull, true);
    
    const u32 select = [this]() -> u32 {
        switch (mFlowNow) {
        case FLOW_MAKE_CATEGORY:
        case FLOW_MAKE_ITEM:
        case FLOW_UPGRADE_CATEGORY:
        case FLOW_UPGRADE_ITEM:
        case FLOW_CREST_CATEGORY:
        case FLOW_CREST_ITEM:
        case FLOW_COLOR_CATEGORY:
        case FLOW_COLOR_ITEM:
        case FLOW_COLOR_ADD_CATEGORY:
        case FLOW_COLOR_ADD_ITEM:
            return mMakeItem.mListCtrl.getCtrl() != nullptr
                ? mMakeItem.mListCtrl.getCtrl()->getCurrentPos() : 0;
        case FLOW_MAKE_ADD:
        case FLOW_CREST_ADD:
            return mAddItem.mListCtrl.getCtrl() != nullptr
                ? mAddItem.mListCtrl.getCtrl()->getCurrentPos() : 0;
        default:
            return mpListCtrl != nullptr ? mpListCtrl->getCurrentPos() : 0;
        }
    }();
    if (select < stPoint::skill_num) {
        stPointItem& item = mPoint.mItem[select];
        item.mNumBox.setMode(cReferenceUINumBox::MODE_EDIT);
    }
}

__attribute__((weak)) void uGUICraft::adjustListCategoryCursor(bool isImmediate) {
    DDON_STUB("uGUICraft::adjustListCategoryCursor")
    /* stub */
}

__attribute__((weak)) void uGUICraft::adjustListItemCursor(bool isImmediate) {
    DDON_STUB("uGUICraft::adjustListItemCursor")
    /* stub */
}

__attribute__((weak)) void uGUICraft::adjustMakeOrderCursor() {
    DDON_STUB("uGUICraft::adjustMakeOrderCursor")
    /* stub */
}

__attribute__((weak)) void uGUICraft::adjustPawnListCursor(bool isImmediate) {
    DDON_STUB("uGUICraft::adjustPawnListCursor")
    /* stub */
}

__attribute__((weak)) void uGUICraft::adjustMakeAddItemCursor() {
    DDON_STUB("uGUICraft::adjustMakeAddItemCursor")
    /* stub */
}

__attribute__((weak)) void uGUICraft::adjustPawnPointCursor() {
    DDON_STUB("uGUICraft::adjustPawnPointCursor")
    /* stub */
}

void uGUICraft::clearPawnSelectList() {
    setObjectMessage(mMakeItem.mpObjMsgNotice, "", 0, false);
    for (u32 i = 0; i < 10; i++) {
        stPawnSelectListItem& list = mPawnSel.mList[i];
        setInstanceVisible(list.mpInstNull, false);
        list.mCraftLvIcon.setVisible(false);
        setObjectMessage(list.mpObjMsgName, "", 0, false);
        setObjectMessage(list.mpObjMsgLv, "", 0, false);
        setObjectMessage(list.mpObjMsgStatus, "", 0, false);
        setObjectMessage(list.mpObjMsgLimit, "", 0, false);
        setObjectMessage(list.mpObjMsgPoint, "", 0, false);
    }
    mPawnSel.mCursor.setVisible(false);
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpListCtrl != nullptr) {
        mpListCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpListCtrl != nullptr) {
        mpListCtrl->clearMouseTouchList();
    }
    clearProgressDetail();
    clearStatus();
}

void uGUICraft::clearStatus() {
    setObjectMessage(static_cast<cGUIObject*>(mStatus.mpObjMsgTitle), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mStatus.mpObjMsgName), "", 0u, false);
    if (mStatus.mCraftLvIcon.mpInstance != nullptr) {
        mStatus.mCraftLvIcon.mpInstance->setVisible(false);
    }
    setObjectMessage(static_cast<cGUIObject*>(mStatus.mpObjMsgLevelVal), "", 0u, false);
    if (mStatus.mpObjTexExpGauge != nullptr) {
        mStatus.mpObjTexExpGauge->setVisible(false);
        setObjectMessage(static_cast<cGUIObject*>(mStatus.mpObjMsgExp), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(mStatus.mParam[0].mpObjMsg), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(mStatus.mParam[0].mpObjMsgVal), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(mStatus.mParam[1].mpObjMsg), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(mStatus.mParam[1].mpObjMsgVal), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(mStatus.mParam[2].mpObjMsg), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(mStatus.mParam[2].mpObjMsgVal), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(mStatus.mParam[3].mpObjMsg), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(mStatus.mParam[3].mpObjMsgVal), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(mStatus.mParam[4].mpObjMsg), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(mStatus.mParam[4].mpObjMsgVal), "", 0u, false);
        cGUIInstance* t0 = getInstance(340u, false);
        if (t0 != nullptr) {
            t0->setVisible(true);
        }
    } else {
        setObjectMessage(static_cast<cGUIObject*>(mStatus.mpObjMsgExp), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(mStatus.mParam[0].mpObjMsg), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(mStatus.mParam[0].mpObjMsgVal), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(mStatus.mParam[1].mpObjMsg), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(mStatus.mParam[1].mpObjMsgVal), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(mStatus.mParam[2].mpObjMsg), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(mStatus.mParam[2].mpObjMsgVal), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(mStatus.mParam[3].mpObjMsg), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(mStatus.mParam[3].mpObjMsgVal), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(mStatus.mParam[4].mpObjMsg), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(mStatus.mParam[4].mpObjMsgVal), "", 0u, false);
        cGUIInstance* t0 = getInstance(340u, false);
        if (t0 != nullptr) {
            t0->setVisible(true);
        }
    }
}

void uGUICraft::clearProgressDetail() {
    // Approximate from the ELF
    setObjectMessage(static_cast<cGUIObject*>(mTotal.mpObjMsgTitle), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mTotal.mpObjMsgAnalyzeResult), "", 0u, false);
    if (mTotal.mPawnIcon[0].mpInstAnim != nullptr) {
        mTotal.mPawnIcon[0].mpInstAnim->setVisible(false);
    }
    setObjectMessage(static_cast<cGUIObject*>(mTotal.mPawnIcon[0].mpObjMsgNo), "", 0u, false);
    if (mTotal.mPawnIcon[1].mpInstAnim != nullptr) {
        mTotal.mPawnIcon[1].mpInstAnim->setVisible(false);
    }
    setObjectMessage(static_cast<cGUIObject*>(mTotal.mPawnIcon[1].mpObjMsgNo), "", 0u, false);
    if (mTotal.mPawnIcon[2].mpInstAnim != nullptr) {
        mTotal.mPawnIcon[2].mpInstAnim->setVisible(false);
    }
    setObjectMessage(static_cast<cGUIObject*>(mTotal.mPawnIcon[2].mpObjMsgNo), "", 0u, false);
    if (mTotal.mPawnIcon[3].mpInstAnim != nullptr) {
        mTotal.mPawnIcon[3].mpInstAnim->setVisible(false);
    }
    setObjectMessage(static_cast<cGUIObject*>(mTotal.mPawnIcon[3].mpObjMsgNo), "", 0u, false);
    for (unsigned int i4_3 = 0; i4_3 != 240; i4_3 = i4_3 + 48u) {
        setObjectMessage(reinterpret_cast<cGUIObject*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i4_3) + 55384)), "", 0u, false);
        setObjectMessage(reinterpret_cast<cGUIObject*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i4_3) + 55392)), "", 0u, false);
        setObjectMessage(reinterpret_cast<cGUIObject*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i4_3) + 55400)), "", 0u, false);
        setObjectMessage(reinterpret_cast<cGUIObject*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i4_3) + 55408)), "", 0u, false);
        setObjectMessage(reinterpret_cast<cGUIObject*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i4_3) + 55416)), "", 0u, false);
        setObjectMessage(reinterpret_cast<cGUIObject*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i4_3) + 55424)), "", 0u, false);
    }
    setObjectMessage(static_cast<cGUIObject*>(mTotal.mpObjMsgAnalyzeResult), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mTotal.mpObjMsgLegendSkill[0]), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mTotal.mpObjMsgLegendSkill[1]), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mTotal.mpObjMsgLegendSkill[2]), "", 0u, false);
    if (mTotal.mpInstAnimLoading != nullptr) {
        mTotal.mpInstAnimLoading->setVisible(false);
    }
    setInstanceVisible(static_cast<cGUIInstance*>(mTotal.mOrder.mpInstAnimAddItemIcon), false);
    if (mTotal.mOrder.mpObjRootProgress != nullptr) {
        mTotal.mOrder.mpObjRootProgress->setVisible(false);
    }
    if (mTotal.mOrder.mMainIcon.mpInstances.elems[0] != nullptr) {
        mTotal.mOrder.mMainIcon.mpInstances.elems[0]->cGUIInstance::setVisible(false);
    }
    if (mTotal.mOrder.mMainIcon.mpInstances.elems[1] != nullptr) {
        mTotal.mOrder.mMainIcon.mpInstances.elems[1]->cGUIInstance::setVisible(false);
    }
    if (mTotal.mOrder.mMainIcon.mpInstances.elems[2] != nullptr) {
        mTotal.mOrder.mMainIcon.mpInstances.elems[2]->cGUIInstance::setVisible(false);
    }
    setObjectMessage(static_cast<cGUIObject*>(mTotal.mOrder.mpObjMsgMainItem), "", 0u, false);
    if (mTotal.mOrder.mAddIcon.mpInstances.elems[0] != nullptr) {
        mTotal.mOrder.mAddIcon.mpInstances.elems[0]->cGUIInstance::setVisible(false);
    }
    if (mTotal.mOrder.mAddIcon.mpInstances.elems[1] != nullptr) {
        mTotal.mOrder.mAddIcon.mpInstances.elems[1]->cGUIInstance::setVisible(false);
    }
    if (mTotal.mOrder.mAddIcon.mpInstances.elems[2] != nullptr) {
        mTotal.mOrder.mAddIcon.mpInstances.elems[2]->cGUIInstance::setVisible(false);
    }
    setObjectMessage(static_cast<cGUIObject*>(mTotal.mOrder.mpObjMsgAddItem), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mTotal.mOrder.mpObjMsgMember), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mTotal.mOrder.mpObjMsgSub00), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mTotal.mOrder.mpObjMsgSub01), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mTotal.mOrder.mpObjMsgSub02), "", 0u, false);
    mTotal.mCharge.deleteData();
    if (mTotal.mCharge.mpInstance != nullptr) {
        mTotal.mCharge.mpInstance->setVisible(false);
    }
    if (mFlowNow != 36) {
        if (mpCraftDetail != nullptr) {
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpCraftDetail) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpCraftDetail) + 16) = t0 & 0xFFFFF7FFu;
            if ((t0 & 18439u) == 18434) {
                mpCraftDetail->callbackChangeVisibleTrueToFalse();
            }
        }
        if (mpDetail != nullptr) {
            mpDetail->mIsDraw = false;
            mpDetail->setCraftMode(false);
            mpDetail->reqRefresh();
            mpDetail->setItemParam(static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr), nCharacterData::EQUIP_SLOT_TYPE_START);
            return;
        }
    }
}

__attribute__((weak)) void uGUICraft::initPawnPoint() {
    DDON_STUB("uGUICraft::initPawnPoint")
    /* stub */
}

void uGUICraft::callEffect(u32 element_no) {
    if (mpEffectRes != nullptr) {
        sEffectExt::EfcParam dummy_param;
        cEfcHandle* pHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(mpEffectRes, 0, element_no, dummy_param, nullptr);
        if (pHandle != nullptr) {
            for (u32 i = 0u; i < 8u; ++i) {
                uEffect2DExt* pEffect = static_cast<sEffectExt*>(sEffect::getInstance())->getEffect2DUnit(pHandle, i);
                if (pEffect != nullptr) {
                    pEffect->setDrawView(64u);
                }
            }
        }
    }
    if (mpScreenSpace != nullptr) {
        uScreenSpace* pUnit = mpScreenSpace;
        typedef u32 t0 __attribute__((may_alias));
        t0& flags = *reinterpret_cast<t0*>(reinterpret_cast<u8*>(static_cast<cUnit*>(pUnit)) + 0x10);
        const u32 mask = ((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10) | 7u;
        const u32 drawn = ((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10) | cUnit::BEFLAG_MOVE;
        const u32 old = flags & mask;
        flags |= cUnit::UATTR_DRAW << 10;
        if (old == drawn && (flags & mask) != drawn) {
            pUnit->callbackChangeVisibleTrueToFalse();
        }
        mpScreenSpace->setMove(true);
    }
}

void uGUICraft::setMakeOrderPointerPos() {
    // Approximate from the ELF
    mPointerPos.x = MtVector2::Zero.x;
    mPointerPos.y = MtVector2::Zero.y;
    if (mpListCtrl != nullptr) {
        if (mpListCtrl->getFocus()) {
            if (mpListCtrl->mCurrentPos == static_cast<int>(mOrder.mCreateNumIndex)) {
                MtVector2 frame40(getObjectScreenPos(static_cast<cGUIObject*>(mOrder.mCreateNum.mpObjNullPointer), MtVector3::Zero));
                mPointerPos.x = frame40.x;
                mPointerPos.y = frame40.y;
                (&mOrder.mButton[0])->update();
                (&mOrder.mButton[1])->update();
            } else {
                if (mpListCtrl->mCurrentPos == static_cast<int>(mOrder.mAnalyzeIndex)) {
                    MtVector2 frame48(getObjectScreenPos(static_cast<cGUIObject*>(mOrder.mAnalyze.mpObjNullPointer), MtVector3::Zero));
                    mPointerPos.x = frame48.x;
                    mPointerPos.y = frame48.y;
                    (&mOrder.mButton[0])->update();
                    (&mOrder.mButton[1])->update();
                } else {
                    if (mpListCtrl->mCurrentPos != static_cast<int>(mOrder.mButtonIndex)) {
                        if (mOrder.mListIndex[static_cast<unsigned int>(mpListCtrl->mCurrentPos)] < mOrder.mListNum) {
                            MtVector2 frame56(getObjectScreenPos(static_cast<cGUIObject*>(mOrder.mList[mOrder.mListIndex[static_cast<unsigned int>(mpListCtrl->mCurrentPos)]].mpObjNullPointerPos), MtVector3::Zero));
                            mPointerPos.x = frame56.x;
                            mPointerPos.y = frame56.y;
                            (&mOrder.mButton[0])->update();
                            (&mOrder.mButton[1])->update();
                        } else {
                            (&mOrder.mButton[0])->update();
                            (&mOrder.mButton[1])->update();
                        }
                    } else {
                        (&mOrder.mButton[0])->update();
                        (&mOrder.mButton[1])->update();
                    }
                }
            }
        } else {
            (&mOrder.mButton[0])->update();
            (&mOrder.mButton[1])->update();
        }
    } else {
        (&mOrder.mButton[0])->update();
        (&mOrder.mButton[1])->update();
    }
}

void uGUICraft::setupItemDetail(bool bDraw, bool bCraft, cItemParam* pParam, rItemList::rItemParam* pItemParam) {
    if (mFlowNow == FLOW_COLOR_ADD_ITEM) {
        return;
    }
    const u32 menu_category = getTopMenuPos();
    const bool isDrawCraftDetail = bDraw && bCraft;
    if (mpCraftDetail != nullptr) {
        mpCraftDetail->setDraw(isDrawCraftDetail);
        if (isDrawCraftDetail) {
            switch (menu_category) {
            case cMenuCraftMenu::CRAFT_MENU_ITEM_CREATE: {
                mpCraftDetail->setupInfo(nullptr, mRecipeType, mRecipeCategory, mRecipeIndex, mRecipeId);
                rCraftRecipe::cCraftRecipe* pRecipe = sCraftManager::getInstance()->getCraftRecipe(mRecipeType)->getRecipeList(mRecipeId);
                if (pRecipe != nullptr) {
                    pItemParam = sItemManager::getInstance()->getItemParam(pRecipe->getItemId());
                }
                break;
            }
            case cMenuCraftMenu::CRAFT_MENU_ITEM_UPGRADE:
                pParam = mpUpGradeEquip;
                mpCraftDetail->setupInfo(pParam, mRecipeType, mRecipeCategory, mRecipeIndex, mRecipeId);
                break;
            case cMenuCraftMenu::CRAFT_MENU_ELEMENT:
                pParam = mpUpGradeEquip;
                mpCraftDetail->setupCrestInfo(pParam);
                break;
            case cMenuCraftMenu::CRAFT_MENU_COLOR:
                pParam = mpUpGradeEquip;
                mpCraftDetail->setupColorInfo(pParam);
                if (mFlowNow != FLOW_COLOR_ADD_CATEGORY) {
                    break;
                }
            default:
                mpCraftDetail->setDraw(false);
                break;
            }
        }
    }
    if (mpDetail != nullptr) {
        mpDetail->setDraw(bDraw);
        mpDetail->setCraftMode(isDrawCraftDetail);
        mpDetail->reqRefresh();
        if (bDraw) {
            mpDetail->setUseCompare(false);
            mpDetail->setUseMockupOnly(false);
            mpDetail->setContext(nullptr, true);
            if (pParam == nullptr && pItemParam == nullptr) {
                nGUIItem::cItem& item = mpDetail->getItemParam();
                pParam = item.getItemParam();
                pItemParam = item.getResourceParam();
            }
            if (pParam != nullptr && pItemParam == nullptr) {
                pItemParam = sItemManager::getInstance()->getItemParam(pParam->getItemNo());
            }
            if (mCompPawnId == 0) {
                mpDetail->setContext(sContextManager::getInstance()->getContextMyPlayer(), true);
            } else {
                mpDetail->setContext(&mPawnContext, true);
            }
            if (mFlowNow == FLOW_COLOR_ADD_CATEGORY) {
                if (pParam != nullptr) {
                    mTempItemParam.copyParam(pParam);
                    const u32 color_index = getCategoryPos();
                    const u32 color_no = color_index < 7 ? color_category_table[color_index] : rItemList::rParam::CRAFT_COLOR_DEFAULT;
                    mTempItemParam.setColorNo(color_no);
                    mpDetail->setCraftMode(false);
                    mpDetail->setUseMockupOnly(true);
                    mpDetail->setItemParam(&mTempItemParam, pItemParam, nCharacterData::EQUIP_SLOT_TYPE_START);
                    mpDetail->refreshMockUp();
                }
            } else {
                const bool isCompareMake = menu_category == cMenuCraftMenu::CRAFT_MENU_ITEM_CREATE;
                                const bool isCompareUpgrade = menu_category == cMenuCraftMenu::CRAFT_MENU_ITEM_UPGRADE && mFlowNow != FLOW_UPGRADE_RESULT_WAIT && mFlowNow != FLOW_UPGRADE_RESULT;
                if (isCompareMake && pItemParam != nullptr) {
                    mpDetail->setUseCompare(true);
                    mpDetail->setItemParam(nullptr, pItemParam, nCharacterData::EQUIP_SLOT_TYPE_START);
                } else if (isCompareUpgrade && pParam != nullptr && pItemParam != nullptr) {
                    mpDetail->setUseCompare(true);
                    mTempEquipData.init();
                    const u32 category = pItemParam->getEquipCategory();
                    mTempEquipData.setEquip(category, 0, pParam);
                    mpDetail->setCompereEquipData(mTempEquipData);
                    mpDetail->setItemParam(&mTempItemParam, mTempItemParam.getItemParam(), nCharacterData::EQUIP_SLOT_TYPE_START);
                } else if (pParam != nullptr || pItemParam != nullptr) {
                    mpDetail->setItemParam(pParam, pItemParam, nCharacterData::EQUIP_SLOT_TYPE_START);
                }
            }
        } else {
            mpDetail->setItemParam(nullptr, nullptr, nCharacterData::EQUIP_SLOT_TYPE_START);
        }
    }
}

__attribute__((weak)) u32 uGUICraft::getSelectedPawnId() {
    DDON_STUB("uGUICraft::getSelectedPawnId")
    return {};
}

__attribute__((weak)) void uGUICraft::watchCraftProgressTime() {
    DDON_STUB("uGUICraft::watchCraftProgressTime")
    /* stub */
}

void uGUICraft::setupMakeTime(cGUIObjMessage* pObj, s32 sec) {
    sec += 59;
    const s32 sec_in_min = 60;
    const s32 sec_in_hour = 3600;
    const s32 hour = sec / sec_in_hour;
    const s32 min = (sec - hour * sec_in_hour) / sec_in_min;
    if (hour > 0) {
        setMsgAnalyzerWork(0, hour);
        setMsgAnalyzerWork(1, min);
        mTempStr.format("%s%s", getMsg(200), getMsg(132));
        setObjectMessage(pObj, mTempStr.ptr(), 0, false);
    } else if (min > 0) {
        setMsgAnalyzerWork(0, min);
        setObjectMessage(pObj, getMsg(132), 0, false);
    } else {
        setObjectMessage(pObj, "", 0, false);
    }
}

bool uGUICraft::checkUseItemCategory(u32 item_id, u32 use_item_cate_index) {
    rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(item_id);
    if (pItemParam != nullptr) {
        const u32 item_cate = pItemParam->mCategory;
        if (item_cate == rItemList::CATEGORY_USE_ITEM) {
            switch (use_item_cate_index) {
            case 0:
            case 1:
            case 2:
            case 3: {
                const u32 param_num = pItemParam->getItemParamNum();
                for (u32 i = 0; i < param_num; i++) {
                    rItemList::rParam* pParam = pItemParam->getItemParam(i);
                    if (pParam == nullptr) {
                        continue;
                    }
                    const u32 kind = pParam->getKindType();
                    switch (use_item_cate_index) {
                    case 0:
                        if (kind == rItemList::rParam::HP_RECOVER) {
                            return true;
                        }
                        break;
                    case 1:
                        if (kind == rItemList::rParam::ST_RECOVER) {
                            return true;
                        }
                        break;
                    case 2:
                        switch (kind) {
                        case rItemList::rParam::POISON_CLEAR:
                        case rItemList::rParam::SlOW_CLEAR:
                        case rItemList::rParam::SLEEP_CLEAR:
                        case rItemList::rParam::STAN_CLEAR:
                        case rItemList::rParam::WATER_CLEAR:
                        case rItemList::rParam::OIL_CLEAR:
                        case rItemList::rParam::SEAL_CLEAR:
                        case rItemList::rParam::SOFTBODY_CLEAR:
                        case rItemList::rParam::STONE_CLEAR:
                        case rItemList::rParam::GOLD_CLEAR:
                        case rItemList::rParam::SPREAD_CLEAR:
                        case rItemList::rParam::FREEZE_CLEAR:
                        case rItemList::rParam::FALLFIRE_CLEAR:
                        case rItemList::rParam::FALLICE_CLEAR:
                        case rItemList::rParam::FALLTHUNDER_CLEAR:
                        case rItemList::rParam::FALLSAINT_CLEAR:
                        case rItemList::rParam::FALLBLIND_CLEAR:
                        case rItemList::rParam::FALLATTACK_CLEAR:
                        case rItemList::rParam::FALLDEF_CLEAR:
                        case rItemList::rParam::FALLMAGIC_CLEAR:
                        case rItemList::rParam::FALLMAGICDEF_CLEAR:
                        case rItemList::rParam::BLIND_CLEAR:
                        case rItemList::rParam::THUNDER_CLEAR:
                        case rItemList::rParam::EROSION_CLEAR:
                            return true;
                        default:
                            break;
                        }
                        break;
                    case 3:
                        switch (kind) {
                        case rItemList::rParam::ATTACK_UP:
                        case rItemList::rParam::DEFENCE_UP:
                        case rItemList::rParam::MAGICATTACK_UP:
                        case rItemList::rParam::MAGICDEFENSE_UP:
                        case rItemList::rParam::POWERREV_UP:
                        case rItemList::rParam::DURABILITY_UP:
                        case rItemList::rParam::SPIRIT_UP:
                        case rItemList::rParam::HP_UP:
                        case rItemList::rParam::ENDURANCE_UP:
                        case rItemList::rParam::EROSION_GUARD_UP:
                            return true;
                        default:
                            break;
                        }
                        break;
                    default:
                        break;
                    }
                }
                break;
            }
            case 4:
                if (pItemParam->getUseType() == rItemList::USE_CATEGORY_THROW) {
                    return true;
                }
                break;
            case 5:
                switch (pItemParam->getUseType()) {
                case rItemList::USE_CATEGORY_MINE:
                case rItemList::USE_CATEGORY_LUMBER:
                case rItemList::USE_CATEGORY_KEY:
                case rItemList::USE_CATEGORY_DOOR_KEY:
                    return true;
                default:
                    break;
                }
                for (u32 i = 0; i < pItemParam->getItemParamNum(); i++) {
                    rItemList::rParam* pParam = pItemParam->getItemParam(i);
                    if (pParam != nullptr && pParam->getKindType() == rItemList::rParam::LANTERN_ON) {
                        return true;
                    }
                }
                break;
            default:
                break;
            }
        } else if (item_cate == rItemList::CATEGORY_JOB_ITEM) {
            if (use_item_cate_index == 6) {
                return true;
            }
        }
    }
    return false;
}

cItemParam* uGUICraft::getItemParam(u32 recipe_type, u32 category, u32 index) {
    cCraftRecipe* pManager = sCraftManager::getInstance()->getCraftRecipe(recipe_type);
    const u32 bag_type = pManager->getSelectItemBagType(category, index);
    MT_CTSTR uid = pManager->getSelectUID(category, index);
    sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(static_cast<nCharacterData::ITEM_BAG_TYPE>(bag_type));
    if (uid != nullptr) {
        if (pBag != nullptr) {
            u32 bag_index;
            if (pBag->searchItemUID(uid, &bag_index)) {
                return pBag->getItemParam(bag_index);
            }
        }
    }
    return nullptr;
}

void uGUICraft::eventDecide() {
    mSMENUdecide = true;
    if (static_cast<int>(mFlowNow) <= 11) {
        if (mFlowNow != 0) {
            if (mFlowNow == 1) {
                setFlowId(2u);
                mSMENUdecide = false;
            } else {
                if (mFlowNow == 2) {
                    sCraftManager::getInstance()->mCraftCtrl.setCreateCount(static_cast<u8>(1));
                    rCraftRecipe::cCraftRecipe* pRecipe = sCraftManager::getInstance()->getCraftRecipe(mRecipeType)->getRecipeList(mRecipeId);
                    if (pRecipe != nullptr) {
                        rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(pRecipe->getItemId());
                        if (pParam != nullptr) {
                            if (static_cast<unsigned int>(pParam->mCategory - 1) > 1) {
                                mOrder.mSelect = static_cast<u32>((pParam->mCategory == 5) ? 2 : 1);
                            } else {
                                mOrder.mSelect = 2;
                            }
                        }
                    }
                }
            }
        } else {
            if (mpTopSel != nullptr) {
                if (mpTopSel->mpListCtrl != nullptr) {
                    if (mpTopSel->mpListCtrl->getCurrentPos() != 1) {
                        if (mpTopSel->mpListCtrl->getCurrentPos() == 2) {
                            mMenuType = 2;
                        } else {
                            if (mpTopSel->mpListCtrl->getCurrentPos() == 3) {
                                mMenuType = 3;
                            } else {
                                mMenuType = 0;
                            }
                        }
                    } else {
                        mMenuType = 1;
                    }
                } else {
                    mMenuType = 0;
                }
                mpTopSel->hide();
            }
        }
    } else {
        if (static_cast<int>(mFlowNow) <= 19) {
            if (mFlowNow == 12) {
                setFlowId(13u);
                mSMENUdecide = false;
            }
        } else {
            if (static_cast<int>(mFlowNow) <= 30) {
                if (mFlowNow == 20) {
                    setFlowId(21u);
                    mSMENUdecide = false;
                }
            } else {
                if (static_cast<int>(mFlowNow) <= 45) {
                    if (mFlowNow != 31) {
                        if (mFlowNow == 35) {
                            setFlowId(36u);
                            mSMENUdecide = false;
                        } else {
                            if (mFlowNow == 41) {
                                mIsEndAnim = true;
                            }
                        }
                    } else {
                        setFlowId(32u);
                        mSMENUdecide = false;
                    }
                } else {
                    if (mFlowNow == 46) {
                        if (mpListCtrl != nullptr) {
                            if (mpListCtrl->mCurrentPos != 5) {
                                setFlowId(47u);
                                mSMENUdecide = false;
                            }
                        } else {
                            setFlowId(47u);
                            mSMENUdecide = false;
                        }
                    }
                }
            }
        }
    }
}

void uGUICraft::eventCancel() {
    mSMENUcancel = false;
    switch (mFlowNow) {
        case 0:
        {
            mSMENUcancel = true;
            break;
        }
        case 1:
        {
            mSMENUcancel = true;
            break;
        }
        case 2:
        {
            setFlowId(1u);
            break;
        }
        case 3:
        {
            mSMENUcancel = true;
            break;
        }
        case 4:
        {
            mSMENUcancel = true;
            break;
        }
        case 5:
        {
            mSMENUcancel = true;
            break;
        }
        case 6:
        {
            mSMENUcancel = true;
            break;
        }
        case 10:
        {
            mSMENUcancel = true;
            break;
        }
        case 12:
        {
            mSMENUcancel = true;
            break;
        }
        case 13:
        {
            setFlowId(12u);
            break;
        }
        case 14:
        {
            mSMENUcancel = true;
            break;
        }
        case 15:
        {
            mSMENUcancel = true;
            break;
        }
        case 16:
        {
            mSMENUcancel = true;
            break;
        }
        case 20:
        {
            mSMENUcancel = true;
            break;
        }
        case 21:
        {
            setFlowId(20u);
            break;
        }
        case 22:
        {
            mSMENUcancel = true;
            break;
        }
        case 23:
        {
            mSMENUcancel = true;
            break;
        }
        case 24:
        {
            mSMENUcancel = true;
            break;
        }
        case 31:
        {
            mSMENUcancel = true;
            break;
        }
        case 32:
        {
            setFlowId(31u);
            break;
        }
        case 33:
        {
            mSMENUcancel = true;
            break;
        }
        case 34:
        {
            mSMENUcancel = true;
            break;
        }
        case 35:
        {
            if (mpDetail != nullptr) {
                mpDetail->resetPageType();
                mSMENUcancel = true;
            } else {
                mSMENUcancel = true;
            }
            break;
        }
        case 36:
        {
            setFlowId(35u);
            break;
        }
        case 41:
        {
            mIsEndAnim = true;
            break;
        }
        case 45:
        {
            mSMENUcancel = true;
            break;
        }
        case 46:
        {
            mSMENUcancel = true;
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUICraft::eventCheck() {
    enum {
        TYPE_NONE,
        TYPE_MAIN_OFF,
        TYPE_SUB_OFF,
        TYPE_TOPPING_OFF,
        TYPE_CREST_OFF,
    };
    sCraftManager::cCraftPawnCtrl* pPawnCtrl = sCraftManager::getInstance()->getCraftCtrl();
    const u32 list_index = mOrder.mListIndex[mOrder.mSelect];
    u32 off_type = TYPE_NONE;
    u32 slot = 0;
    switch (mFlowNow) {
    case FLOW_MAKE_ORDER:
        if (list_index == 1) {
            off_type = TYPE_MAIN_OFF;
        } else if (list_index >= 2 && list_index <= 4) {
            off_type = TYPE_SUB_OFF;
            slot = list_index - 1;
        } else if (list_index == 5) {
            off_type = TYPE_TOPPING_OFF;
        }
        break;
    case FLOW_UPGRADE_ORDER:
        if (list_index == 2) {
            off_type = TYPE_MAIN_OFF;
        } else if (list_index >= 3 && list_index <= 5) {
            off_type = TYPE_SUB_OFF;
            slot = list_index - 2;
        }
        break;
    case FLOW_CREST_ORDER:
        if (list_index == 1) {
            off_type = TYPE_MAIN_OFF;
        } else if (list_index >= 2 && list_index <= 5) {
            off_type = TYPE_CREST_OFF;
            slot = list_index - 2;
        }
        break;
    case FLOW_COLOR_ORDER:
        if (list_index == 2) {
            off_type = TYPE_MAIN_OFF;
        }
        break;
    default:
        return;
    }
    switch (off_type) {
    case TYPE_NONE:
        return;
    case TYPE_MAIN_OFF:
        pPawnCtrl->resetSelectedCraftPawn();
        mOrder.mIsAnalyzed = false;
        break;
    case TYPE_SUB_OFF:
        pPawnCtrl->setCraftPawnId(0, slot);
        mOrder.mIsAnalyzed = false;
        break;
    case TYPE_TOPPING_OFF:
        pPawnCtrl->setToppingUID("", 0);
        mOrder.mIsAnalyzed = false;
        break;
    case TYPE_CREST_OFF:
        pPawnCtrl->setCraftElementUID(slot, "");
        break;
    default:
        break;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5);
    switch (mFlowNow) {
    case FLOW_MAKE_ORDER:
        setupOrder();
        break;
    case FLOW_UPGRADE_ORDER:
        setupUpGradeOrder();
        break;
    case FLOW_CREST_ORDER:
        setupCrestOrder();
        break;
    case FLOW_COLOR_ORDER:
        setupColorOrder();
        break;
    default:
        break;
    }
}

__attribute__((weak)) void uGUICraft::eventAdjustCursor() {
    DDON_STUB("uGUICraft::eventAdjustCursor")
    /* stub */
}

void uGUICraft::eventAdjustTab() {
    // Approximate from the ELF
    if (mFlowNow > 32u) {
        if (static_cast<int>(mFlowNow) <= 30) {
            if (static_cast<int>(mFlowNow) <= 5) {
                if (mFlowNow != 1) {
                    if (mFlowNow != 2) {
                        adjustListCategoryCursor(false);
                        adjustListItemCursor(false);
                    } else {
                        if (mpTabCtrl != nullptr) {
                            s32 t3 = mpTabCtrl->getCurrentPos();
                            if (static_cast<unsigned int>(t3) <= 4) {
                                mMakeItem.mMakeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t3), true, true);
                            }
                            mTempTabPos = static_cast<u32>(t3);
                            setFlowId(1u);
                            setupRequestRecipeCategory();
                            setupMakeCategory();
                            adjustListCategoryCursor(false);
                            adjustListItemCursor(false);
                        } else {
                            mMakeItem.mMakeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                            mTempTabPos = 0;
                            setFlowId(1u);
                            setupRequestRecipeCategory();
                            setupMakeCategory();
                            adjustListCategoryCursor(false);
                            adjustListItemCursor(false);
                        }
                    }
                } else {
                    if (mpTabCtrl != nullptr) {
                        s32 t0 = mpTabCtrl->getCurrentPos();
                        if (static_cast<unsigned int>(t0) <= 4) {
                            mMakeItem.mMakeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t0), true, true);
                        }
                        mTempTabPos = static_cast<u32>(t0);
                        setupRequestRecipeCategory();
                        setupMakeCategory();
                        adjustListCategoryCursor(false);
                        adjustListItemCursor(false);
                    } else {
                        mMakeItem.mMakeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                        mTempTabPos = 0;
                        setupRequestRecipeCategory();
                        setupMakeCategory();
                        adjustListCategoryCursor(false);
                        adjustListItemCursor(false);
                    }
                }
            } else {
                if (static_cast<int>(mFlowNow) > 11) {
                    switch (mFlowNow - 12u) {
                        case 0:
                        {
                            if (mpTabCtrl != nullptr) {
                                s32 t4 = mpTabCtrl->getCurrentPos();
                                if (static_cast<unsigned int>(t4) > 1) {
                                    mTempTabPos = static_cast<u32>(t4);
                                    setupRequestRecipeCategory();
                                    setupUpGradeCategory();
                                    adjustListCategoryCursor(false);
                                    adjustListItemCursor(false);
                                } else {
                                    mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t4), true, true);
                                    mTempTabPos = static_cast<u32>(t4);
                                    setupRequestRecipeCategory();
                                    setupUpGradeCategory();
                                    adjustListCategoryCursor(false);
                                    adjustListItemCursor(false);
                                }
                            } else {
                                mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                mTempTabPos = 0;
                                setupRequestRecipeCategory();
                                setupUpGradeCategory();
                                adjustListCategoryCursor(false);
                                adjustListItemCursor(false);
                            }
                            break;
                        }
                        case 1:
                        {
                            if (mpTabCtrl != nullptr) {
                                s32 t5 = mpTabCtrl->getCurrentPos();
                                if (static_cast<unsigned int>(t5) > 1) {
                                    mTempTabPos = static_cast<u32>(t5);
                                    setFlowId(12u);
                                    setupRequestRecipeCategory();
                                    setupUpGradeCategory();
                                    adjustListCategoryCursor(false);
                                    adjustListItemCursor(false);
                                } else {
                                    mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t5), true, true);
                                    mTempTabPos = static_cast<u32>(t5);
                                    setFlowId(12u);
                                    setupRequestRecipeCategory();
                                    setupUpGradeCategory();
                                    adjustListCategoryCursor(false);
                                    adjustListItemCursor(false);
                                }
                            } else {
                                mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                mTempTabPos = 0;
                                setFlowId(12u);
                                setupRequestRecipeCategory();
                                setupUpGradeCategory();
                                adjustListCategoryCursor(false);
                                adjustListItemCursor(false);
                            }
                            break;
                        }
                        case 4:
                        {
                            if (mpTabCtrl == nullptr) {
                                mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                clearPawnSelectList();
                                adjustListCategoryCursor(false);
                                adjustListItemCursor(false);
                            } else {
                                if (static_cast<unsigned int>(mpTabCtrl->getCurrentPos()) <= 1) {
                                    mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                                    clearPawnSelectList();
                                    adjustListCategoryCursor(false);
                                    adjustListItemCursor(false);
                                } else {
                                    clearPawnSelectList();
                                    adjustListCategoryCursor(false);
                                    adjustListItemCursor(false);
                                }
                            }
                            break;
                        }
                        case 8:
                        {
                            if (mpTabCtrl != nullptr) {
                                s32 t6 = mpTabCtrl->getCurrentPos();
                                if (static_cast<unsigned int>(t6) <= 1) {
                                    mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t6), true, true);
                                    mTempTabPos = static_cast<u32>(t6);
                                    setupUpGradeCategory();
                                    adjustListCategoryCursor(false);
                                    adjustListItemCursor(false);
                                } else {
                                    mTempTabPos = static_cast<u32>(t6);
                                    setupUpGradeCategory();
                                    adjustListCategoryCursor(false);
                                    adjustListItemCursor(false);
                                }
                            } else {
                                mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                mTempTabPos = 0;
                                setupUpGradeCategory();
                                adjustListCategoryCursor(false);
                                adjustListItemCursor(false);
                            }
                            break;
                        }
                        case 9:
                        {
                            if (mpTabCtrl != nullptr) {
                                s32 t7 = mpTabCtrl->getCurrentPos();
                                if (static_cast<unsigned int>(t7) > 1) {
                                    mTempTabPos = static_cast<u32>(t7);
                                    setFlowId(20u);
                                    setupUpGradeCategory();
                                    adjustListCategoryCursor(false);
                                    adjustListItemCursor(false);
                                } else {
                                    mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t7), true, true);
                                    mTempTabPos = static_cast<u32>(t7);
                                    setFlowId(20u);
                                    setupUpGradeCategory();
                                    adjustListCategoryCursor(false);
                                    adjustListItemCursor(false);
                                }
                            } else {
                                mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                mTempTabPos = 0;
                                setFlowId(20u);
                                setupUpGradeCategory();
                                adjustListCategoryCursor(false);
                                adjustListItemCursor(false);
                            }
                            break;
                        }
                        default:
                        {
                            adjustListCategoryCursor(false);
                            adjustListItemCursor(false);
                            break;
                        }
                    }
                } else {
                    if (mFlowNow == 6) {
                        if (mpTabCtrl != nullptr) {
                            if (static_cast<unsigned int>(mpTabCtrl->getCurrentPos()) <= 1) {
                                mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                            }
                        } else {
                            mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                        }
                        clearPawnSelectList();
                        setupItemDetail(true, true, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                    }
                    adjustListCategoryCursor(false);
                    adjustListItemCursor(false);
                }
            }
        } else {
            if (mFlowNow != 31) {
                if (mFlowNow != 32) {
                    adjustListCategoryCursor(false);
                    adjustListItemCursor(false);
                } else {
                    if (mpTabCtrl != nullptr) {
                        s32 t2 = mpTabCtrl->getCurrentPos();
                        if (static_cast<unsigned int>(t2) <= 1) {
                            mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t2), true, true);
                        }
                        mTempTabPos = static_cast<u32>(t2);
                        setFlowId(31u);
                        setupUpGradeCategory();
                        adjustListCategoryCursor(false);
                        adjustListItemCursor(false);
                    } else {
                        mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                        mTempTabPos = 0;
                        setFlowId(31u);
                        setupUpGradeCategory();
                        adjustListCategoryCursor(false);
                        adjustListItemCursor(false);
                    }
                }
            } else {
                if (mpTabCtrl != nullptr) {
                    s32 t1 = mpTabCtrl->getCurrentPos();
                    if (static_cast<unsigned int>(t1) <= 1) {
                        mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t1), true, true);
                    }
                    mTempTabPos = static_cast<u32>(t1);
                    setupUpGradeCategory();
                    adjustListCategoryCursor(false);
                    adjustListItemCursor(false);
                } else {
                    mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                    mTempTabPos = 0;
                    setupUpGradeCategory();
                    adjustListCategoryCursor(false);
                    adjustListItemCursor(false);
                }
            }
        }
    } else {
        if (((0x180303006ul >> (mFlowNow & 63u)) & 1ul) == 0) {
            if (static_cast<int>(mFlowNow) <= 30) {
                if (static_cast<int>(mFlowNow) <= 5) {
                    if (mFlowNow != 1) {
                        if (mFlowNow != 2) {
                            adjustListCategoryCursor(false);
                            adjustListItemCursor(false);
                        } else {
                            if (mpTabCtrl != nullptr) {
                                s32 t3 = mpTabCtrl->getCurrentPos();
                                if (static_cast<unsigned int>(t3) <= 4) {
                                    mMakeItem.mMakeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t3), true, true);
                                }
                                mTempTabPos = static_cast<u32>(t3);
                                setFlowId(1u);
                                setupRequestRecipeCategory();
                                setupMakeCategory();
                                adjustListCategoryCursor(false);
                                adjustListItemCursor(false);
                            } else {
                                mMakeItem.mMakeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                mTempTabPos = 0;
                                setFlowId(1u);
                                setupRequestRecipeCategory();
                                setupMakeCategory();
                                adjustListCategoryCursor(false);
                                adjustListItemCursor(false);
                            }
                        }
                    } else {
                        if (mpTabCtrl != nullptr) {
                            s32 t0 = mpTabCtrl->getCurrentPos();
                            if (static_cast<unsigned int>(t0) <= 4) {
                                mMakeItem.mMakeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t0), true, true);
                            }
                            mTempTabPos = static_cast<u32>(t0);
                            setupRequestRecipeCategory();
                            setupMakeCategory();
                            adjustListCategoryCursor(false);
                            adjustListItemCursor(false);
                        } else {
                            mMakeItem.mMakeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                            mTempTabPos = 0;
                            setupRequestRecipeCategory();
                            setupMakeCategory();
                            adjustListCategoryCursor(false);
                            adjustListItemCursor(false);
                        }
                    }
                } else {
                    if (static_cast<int>(mFlowNow) > 11) {
                        switch (mFlowNow - 12u) {
                            case 0:
                            {
                                if (mpTabCtrl != nullptr) {
                                    s32 t4 = mpTabCtrl->getCurrentPos();
                                    if (static_cast<unsigned int>(t4) > 1) {
                                        mTempTabPos = static_cast<u32>(t4);
                                        setupRequestRecipeCategory();
                                        setupUpGradeCategory();
                                        adjustListCategoryCursor(false);
                                        adjustListItemCursor(false);
                                    } else {
                                        mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t4), true, true);
                                        mTempTabPos = static_cast<u32>(t4);
                                        setupRequestRecipeCategory();
                                        setupUpGradeCategory();
                                        adjustListCategoryCursor(false);
                                        adjustListItemCursor(false);
                                    }
                                } else {
                                    mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                    mTempTabPos = 0;
                                    setupRequestRecipeCategory();
                                    setupUpGradeCategory();
                                    adjustListCategoryCursor(false);
                                    adjustListItemCursor(false);
                                }
                                break;
                            }
                            case 1:
                            {
                                if (mpTabCtrl != nullptr) {
                                    s32 t5 = mpTabCtrl->getCurrentPos();
                                    if (static_cast<unsigned int>(t5) > 1) {
                                        mTempTabPos = static_cast<u32>(t5);
                                        setFlowId(12u);
                                        setupRequestRecipeCategory();
                                        setupUpGradeCategory();
                                        adjustListCategoryCursor(false);
                                        adjustListItemCursor(false);
                                    } else {
                                        mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t5), true, true);
                                        mTempTabPos = static_cast<u32>(t5);
                                        setFlowId(12u);
                                        setupRequestRecipeCategory();
                                        setupUpGradeCategory();
                                        adjustListCategoryCursor(false);
                                        adjustListItemCursor(false);
                                    }
                                } else {
                                    mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                    mTempTabPos = 0;
                                    setFlowId(12u);
                                    setupRequestRecipeCategory();
                                    setupUpGradeCategory();
                                    adjustListCategoryCursor(false);
                                    adjustListItemCursor(false);
                                }
                                break;
                            }
                            case 4:
                            {
                                if (mpTabCtrl == nullptr) {
                                    mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                    clearPawnSelectList();
                                    adjustListCategoryCursor(false);
                                    adjustListItemCursor(false);
                                } else {
                                    if (static_cast<unsigned int>(mpTabCtrl->getCurrentPos()) <= 1) {
                                        mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                                        clearPawnSelectList();
                                        adjustListCategoryCursor(false);
                                        adjustListItemCursor(false);
                                    } else {
                                        clearPawnSelectList();
                                        adjustListCategoryCursor(false);
                                        adjustListItemCursor(false);
                                    }
                                }
                                break;
                            }
                            case 8:
                            {
                                if (mpTabCtrl != nullptr) {
                                    s32 t6 = mpTabCtrl->getCurrentPos();
                                    if (static_cast<unsigned int>(t6) <= 1) {
                                        mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t6), true, true);
                                        mTempTabPos = static_cast<u32>(t6);
                                        setupUpGradeCategory();
                                        adjustListCategoryCursor(false);
                                        adjustListItemCursor(false);
                                    } else {
                                        mTempTabPos = static_cast<u32>(t6);
                                        setupUpGradeCategory();
                                        adjustListCategoryCursor(false);
                                        adjustListItemCursor(false);
                                    }
                                } else {
                                    mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                    mTempTabPos = 0;
                                    setupUpGradeCategory();
                                    adjustListCategoryCursor(false);
                                    adjustListItemCursor(false);
                                }
                                break;
                            }
                            case 9:
                            {
                                if (mpTabCtrl != nullptr) {
                                    s32 t7 = mpTabCtrl->getCurrentPos();
                                    if (static_cast<unsigned int>(t7) > 1) {
                                        mTempTabPos = static_cast<u32>(t7);
                                        setFlowId(20u);
                                        setupUpGradeCategory();
                                        adjustListCategoryCursor(false);
                                        adjustListItemCursor(false);
                                    } else {
                                        mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t7), true, true);
                                        mTempTabPos = static_cast<u32>(t7);
                                        setFlowId(20u);
                                        setupUpGradeCategory();
                                        adjustListCategoryCursor(false);
                                        adjustListItemCursor(false);
                                    }
                                } else {
                                    mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                    mTempTabPos = 0;
                                    setFlowId(20u);
                                    setupUpGradeCategory();
                                    adjustListCategoryCursor(false);
                                    adjustListItemCursor(false);
                                }
                                break;
                            }
                            default:
                            {
                                adjustListCategoryCursor(false);
                                adjustListItemCursor(false);
                                break;
                            }
                        }
                    } else {
                        if (mFlowNow == 6) {
                            if (mpTabCtrl != nullptr) {
                                if (static_cast<unsigned int>(mpTabCtrl->getCurrentPos()) <= 1) {
                                    mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                                }
                            } else {
                                mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                            }
                            clearPawnSelectList();
                            setupItemDetail(true, true, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                        }
                        adjustListCategoryCursor(false);
                        adjustListItemCursor(false);
                    }
                }
            } else {
                if (mFlowNow != 31) {
                    if (mFlowNow != 32) {
                        adjustListCategoryCursor(false);
                        adjustListItemCursor(false);
                    } else {
                        if (mpTabCtrl != nullptr) {
                            s32 t2 = mpTabCtrl->getCurrentPos();
                            if (static_cast<unsigned int>(t2) <= 1) {
                                mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t2), true, true);
                            }
                            mTempTabPos = static_cast<u32>(t2);
                            setFlowId(31u);
                            setupUpGradeCategory();
                            adjustListCategoryCursor(false);
                            adjustListItemCursor(false);
                        } else {
                            mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                            mTempTabPos = 0;
                            setFlowId(31u);
                            setupUpGradeCategory();
                            adjustListCategoryCursor(false);
                            adjustListItemCursor(false);
                        }
                    }
                } else {
                    if (mpTabCtrl != nullptr) {
                        s32 t1 = mpTabCtrl->getCurrentPos();
                        if (static_cast<unsigned int>(t1) <= 1) {
                            mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t1), true, true);
                        }
                        mTempTabPos = static_cast<u32>(t1);
                        setupUpGradeCategory();
                        adjustListCategoryCursor(false);
                        adjustListItemCursor(false);
                    } else {
                        mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                        mTempTabPos = 0;
                        setupUpGradeCategory();
                        adjustListCategoryCursor(false);
                        adjustListItemCursor(false);
                    }
                }
            }
        } else {
            mTempCategoryPos = 0;
            mTempListPos = 0;
            mTempScrollPos = 0.0f;
            if (mpCategoryCtrl == nullptr) {
                if (static_cast<int>(mFlowNow) <= 30) {
                    if (static_cast<int>(mFlowNow) <= 5) {
                        if (mFlowNow != 1) {
                            if (mFlowNow != 2) {
                                adjustListCategoryCursor(false);
                                adjustListItemCursor(false);
                            } else {
                                if (mpTabCtrl != nullptr) {
                                    s32 t3 = mpTabCtrl->getCurrentPos();
                                    if (static_cast<unsigned int>(t3) <= 4) {
                                        mMakeItem.mMakeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t3), true, true);
                                    }
                                    mTempTabPos = static_cast<u32>(t3);
                                    setFlowId(1u);
                                    setupRequestRecipeCategory();
                                    setupMakeCategory();
                                    adjustListCategoryCursor(false);
                                    adjustListItemCursor(false);
                                } else {
                                    mMakeItem.mMakeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                    mTempTabPos = 0;
                                    setFlowId(1u);
                                    setupRequestRecipeCategory();
                                    setupMakeCategory();
                                    adjustListCategoryCursor(false);
                                    adjustListItemCursor(false);
                                }
                            }
                        } else {
                            if (mpTabCtrl != nullptr) {
                                s32 t0 = mpTabCtrl->getCurrentPos();
                                if (static_cast<unsigned int>(t0) <= 4) {
                                    mMakeItem.mMakeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t0), true, true);
                                }
                                mTempTabPos = static_cast<u32>(t0);
                                setupRequestRecipeCategory();
                                setupMakeCategory();
                                adjustListCategoryCursor(false);
                                adjustListItemCursor(false);
                            } else {
                                mMakeItem.mMakeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                mTempTabPos = 0;
                                setupRequestRecipeCategory();
                                setupMakeCategory();
                                adjustListCategoryCursor(false);
                                adjustListItemCursor(false);
                            }
                        }
                    } else {
                        if (static_cast<int>(mFlowNow) > 11) {
                            switch (mFlowNow - 12u) {
                                case 0:
                                {
                                    if (mpTabCtrl != nullptr) {
                                        s32 t4 = mpTabCtrl->getCurrentPos();
                                        if (static_cast<unsigned int>(t4) > 1) {
                                            mTempTabPos = static_cast<u32>(t4);
                                            setupRequestRecipeCategory();
                                            setupUpGradeCategory();
                                            adjustListCategoryCursor(false);
                                            adjustListItemCursor(false);
                                        } else {
                                            mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t4), true, true);
                                            mTempTabPos = static_cast<u32>(t4);
                                            setupRequestRecipeCategory();
                                            setupUpGradeCategory();
                                            adjustListCategoryCursor(false);
                                            adjustListItemCursor(false);
                                        }
                                    } else {
                                        mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                        mTempTabPos = 0;
                                        setupRequestRecipeCategory();
                                        setupUpGradeCategory();
                                        adjustListCategoryCursor(false);
                                        adjustListItemCursor(false);
                                    }
                                    break;
                                }
                                case 1:
                                {
                                    if (mpTabCtrl != nullptr) {
                                        s32 t5 = mpTabCtrl->getCurrentPos();
                                        if (static_cast<unsigned int>(t5) > 1) {
                                            mTempTabPos = static_cast<u32>(t5);
                                            setFlowId(12u);
                                            setupRequestRecipeCategory();
                                            setupUpGradeCategory();
                                            adjustListCategoryCursor(false);
                                            adjustListItemCursor(false);
                                        } else {
                                            mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t5), true, true);
                                            mTempTabPos = static_cast<u32>(t5);
                                            setFlowId(12u);
                                            setupRequestRecipeCategory();
                                            setupUpGradeCategory();
                                            adjustListCategoryCursor(false);
                                            adjustListItemCursor(false);
                                        }
                                    } else {
                                        mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                        mTempTabPos = 0;
                                        setFlowId(12u);
                                        setupRequestRecipeCategory();
                                        setupUpGradeCategory();
                                        adjustListCategoryCursor(false);
                                        adjustListItemCursor(false);
                                    }
                                    break;
                                }
                                case 4:
                                {
                                    if (mpTabCtrl == nullptr) {
                                        mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                        clearPawnSelectList();
                                        adjustListCategoryCursor(false);
                                        adjustListItemCursor(false);
                                    } else {
                                        if (static_cast<unsigned int>(mpTabCtrl->getCurrentPos()) <= 1) {
                                            mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                                            clearPawnSelectList();
                                            adjustListCategoryCursor(false);
                                            adjustListItemCursor(false);
                                        } else {
                                            clearPawnSelectList();
                                            adjustListCategoryCursor(false);
                                            adjustListItemCursor(false);
                                        }
                                    }
                                    break;
                                }
                                case 8:
                                {
                                    if (mpTabCtrl != nullptr) {
                                        s32 t6 = mpTabCtrl->getCurrentPos();
                                        if (static_cast<unsigned int>(t6) <= 1) {
                                            mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t6), true, true);
                                            mTempTabPos = static_cast<u32>(t6);
                                            setupUpGradeCategory();
                                            adjustListCategoryCursor(false);
                                            adjustListItemCursor(false);
                                        } else {
                                            mTempTabPos = static_cast<u32>(t6);
                                            setupUpGradeCategory();
                                            adjustListCategoryCursor(false);
                                            adjustListItemCursor(false);
                                        }
                                    } else {
                                        mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                        mTempTabPos = 0;
                                        setupUpGradeCategory();
                                        adjustListCategoryCursor(false);
                                        adjustListItemCursor(false);
                                    }
                                    break;
                                }
                                case 9:
                                {
                                    if (mpTabCtrl != nullptr) {
                                        s32 t7 = mpTabCtrl->getCurrentPos();
                                        if (static_cast<unsigned int>(t7) > 1) {
                                            mTempTabPos = static_cast<u32>(t7);
                                            setFlowId(20u);
                                            setupUpGradeCategory();
                                            adjustListCategoryCursor(false);
                                            adjustListItemCursor(false);
                                        } else {
                                            mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t7), true, true);
                                            mTempTabPos = static_cast<u32>(t7);
                                            setFlowId(20u);
                                            setupUpGradeCategory();
                                            adjustListCategoryCursor(false);
                                            adjustListItemCursor(false);
                                        }
                                    } else {
                                        mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                        mTempTabPos = 0;
                                        setFlowId(20u);
                                        setupUpGradeCategory();
                                        adjustListCategoryCursor(false);
                                        adjustListItemCursor(false);
                                    }
                                    break;
                                }
                                default:
                                {
                                    adjustListCategoryCursor(false);
                                    adjustListItemCursor(false);
                                    break;
                                }
                            }
                        } else {
                            if (mFlowNow == 6) {
                                if (mpTabCtrl != nullptr) {
                                    if (static_cast<unsigned int>(mpTabCtrl->getCurrentPos()) <= 1) {
                                        mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                                    }
                                } else {
                                    mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                }
                                clearPawnSelectList();
                                setupItemDetail(true, true, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                            }
                            adjustListCategoryCursor(false);
                            adjustListItemCursor(false);
                        }
                    }
                } else {
                    if (mFlowNow != 31) {
                        if (mFlowNow != 32) {
                            adjustListCategoryCursor(false);
                            adjustListItemCursor(false);
                        } else {
                            if (mpTabCtrl != nullptr) {
                                s32 t2 = mpTabCtrl->getCurrentPos();
                                if (static_cast<unsigned int>(t2) <= 1) {
                                    mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t2), true, true);
                                }
                                mTempTabPos = static_cast<u32>(t2);
                                setFlowId(31u);
                                setupUpGradeCategory();
                                adjustListCategoryCursor(false);
                                adjustListItemCursor(false);
                            } else {
                                mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                mTempTabPos = 0;
                                setFlowId(31u);
                                setupUpGradeCategory();
                                adjustListCategoryCursor(false);
                                adjustListItemCursor(false);
                            }
                        }
                    } else {
                        if (mpTabCtrl != nullptr) {
                            s32 t1 = mpTabCtrl->getCurrentPos();
                            if (static_cast<unsigned int>(t1) <= 1) {
                                mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t1), true, true);
                            }
                            mTempTabPos = static_cast<u32>(t1);
                            setupUpGradeCategory();
                            adjustListCategoryCursor(false);
                            adjustListItemCursor(false);
                        } else {
                            mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                            mTempTabPos = 0;
                            setupUpGradeCategory();
                            adjustListCategoryCursor(false);
                            adjustListItemCursor(false);
                        }
                    }
                }
            } else {
                mpCategoryCtrl->setCurrentPos(0, false);
                if (static_cast<int>(mFlowNow) <= 30) {
                    if (static_cast<int>(mFlowNow) <= 5) {
                        if (mFlowNow != 1) {
                            if (mFlowNow != 2) {
                                adjustListCategoryCursor(false);
                                adjustListItemCursor(false);
                            } else {
                                if (mpTabCtrl != nullptr) {
                                    s32 t3 = mpTabCtrl->getCurrentPos();
                                    if (static_cast<unsigned int>(t3) <= 4) {
                                        mMakeItem.mMakeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t3), true, true);
                                    }
                                    mTempTabPos = static_cast<u32>(t3);
                                    setFlowId(1u);
                                    setupRequestRecipeCategory();
                                    setupMakeCategory();
                                    adjustListCategoryCursor(false);
                                    adjustListItemCursor(false);
                                } else {
                                    mMakeItem.mMakeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                    mTempTabPos = 0;
                                    setFlowId(1u);
                                    setupRequestRecipeCategory();
                                    setupMakeCategory();
                                    adjustListCategoryCursor(false);
                                    adjustListItemCursor(false);
                                }
                            }
                        } else {
                            if (mpTabCtrl != nullptr) {
                                s32 t0 = mpTabCtrl->getCurrentPos();
                                if (static_cast<unsigned int>(t0) <= 4) {
                                    mMakeItem.mMakeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t0), true, true);
                                }
                                mTempTabPos = static_cast<u32>(t0);
                                setupRequestRecipeCategory();
                                setupMakeCategory();
                                adjustListCategoryCursor(false);
                                adjustListItemCursor(false);
                            } else {
                                mMakeItem.mMakeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                mTempTabPos = 0;
                                setupRequestRecipeCategory();
                                setupMakeCategory();
                                adjustListCategoryCursor(false);
                                adjustListItemCursor(false);
                            }
                        }
                    } else {
                        if (static_cast<int>(mFlowNow) > 11) {
                            switch (mFlowNow - 12u) {
                                case 0:
                                {
                                    if (mpTabCtrl != nullptr) {
                                        s32 t4 = mpTabCtrl->getCurrentPos();
                                        if (static_cast<unsigned int>(t4) > 1) {
                                            mTempTabPos = static_cast<u32>(t4);
                                            setupRequestRecipeCategory();
                                            setupUpGradeCategory();
                                            adjustListCategoryCursor(false);
                                            adjustListItemCursor(false);
                                        } else {
                                            mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t4), true, true);
                                            mTempTabPos = static_cast<u32>(t4);
                                            setupRequestRecipeCategory();
                                            setupUpGradeCategory();
                                            adjustListCategoryCursor(false);
                                            adjustListItemCursor(false);
                                        }
                                    } else {
                                        mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                        mTempTabPos = 0;
                                        setupRequestRecipeCategory();
                                        setupUpGradeCategory();
                                        adjustListCategoryCursor(false);
                                        adjustListItemCursor(false);
                                    }
                                    break;
                                }
                                case 1:
                                {
                                    if (mpTabCtrl != nullptr) {
                                        s32 t5 = mpTabCtrl->getCurrentPos();
                                        if (static_cast<unsigned int>(t5) > 1) {
                                            mTempTabPos = static_cast<u32>(t5);
                                            setFlowId(12u);
                                            setupRequestRecipeCategory();
                                            setupUpGradeCategory();
                                            adjustListCategoryCursor(false);
                                            adjustListItemCursor(false);
                                        } else {
                                            mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t5), true, true);
                                            mTempTabPos = static_cast<u32>(t5);
                                            setFlowId(12u);
                                            setupRequestRecipeCategory();
                                            setupUpGradeCategory();
                                            adjustListCategoryCursor(false);
                                            adjustListItemCursor(false);
                                        }
                                    } else {
                                        mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                        mTempTabPos = 0;
                                        setFlowId(12u);
                                        setupRequestRecipeCategory();
                                        setupUpGradeCategory();
                                        adjustListCategoryCursor(false);
                                        adjustListItemCursor(false);
                                    }
                                    break;
                                }
                                case 4:
                                {
                                    if (mpTabCtrl != nullptr) {
                                        if (static_cast<unsigned int>(mpTabCtrl->getCurrentPos()) > 1) {
                                            clearPawnSelectList();
                                            adjustListCategoryCursor(false);
                                            adjustListItemCursor(false);
                                        } else {
                                            mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                                            clearPawnSelectList();
                                            adjustListCategoryCursor(false);
                                            adjustListItemCursor(false);
                                        }
                                    } else {
                                        mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                        clearPawnSelectList();
                                        adjustListCategoryCursor(false);
                                        adjustListItemCursor(false);
                                    }
                                    break;
                                }
                                case 8:
                                {
                                    if (mpTabCtrl != nullptr) {
                                        s32 t6 = mpTabCtrl->getCurrentPos();
                                        if (static_cast<unsigned int>(t6) > 1) {
                                            mTempTabPos = static_cast<u32>(t6);
                                            setupUpGradeCategory();
                                            adjustListCategoryCursor(false);
                                            adjustListItemCursor(false);
                                        } else {
                                            mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t6), true, true);
                                            mTempTabPos = static_cast<u32>(t6);
                                            setupUpGradeCategory();
                                            adjustListCategoryCursor(false);
                                            adjustListItemCursor(false);
                                        }
                                    } else {
                                        mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                        mTempTabPos = 0;
                                        setupUpGradeCategory();
                                        adjustListCategoryCursor(false);
                                        adjustListItemCursor(false);
                                    }
                                    break;
                                }
                                case 9:
                                {
                                    if (mpTabCtrl != nullptr) {
                                        s32 t7 = mpTabCtrl->getCurrentPos();
                                        if (static_cast<unsigned int>(t7) > 1) {
                                            mTempTabPos = static_cast<u32>(t7);
                                            setFlowId(20u);
                                            setupUpGradeCategory();
                                            adjustListCategoryCursor(false);
                                            adjustListItemCursor(false);
                                        } else {
                                            mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t7), true, true);
                                            mTempTabPos = static_cast<u32>(t7);
                                            setFlowId(20u);
                                            setupUpGradeCategory();
                                            adjustListCategoryCursor(false);
                                            adjustListItemCursor(false);
                                        }
                                    } else {
                                        mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                        mTempTabPos = 0;
                                        setFlowId(20u);
                                        setupUpGradeCategory();
                                        adjustListCategoryCursor(false);
                                        adjustListItemCursor(false);
                                    }
                                    break;
                                }
                                default:
                                {
                                    adjustListCategoryCursor(false);
                                    adjustListItemCursor(false);
                                    break;
                                }
                            }
                        } else {
                            if (mFlowNow == 6) {
                                if (mpTabCtrl != nullptr) {
                                    if (static_cast<unsigned int>(mpTabCtrl->getCurrentPos()) <= 1) {
                                        mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                                    }
                                } else {
                                    mPawnSel.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                }
                                clearPawnSelectList();
                                setupItemDetail(true, true, static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr));
                            }
                            adjustListCategoryCursor(false);
                            adjustListItemCursor(false);
                        }
                    }
                } else {
                    if (mFlowNow != 31) {
                        if (mFlowNow != 32) {
                            adjustListCategoryCursor(false);
                            adjustListItemCursor(false);
                        } else {
                            if (mpTabCtrl != nullptr) {
                                s32 t2 = mpTabCtrl->getCurrentPos();
                                if (static_cast<unsigned int>(t2) <= 1) {
                                    mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t2), true, true);
                                }
                                mTempTabPos = static_cast<u32>(t2);
                                setFlowId(31u);
                                setupUpGradeCategory();
                                adjustListCategoryCursor(false);
                                adjustListItemCursor(false);
                            } else {
                                mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                                mTempTabPos = 0;
                                setFlowId(31u);
                                setupUpGradeCategory();
                                adjustListCategoryCursor(false);
                                adjustListItemCursor(false);
                            }
                        }
                    } else {
                        if (mpTabCtrl != nullptr) {
                            s32 t1 = mpTabCtrl->getCurrentPos();
                            if (static_cast<unsigned int>(t1) <= 1) {
                                mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t1), true, true);
                            }
                            mTempTabPos = static_cast<u32>(t1);
                            setupUpGradeCategory();
                            adjustListCategoryCursor(false);
                            adjustListItemCursor(false);
                        } else {
                            mMakeItem.mUpGradeTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                            mTempTabPos = 0;
                            setupUpGradeCategory();
                            adjustListCategoryCursor(false);
                            adjustListItemCursor(false);
                        }
                    }
                }
            }
        }
    }
}

__attribute__((weak)) u32 uGUICraft::evCtrlDecide(cControl::Message* msg) {
    DDON_STUB("uGUICraft::evCtrlDecide")
    return {};
}

u32 uGUICraft::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
        if (mFlowNow <= 46u) {
            if (((0x401B8170741Eul >> (mFlowNow & 63u)) & 1ul) != 0) {
                msg->changeSE = 5;
                setInputEvent(67u);
                return 1;
            } else {
                if (((0x220400818061ul >> (mFlowNow & 63u)) & 1ul) != 0) {
                    setInputEvent(67u);
                    return 1;
                } else {
                    return 0;
                }
            }
        } else {
            return 0;
        }
    } else {
        if (mFlowNow <= 46u) {
            if ((((0x401B8170741Eul >> (mFlowNow & 63u)) & 1ul) == 0) && (((0x220400818061ul >> (mFlowNow & 63u)) & 1ul) == 0)) {
                return 0;
            }
            setInputEvent(67u);
            return 1;
        } else {
            return 0;
        }
    }
}

u32 uGUICraft::evCtrlClose(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
        if (mFlowNow <= 46u) {
            if (((0x401B8170741Eul >> (mFlowNow & 63u)) & 1ul) != 0) {
                msg->changeSE = 5;
                setInputEvent(68u);
                return 1;
            } else {
                if (((0x200400818060ul >> (mFlowNow & 63u)) & 1ul) != 0) {
                    setInputEvent(68u);
                    return 1;
                } else {
                    return 0;
                }
            }
        } else {
            return 0;
        }
    } else {
        if (mFlowNow <= 46u) {
            if ((((0x401B8170741Eul >> (mFlowNow & 63u)) & 1ul) == 0) && (((0x200400818060ul >> (mFlowNow & 63u)) & 1ul) == 0)) {
                return 0;
            }
            setInputEvent(68u);
            return 1;
        } else {
            return 0;
        }
    }
}

u32 uGUICraft::evCtrlCheck(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
        u32 t0 = mFlowNow;
        if (t0 <= 36u) {
            if (((0x1980303006ul >> (t0 & 63u)) & 1ul) != 0) {
                msg->changeSE = 4;
                setInputEvent(70u);
                return 1;
            } else {
                if (((0x200404008ul >> (t0 & 63u)) & 1ul) != 0) {
                    u32 t2 = mOrder.mSelect;
                    const u32 list_index = mOrder.mListIndex[t2];
                    if (static_cast<int>(t0) <= 13) {
                        if (t0 == 3) {
                            if ((list_index - 1u) > 4u) {
                                return 0;
                            } else {
                                msg->changeSE = 5;
                                setInputEvent(69u);
                                return 1;
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        if (t0 != 14) {
                            if (t0 == 22) {
                                if ((list_index - 1u) > 4u) {
                                    return 0;
                                } else {
                                    msg->changeSE = 5;
                                    setInputEvent(69u);
                                    return 1;
                                }
                            } else {
                                if (t0 == 33) {
                                    if (list_index == 2) {
                                        msg->changeSE = 5;
                                        setInputEvent(69u);
                                        return 1;
                                    }
                                }
                                return 0;
                            }
                        } else {
                            if ((list_index - 2u) <= 3u) {
                                msg->changeSE = 5;
                                setInputEvent(69u);
                                return 1;
                            } else {
                                return 0;
                            }
                        }
                    }
                } else {
                    return 0;
                }
            }
        } else {
            return 0;
        }
    } else {
        u32 t0 = mFlowNow;
        if (t0 <= 36u) {
            if (((0x1980303006ul >> (t0 & 63u)) & 1ul) != 0) {
                setInputEvent(70u);
                return 1;
            } else {
                if (((0x200404008ul >> (t0 & 63u)) & 1ul) != 0) {
                    u32 t2 = mOrder.mSelect;
                    const u32 list_index = mOrder.mListIndex[t2];
                    if (static_cast<int>(t0) <= 13) {
                        if (t0 == 3) {
                            if ((list_index - 1u) > 4u) {
                                return 0;
                            } else {
                                setInputEvent(69u);
                                return 1;
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        if (t0 != 14) {
                            if (t0 == 22) {
                                if ((list_index - 1u) > 4u) {
                                    return 0;
                                } else {
                                    setInputEvent(69u);
                                    return 1;
                                }
                            } else {
                                if (t0 == 33) {
                                    if (list_index == 2) {
                                        setInputEvent(69u);
                                        return 1;
                                    }
                                }
                                return 0;
                            }
                        } else {
                            if ((list_index - 2u) <= 3u) {
                                setInputEvent(69u);
                                return 1;
                            } else {
                                return 0;
                            }
                        }
                    }
                } else {
                    return 0;
                }
            }
        } else {
            return 0;
        }
    }
}

u32 uGUICraft::evCtrlStart(cControl::Message* msg) {
    if (mFlowNow != 2) {
        if (mFlowNow == 13) {
            if (sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_CRAFT_BAGGAGE_EXTEND)) {
                rCraftRecipe::cCraftRecipe* pRecipe = sCraftManager::getInstance()->getCraftRecipe(mRecipeType)->getRecipeList(mRecipeId);
                if ((pRecipe != nullptr) && !pRecipe->mIsBaggage) {
                    if (msg != nullptr) {
                        msg->changeSE = 4;
                    }
                    setInputEvent(73u);
                    return 1;
                }
                if (msg != nullptr) {
                    msg->changeSE = 0;
                }
                setInputEvent(0u);
                return 0;
            } else {
                sGUI* t0 = sGUI::getInstance();
                static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGMDRes, 244u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                if (msg != nullptr) {
                    msg->changeSE = 20;
                }
                setInputEvent(2u);
                return 1;
            }
        } else {
            if (msg != nullptr) {
                msg->changeSE = 0;
            }
            setInputEvent(0u);
            return 0;
        }
    } else {
        if (sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_CRAFT_BAGGAGE_EXTEND)) {
            rCraftRecipe::cCraftRecipe* pRecipe = sCraftManager::getInstance()->getCraftRecipe(mRecipeType)->getRecipeList(mRecipeId);
            if ((pRecipe != nullptr) && !pRecipe->mIsBaggage) {
                if (msg != nullptr) {
                    msg->changeSE = 4;
                }
                setInputEvent(73u);
                return 1;
            }
            if (msg != nullptr) {
                msg->changeSE = 0;
            }
            setInputEvent(0u);
            return 0;
        } else {
            sGUI* t0 = sGUI::getInstance();
            static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGMDRes, 244u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
            if (msg != nullptr) {
                msg->changeSE = 20;
            }
            setInputEvent(2u);
            return 1;
        }
    }
}

u32 uGUICraft::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            if (mFlowNow <= 33u) {
                if (((0x200404008ul >> (mFlowNow & 63u)) & 1ul) == 0) {
                    if (msg->pSender->getCurrentPos() == msg->pSender->mOldPos) {
                        msg->changeSE = 0;
                    } else {
                        msg->changeSE = 2;
                        setInputEvent(76u);
                    }
                } else {
                    msg->changeSE = 2;
                    setInputEvent(76u);
                }
            } else {
                if (msg->pSender->getCurrentPos() == msg->pSender->mOldPos) {
                    msg->changeSE = 0;
                } else {
                    msg->changeSE = 2;
                    setInputEvent(76u);
                }
            }
        } else {
            msg->changeSE = 2;
            setInputEvent(76u);
        }
    } else {
        setInputEvent(76u);
    }
    return 0;
}

u32 uGUICraft::evCtrlAdjustTab(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            if ((msg->pSender != nullptr) && (msg->pSender->getCurrentPos() != msg->pSender->mOldPos)) {
                msg->changeSE = 3;
                setInputEvent(77u);
                return 1;
            }
            msg->changeSE = 0;
            setInputEvent(0u);
            return 0;
        }
        msg->changeSE = 3;
    }
    setInputEvent(77u);
    return 1;
}

u32 uGUICraft::evCtrlLeft(cControl::Message* msg) {
    if (mFlowNow == 46) {
        if (mpListCtrl != nullptr) {
            if (static_cast<unsigned int>(mpListCtrl->getCurrentPos()) <= 4) {
                if (mPoint.mItem[static_cast<unsigned int>(mpListCtrl->getCurrentPos())].mNumBox.mCurrentNum != 0) {
                    if (msg != nullptr) {
                        msg->changeSE = 2;
                    }
                    setInputEvent(78u);
                } else {
                    if (msg != nullptr) {
                        msg->changeSE = 20;
                    }
                    setInputEvent(2u);
                }
            } else {
                if (msg != nullptr) {
                    msg->changeSE = 2;
                }
                setInputEvent(78u);
            }
        } else {
            if (mPoint.mItem[0].mNumBox.mCurrentNum != 0) {
                if (msg != nullptr) {
                    msg->changeSE = 2;
                }
                setInputEvent(78u);
            } else {
                if (msg != nullptr) {
                    msg->changeSE = 20;
                }
                setInputEvent(2u);
            }
        }
    } else {
        if (msg != nullptr) {
            msg->changeSE = 2;
        }
        setInputEvent(78u);
    }
    return 0;
}

u32 uGUICraft::evCtrlRight(cControl::Message* msg) {
    if (mFlowNow == 46) {
        if (mPoint.mHavePoint != 0) {
            if (msg != nullptr) {
                msg->changeSE = 2;
            }
            setInputEvent(79u);
        } else {
            if (msg != nullptr) {
                msg->changeSE = 20;
            }
            setInputEvent(2u);
        }
    } else {
        if (msg != nullptr) {
            msg->changeSE = 2;
        }
        setInputEvent(79u);
    }
    return 0;
}

__attribute__((weak)) u32 uGUICraft::evCtrlMouseClick(cControl::Message* msg) {
    DDON_STUB("uGUICraft::evCtrlMouseClick")
    return {};
}

u32 uGUICraft::callbackPopSel00(MtObject* pDummy, MtObject* pUnit) {
    if (pUnit != nullptr) {
        static_cast<uGUIBase*>(pUnit)->setInputEvent(71u);
    }
    return 0;
}

u32 uGUICraft::callbackPopSel01(MtObject* pDummy, MtObject* pUnit) {
    if (pUnit != nullptr) {
        static_cast<uGUIBase*>(pUnit)->setInputEvent(72u);
    }
    return 0;
}

u32 uGUICraft::getTopMenuPos() {
    if (mpTopSel != nullptr) {
        if (mpTopSel->mpListCtrl != nullptr) {
            return static_cast<u32>(mpTopSel->mpListCtrl->getCurrentPos());
        }
    }
    return 0;
}

u32 uGUICraft::getListPos() {
    switch (mFlowNow) {
    case FLOW_MAKE_CATEGORY:
    case FLOW_MAKE_ITEM:
    case FLOW_UPGRADE_CATEGORY:
    case FLOW_UPGRADE_ITEM:
    case FLOW_CREST_CATEGORY:
    case FLOW_CREST_ITEM:
    case FLOW_COLOR_CATEGORY:
    case FLOW_COLOR_ITEM:
    case FLOW_COLOR_ADD_CATEGORY:
    case FLOW_COLOR_ADD_ITEM:
        return mMakeItem.mListCtrl.getCtrl() != nullptr ? mMakeItem.mListCtrl.getCtrl()->getCurrentPos() : 0;
    case FLOW_MAKE_ADD:
    case FLOW_CREST_ADD:
        return mAddItem.mListCtrl.getCtrl() != nullptr ? mAddItem.mListCtrl.getCtrl()->getCurrentPos() : 0;
    default:
        break;
    }
    return mpListCtrl != nullptr ? mpListCtrl->getCurrentPos() : 0;
}

u32 uGUICraft::getMenuNo() {
    const u32 select = mpListCtrl != nullptr ? mpListCtrl->getCurrentPos() : 0;
    if (select == mOrder.mButtonIndex) {
        return mOrder.mDecideMenuNo;
    }
    if (select < 9) {
        const u32 index = mOrder.mListIndex[select];
        if (index < 6) {
            return mOrder.mList[index].mMenuNo;
        }
    }
    return 0;
}

s32 uGUICraft::getSMenuCursorY() {
    return getListPos();
}

MtObject* uGUICraft::MyDTI::newInstance() const {
    return new (16u) uGUICraft;
}

uGUICraft::stOrder::stOrder() : mpInstAnimColor00(nullptr), mpInstAnimColor01(nullptr), mpInstAnimLine(nullptr), mpObjMsgTitle(nullptr), mpObjMsgTitleSub(nullptr), mpObjMsgHeader00(nullptr), mpObjMsgHeader01(nullptr), mpObjMsgHeader02(nullptr), mpObjMsgPt(nullptr), mpObjMsgPtVal(nullptr), mpObjTexGauge(nullptr), mpObjTexGaugeUp(nullptr), mpObjTexColor00(nullptr), mpObjTexColor01(nullptr), mListNum(0u), mCreateNumIndex(0u), mAnalyzeIndex(0u), mButtonIndex(0u), mSelect(0u), mDecideMenuNo(0u), mSelectSlotNo(-1), mIsAnalyzed(false), mIsEnoughCraftCount(false) {
    for (u32 i = 0; i < 4; i++) {
        mpInstAnimGradeIcon[i] = nullptr;
    }
    for (u32 i = 0; i < 9; i++) {
        mListIndex[i] = 6u;
    }
}

uGUICraft::stMakeItem::stMakeItem() {
    DDON_STUB("uGUICraft::stMakeItem::stMakeItem")
    /* stub */
}

const MtDTI& uGUICraft::cListItem::getDTI() const {
    return uGUICraft::cListItem::DTI;
}

MtObject* uGUICraft::cListItem::MyDTI::newInstance() const {
    return new (16u) cListItem;
}

const MtDTI& uGUICraft::cAddListItem::getDTI() const {
    return uGUICraft::cAddListItem::DTI;
}

MtObject* uGUICraft::cAddListItem::MyDTI::newInstance() const {
    return new (16u) uGUICraft::cAddListItem;
}

const MtDTI& uGUICraft::cListInfo::getDTI() const {
    return uGUICraft::cListInfo::DTI;
}

MtObject* uGUICraft::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUICraft::cListInfo;
}

const MtDTI& uGUICraft::cCreateRecipeSort::getDTI() const {
    return uGUICraft::cCreateRecipeSort::DTI;
}

MtObject* uGUICraft::cCreateRecipeSort::MyDTI::newInstance() const {
    return new (16u) cCreateRecipeSort(0u, 0u, 0u, 0u);
}

const MtDTI& uGUICraft::cAddListInfo::getDTI() const {
    return uGUICraft::cAddListInfo::DTI;
}

MtObject* uGUICraft::cAddListInfo::MyDTI::newInstance() const {
    return new (16u) uGUICraft::cAddListInfo;
}

inline uGUICraft::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICraft::MyDTI uGUICraft::DTI("uGUICraft", &::uGUIBase::DTI, 0x10220ul, 0u, 0u);

inline uGUICraft::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICraft::cListItem::MyDTI uGUICraft::cListItem::DTI("uGUICraft::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 656ul, 0u, 0u);

inline uGUICraft::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICraft::cListInfo::MyDTI uGUICraft::cListInfo::DTI("uGUICraft::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 64ul, 0u, 0u);

inline uGUICraft::cCreateRecipeSort::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICraft::cCreateRecipeSort::MyDTI uGUICraft::cCreateRecipeSort::DTI("uGUICraft::cCreateRecipeSort", &::cUIObject::DTI, 40ul, 0u, 0u);

inline uGUICraft::cAddListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICraft::cAddListItem::MyDTI uGUICraft::cAddListItem::DTI("uGUICraft::cAddListItem", &::uGUIBase::cScrollListItemBase::DTI, 576ul, 0u, 0u);

inline uGUICraft::cAddListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICraft::cAddListInfo::MyDTI uGUICraft::cAddListInfo::DTI("uGUICraft::cAddListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 64ul, 0u, 0u);

template MtTypedArray<uGUICraft::cCreateRecipeSort>::~MtTypedArray();

