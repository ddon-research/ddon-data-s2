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

MtObject* uGUICraft::MyDTI::newInstance() const {
    return new (16u) uGUICraft;
}

MtObject* uGUICraft::cListItem::MyDTI::newInstance() const {
    return new (16u) cListItem;
}

MtObject* uGUICraft::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUICraft::cListInfo;
}

MtObject* uGUICraft::cCreateRecipeSort::MyDTI::newInstance() const {
    return new (16u) cCreateRecipeSort(0u, 0u, 0u, 0u);
}

MtObject* uGUICraft::cAddListItem::MyDTI::newInstance() const {
    return new (16u) uGUICraft::cAddListItem;
}

MtObject* uGUICraft::cAddListInfo::MyDTI::newInstance() const {
    return new (16u) uGUICraft::cAddListInfo;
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

void uGUICraft::adjustScale() {
    const f32 fScaleRate = getScaleForDefaultResolution(1.0f);
    setInstanceScale(mpInstNullBase, fScaleRate);
    const MtVector2 screen_pos = getInstanceScreenPos(getInstance(5, false), getPos());
    const MtVector3 pos(screen_pos.x, screen_pos.y, 0.0f);
    if (mpCraftDetail != nullptr) {
        mpCraftDetail->setPos(pos);
    }
    if (mpDetail != nullptr) {
        mpDetail->setPos(pos);
    }
}

__attribute__((weak)) void uGUICraft::updateMove() {
    DDON_STUB("uGUICraft::updateMove")
    /* stub */
}

void uGUICraft::watchCraftProgressTime() {
    switch (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(249)) {
    case sNetworkExt::NET_STAT_SUCCESS:
    case sNetworkExt::NET_STAT_CANCEL:
        break;
    default:
        mIsUpdateProgressTime = true;
        return;
    }
    
    if (mIsUpdateProgressTime) {
        for (u32 i = 0; i < stWatchTime::pawn_num; ++i) {
            stWatchTime& watch = mWatchTime[i];
            watch.mPawnId = 0;
            for (u32 j = 0; j < stWatchTime::support_num; ++j) {
                watch.mSupportId[j] = 0;
            }
        }
    
        const nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES* pData =
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCraftProgressListPacket();
        if (pData != nullptr) {
            u32 count = 0;
            const MtTypedArray<CDataCraftProgress>& list = pData->CraftProgressList();
            for (u32 i = 0; i < list.length() && count < stWatchTime::pawn_num; ++i) {
                CDataCraftProgress* pParam = list[i];
                if (pParam != nullptr) {
                    stWatchTime& watch = mWatchTime[count++];
                    watch.mPawnId = pParam->m_CraftMainPawnInfo.m_unPawnID;
                    watch.mTime = static_cast<f32>(pParam->m_unRemainTime) * sMain::getInstance()->mFps;
                    const MtTypedArray<CDataCraftPawnInfo>& support = pParam->m_CraftSupportPawnInfoList;
                    for (u32 j = 0; j < support.length() && j < stWatchTime::support_num; ++j) {
                        CDataCraftPawnInfo* pSupport = support[j];
                        if (pSupport != nullptr) {
                            watch.mSupportId[j] = pSupport->m_unPawnID;
                        }
                    }
                }
            }
        }
    
        mIsUpdateProgressTime = false;
    } else {
        const f32 delta_time = sWorkRate::getInstance()->getGameDeltaTime();
        for (u32 i = 0; i < stWatchTime::pawn_num; ++i) {
            if (mWatchTime[i].mPawnId != 0) {
                mWatchTime[i].mTime -= delta_time;
            }
        }
    }
}

void uGUICraft::setupMakeItemListControl() {
    const f32 disp_range = cGUIUtility::getSize(mMakeItem.mpObjPolyMaskCenter).y;
    mMakeItem.mListCtrl.setupList(disp_range, disp_range, 0.0f, disp_range, mTempListPos, 0.0f, true);
    mMakeItem.mListCtrl.setEnableKey(false);
    mMakeItem.mListCtrl.setSliderPosEx(mTempScrollPos, true);
    mMakeItem.mListCtrl.clearCursorFocus();
    
    cControl* pCtrl = mMakeItem.mListCtrl.getCtrl();
    if (pCtrl != nullptr) {
        pCtrl->setMessageEvent(&uGUICraft::evCtrlMouseClick, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
    }
    
    if (mMakeItem.mListCtrl.mInfoArray.length() != 0) {
        setObjectMessage(mMakeItem.mpObjMsgNotice, "", 0, false);
        switch (mFlowNow) {
        case FLOW_MAKE_ITEM:
        case FLOW_UPGRADE_ITEM:
        case FLOW_CREST_ITEM:
        case FLOW_COLOR_ITEM:
        case FLOW_COLOR_ADD_ITEM:
            mMakeItem.mListCtrl.setEnableKey(true);
            break;
        default:
            break;
        }
    } else {
        switch (mFlowNow) {
        case FLOW_MAKE_CATEGORY:
        case FLOW_MAKE_ITEM:
            if (getTabPos() == TAB_ITEM_SPECIAL) {
                const u32 msg_index = (getCategoryPos() == SPECIAL_CATE_EXAM) ? 203 : 211;
                setObjectMessage(mMakeItem.mpObjMsgNotice, getMsg(msg_index), 0, false);
            } else {
                setObjectMessage(mMakeItem.mpObjMsgNotice, getMsg(193), 0, false);
            }
            break;
        case FLOW_UPGRADE_CATEGORY:
        case FLOW_UPGRADE_ITEM:
            setObjectMessage(mMakeItem.mpObjMsgNotice, getMsg(187), 0, false);
            break;
        case FLOW_CREST_CATEGORY:
        case FLOW_CREST_ITEM:
            setObjectMessage(mMakeItem.mpObjMsgNotice, getMsg(189), 0, false);
            break;
        case FLOW_COLOR_CATEGORY:
        case FLOW_COLOR_ITEM:
            setObjectMessage(mMakeItem.mpObjMsgNotice, getMsg(188), 0, false);
            break;
        case FLOW_COLOR_ADD_CATEGORY:
        case FLOW_COLOR_ADD_ITEM:
            setObjectMessage(mMakeItem.mpObjMsgNotice, getMsg(191), 0, false);
            break;
        default:
            break;
        }
    }
    
    cListInfo* pInfo = static_cast<cListInfo*>(mMakeItem.mListCtrl.getInfo(0));
    if (pInfo != nullptr) {
        mMakeItem.mListCtrl.mCursor.setPosTargetY(pInfo->mListPos, true);
    }
    
    forceUpdateMatrix();
}

__attribute__((weak)) void uGUICraft::setFlowId(u32 flow_id) {
    DDON_STUB("uGUICraft::setFlowId")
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

__attribute__((weak)) void uGUICraft::setupPawnSelectList(u32 type) {
    DDON_STUB("uGUICraft::setupPawnSelectList")
    /* stub */
}

__attribute__((weak)) void uGUICraft::adjustPawnListCursor(bool isImmediate) {
    DDON_STUB("uGUICraft::adjustPawnListCursor")
    /* stub */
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

__attribute__((weak)) void uGUICraft::setupProgressPawnList() {
    DDON_STUB("uGUICraft::setupProgressPawnList")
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

void uGUICraft::setupPointPawnSelectList() {
    const cPawnListVec& param_list = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyPawnListRef();
    const u32 pawn_num = param_list.length() < static_cast<sNetworkExt*>(sNetwork::getInstance())->getMyPawnMaxNum() ? param_list.length() : static_cast<sNetworkExt*>(sNetwork::getInstance())->getMyPawnMaxNum();
    for (u32 i = 0; i < 10; i++) {
        stPawnSelectListItem& list = mPawnSel.mList[i];
        setInstanceVisible(list.mpInstNull, false);
        if (i < pawn_num) {
            const cPawnListParam* pParam = param_list[i];
            if (pParam != nullptr) {
                setInstanceVisible(list.mpInstNull, true);
                setSequenceId(list.mpInstAnim, 1000047, true);
                list.mpInstNull->setPositionY(mPawnSel.mBasePos + i * mPawnSel.mListOffset);
                list.mCraftLvIcon.setPositionX(mPawnSel.mCraftIconPos);
                list.mCharge.setPositionX(mPawnSel.mChargeIconPos);
                const u32 pawn_id = pParam->m_nPawnId;
                const CCraftPawnList* pCraftParam = getPawnCraftParam(pawn_id);
                const u32 state = sCraftManager::getInstance()->getMyPawnCraftState(pawn_id);
                if (state < 7) {
                    cGUIUtility::setCurrentFrame(list.mpObjRootProgress, status_frame[state]);
                }
                const bool isEnable = state == 1 || state == 5;
                const MtColor color = isEnable ? sGUIExt::FONT_COLOR_DEFAULT : sGUIExt::FONT_COLOR_DISABLE;
                setObjectMessageColor(list.mpObjMsgName, sCraftManager::getInstance()->getPawnName(pawn_id), color, 0, false);
                const u32 level = sCraftManager::getInstance()->getPawnRank(pawn_id);
                mTempStr.format("%d", level);
                setObjectMessage(list.mpObjMsgLv, mTempStr, 0, false);
                list.mCraftLvIcon.setLevel(level);
                list.mCraftLvIcon.setVisible(true);
                setInstanceVisible(list.mpInstAnimAddItemIcon, false);
                const u32 point = pCraftParam != nullptr ? pCraftParam->m_unCraftPoint : 0;
                mTempStr.format("%d", point);
                setObjectMessage(list.mpObjMsgPoint, mTempStr, 0, false);
                list.mCharge.deleteData();
                list.mCharge.setVisible(false);
                cGUIUtility::setVisible(list.mpObjNullExam, sCraftManager::getInstance()->isCappingToPawnId(pawn_id));
            }
        }
    }
    if (pawn_num != 0) {
        setObjectMessage(mMakeItem.mpObjMsgNotice, "", 0, false);
        if (mpListCtrl != nullptr) {
            mpListCtrl->resetItemNum(pawn_num, nullptr, 0);
            mpListCtrl->clearMouseTouchList();
            for (u32 i = 0; i < pawn_num; i++) {
                stPawnSelectListItem& list = mPawnSel.mList[i];
                mpListCtrl->addMouseTouchListLight(list.mpInstAnim, list.mpObjPolyCollision, i, -1);
            }
            if (mpListCtrl != nullptr) {
                mpListCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
        }
    } else {
        setObjectMessage(mMakeItem.mpObjMsgNotice, getMsg(192), 0, false);
    }
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    setupStatus(getSelectedPawnId());
}

void uGUICraft::setupPawnPoint() {
    cCharacterData::stPawnData& pawnData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mRecvPawnData;
    setObjectMessage(mPoint.mpObjMsgName, pawnData.getFirstName(), 0, false);
    const u32 level = pawnData.mCraftRank;
    mTempStr.format("%d", level);
    setObjectMessage(mPoint.mpObjMsgLvVal, mTempStr, 0, false);
    mPoint.mCraftLvIcon.setLevel(level);
    mPoint.mCraftLvIcon.setVisible(true);
    s32 total = 0;
    for (u32 i = 0; i < 5; i++) {
        total += mPoint.mItem[i].mNumBox.getNum();
    }
    mPoint.mHavePoint = pawnData.mCraftPoint - total;
    mTempStr.format("%d", mPoint.mHavePoint);
    const MtColor color = mPoint.mHavePoint ? sGUIExt::FONT_COLOR_DEFAULT : sGUIExt::FONT_COLOR_DISABLE;
    setObjectMessageColor(mPoint.mpObjMsgPointVal, mTempStr, color, 0, false);
    for (u32 i = 0; i < 5; i++) {
        stPointItem& item = mPoint.mItem[i];
        const s32 skill_point = pawnData.mCraftExt[i] + 1;
        mTempStr.format("%d", skill_point);
        setObjectMessage(item.mpObjMsgVal, mTempStr, 0, false);
        s32 limit = sGame::getInstance()->mLimitCraftSkillLevel - skill_point;
        s32 numMax = item.mNumBox.getNum() + mPoint.mHavePoint;
        numMax = numMax < limit ? numMax : limit;
        item.mNumBox.setMax(numMax);
    }
}

void uGUICraft::adjustPawnPointCursor() {
    const u32 select = getListPos();
    for (u32 i = 0; i < stPoint::skill_num; ++i) {
        mPoint.mItem[i].mNumBox.setFocus(false);
    }
    mPoint.mButton[0].setFocus(false);
    mPoint.mButton[1].setFocus(false);
    if (mpLRCtrl != nullptr) {
        mpLRCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (select != stPoint::skill_num) {
        if (mpLRCtrl != nullptr) {
            mpLRCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (select < stPoint::skill_num) {
            mPoint.mItem[select].mNumBox.setFocus(true);
        }
    } else {
        if (mpButtonCtrl != nullptr) {
            mpButtonCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        const u32 button = getButtonPos();
        if (button < 2) {
            mPoint.mButton[button].setFocus(true);
        }
    }
}

void uGUICraft::setMakeOrderPointerPos() {
    mPointerPos = MtVector2::Zero;
    const bool isActive = mpListCtrl != nullptr && mpListCtrl->getFocus();
    if (isActive) {
        const u32 select = mpListCtrl->getCurrentPos();
        if (select == mOrder.mCreateNumIndex) {
            mPointerPos = getObjectScreenPos(mOrder.mCreateNum.mpObjNullPointer, MtVector3::Zero);
        } else if (select == mOrder.mAnalyzeIndex) {
            mPointerPos = getObjectScreenPos(mOrder.mAnalyze.mpObjNullPointer, MtVector3::Zero);
        } else if (select != mOrder.mButtonIndex) {
            const u32 list_index = mOrder.mListIndex[select];
            if (list_index < mOrder.mListNum) {
                mPointerPos = getObjectScreenPos(mOrder.mList[list_index].mpObjNullPointerPos, MtVector3::Zero);
            }
        }
    }
    mOrder.mButton[0].update();
    mOrder.mButton[1].update();
}

__attribute__((weak)) void uGUICraft::updateUpGradeResult() {
    DDON_STUB("uGUICraft::updateUpGradeResult")
    /* stub */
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

void uGUICraft::updateFilter() {
    if (this->mpPopFilter != nullptr) {
        if (this->mpPopFilter->mResult != uGUIBase::RESULT_EXIT) {
            return;
        }
        if (this->mpPopFilter->isDecide()) {
            bool modify = false;
            u32 job_bit = this->mpPopFilter->getParam(1);
            if (job_bit == 0xff) {
                job_bit = 0;
            }
            if (this->mFilter.mJobBit != job_bit) {
                modify = true;
            }
            this->mFilter.mJobBit = job_bit;
    
            bool use = this->mpPopFilter->getParam(2) != 0;
            if (this->mFilter.mUseItemRank != use) {
                modify = true;
            }
            if (use) {
                if (this->mFilter.mItemRankMax != this->mpPopFilter->getParam(4)) {
                    modify = true;
                }
                if (this->mFilter.mItemRankMin != this->mpPopFilter->getParam(3)) {
                    modify = true;
                }
            }
            this->mFilter.mUseItemRank = use;
            this->mFilter.mItemRankMax = this->mpPopFilter->getParam(4);
            this->mFilter.mItemRankMin = this->mpPopFilter->getParam(3);
    
            use = this->mpPopFilter->getParam(5) != 0;
            if (this->mFilter.mUseEquipLevel != use) {
                modify = true;
            }
            if (use) {
                if (this->mFilter.mEquipLevelMax != this->mpPopFilter->getParam(7)) {
                    modify = true;
                }
                if (this->mFilter.mEquipLevelMin != this->mpPopFilter->getParam(6)) {
                    modify = true;
                }
            }
            this->mFilter.mUseEquipLevel = use;
            this->mFilter.mEquipLevelMax = this->mpPopFilter->getParam(7);
            this->mFilter.mEquipLevelMin = this->mpPopFilter->getParam(6);
    
            const u32 sex = this->mpPopFilter->getParam(8);
            if (sex != this->mFilter.mSex) {
                modify = true;
            }
            this->mFilter.mSex = sex;
    
            this->mFilter.mIsModify = modify;
        }
        if (this->mpPopFilter != nullptr) {
            this->mpPopFilter->exitGUI();
        }
    }
    this->mpPopFilter = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    this->setFlowId(this->mReturnFlowId);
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

__attribute__((weak)) void uGUICraft::setup() {
    DDON_STUB("uGUICraft::setup")
    /* stub */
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

void uGUICraft::setupAddListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (!pItemBase || !pInfoBase) {
        return;
    }
    cAddListItem* pItem = static_cast<cAddListItem*>(pItemBase);
    cAddListInfo* pInfo = static_cast<cAddListInfo*>(pInfoBase);
    cItemParam* pParam = cGUIUtility::getItemParamFromUID(pInfo->mUID.ptr(), sItemManager::STORAGE_FILLTER_TYPE_ALL);
    if (!pInfo->mpItemParam || !pParam) {
        return;
    }
    const bool isFocus = false;
    pItem->setFocusInstance(pItem->mpInstFocus, 1000014, 1000051, 1000051, 7);
    setObjectMessage(pItem->mpObjMsgName, pInfo->mpItemParam->getItemName(), 0, false);
    if (mFlowNow == FLOW_CREST_ADD) {
        mTempStr.format("%d", calcCrestHaveNum(pParam));
    } else {
        mTempStr.format("%d", pParam->getItemNum());
    }
    setObjectMessage(pItem->mpObjMsgNum, mTempStr, 0, false);
    pItem->mIcon.setIconFromParam(pInfo->mpItemParam);
    pItem->mStorage.setImage(pInfo->mBagType, pParam);
    pItem->mpInstPointerTarget = pItem->mIcon.getInstance();
}

void uGUICraft::hideAddListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cAddListItem* pItem = static_cast<cAddListItem*>(pItemBase);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgName), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgNum), "", 0u, false);
}

__attribute__((weak)) u32 uGUICraft::evCtrlDecide(cControl::Message* msg) {
    DDON_STUB("uGUICraft::evCtrlDecide")
    return {};
}

__attribute__((weak)) u32 uGUICraft::evCtrlMouseClick(cControl::Message* msg) {
    DDON_STUB("uGUICraft::evCtrlMouseClick")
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

void uGUICraft::moveEvent() {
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
        switch (getInputEvent()) {
        case INPUTEVENT_SCROLLLIST_LEFT:
            for (s32 i = (mMakeItem.mListCtrl.getCtrl() != nullptr ? mMakeItem.mListCtrl.getCtrl()->getOldPos() : 0) - 1; i >= 0; i--) {
                if (checkListInfoHeader(i)) {
                    break;
                }
            }
            break;
        case INPUTEVENT_SCROLLLIST_RIGHT:
            for (u32 i = (mMakeItem.mListCtrl.getCtrl() != nullptr ? mMakeItem.mListCtrl.getCtrl()->getOldPos() : 0) + 1; i < mMakeItem.mListCtrl.length(); i++) {
                if (checkListInfoHeader(i)) {
                    break;
                }
            }
            break;
        }
        break;
    default:
        break;
    }
    if (mMakeItem.mListCtrl.moveEvent()) {
        adjustListItemCursor(false);
        return;
    }
    if (mAddItem.mListCtrl.moveEvent()) {
        adjustMakeAddItemCursor();
        return;
    }
    switch (getInputEvent()) {
    case INPUTEVENT_DECIDE:
        eventAdjustCursor();
        eventDecide();
        break;
    case INPUTEVENT_CANCEL:
        eventAdjustCursor();
        eventCancel();
        break;
    case INPUTEVENT_CLOSE:
        eventClose();
        break;
    case INPUTEVENT_CHECK:
        eventCheck();
        break;
    case INPUTEVENT_SUB_MENU:
        eventSubMenu();
        break;
    case INPUTEVENT_POP_SEL_00:
        setFlowId(FLOW_CHARA_SELECT);
        break;
    case INPUTEVENT_POP_SEL_01:
        setFlowId(FLOW_FILTER);
        break;
    case INPUTEVENT_GET_CHEST:
        eventGetChest();
        break;
    case INPUTEVENT_ANALYZE:
        eventAnalyze();
        break;
    case INPUTEVENT_CREATE_NUM_SELECT:
        eventCreateNumSelect();
        break;
    case INPUTEVENT_NOT_SELECT:
    case INPUTEVENT_ADJUST_CURSOR:
        eventAdjustCursor();
        break;
    case INPUTEVENT_ADJUST_TAB:
        eventAdjustTab();
        break;
    case INPUTEVENT_LEFT:
        eventLeft();
        break;
    case INPUTEVENT_RIGHT:
        eventRight();
        break;
    case INPUTEVENT_NUMBOX_UP:
    case INPUTEVENT_NUMBOX_DOWN:
    case INPUTEVENT_NUMBOX_LEFT:
    case INPUTEVENT_NUMBOX_RIGHT:
    case INPUTEVENT_NUMBOX_DECIDE:
    case INPUTEVENT_NUMBOX_CANCEL:
    case INPUTEVENT_NUMBOX_MOVE:
    case INPUTEVENT_NUMBOX_LCLICK_OOMT:
    case INPUTEVENT_NUMBOX_KEY_NUMBER_0:
    case INPUTEVENT_NUMBOX_KEY_NUMBER_1:
    case INPUTEVENT_NUMBOX_KEY_NUMBER_2:
    case INPUTEVENT_NUMBOX_KEY_NUMBER_3:
    case INPUTEVENT_NUMBOX_KEY_NUMBER_4:
    case INPUTEVENT_NUMBOX_KEY_NUMBER_5:
    case INPUTEVENT_NUMBOX_KEY_NUMBER_6:
    case INPUTEVENT_NUMBOX_KEY_NUMBER_7:
    case INPUTEVENT_NUMBOX_KEY_NUMBER_8:
    case INPUTEVENT_NUMBOX_KEY_NUMBER_9:
    case INPUTEVENT_NUMBOX_KEY_BACKSPACE:
    case INPUTEVENT_NUMBOX_KEY_DELETE: {
        const u32 select = getListPos();
        if (select < sizeof(mPoint.mItem) / sizeof(mPoint.mItem[0])) {
            uGUIBase::cReferenceUINumBox& num_box = mPoint.mItem[select].mNumBox;
            num_box.moveEvent();
            if (num_box.getMode() == uGUIBase::cReferenceUINumBox::MODE_DEFAULT) {
                setFlowId(FLOW_POINT);
            }
        }
        break;
    }
    default:
        break;
    }
}

void uGUICraft::adjustListItemCursor(bool isImmediate) {
    switch (mFlowNow) {
    case FLOW_MAKE_CATEGORY:
    case FLOW_UPGRADE_CATEGORY:
    case FLOW_CREST_CATEGORY:
    case FLOW_COLOR_CATEGORY:
    case FLOW_COLOR_ADD_CATEGORY:
        (&mMakeItem.mCateCursor)->setPosPointerReqAuto(true);
        return;
    case FLOW_MAKE_ITEM:
    case FLOW_UPGRADE_ITEM:
    case FLOW_CREST_ITEM:
    case FLOW_COLOR_ITEM:
        setupItemDetail(false, false, nullptr, nullptr);
    case FLOW_COLOR_ADD_ITEM: {
        const u32 select = mMakeItem.mListCtrl.getCtrl() != nullptr ? mMakeItem.mListCtrl.getCtrl()->getCurrentPos() : 0;
        mMakeItem.mListCtrl.setListPos(select, isImmediate);
        cListInfo* pInfo = static_cast<cListInfo*>(mMakeItem.mListCtrl.getInfo(select));
        if (pInfo != nullptr) {
            mMakeItem.mListCtrl.refCursor().setPosTargetY(pInfo->mListPos, isImmediate);
            switch (mFlowNow) {
            case FLOW_MAKE_ITEM:
            case FLOW_UPGRADE_ITEM: {
                cCraftRecipe* pManager = sCraftManager::getInstance()->getCraftRecipe(mRecipeType);
                mRecipeCategory = pInfo->mCategory;
                mRecipeIndex = pInfo->mIndex;
                mRecipeId = pManager->getRecipeId(mRecipeCategory, mRecipeIndex);
                setupUpGradeParam();
                mTempListPos = select;
                mTempScrollPos = mMakeItem.mListCtrl.getPosCtrl().getTargetPos();
                break;
            }
            case FLOW_CREST_ITEM:
            case FLOW_COLOR_ITEM: {
                const nCharacterData::EQUIP_CATEGORY category = static_cast<nCharacterData::EQUIP_CATEGORY>(pInfo->mCategory);
                mRecipeCategory = sCraftManager::getInstance()->convEquipCategoryToIndex(category);
                mRecipeIndex = pInfo->mIndex;
                cItemParam* pItemParam = sCraftManager::getInstance()->getProcessItemListToSlotParam(category, mRecipeIndex);
                if (pItemParam != nullptr) {
                    mpUpGradeEquip = pItemParam;
                }
                mTempListPos = select;
                mTempScrollPos = mMakeItem.mListCtrl.getPosCtrl().getTargetPos();
                break;
            }
            case FLOW_COLOR_ADD_ITEM:
                mRecipeCategory = pInfo->mCategory;
                mRecipeIndex = pInfo->mIndex;
                break;
            default:
                break;
            }
            setupItemDetail(true, true, nullptr, nullptr);
        }
        mMakeItem.mListCtrl.setAutoDispPointer(true);
        mMakeItem.mListCtrl.refCursor().setVisible(true);
        break;
    }
    default:
        break;
    }
}

void uGUICraft::adjustMakeAddItemCursor() {
    setInstanceVisible(mStatus.mpInstNull, false);
    setupItemDetail(false, false, nullptr, nullptr);
    mAddItem.mListCtrl.setListPos(mAddItem.mListCtrl.getCtrl() != nullptr ? mAddItem.mListCtrl.getCtrl()->getCurrentPos() : 0, false);
    cAddListInfo* pInfo = static_cast<cAddListInfo*>(mAddItem.mListCtrl.getInfo(getListPos()));
    if (pInfo != nullptr) {
        mAddItem.mListCtrl.refCursor().setPosTargetY(pInfo->mTopPos, false);
        rItemList::rItemParam* pItemParam = pInfo->mpItemParam;
        if (pItemParam != nullptr) {
            MtString infoStr;
            pItemParam->getItemInfo(infoStr);
            if (mFlowNow == FLOW_CREST_ADD) {
                MtStringEx<128> add_str;
                const u32 element_num = pItemParam->getItemInstructionNum();
                for (u32 i = 0; i < element_num; i++) {
                    if (cGUIUtility::getCrestElementParamMsg(pItemParam, i, mpGMDParamRes, add_str)) {
                        infoStr += '\n';
                        infoStr += add_str.ptr();
                    }
                }
            }
            setObjectMessage(mStatus.mpObjMsgInfo, infoStr.ptr(), 0, false);
            setInstanceVisible(mStatus.mpInstNull, true);
            switch (mFlowNow) {
            case FLOW_MAKE_ADD:
            case FLOW_CREST_ADD:
                setupItemDetail(true, true, nullptr, nullptr);
                break;
            default:
                break;
            }
        }
    }
    mAddItem.mListCtrl.setAutoDispPointer(true);
}

void uGUICraft::eventAdjustCursor() {
    switch (mFlowNow) {
    case FLOW_MAKE_CATEGORY:
    case FLOW_UPGRADE_CATEGORY:
    case FLOW_CREST_CATEGORY:
    case FLOW_COLOR_CATEGORY:
        mTempListPos = 0;
        mTempScrollPos = 0.0f;
        break;
    }
    switch (mFlowNow) {
    case FLOW_MAKE_CATEGORY:
        setupRequestRecipeCategory();
        setupMakeItemRecipeList();
        break;
    case FLOW_MAKE_ORDER:
    case FLOW_UPGRADE_ORDER:
    case FLOW_CREST_ORDER:
    case FLOW_COLOR_ORDER:
        adjustMakeOrderCursor();
        break;
    case FLOW_MAKE_ADD:
    case FLOW_CREST_ADD:
        adjustMakeAddItemCursor();
        break;
    case FLOW_MAKE_MAIN:
    case FLOW_MAKE_SUB:
    case FLOW_UPGRADE_MAIN:
    case FLOW_UPGRADE_SUB:
        adjustPawnListCursor(false);
        setupTotal();
        setupStatus(mPawnId);
        break;
    case FLOW_UPGRADE_CATEGORY:
        setupRequestRecipeCategory();
        setupUpGradeItemRecipeList();
        break;
    case FLOW_MAKE_PROGRESS:
        adjustPawnListCursor(false);
        setupProgressDetail();
        setupStatus(mPawnId);
        mResult.mProgressIndex = getListPos();
        break;
    case FLOW_MAKE_RESULT:
        adjustMakeResultCursor();
        break;
    case FLOW_CREST_CATEGORY:
    case FLOW_COLOR_CATEGORY:
        setupCrestEquipRecipeList();
        break;
    case FLOW_COLOR_ADD_CATEGORY:
        setupColorItemRecipeList();
        break;
    case FLOW_POINT_PAWN:
        adjustPawnListCursor(false);
        setupStatus(mPawnId);
        break;
    case FLOW_POINT:
        adjustPawnPointCursor();
        break;
    }
    adjustListCategoryCursor(false);
    adjustListItemCursor(false);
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

void uGUICraft::eventAdjustTab() {
    switch (mFlowNow) {
        case FLOW_MAKE_CATEGORY:
        case FLOW_MAKE_ITEM:
        case FLOW_UPGRADE_CATEGORY:
        case FLOW_UPGRADE_ITEM:
        case FLOW_CREST_CATEGORY:
        case FLOW_CREST_ITEM:
        case FLOW_COLOR_CATEGORY:
        case FLOW_COLOR_ITEM:
            mTempCategoryPos = 0;
            mTempListPos = 0;
            mTempScrollPos = 0.0f;
            if (mpCategoryCtrl != nullptr) {
                mpCategoryCtrl->setCurrentPos(0, false);
            }
            break;
        default:
            break;
    }
    switch (mFlowNow) {
        case FLOW_MAKE_CATEGORY:
            adjustMakeCategoryTab();
            setupRequestRecipeCategory();
            setupMakeCategory();
            break;
        case FLOW_MAKE_ITEM:
            adjustMakeCategoryTab();
            setFlowId(FLOW_MAKE_CATEGORY);
            setupRequestRecipeCategory();
            setupMakeCategory();
            break;
        case FLOW_MAKE_SUB:
            adjustPawnListTab();
            clearPawnSelectList();
            setupItemDetail(true, true, nullptr, nullptr);
            break;
        case FLOW_UPGRADE_CATEGORY:
            adjustUpGradeCategoryTab();
            setupRequestRecipeCategory();
            setupUpGradeCategory();
            break;
        case FLOW_UPGRADE_ITEM:
            adjustUpGradeCategoryTab();
            setFlowId(FLOW_UPGRADE_CATEGORY);
            setupRequestRecipeCategory();
            setupUpGradeCategory();
            break;
        case FLOW_CREST_CATEGORY:
            adjustUpGradeCategoryTab();
            setupUpGradeCategory();
            break;
        case FLOW_CREST_ITEM:
            adjustUpGradeCategoryTab();
            setFlowId(FLOW_CREST_CATEGORY);
            setupUpGradeCategory();
            break;
        case FLOW_COLOR_CATEGORY:
            adjustUpGradeCategoryTab();
            setupUpGradeCategory();
            break;
        case FLOW_COLOR_ITEM:
            adjustUpGradeCategoryTab();
            setFlowId(FLOW_COLOR_CATEGORY);
            setupUpGradeCategory();
            break;
        case FLOW_UPGRADE_SUB:
            adjustPawnListTab();
            clearPawnSelectList();
            break;
        default:
            break;
    }
    adjustListCategoryCursor(false);
    adjustListItemCursor(false);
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

void uGUICraft::setupOrder() {
    setupOrderCommon();
    sCraftManager::cCraftPawnCtrl* pCtrl = sCraftManager::getInstance()->getCraftCtrl();
    bool isNumSelectEnable = false;
    mPawnId = pCtrl->getCraftPawnId(0);
    const u32 support_num = sCraftManager::getInstance()->getSupportNum(mPawnId);
    rCraftRecipe::cCraftRecipe* pRecipe = sCraftManager::getInstance()->getCraftRecipe(mRecipeType)->getRecipeList(mRecipeId);
    rItemList::rItemParam* pParam = pRecipe ? sItemManager::getInstance()->getItemParam(pRecipe->getItemId()) : nullptr;
    if (pParam) {
        setObjectMessage(mOrder.mList[0].mpObjMsgTextBox, pParam->getItemName(), 0, false);
        rItemList::ITEM_CATEGORY item_cate = pParam->getItemCategory();
        isNumSelectEnable = item_cate == rItemList::CATEGORY_USE_ITEM || item_cate == rItemList::CATEGORY_MATERIAL_ITEM || item_cate == rItemList::CATEGORY_JOB_ITEM;
        stOrderCreateNum& create = mOrder.mCreateNum;
        if (isNumSelectEnable) {
            setObjectMessage(create.mpObjMsgTitle, getMsg(234), 0, false);
            mTempStr.format("%d", sCraftManager::getInstance()->getCraftCtrl()->getCreateCount());
            setObjectMessage(create.mpObjMsgNum, mTempStr.ptr(), 0, false);
            setMsgAnalyzerWork(0, pCtrl->getCreateCountMax());
            setObjectMessage(create.mpObjMsgLimit, getMsg(233), 0, false);
            cGUIUtility::setVisible(create.mpInstAnim, true);
        } else {
            setObjectMessage(create.mpObjMsgTitle, "", 0, false);
            setObjectMessage(create.mpObjMsgNum, "", 0, false);
            setObjectMessage(create.mpObjMsgLimit, "", 0, false);
            cGUIUtility::setVisible(create.mpInstAnim, false);
        }
    }
    for (u32 i = 0; i < 4; i++) {
        const u32 index = i + 1;
        stOrderListItem& order = mOrder.mList[index];
        if (i != 0) {
            const u32 support_slot_no = i - 1;
            order.mIsEnable = support_slot_no < support_num;
        }
        if (order.mIsEnable) {
            setupOrderPawnInfo(order, pCtrl->getCraftPawnId(i));
        } else {
            setInstanceVisible(order.mpInstNull, false);
            pCtrl->setCraftPawnId(0, i);
        }
    }
    {
        stOrderListItem& order = mOrder.mList[5];
        const u32 eq_cate = pParam ? pParam->getEquipCategory() : 0;
        order.mIsEnable = sCraftManager::getInstance()->getCategoryCraftPlusMaterial(static_cast<nCharacterData::EQUIP_CATEGORY>(eq_cate));
        setInstanceVisible(order.mpInstNull, order.mIsEnable);
        setInstanceVisible(mOrder.mpInstAnimLine, order.mIsEnable);
        if (order.mIsEnable) {
            if (pCtrl->isTopping()) {
                setObjectMessage(order.mpObjMsgTextBox, pCtrl->getToppingItemName(), 0, false);
            } else {
                setObjectMessage(order.mpObjMsgTextBox, getCmnMsg(41), 0, false);
            }
            setObjectMessage(mOrder.mpObjMsgHeader02, getMsg(145), 0, false);
        }
    }
    for (u32 i = 0; i < mOrder.mListNum; i++) {
        mOrder.mList[i].mIsSelectable = mOrder.mList[i].mIsEnable;
    }
    u32 list_num = 0;
    for (u32 i = 0; i < mOrder.mListNum; i++) {
        list_num += mOrder.mList[i].mIsSelectable;
    }
    if (isNumSelectEnable) {
        mOrder.mCreateNumIndex = 1;
        list_num++;
        mOrder.mAnalyzeIndex = support_num + 3;
    } else {
        mOrder.mAnalyzeIndex = support_num + 2;
    }
    list_num++;
    setupOrderListCtrl(list_num);
    for (u32 i = 0; i < 4; i++) {
        const u32 index = i + 1;
        if (mOrder.mListIndex[mOrder.mSelect] == index && pCtrl->getCraftPawnId(i)) {
            mOrder.mSelect++;
        }
    }
    if (mOrder.mListIndex[mOrder.mSelect] == 5 && pCtrl->isTopping()) {
        mOrder.mSelect++;
    }
    if (mpListCtrl) {
        mpListCtrl->setCurrentPos(mOrder.mSelect, false);
    }
    adjustMakeOrderCursor();
    setupTotal();
    setupItemDetail(true, true, nullptr, nullptr);
}

void uGUICraft::setupUpGradeOrder() {
    setupOrderCommon();
    
    sCraftManager::cCraftPawnCtrl* pCtrl = sCraftManager::getInstance()->getCraftCtrl();
    mPawnId = pCtrl->getCraftPawnId(sCraftManager::cCraftPawnCtrl::CRAFT_SLOT_MAIN_PAWN);
    const u32 support_num = sCraftManager::getInstance()->getSupportNum(mPawnId);
    
    rCraftRecipe::cCraftRecipe* pRecipe = sCraftManager::getInstance()->getCraftRecipe(mRecipeType)->getRecipeList(mRecipeId);
    rItemList::rItemParam* pParam = pRecipe != nullptr ? sItemManager::getInstance()->getItemParam(pRecipe->getItemId()) : nullptr;
    if (pParam != nullptr) {
        setObjectMessage(mOrder.mList[ORDER_UPGRADE_MAIN_ITEM].mpObjMsgTextBox, pParam->getItemName(), 0, false);
    }
    
    for (u32 i = 0; i < 4; i++) {
        const u32 index = ORDER_UPGRADE_MAIN + i;
        stOrderListItem& order = mOrder.mList[index];
        const u32 pawn_id = pCtrl->getCraftPawnId(i);
        if (i > 0) {
            const u32 support_slot_no = i - 1;
            order.mIsEnable = support_slot_no < support_num;
        }
        if (order.mIsEnable) {
            setupOrderPawnInfo(order, pawn_id);
        } else {
            setInstanceVisible(order.mpInstNull, false);
            pCtrl->setCraftPawnId(0, i);
        }
    }
    
    cGUIUtility::setupGradeIcon(mOrder.mpInstAnimGradeIcon, pParam);
    
    const u32 point = mResult.mTempEquipParam.getEquipPoint();
    u32 exp = 0;
    if (pParam != nullptr) {
        exp = sCraftManager::getInstance()->getCraftUpGradeExpMax(pParam->getGrade() + 1);
    }
    const u32 point_max = exp;
    
    setMsgAnalyzerWork(0, point);
    setMsgAnalyzerWork(1, point_max);
    setObjectMessage(mOrder.mpObjMsgPtVal, getMenuMsg(18), 0, false);
    setStatusGauge(mOrder.mpObjTexGauge, nullptr, static_cast<f32>(point), static_cast<f32>(point_max), false);
    
    for (u32 i = 0; i < mOrder.mListNum; i++) {
        mOrder.mList[i].mIsSelectable = mOrder.mList[i].mIsEnable;
    }
    mOrder.mList[ORDER_UPGRADE_POINT].mIsSelectable = false;
    
    u32 list_num = 0;
    for (u32 i = 0; i < ORDER_UPGRADE_NUM; i++) {
        if (mOrder.mList[i].mIsSelectable) {
            list_num++;
        }
    }
    mOrder.mAnalyzeIndex = list_num;
    list_num++;
    setupOrderListCtrl(list_num);
    
    for (u32 i = 0; i < 4; i++) {
        const u32 index = ORDER_UPGRADE_MAIN + i;
        if (mOrder.mListIndex[mOrder.mSelect] == index && pCtrl->getCraftPawnId(i) != 0) {
            mOrder.mSelect++;
        }
    }
    
    if (mpListCtrl != nullptr) {
        mpListCtrl->setCurrentPos(mOrder.mSelect, false);
    }
    adjustMakeOrderCursor();
    setupTotal();
    setupItemDetail(true, true, nullptr, nullptr);
}

void uGUICraft::setupCrestOrder() {
    setupOrderCommon();
    setInstanceVisible(mStatus.mpInstNull, false);
    mPawnId = sCraftManager::getInstance()->getCraftCtrl()->getCraftPawnId(0);
    MT_CTSTR UID = sCraftManager::getInstance()->getCraftCtrl()->getUpGradeUID();
    cItemParam* pParam = cGUIUtility::getItemParamFromUID(UID, sItemManager::STORAGE_FILLTER_TYPE_ALL);
    const u32 slot_num = pParam ? pParam->getElementSlot() : 0;
    setupOrderPawnInfo(mOrder.mList[1], mPawnId);
    if (pParam) {
        MtString str;
        cGUIUtility::makeItemName(str, pParam);
        setObjectMessage(mOrder.mList[0].mpObjMsgTextBox, str, 0, false);
        for (u32 i = 2; i < 6; i++) {
            stOrderListItem& order = mOrder.mList[i];
            const u32 index = i - 2;
            const u32 slot_no = i - 1;
            if (index < slot_num) {
                setInstanceVisible(order.mpInstNull, true);
                const u32 item_id = sCraftManager::getInstance()->getCraftCtrl()->getElementItemId(index);
                if (item_id) {
                    setObjectMessage(order.mpObjMsgTextBox, cGUIUtility::getItemName(item_id), 0, false);
                    cGUIUtility::setCurrentFrame(order.mpObjRootCrestIcon, cGUIUtility::getCrestIconFrame(item_id));
                    order.mIsCrestDisable = isDisableCrestSlot(pParam, slot_no);
                    cGUIUtility::setVisible(order.mpObjTexCrestLockIcon, order.mIsCrestDisable);
                } else {
                    setObjectMessage(order.mpObjMsgTextBox, getMsg(87), 0, false);
                    cGUIUtility::setCurrentFrame(order.mpObjRootCrestIcon, 0.0f);
                }
                order.mIsEnable = mPawnId != 0;
            } else {
                setInstanceVisible(order.mpInstNull, false);
                order.mIsEnable = false;
            }
        }
    }
    for (u32 i = 0; i < mOrder.mListNum; i++) {
        mOrder.mList[i].mIsSelectable = mOrder.mList[i].mIsEnable;
    }
    u32 list_num = 0;
    for (u32 i = 0; i < mOrder.mListNum; i++) {
        list_num += mOrder.mList[i].mIsSelectable;
    }
    list_num++;
    mOrder.mAnalyzeIndex = 2;
    setupOrderListCtrl(list_num);
    if (mPawnId && mOrder.mListIndex[mOrder.mSelect] == 1) {
        mOrder.mSelect++;
    }
    if (mpListCtrl) {
        mpListCtrl->setCurrentPos(mOrder.mSelect, false);
    }
    adjustMakeOrderCursor();
    setupTotal();
    setupItemDetail(true, true, nullptr, nullptr);
}

__attribute__((weak)) void uGUICraft::setupColorOrder() {
    DDON_STUB("uGUICraft::setupColorOrder")
    /* stub */
}

u32 uGUICraft::getTopMenuPos() {
    if (mpTopSel != nullptr) {
        if (mpTopSel->mpListCtrl != nullptr) {
            return static_cast<u32>(mpTopSel->mpListCtrl->getCurrentPos());
        }
    }
    return 0;
}

__attribute__((weak)) void uGUICraft::setupRequestRecipeCategory() {
    DDON_STUB("uGUICraft::setupRequestRecipeCategory")
    /* stub */
}

__attribute__((weak)) void uGUICraft::setupMakeItemRecipeList() {
    DDON_STUB("uGUICraft::setupMakeItemRecipeList")
    /* stub */
}

void uGUICraft::adjustMakeOrderCursor() {
    const bool isActive = (mpListCtrl != nullptr) ? mpListCtrl->getFocus() : false;
    const u32 select = getListPos();
    
    const u32 list_index = mOrder.mListIndex[select];
    
    for (u32 i = 0; i < mOrder.mListNum; ++i) {
        stOrderListItem& order = mOrder.mList[i];
        const bool isFocus = isActive && (i == list_index);
        const u32 seq_id = order.mIsEnable ? (isFocus ? 4u : 1u) : (isFocus ? 1000028u : 7u);
        setSequenceId(order.mpInstAnimTextBox, seq_id, false);
        cGUIUtility::setVisible(order.mpObjNullBtn, order.mIsSelectable);
    }
    
    if (mFlowNow == FLOW_MAKE_ORDER) {
        const bool isFocus = (select == mOrder.mCreateNumIndex);
        const u32 seq_id = isFocus ? 4u : 1u;
        setSequenceId(mOrder.mCreateNum.mpInstAnim, seq_id, false);
    }
    
    {
        const u32 type = 0;
        const s32 pawn_id = sCraftManager::getInstance()->getCraftCtrl()->getCraftPawnId(type);
        const bool isAnalyzeEnable = (!mOrder.mIsAnalyzed) && (pawn_id != 0);
        const bool isFocus = (select == mOrder.mAnalyzeIndex);
        const u32 seq_id = isAnalyzeEnable ? (isFocus ? 4u : 1u) : 7u;
        setSequenceId(mOrder.mAnalyze.mpInstAnim, seq_id, false);
    }
    
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (select == mOrder.mButtonIndex) {
        if (mpButtonCtrl != nullptr) {
            mpButtonCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        const u32 yes_no = getButtonPos();
        for (u32 i = 0; i < BUTTON_NUM; ++i) {
            const bool isFocus = isActive && (i == yes_no);
            mOrder.mButton[i].setFocus(isFocus);
        }
    } else {
        mOrder.mButton[BUTTON_YES].setFocus(false);
        mOrder.mButton[BUTTON_NO].setFocus(false);
    }
    mOrder.mSelect = select;
    
    mOrder.mSelectSlotNo = -1;
    sCraftManager::cCraftPawnCtrl* pPawnCtrl = sCraftManager::getInstance()->getCraftCtrl();
    if (mpCheckCtrl != nullptr) {
        mpCheckCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    mMakeItem.mGuideBit.off(GUIDE_PAWN_OFF);
    mMakeItem.mGuideBit.off(GUIDE_TOPPING_OFF);
    mMakeItem.mGuideBit.off(GUIDE_CREST_OFF);
    switch (mFlowNow) {
    case FLOW_MAKE_ORDER:
        if (list_index >= ORDER_MAIN && list_index <= ORDER_SUB_02) {
            mOrder.mSelectSlotNo = list_index - ORDER_MAIN;
            const u32 type = mOrder.mSelectSlotNo;
            if (pPawnCtrl->getCraftPawnId(type) != 0) {
                if (mpCheckCtrl != nullptr) {
                    mpCheckCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
                }
                mMakeItem.mGuideBit.set(GUIDE_PAWN_OFF);
            }
        } else if (list_index == ORDER_ADD_ITEM) {
            if (pPawnCtrl->isTopping()) {
                if (mpCheckCtrl != nullptr) {
                    mpCheckCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
                }
                mMakeItem.mGuideBit.set(GUIDE_TOPPING_OFF);
            }
        }
        break;
    case FLOW_UPGRADE_ORDER:
        if (list_index >= ORDER_UPGRADE_MAIN && list_index <= ORDER_UPGRADE_SUB_02) {
            mOrder.mSelectSlotNo = list_index - ORDER_UPGRADE_MAIN;
            const u32 type = mOrder.mSelectSlotNo;
            if (pPawnCtrl->getCraftPawnId(type) != 0) {
                if (mpCheckCtrl != nullptr) {
                    mpCheckCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
                }
                mMakeItem.mGuideBit.set(GUIDE_PAWN_OFF);
            }
        }
        break;
    case FLOW_CREST_ORDER:
        if (list_index == ORDER_CREST_MAIN) {
            const u32 type = 0;
            if (pPawnCtrl->getCraftPawnId(type) != 0) {
                if (mpCheckCtrl != nullptr) {
                    mpCheckCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
                }
                mMakeItem.mGuideBit.set(GUIDE_PAWN_OFF);
            }
        } else if (list_index >= ORDER_CREST_SLOT_00 && list_index <= ORDER_CREST_SLOT_03) {
            mOrder.mSelectSlotNo = list_index - ORDER_CREST_SLOT_00;
            const u32 type = mOrder.mSelectSlotNo;
            if (pPawnCtrl->getCraftElementUID(type)[0] != '\0') {
                if (mpCheckCtrl != nullptr) {
                    mpCheckCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
                }
                mMakeItem.mGuideBit.set(GUIDE_CREST_OFF);
                mTempCrestColor = cGUIUtility::getCrestIconFrame(sCraftManager::getInstance()->getCraftCtrl()->getElementItemId(type));
            }
        }
        break;
    case FLOW_COLOR_ORDER:
        if (list_index == ORDER_COLOR_MAIN) {
            const u32 type = 0;
            if (pPawnCtrl->getCraftPawnId(type) != 0) {
                if (mpCheckCtrl != nullptr) {
                    mpCheckCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
                }
                mMakeItem.mGuideBit.set(GUIDE_PAWN_OFF);
            }
        }
        break;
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

void uGUICraft::setupProgressDetail() {
    setObjectMessage(mTotal.mpObjMsgTitle, getMsg(56), 0, false);
    nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES* pProgressListRes = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCraftProgressListPacket();
    if (pProgressListRes == nullptr) { return; }
    const MtTypedArray<CDataCraftProgress>& progress_list = pProgressListRes->m_CraftProgressList;
    cCraftRecipe* pManager = sCraftManager::getInstance()->getCraftRecipe(0);
    const u32 select = getListPos();
    if (select >= progress_list.length()) { return; }
    const CCraftProgress* pProgress = progress_list[select];
    if (pProgress == nullptr) { return; }
    rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(pProgress->m_unItemID);
    const u32 progress = sCraftManager::getInstance()->getCraftCtrl()->getProgressStatus(pProgress->m_CraftMainPawnInfo.m_unPawnID);
    if (progress == 2) {
        cGUIUtility::setCurrentFrame(mTotal.mOrder.mpObjRootProgress, 1.0f);
    } else {
        cGUIUtility::setCurrentFrame(mTotal.mOrder.mpObjRootProgress, 2.0f);
    }
    cGUIUtility::setVisible(mTotal.mOrder.mpObjRootProgress, true);
    const s32 time = getProgressTime(pProgress->m_CraftMainPawnInfo.m_unPawnID);
    setupMakeTime(mTotal.mOrder.mpObjMsgTime, time);
    mTotal.mOrder.mMainIcon.setVisibleIcon(false);
    mTotal.mOrder.mMainIcon.setVisibleBG(false);
    mTotal.mOrder.mMainIcon.setVisibleInfo(false);
    setObjectMessage(mTotal.mOrder.mpObjMsgMainItem, "", 0, false);
    if (pItemParam != nullptr) {
        mTotal.mOrder.mMainIcon.setIconFromParam(pItemParam);
        mTotal.mOrder.mMainIcon.setVisibleIcon(true);
        mTotal.mOrder.mMainIcon.setVisibleBG(true);
        mTotal.mOrder.mMainIcon.setVisibleInfo(true);
        if (pProgress->m_unCreateCount <= 1) {
            setObjectMessage(mTotal.mOrder.mpObjMsgMainItem, pItemParam->getItemName(), 0, false);
        } else {
            setMsgAnalyzerWork(0, pProgress->m_unCreateCount);
            mTempStr.format("%s%s", pItemParam->getItemName(), getMsg(239));
            setObjectMessage(mTotal.mOrder.mpObjMsgMainItem, mTempStr.ptr(), 0, false);
        }
        setupItemDetail(true, false, nullptr, pItemParam);
    }
    mTotal.mOrder.mAddIcon.setVisibleIcon(false);
    mTotal.mOrder.mAddIcon.setVisibleBG(false);
    mTotal.mOrder.mAddIcon.setVisibleInfo(false);
    setInstanceVisible(mTotal.mOrder.mpInstAnimAddItemIcon, false);
    setObjectMessage(mTotal.mOrder.mpObjMsgAddItem, "", 0, false);
    pItemParam = sItemManager::getInstance()->getItemParam(pProgress->m_unToppingID);
    if (pItemParam != nullptr) {
        mTotal.mOrder.mAddIcon.setIconFromParam(pItemParam);
        mTotal.mOrder.mAddIcon.setVisibleIcon(true);
        mTotal.mOrder.mAddIcon.setVisibleBG(true);
        mTotal.mOrder.mAddIcon.setVisibleInfo(true);
        setInstanceVisible(mTotal.mOrder.mpInstAnimAddItemIcon, true);
        setObjectMessage(mTotal.mOrder.mpObjMsgAddItem, pItemParam->getItemName(), 0, false);
    }
    setObjectMessage(mTotal.mOrder.mpObjMsgMember, getMsg(144), 0, false);
    setObjectMessage(mTotal.mOrder.mpObjMsgSub00, getMsg(152), 0, false);
    setObjectMessage(mTotal.mOrder.mpObjMsgSub01, "", 0, false);
    setObjectMessage(mTotal.mOrder.mpObjMsgSub02, "", 0, false);
    cGUIObjMessage* obj_ptr_table[3] = {mTotal.mOrder.mpObjMsgSub00, mTotal.mOrder.mpObjMsgSub01, mTotal.mOrder.mpObjMsgSub02};
    const u32 obj_num = 3;
    const MtTypedArray<CDataCraftPawnInfo>& pawn_list = pProgress->m_CraftSupportPawnInfoList;
    for (u32 i = 0; i < obj_num; i++) {
        if (i < pawn_list.length() && pawn_list[i] != nullptr) {
            setObjectMessage(obj_ptr_table[i], sCraftManager::getInstance()->getPawnName(pawn_list[i]->m_unPawnID), 0, false);
        }
    }
}

__attribute__((weak)) void uGUICraft::setupCrestEquipRecipeList() {
    DDON_STUB("uGUICraft::setupCrestEquipRecipeList")
    /* stub */
}

void uGUICraft::setupColorItemRecipeList() {
    mMakeItem.mListCtrl.clearInfo();
    mRecipeCategory = 0;
    mRecipeIndex = 0;
    const u32 list_num = sCraftManager::getInstance()->getPlusItemListNum();
    const u32 color_index = getCategoryPos();
    const u32 color_category = color_index < 7 ? color_category_table[color_index] : 2;
    {
        s32 pos = 0;
        for (u32 i = 0; i < list_num; i++) {
            rItemList::rItemParam* pItemParam = sCraftManager::getInstance()->getPlusItemListToItemParam(i);
            const u32 color_no = getColorNo(pItemParam);
            if (color_no == color_category || color_no == 1) {
                addListInfo(pos, ITEM_TYPE_COLOR, color_category, i, 0, false, 0);
            }
        }
    }
    setupMakeItemListControl();
}

void uGUICraft::adjustListCategoryCursor(bool isImmediate) {
    mMakeItem.mCateCursor.setVisible(false);
    
    switch (mFlowNow) {
    case FLOW_MAKE_CATEGORY:
    case FLOW_UPGRADE_CATEGORY:
    case FLOW_CREST_CATEGORY:
    case FLOW_COLOR_CATEGORY:
    case FLOW_COLOR_ADD_CATEGORY:
        for (u32 i = 0; i < stMakeItem::category_max; ++i) {
            setSequenceId(mMakeItem.mCategory[i].mpInstAnim, 1, true);
        }
        {
            const u32 select = getCategoryPos();
            if (select < stMakeItem::category_max) {
                stCategoryListItem& cate = mMakeItem.mCategory[select];
                mMakeItem.mCateCursor.setPosTargetY(cGUIUtility::getPosY(cate.mpInstAnim), isImmediate);
                mMakeItem.mCateCursor.setVisible(true);
                setSequenceId(cate.mpInstAnim, 4, true);
                if (mFlowNow == FLOW_COLOR_ADD_CATEGORY) {
                    setupItemDetail(true, true, nullptr, nullptr);
                }
            }
            if (mFlowNow != FLOW_COLOR_ADD_CATEGORY) {
                mTempCategoryPos = select;
            }
        }
        if (mIsReturnItemList) {
            forceUpdateMatrix();
            mMakeItem.mCateCursor.setVisible(false);
        }
        break;
    case FLOW_MAKE_ITEM:
    case FLOW_UPGRADE_ITEM:
    case FLOW_CREST_ITEM:
    case FLOW_COLOR_ITEM:
    case FLOW_COLOR_ADD_ITEM:
        for (u32 i = 0; i < stMakeItem::category_max; ++i) {
            setSequenceId(mMakeItem.mCategory[i].mpInstAnim, 1, true);
        }
        {
            const u32 select = getCategoryPos();
            if (select < stMakeItem::category_max) {
                setSequenceId(mMakeItem.mCategory[select].mpInstAnim, 5, true);
            }
        }
        break;
    default:
        break;
    }
}

void uGUICraft::initListCategory() {
    const f32 base_pos = cGUIUtility::getPosY(mMakeItem.mCategory[0].mpInstAnim);
    const f32 color_base_pos = cGUIUtility::getPosY(mMakeItem.mCategory[0].mpInstAnimColor);
    for (u32 i = 0; i < 15; i++) {
        stCategoryListItem& list = mMakeItem.mCategory[i];
        const f32 offset = static_cast<f32>(i * mVar.mParam_itemlistcate);
        cGUIUtility::setPosY(list.mpInstAnim, base_pos + offset);
        cGUIUtility::setPosY(list.mpInstAnimColor, color_base_pos + offset);
        setInstanceVisible(list.mpInstAnim, false);
        setInstanceVisible(list.mpInstAnimColor, false);
        setObjectMessage(list.mpObjMsg, "", 0, false);
    }
    if (mFlowNow == FLOW_COLOR_ADD_CATEGORY) {
        mMakeItem.mCateCursor.setPosTargetY(base_pos, true);
    } else {
        mMakeItem.mCateCursor.setPosTargetY(base_pos + static_cast<f32>(mVar.mParam_itemlistcate * mTempCategoryPos), true);
    }
    mMakeItem.mCateCursor.setVisible(true);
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

u32 uGUICraft::getSelectedPawnId() {
    switch (mFlowNow) {
    case FLOW_MAKE_MAIN:
    case FLOW_MAKE_SUB:
    case FLOW_UPGRADE_MAIN:
    case FLOW_UPGRADE_SUB:
    case FLOW_CREST_MAIN:
    case FLOW_COLOR_MAIN:
    case FLOW_POINT_PAWN: {
        const cPawnListParam* pParam = getSelectedPawnParam();
        if (pParam != nullptr) {
            return pParam->m_nPawnId;
        }
        break;
    }
    case FLOW_MAKE_PROGRESS:
        return getSelectedProgressPawnId();
    default:
        break;
    }
    return 0;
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

void uGUICraft::setupUpGradeCategory() {
    initListCategory();
    const bool isCrest = (mFlowNow == FLOW_CREST_CATEGORY || mFlowNow == FLOW_CREST_ITEM);
    if (mpCategoryCtrl != nullptr) {
        mpCategoryCtrl->clearMouseTouchList();
        switch (getTabPos()) {
        case TAB_ITEM_WEAPON:
            if (isCrest) {
                mpCategoryCtrl->resetItemNum(10, nullptr, mTempCategoryPos);
                for (u32 i = 0; i < 10; i++) {
                    stCategoryListItem& list = mMakeItem.mCategory[i];
                    setInstanceVisible(list.mpInstAnim, true);
                    const u32 wep_id = crest_wep_id_table[i];
                    setObjectMessage(list.mpObjMsg, getWepCategoryName(wep_id), 0, false);
                    mpCategoryCtrl->addMouseTouchListLight(list.mpInstAnim, list.mpObjPolyCollision, i, -1);
                }
            } else {
                mpCategoryCtrl->resetItemNum(12, nullptr, mTempCategoryPos);
                for (u32 i = 0; i < 12; i++) {
                    stCategoryListItem& list = mMakeItem.mCategory[i];
                    setInstanceVisible(list.mpInstAnim, true);
                    const u32 wep_id = wep_id_table[i];
                    setObjectMessage(list.mpObjMsg, getWepCategoryName(wep_id), 0, false);
                    mpCategoryCtrl->addMouseTouchListLight(list.mpInstAnim, list.mpObjPolyCollision, i, -1);
                }
            }
            break;
        case TAB_ITEM_ARMOR:
            if (isCrest) {
                mpCategoryCtrl->resetItemNum(5, nullptr, mTempCategoryPos);
                for (u32 i = 0; i < 5; i++) {
                    stCategoryListItem& list = mMakeItem.mCategory[i];
                    setInstanceVisible(list.mpInstAnim, true);
                    const u32 armor_id = crest_armor_id_table[i];
                    setObjectMessage(list.mpObjMsg, cGUIUtility::getEquipPartsNameFromCategory(mpGMDParamRes, armor_id), 0, false);
                    mpCategoryCtrl->addMouseTouchListLight(list.mpInstAnim, list.mpObjPolyCollision, i, -1);
                }
            } else {
                mpCategoryCtrl->resetItemNum(8, nullptr, mTempCategoryPos);
                for (u32 i = 0; i < 8; i++) {
                    stCategoryListItem& list = mMakeItem.mCategory[i];
                    setInstanceVisible(list.mpInstAnim, true);
                    const u32 armor_id = upgrade_armor_id_table[i];
                    setObjectMessage(list.mpObjMsg, cGUIUtility::getEquipPartsNameFromCategory(mpGMDParamRes, armor_id), 0, false);
                    mpCategoryCtrl->addMouseTouchListLight(list.mpInstAnim, list.mpObjPolyCollision, i, -1);
                }
            }
            break;
        default:
            break;
        }
    }
    if (mpCategoryCtrl != nullptr) {
        mpCategoryCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    switch (mFlowNow) {
    case FLOW_CREST_CATEGORY:
    case FLOW_CREST_ITEM:
    case FLOW_COLOR_CATEGORY:
    case FLOW_COLOR_ITEM:
        setupCrestEquipRecipeList();
        break;
    default:
        setupUpGradeItemRecipeList();
        break;
    }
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

void uGUICraft::setupTopMenu() {
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    setupMainPawnStatus(true);
    resetItemDetailPage();
    mTempTabPos = 0;
    mTempCategoryPos = 0;
    mTempListPos = 0;
    mTempScrollPos = 0.0f;
    mCompPawnId = 0;
    mFilter.reset();
    if (mpTopSel != nullptr) {
        mpTopSel->setExamIcon(false);
        const cPawnListVec& list = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyPawnListRef();
        for (u32 i = 0; i < list.length(); i++) {
            cPawnListParam* pPawn = list[i];
            if (pPawn != nullptr && sCraftManager::getInstance()->isCappingToPawnId(pPawn->m_nPawnId)) {
                mpTopSel->setExamIcon(true);
                break;
            }
        }
        u32 count = 0;
        nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES* pProgressListRes = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCraftProgressListPacket();
        if (pProgressListRes != nullptr) {
            const MtTypedArray<CDataCraftProgress>& progress_list = pProgressListRes->m_CraftProgressList;
            const CCraftProgress* pProgress = nullptr;
            rItemList::rItemParam* pItemParam = nullptr;
            const u32 progress_num = progress_list.length();
            for (u32 i = 0; i < progress_num; i++) {
                pProgress = progress_list[i];
                if (pProgress != nullptr) {
                    pItemParam = sItemManager::getInstance()->getItemParam(pProgress->m_unItemID);
                    if (pItemParam != nullptr) {
                        const u32 progress = sCraftManager::getInstance()->getCraftCtrl()->getProgressStatus(pProgress->m_CraftMainPawnInfo.m_unPawnID);
                        if (progress == sCraftManager::CRAFT_TASK_STATE_COMPLETE) {
                            count++;
                        }
                    }
                }
            }
        }
        const bool isVisible = count != 0;
        mpTopSel->setCompleteIcon(isVisible, count);
    }
    if (!mIsOpen) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSeRes, 10, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
        mIsOpen = true;
    }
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

void uGUICraft::setupGetChest() {
    CommonU32Vec req_list;
    req_list.setAutoDelete(false);
    req_list.add(new (16u) CDataCommonU32(mRecipeId));
    switch (mReturnFlowId) {
    case 2:
        sCraftManager::getInstance()->reqCreateRecipeToBaggage(req_list);
        break;
    case 13:
        sCraftManager::getInstance()->reqUpGradeRecipeToBaggage(req_list);
        break;
    default:
        break;
    }
    req_list.deleteAll(static_cast<size_t>(-1));
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->exitGUI();
    }
    mpSystemMsg = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    mpSystemMsg = new (16u) uGUISystemMsg(0, 0, false);
    mpSystemMsg->setText(getMsg(243), -1);
    mpSystemMsg->setSkipType(1);
    mpSystemMsg->setCntSkipChk(-1.0f);
    sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpSystemMsg, getUnitGroup());
    mpSystemMsg->setBasePointerPriority(getNextBasePointerPriority(), 0);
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

void uGUICraft::setupUpGradeResultWait() {
    setObjectMessage(mResult.mpObjMsgNotice, getMsg(77), 0, false);
    setObjectMessage(mResult.mpObjMsgPlus00, "", 0, false);
    setObjectMessage(mResult.mpObjMsgPlusUnit00, "", 0, false);
    setObjectMessage(mResult.mpObjMsgPlus01, "", 0, false);
    setObjectMessage(mResult.mpObjMsgPlusUnit01, "", 0, false);
    mResult.mUpGradeItemVec.setAutoDelete(true);
    mResult.mUpGradeItemVec.deleteAll(true);
    mResult.mUpGradeBeforeItemId = 0;
    const u32 last_item_id = sCraftManager::getInstance()->mCraftUpGrade.getUpGradeItem();
    if (last_item_id != 0) {
        const CommonU32Vec& vec = sCraftManager::getInstance()->mCraftUpGrade.mUpGradeHistory;
        for (u32 i = 0; i < vec.length(); i++) {
            const CDataCommonU32* pVal = vec[i];
            if (pVal != nullptr && pVal->m_unvalue != last_item_id && sItemManager::getInstance()->getItemParam(pVal->m_unvalue) != nullptr) {
                mResult.mUpGradeItemVec.add(new (16u) CDataCommonU32(pVal->m_unvalue));
            }
        }
        mResult.mUpGradeItemVec.add(new (16u) CDataCommonU32(last_item_id));
        mResult.mUpGradeBeforeItemId = sCraftManager::getInstance()->mCraftUpGrade.getUpGradeBeforeItem();
    }
    popUpGradeItem();
    MT_CTSTR UID = sCraftManager::getInstance()->mCraftCtrl.getUpGradeUID();
    cItemParam* pParam = cGUIUtility::getItemParamFromUID(UID, sItemManager::STORAGE_FILLTER_TYPE_ALL);
    if (pParam != nullptr) {
        mResult.mNowEquipPoint = pParam->mEquipPoint;
    }
    const u32 seq_id = sCraftManager::getInstance()->mCraftCtrl.isMakeGreatSuccess() ? 0xf4248 : 0xf4247;
    setSequenceId(mResult.mpInstAnimSuccess, seq_id, true);
    const u32 item_id = mResult.mTempEquipParam.getItemNo();
    rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(item_id);
    const u32 grade = pItemParam == nullptr ? 1 : pItemParam->mGrade + 1;
    const u32 point = mResult.mTempEquipParam.mEquipPoint;
    const u32 point_max = sCraftManager::getInstance()->getCraftUpGradeExpMax(grade);
    mResult.mMaxPoint = point_max;
    setupUpGradeResultItem(item_id);
    setupUpGradeResultGauge(point);
    cGUIUtility::setVisible(mResult.mpObjTexGauge, true);
    cGUIUtility::setVisible(mResult.mpObjTexGaugeUp, false);
    if (mResult.mpInstAnimGaugeEffect != nullptr) {
        const f32 max_frame = 99.0f;
        const f32 rate = point_max == 0 ? 0.0f : static_cast<f32>(point) / static_cast<f32>(point_max);
        const f32 frame = rate * max_frame;
        mResult.mpInstAnimGaugeEffect->setCurrentFrame(frame, false);
        mResult.mpInstAnimGaugeEffect->setSpeed(1.0f);
        setInstanceVisible(mResult.mpInstAnimGaugeEffect, true);
    }
    if (mResult.mpObjColorGaugeEffect != nullptr) {
        mResult.mpObjColorGaugeEffect->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, 1.0f));
    }
    setInstanceVisible(mResult.mpInstAnimGradeUp, false);
    setupResultExp();
    const u32 pawn_id = sCraftManager::getInstance()->getCraftCtrl()->getCraftPawnId(0);
    setObjectMessage(mResult.mpObjMsgName, sCraftManager::getInstance()->getPawnName(pawn_id), 0, false);
    const u32 level = sCraftManager::getInstance()->getPawnRank(pawn_id);
    setMsgAnalyzerWork(0, level);
    setObjectMessage(mResult.mpObjMsgLv, getMsg(138), 0, false);
    mResult.mCraftLvIcon.setLevel(level);
    mResult.mButton->setMessage(getMsg(139));
    mResult.mButton->setEnable(false);
    mResult.mButton->setFocus(false);
    mIsEndAnim = false;
    mResult.mRno = 0;
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSeRes, 2, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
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

void uGUICraft::setupMakeResultWait() {
    setObjectMessage(mResult.mpObjMsgNotice, getMsg(61), 0, false);
    setObjectMessage(mResult.mpObjMsgPlus00, "", 0, false);
    setObjectMessage(mResult.mpObjMsgPlusUnit00, "", 0, false);
    setObjectMessage(mResult.mpObjMsgPlus01, "", 0, false);
    setObjectMessage(mResult.mpObjMsgPlusUnit01, "", 0, false);
    u32 req_se = 2;
    mIsFurniture = false;
    nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES* pProgressListRes = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCraftProgressListPacket();
    if (pProgressListRes != nullptr) {
        const MtTypedArray<CDataCraftProgress>& progress_list = pProgressListRes->m_CraftProgressList;
        if (mResult.mProgressIndex < progress_list.length()) {
            const CCraftProgress* pProgress = progress_list[mResult.mProgressIndex];
            if (pProgress != nullptr) {
                const u32 pawn_id = pProgress->m_CraftMainPawnInfo.m_unPawnID;
                setSequenceId(mResult.mpInstAnimSuccess, 1000007, true);
                setObjectMessage(mResult.mpObjMsgPlus00, "", 0, false);
                mResult.mIcon.clearQuality();
                const CCraftProductInfo* pProduct = sCraftManager::getInstance()->getCraftCtrl()->getCraftProudctInfo();
                if (pProduct != nullptr) {
                    const u32 item_id = pProduct->m_unItemID;
                    rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(item_id);
                    if (pItemParam != nullptr) {
                        u32 plus = pProduct->m_ucPlusValue;
                        {
                            MtString str;
                            cGUIUtility::makeItemName(str, item_id, plus);
                            setObjectMessage(mResult.mpObjMsgItemName, str, 0, false);
                        }
                        if (pProduct->m_unItemNum >= 2) {
                            mTempStr.format("%s%d", static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 109), pProduct->m_unItemNum);
                            setObjectMessage(mResult.mpObjMsgPlus00, mTempStr.ptr(), 0, false);
                            setSequenceId(mResult.mpInstAnimPlus, 1000007, true);
                        }
                        mResult.mIcon.setIconFromParam(pItemParam);
                        if (sCraftManager::getInstance()->getCraftCtrl()->isMakeGreatSuccess()) {
                            setSequenceId(mResult.mpInstAnimSuccess, 1000008, true);
                            req_se = 1;
                            if (plus != 0) {
                                setMsgAnalyzerWork(0, plus);
                                setObjectMessage(mResult.mpObjMsgPlus00, getMsg(153), 0, false);
                                setSequenceId(mResult.mpInstAnimPlus, 1000007, true);
                                mResult.mIcon.setQuality(plus);
                            }
                        }
                        if (pItemParam->mCategory == rItemList::CATEGORY_FURNITURE) {
                            mIsFurniture = true;
                        }
                    }
                    const u32 add_exp = pProduct->m_unExp;
                    const u32 bonus_exp = pProduct->m_unExtraBonus;
                    setupResultExp(add_exp, bonus_exp);
                }
                setObjectMessage(mResult.mpObjMsgName, sCraftManager::getInstance()->getPawnName(pawn_id), 0, false);
                const u32 level = sCraftManager::getInstance()->getPawnRank(pawn_id);
                mTempStr.format("%d", level);
                setObjectMessage(mResult.mpObjMsgLv, mTempStr, 0, false);
                mResult.mCraftLvIcon.setLevel(level);
            }
        }
    }
    uGUIBase::cReferenceUIButton& bag_btn = mResult.mButton[0];
    uGUIBase::cReferenceUIButton& box_btn = mResult.mButton[1];
    bag_btn.setMessage(getMsg(62));
    bag_btn.setEnable(false);
    bag_btn.setFocus(false);
    if (mIsFurniture) {
        cGUIUtility::setPosX(bag_btn.getInstance(), 0.0f);
        box_btn.setVisible(false);
    } else {
        box_btn.setMessage(getMsg(59));
        box_btn.setEnable(false);
        box_btn.setFocus(false);
        box_btn.setVisible(true);
        bag_btn.adjust2Buttons(box_btn, 0);
    }
    setupItemDetail(true, false, nullptr, nullptr);
    callEffect(0);
    mIsEndAnim = false;
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSeRes, req_se, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
}

void uGUICraft::setupMakeResult() {
    if (mIsFurniture) {
        if (mpButtonCtrl != nullptr) {
            mpButtonCtrl->resetItemNum(1, nullptr, 0);
            mpButtonCtrl->clearMouseTouchList();
            mResult.mButton[0].addMouseTouchListDefault(mpButtonCtrl, 0, -1);
        }
        mResult.mButton[0].setEnable(true);
    } else {
        if (mpButtonCtrl != nullptr) {
            mpButtonCtrl->resetItemNum(2, nullptr, 1);
            mpButtonCtrl->clearMouseTouchList();
            mResult.mButton[0].addMouseTouchListDefault(mpButtonCtrl, 0, -1);
            mResult.mButton[1].addMouseTouchListDefault(mpButtonCtrl, 1, -1);
        }
        mResult.mButton[0].setEnable(mIsEnableReceiveBag);
        mResult.mButton[1].setEnable(mIsEnableReceiveBox);
    }
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->clrCtrlF(8);
    }
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->clrCtrlF(8);
    }
    adjustMakeResultCursor();
    resetItemDetailPage();
    setupItemDetail(true, false, nullptr, nullptr);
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

void uGUICraft::setupCrestResultWait() {
    const bool isCrest = mFlowNow == FLOW_CREST_RESULT_WAIT;
    const bool isBreak = mFlowNow == FLOW_CREST_BREAK_RESULT_WAIT;
    const bool isColor = mFlowNow == FLOW_COLOR_RESULT_WAIT;
    MT_CTSTR title = isCrest ? getMsg(90) : isBreak ? getMsg(93) : getMsg(100);
    setObjectMessage(mResult.mpObjMsgNotice, title, 0, false);
    setObjectMessage(mResult.mpObjMsgPlus00, "", 0, false);
    setObjectMessage(mResult.mpObjMsgPlusUnit00, "", 0, false);
    setObjectMessage(mResult.mpObjMsgPlus01, "", 0, false);
    setObjectMessage(mResult.mpObjMsgPlusUnit01, "", 0, false);
    MT_CTSTR UID = sCraftManager::getInstance()->getCraftCtrl()->getUpGradeUID();
    cItemParam* pParam = cGUIUtility::getItemParamFromUID(UID, sItemManager::STORAGE_FILLTER_TYPE_ALL);
    rItemList::rItemParam* pItemParam = pParam != nullptr ? sItemManager::getInstance()->getItemParam(pParam->getItemNo()) : nullptr;
    if (pItemParam != nullptr) {
        MtString str;
        cGUIUtility::makeItemName(str, pParam);
        setObjectMessage(mResult.mpObjMsgItemName, str, 0, false);
        if (isCrest) {
            setSequenceId(mResult.mpInstAnimSuccess, 1000037, true);
            setSequenceId(mResult.mpObjRootCrestIcon, 1, false);
            cGUIUtility::setCurrentFrame(mResult.mpObjRootCrestIcon, mTempCrestColor);
        } else if (isBreak) {
            setSequenceId(mResult.mpInstAnimSuccess, 1000037, true);
            cGUIUtility::setCurrentFrame(mResult.mpObjRootCrestIcon, 0.0f);
            sChat::getInstance()->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 103), sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM, nullptr, true, nullptr, nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
        } else if (isColor) {
            setSequenceId(mResult.mpInstAnimSuccess, 1000039, true);
            mResult.mIcon.setIconFromParam(pParam);
        }
        setInstanceVisible(mResult.mpInstAnimGradeUp, false);
        setupResultExp();
    }
    const u32 pawn_id = sCraftManager::getInstance()->getCraftCtrl()->getCraftPawnId(0);
    setObjectMessage(mResult.mpObjMsgName, sCraftManager::getInstance()->getPawnName(pawn_id), 0, false);
    const u32 level = sCraftManager::getInstance()->getPawnRank(pawn_id);
    setMsgAnalyzerWork(0, level);
    setObjectMessage(mResult.mpObjMsgLv, getMsg(138), 0, false);
    mResult.mCraftLvIcon.setLevel(level);
    mResult.mButton[0].setMessage(getMsg(139));
    mResult.mButton[0].setEnable(false);
    mResult.mButton[0].setFocus(false);
    setupItemDetail(true, false, pParam, pItemParam);
    mIsEndAnim = false;
    mResult.mRno = 0;
    const u32 req_se = isCrest ? 40 : isBreak ? 41 : 5;
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSeRes, req_se, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
}

void uGUICraft::setupLvUp() {
    setInstanceVisible(mExam.mpInstNull, false);
    setInstanceVisible(mPoint.mpInstNull, false);
    setInstanceVisible(mPawnList.mpInstNull, false);
    const u32 pawn_id = sCraftManager::getInstance()->mCraftRankUp.getPawnId();
    MT_CTSTR name = sCraftManager::getInstance()->getCraftCtrl()->getPawnNameToPawnId(pawn_id);
    const u32 rank = sCraftManager::getInstance()->mCraftRankUp.getCraftRank();
    const u32 point = sCraftManager::getInstance()->mCraftRankUp.getAddCraftPoint();
    const f32 lvup_pos = -60.0f;
    if (mpLvUp != nullptr) {
        mpLvUp->kill();
        mpLvUp = nullptr;
    }
    mpLvUp = new (16u) uGUIQueueAnnounceLvUp();
    if (mpLvUp != nullptr) {
        mpLvUp->setState(uGUIQueueAnnounce::STATE_CRAFT_LVUP);
        mpLvUp->setCraftRank(rank);
        mpLvUp->setPos(MtVector3(0.0f, lvup_pos, 0.0f));
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpLvUp, getUnitGroup());
        mpLvUp->setBasePointerPriority(getNextBasePointerPriority(), 0u);
    }
    if (name != nullptr) {
        if (mpAnnounce != nullptr) {
            mpAnnounce->kill();
            mpAnnounce = nullptr;
        }
        mpAnnounce = new (16u) uGUIAnnounce();
        if (mpAnnounce != nullptr) {
            mpAnnounce->setType(0u);
            mpAnnounce->setMsgAnalyzerAutoClear(false);
            mpAnnounce->setMsgAnalyzerWork(0u, name);
            mpAnnounce->setMsgAnalyzerWork(1u, static_cast<s32>(rank));
            mpAnnounce->setMsgAnalyzerWork(2u, static_cast<s32>(point));
            mpAnnounce->start(getMsg(70u), 0u, true, 90);
            mpAnnounce->setPos(MtVector3(0.0f, 140.0f, 0.0f));
            sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpAnnounce, getUnitGroup());
            mpAnnounce->setBasePointerPriority(getNextBasePointerPriority(), 0u);
        }
    }
    mIsEndAnim = false;
    sQuestManagerExt::getInstance()->notifyLevelUpCraft();
}

void uGUICraft::setupExam() {
    setSequenceId(mExam.mpInstAnim, 2u, true);
    setupExamSub(sCraftManager::getInstance()->mCraftRankUp.getPawnId(), false);
    mExam.mButton.setMessage(getMsg(141u));
    mExam.mButton.setFocus(true);
    mExam.mButton.setVisible(true);
    if (mpDecideCtrl != nullptr) {
        mExam.mButton.addMouseTouchListDefault(mpDecideCtrl, 0, -1);
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->clrCtrlF(8);
        }
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->clrCtrlF(8);
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 34u);
    sQuestManagerExt::getInstance()->notifyOpenCraftExam();
}

void uGUICraft::setupExamClear() {
    setInstanceVisible(mExam.mpInstNull, true);
    setInstanceVisible(mPoint.mpInstNull, false);
    setInstanceVisible(mPawnList.mpInstNull, false);
    mExam.mButton.setMessage(getMsg(139));
    mExam.mButton.setFocus(true);
    mExam.mButton.setVisible(true);
    if (mpDecideCtrl != nullptr) {
        mExam.mButton.addMouseTouchListDefault(mpDecideCtrl, 0, -1);
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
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

void uGUICraft::initPawnPoint() {
    setInstanceVisible(mMain.mpInstNull, false);
    setInstanceVisible(mPawnSel.mpInstNull, false);
    setInstanceVisible(mPoint.mpInstNull, true);
    
    setObjectMessage(mPoint.mpObjMsgTitle, getMsg(66), 0, false);
    
    setObjectMessage(mPoint.mpObjMsgName, "", 0, false);
    setObjectMessage(mPoint.mpObjMsgLvVal, "", 0, false);
    setObjectMessage(mPoint.mpObjMsgPoint, getMsg(65), 0, false);
    setObjectMessage(mPoint.mpObjMsgPointVal, "0", 0, false);
    setObjectMessage(mPoint.mpObjMsgPointUnit, getCmnMsg(18), 0, false);
    
    for (u32 i = 0; i < stPoint::skill_num; ++i) {
        stPointItem& item = mPoint.mItem[i];
        setObjectMessage(item.mpObjMsgName, getMsg(skill_name[i]), 0, false);
        setObjectMessage(item.mpObjMsgVal, "0", 0, false);
        setObjectMessage(item.mpObjMsgPlus, getCmnMsg(42), 0, false);
        item.mNumBox.setNum(0);
        item.mNumBox.setFocus(false);
    }
    
    mPoint.mButton[0].setMessage(getCmnMsg(3));
    mPoint.mButton[0].setFocus(false);
    mPoint.mButton[1].setMessage(getCmnMsg(4));
    mPoint.mButton[1].setFocus(false);
    
    if (mpListCtrl != nullptr) {
        mpListCtrl->resetItemNum(6, nullptr, 0);
        mpListCtrl->setVisibleSize(6);
        mpListCtrl->clearMouseTouchList();
        for (u32 i = 0; i < stPoint::skill_num; ++i) {
            mPoint.mItem[i].mNumBox.addMouseTouchList(mpListCtrl, i);
        }
    }
    
    mPoint.mCraftLvIcon.setVisible(false);
    
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->resetItemNum(2, nullptr, 0);
        mpButtonCtrl->clearMouseTouchList();
        mPoint.mButton[0].addMouseTouchListDefault(mpButtonCtrl, 0, -1);
        mPoint.mButton[1].addMouseTouchListDefault(mpButtonCtrl, 1, -1);
    }
    
    setupStatus(mPawnId);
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

void uGUICraft::setupMainPawnStatus(bool isProgress) {
    setInstanceVisible(mPawnList.mpInstNull, true);
    setObjectMessage(mPawnList.mpObjMsgTitle, getMsg(8), 0, false);
    
    const cPawnListVec& pawn_list = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyPawnListRef();
    const cPawnListParam* pParam = nullptr;
    for (u32 i = 0; i < 10; i++) {
        stPawnListItem& list = mPawnList.mList[i];
        pParam = (i < pawn_list.length()) ? pawn_list[i] : nullptr;
        const u32 pawn_id = (pParam != nullptr) ? pParam->m_nPawnId : 0;
    
        const bool isVisible = pawn_id != 0;
        setInstanceVisible(list.mpInstNull, isVisible);
    
        if (pawn_id == 0) {
            continue;
        }
    
        const u32 seq_id = isProgress ? 1u : 1000014u;
        setSequenceId(list.mpInstAnim, seq_id, false);
    
        setObjectMessage(list.mpObjMsgAnnounce, "", 0, false);
        setObjectMessage(list.mpObjMsgLevel, "", 0, false);
        setObjectMessage(list.mpObjMsgTime, "", 0, false);
        cGUIUtility::setVisible(list.mpObjNullAnnounce, false);
        list.mCraftLvIcon.setVisible(false);
    
        cGUIUtility::setPosX(list.mCharge.getInstance(), mPawnList.mChargeIconPos);
        list.mCharge.deleteData();
        list.mCharge.setVisible(false);
    
        cGUIUtility::setVisible(list.mpObjNullExam, sCraftManager::getInstance()->isCappingToPawnId(pawn_id));
    
        setObjectMessage(list.mpObjMsgName, sCraftManager::getInstance()->getPawnName(pawn_id), 0, false);
    
        if (isProgress) {
            const s32 time = getProgressTime(pawn_id);
            const u32 state = sCraftManager::getInstance()->getMyPawnCraftState(pawn_id);
            if (state < 7) {
                cGUIUtility::setCurrentFrame(list.mpObjRootProgress, static_cast<f32>(status_frame[state]));
                if (state == 2) {
                    setObjectMessage(list.mpObjMsgAnnounce, getMsg(57), 0, false);
                    cGUIUtility::setVisible(list.mpObjNullAnnounce, true);
                } else if (state == 3 && time < 60) {
                    setObjectMessage(list.mpObjMsgAnnounce, getMsg(50), 0, false);
                    cGUIUtility::setVisible(list.mpObjNullAnnounce, true);
                }
            }
            if (!cGUIUtility::isVisible(list.mpObjNullAnnounce)) {
                setupMakeTime(list.mpObjMsgTime, time);
            }
            if (isChargeProgress(pawn_id)) {
                list.mCharge.addData(0, 67, nullptr);
                list.mCharge.setVisible(true);
            }
        } else {
            mTempStr.format("%d", sCraftManager::getInstance()->getPawnRank(pawn_id));
            setObjectMessage(list.mpObjMsgLevel, mTempStr.ptr(), 0, false);
            list.mCraftLvIcon.setVisible(true);
        }
    }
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

void uGUICraft::setupMakeAddItemList() {
    rItemList::rItemParam* pItemParam = nullptr;
    cItemParam* pParam = nullptr;
    sCraftManager::cCraftUpGradeItemList* pAddParam = nullptr;
    
    mAddItem.mListCtrl.clearInfo();
    const u32 list_num = sCraftManager::getInstance()->getPlusItemListNum();
    const s32 offset = mVar.mParam_materiallist;
    s32 pos = 0;
    
    for (u32 i = 0; i < list_num; i++) {
        pAddParam = sCraftManager::getInstance()->getPlusItemList(i);
        pItemParam = sCraftManager::getInstance()->getPlusItemListToItemParam(i);
        if (pAddParam == nullptr || pItemParam == nullptr) {
            continue;
        }
        MT_CTSTR UID = pAddParam->getUID();
        pParam = cGUIUtility::getItemParamFromUID(UID, sItemManager::STORAGE_FILLTER_TYPE_ALL);
        if (pParam == nullptr) {
            continue;
        }
        cAddListInfo* pInfo = new (16u) cAddListInfo();
        pInfo->mTopPos = static_cast<f32>(pos);
        pos += offset;
        pInfo->mBottomPos = static_cast<f32>(pos);
        pInfo->mUID = UID;
        pInfo->mpItemParam = pItemParam;
        pInfo->mBagType = pAddParam->getBagType();
        mAddItem.mListCtrl.addInfo(pInfo);
    }
    
    const f32 disp_range = cGUIUtility::getSize(mAddItem.mpObjPolyMaskCenter).y;
    const f32 disp_top = 0.0f;
    const f32 disp_bottom = disp_range + cGUIUtility::getSize(mAddItem.mpObjPolyMaskBottom).y;
    mAddItem.mListCtrl.setupList(disp_range, disp_range, disp_top, disp_bottom, 0, 0.0f, true);
    
    cControl* pCtrl = mAddItem.mListCtrl.getCtrl();
    if (pCtrl != nullptr) {
        pCtrl->setMessageEvent(&uGUICraft::evCtrlMouseClick, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
    }
    
    if (mAddItem.mListCtrl.mInfoArray.length() != 0) {
        setObjectMessage(mMakeItem.mpObjMsgNotice, "", 0, false);
    } else {
        setObjectMessage(mMakeItem.mpObjMsgNotice, getMsg(190), 0, false);
    }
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

void uGUICraft::setupUpGradeResultItem(u32 item_id) {
    rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(item_id);
    const u32 grade = (pItemParam != nullptr) ? pItemParam->mGrade : 0u;
    
    MtString str;
    cGUIUtility::makeItemName(str, item_id, mResult.mTempEquipParam.getCraftPlusParam());
    setObjectMessage(mResult.mpObjMsgItemName, str, 0u, false);
    
    mResult.mIcon.setIconFromId(item_id);
    mResult.mIcon.setQuality(mResult.mTempEquipParam.getCraftPlusParam());
    mResult.mIcon.setEquipColorFromColorNo(mResult.mTempEquipParam.mColorNo);
    
    for (u32 i = 0; i < 4; ++i) {
        bool isVisible = (i < grade);
        setSequenceId(mResult.mpObjRootGradeIcon[i], 0xf4259u, true);
        cGUIUtility::setVisible(mResult.mpObjRootGradeIcon[i], isVisible);
    }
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

void uGUICraft::setupExamSub(u32 pawn_id, bool isCleared) {
    setInstanceVisible(mExam.mpInstNull, true);
    setInstanceVisible(mPoint.mpInstNull, false);
    setInstanceVisible(mPawnList.mpInstNull, false);
    
    const u32 rank_limit = sCraftManager::getInstance()->getPawnRankLimit(pawn_id);
    rCraftCapPass* pCapRes = sCraftManager::getInstance()->getCraftCapRes();
    cCraftRecipe* pRecipe = sCraftManager::getInstance()->getCraftRecipe(sCraftManager::RECIPE_TYPE_CREATE);
    rCraftRecipe::cCraftRecipe* pRecipeData = nullptr;
    cCraftCapPassData* pCapData = nullptr;
    if (isCleared) {
        pRecipeData = pRecipe->getCapRecipeFromCapLv(pCapRes, rank_limit);
        pCapData = sCraftManager::getInstance()->getCraftCapDataFromCapLv(pCapRes, rank_limit);
    } else {
        pRecipeData = pRecipe->getCapRecipeFromLimit(pCapRes, rank_limit);
        pCapData = sCraftManager::getInstance()->getCraftCapDataFromStartLv(pCapRes, rank_limit);
    }
    
    if (pRecipeData && pCapData) {
        setObjectMessage(mExam.mpObjMsgName, sCraftManager::getInstance()->getPawnName(pawn_id), 0, false);
    
        const u32 class_no = sCraftManager::getInstance()->getCapPassNum(pCapData->mLvCap, pCapRes);
        setObjectMessage(mExam.mpObjMsgRecipeTitle, getMsg(157), 0, false);
    
        rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(pRecipeData->getItemId());
        if (pParam) {
            setObjectMessage(mExam.mpObjMsgRecipeName, pParam->getItemName(), 0, false);
            mExam.mIcon.setIconFromParam(pParam);
        }
    
        setObjectMessage(mExam.mpObjMsgResultTitle, getMsg(158), 0, false);
    
        setMsgAnalyzerWork(0, pCapData->mStartLv);
        const u16 cap_level = pCapData->mLvCap < sGame::getInstance()->mLimitCraftLevel
            ? pCapData->mLvCap
            : sGame::getInstance()->mLimitCraftLevel;
        setMsgAnalyzerWork(1, cap_level);
        mTempStr.format("%s%s", getMsg(180), getMsg(182));
        setObjectMessage(mExam.mpObjMsgResult00, mTempStr.ptr(), 0, false);
    
        setObjectMessage(mExam.mpObjMsgResult01, "", 0, false);
        if (class_no != 0) {
            const u32 assist_num_prev = sCraftManager::getInstance()->getSupportNumFromPassNum(class_no - 1);
            const u32 assist_num_next = sCraftManager::getInstance()->getSupportNumFromPassNum(class_no);
            if (assist_num_next > assist_num_prev) {
                setMsgAnalyzerWork(0, assist_num_prev);
                setMsgAnalyzerWork(1, assist_num_next);
                mTempStr.format("%s%s", getMsg(181), getMsg(182));
                setObjectMessage(mExam.mpObjMsgResult01, mTempStr.ptr(), 0, false);
            }
        }
    }
    
    mIsEndAnim = false;
}

void uGUICraft::clearProgressDetail() {
    setObjectMessage(mTotal.mpObjMsgTitle, "", 0, false);
    setObjectMessage(mTotal.mpObjMsgAnalyzeResult, "", 0, false);
    for (u32 i = 0; i < 4; i++) {
        stPawnIcon& icon = mTotal.mPawnIcon[i];
        cGUIUtility::setVisible(icon.mpInstAnim, false);
        setObjectMessage(icon.mpObjMsgNo, "", 0, false);
    }
    for (u32 i = 0; i < 5; i++) {
        stSkillParam& param = mTotal.mParam[i];
        setObjectMessage(param.mpObjMsg, "", 0, false);
        setObjectMessage(param.mpObjMsgEffect, "", 0, false);
        for (u32 j = 0; j < 4; j++) {
            setObjectMessage(param.mpObjMsgVal[j], "", 0, false);
        }
    }
    setObjectMessage(mTotal.mpObjMsgAnalyzeResult, "", 0, false);
    for (u32 i = 0; i < 3; i++) {
        setObjectMessage(mTotal.mpObjMsgLegendSkill[i], "", 0, false);
    }
    cGUIUtility::setVisible(mTotal.mpInstAnimLoading, false);
    setInstanceVisible(mTotal.mOrder.mpInstAnimAddItemIcon, false);
    cGUIUtility::setVisible(mTotal.mOrder.mpObjRootProgress, false);
    mTotal.mOrder.mMainIcon.setVisible(false);
    setObjectMessage(mTotal.mOrder.mpObjMsgMainItem, "", 0, false);
    mTotal.mOrder.mAddIcon.setVisible(false);
    setObjectMessage(mTotal.mOrder.mpObjMsgAddItem, "", 0, false);
    setObjectMessage(mTotal.mOrder.mpObjMsgMember, "", 0, false);
    setObjectMessage(mTotal.mOrder.mpObjMsgSub00, "", 0, false);
    setObjectMessage(mTotal.mOrder.mpObjMsgSub01, "", 0, false);
    setObjectMessage(mTotal.mOrder.mpObjMsgSub02, "", 0, false);
    mTotal.mCharge.deleteData();
    mTotal.mCharge.setVisible(false);
    setupItemDetail(false, false, nullptr, nullptr);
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

__attribute__((weak)) void uGUICraft::setupOrderCommon() {
    DDON_STUB("uGUICraft::setupOrderCommon")
    /* stub */
}

void uGUICraft::setEnableOrder(bool isEnable) {
    uGUIBase::cReferenceUIButton& button = mOrder.mButton[0];
    if (mRecipeType == 0) {
        if (mpCraftDetail != nullptr) {
            if (!mpCraftDetail->isEnoughGold() || !mpCraftDetail->mIsEnoughMaterial) {
                isEnable = false;
            }
        }
        if (!mOrder.mIsEnoughCraftCount) {
            isEnable = false;
        }
    }
    if (button.isEnable() != isEnable) {
        button.setEnable(isEnable);
        button.setFocus(button.isFocus());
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

const MtDTI& uGUICraft::getDTI() const {
    return uGUICraft::DTI;
}

s32 uGUICraft::getSMenuCursorY() {
    return getListPos();
}

const MtDTI& uGUICraft::cCreateRecipeSort::getDTI() const {
    return uGUICraft::cCreateRecipeSort::DTI;
}

const MtDTI& uGUICraft::cListItem::getDTI() const {
    return uGUICraft::cListItem::DTI;
}

const MtDTI& uGUICraft::cAddListItem::getDTI() const {
    return uGUICraft::cAddListItem::DTI;
}

uGUICraft::stMakeItem::stMakeItem() : mpObjMsgNotice(nullptr), mpObjPolyMaskCenter(nullptr) {
}

uGUICraft::stOrder::stOrder() : mpInstAnimColor00(nullptr), mpInstAnimColor01(nullptr), mpInstAnimLine(nullptr), mpObjMsgTitle(nullptr), mpObjMsgTitleSub(nullptr), mpObjMsgHeader00(nullptr), mpObjMsgHeader01(nullptr), mpObjMsgHeader02(nullptr), mpObjMsgPt(nullptr), mpObjMsgPtVal(nullptr), mpObjTexGauge(nullptr), mpObjTexGaugeUp(nullptr), mpObjTexColor00(nullptr), mpObjTexColor01(nullptr), mListNum(0u), mCreateNumIndex(0u), mAnalyzeIndex(0u), mButtonIndex(0u), mSelect(0u), mDecideMenuNo(0u), mSelectSlotNo(-1), mIsAnalyzed(false), mIsEnoughCraftCount(false) {
    for (u32 i = 0; i < 4; i++) {
        mpInstAnimGradeIcon[i] = nullptr;
    }
    for (u32 i = 0; i < 9; i++) {
        mListIndex[i] = 6u;
    }
}

const MtDTI& uGUICraft::cAddListInfo::getDTI() const {
    return uGUICraft::cAddListInfo::DTI;
}

const MtDTI& uGUICraft::cListInfo::getDTI() const {
    return uGUICraft::cListInfo::DTI;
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

