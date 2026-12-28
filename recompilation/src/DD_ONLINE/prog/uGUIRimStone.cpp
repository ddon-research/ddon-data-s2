// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIRimStone.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cCharacterData.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIPageList.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cMenuSupport.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern const MtColor elf_DefaultPawnNameColors_25b46c8[2] __asm__("_ZL21DefaultPawnNameColors") __attribute__((visibility("hidden")));

static const u32 STR_TAB_name_ids[4] = {
    17,
    18,
    19,
    35,
};

static const MtColor DefaultPawnNameColors[2] = {
    MtColor(0xffc8aa8c),
    MtColor(0xff9682c8),
};

MtObject* uGUIRimStone::MyDTI::newInstance() const {
    return new (16u) uGUIRimStone;
}

MtObject* uGUIRimStone::cGUIPageListCommon::MyDTI::newInstance() const {
    return nullptr;
}

MtObject* uGUIRimStone::cGUIPageListSearchCategory::MyDTI::newInstance() const {
    return new (16u) uGUIRimStone::cGUIPageListSearchCategory;
}

MtObject* uGUIRimStone::cGUIPageListSearchPawn::MyDTI::newInstance() const {
    return new (16u) uGUIRimStone::cGUIPageListSearchPawn;
}

MtObject* uGUIRimStone::cGUIPageListMainPawn::MyDTI::newInstance() const {
    return new (16u) uGUIRimStone::cGUIPageListMainPawn;
}

MtObject* uGUIRimStone::cGUIPageListSupportPawn::MyDTI::newInstance() const {
    return new (16u) uGUIRimStone::cGUIPageListSupportPawn;
}

MtObject* uGUIRimStone::cGUIPageListLostPawn::MyDTI::newInstance() const {
    return new (16u) uGUIRimStone::cGUIPageListLostPawn;
}

void uGUIRimStone::RequestSearchResultSe(uGUIBase* base) {
    if (base == nullptr) {
        return;
    }
    uGUIRimStone* const rim_stone = static_cast<uGUIRimStone*>(base);
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(rim_stone->mpSeRes, 2u);
}

uGUIRimStone::uGUIRimStone() : uGUIBase(1u, false) {
    mpGUIRes = nullptr;
    mpSeRes = nullptr;
    mMode = MODE_INVALID;
    memset(&mData, 0, sizeof(mData));
    mTabNum = 4;
    for (int i = 0; i < 2; i++) {
        mPawnNameColors[i] = ::elf_DefaultPawnNameColors_25b46c8[i];
    }
    mIsSetup = false;
    for (u32 i = 0; i < RS_BIT_MAX; i++) {
        memset(&mTblGuide[i], 0, sizeof(mTblGuide[i]));
    }
    orBaseF(BASEF_AAM | BASEF_WINDOW | BASEF_USE_MENU_CMN);
    setEndType(ENDTYPE_KILL);
    setBasePointerPriority(9u, 1u);
    setArcTag(rArchiveListArray::convTagId("uGUIRimStone"), 0u, false);
}

uGUIRimStone::~uGUIRimStone() {
    for (u32 i = 0; i < mDummyPawnList.size(); i++) {
        if (mDummyPawnList.mpArray[static_cast<s32>(i)] != nullptr) {
            delete mDummyPawnList.mpArray[static_cast<s32>(i)];
            mDummyPawnList.mpArray[static_cast<s32>(i)] = nullptr;
        }
    }
    mDummyPawnList.clear(true);
    if (mpSeRes != nullptr) {
        mpSeRes->release();
        mpSeRes = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
}

bool uGUIRimStone::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_RIMSTONE_GUI"), 129u, 1435226503l))) != nullptr) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_RIM_STONE_GMD", 0u)) {
                if ((mpSeRes == nullptr) && ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_RIM_SRQR"), 129u, 0l))) == nullptr)) {
                    return false;
                }
                return true;
            }
        }
    } else {
        if (loadGMDarc(getArcTag(0u), "RES_ID_RIM_STONE_GMD", 0u)) {
            if ((mpSeRes == nullptr) && ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_RIM_SRQR"), 129u, 0l))) == nullptr)) {
                return false;
            }
            return true;
        }
    }
    return false;
}

void uGUIRimStone::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11), true);
    setPlay(true);
    setFlowAndInit(14, false);
    if (!sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_PAWN_REVIVE_BY_RIM)) {
        mTabNum--;
    }
    getCastInstance(mData.mpINST_Null_all, 3);
    getCastInstance(mData.mpINST_Null_tab, 14);
    getCastInstance(mData.mpINST_Null_pawn, 248);
    getCastInstance(mData.mpINST_Null_listmove, 98);
    getCastInstance(mData.mpINST_msg_btn00, 261);
    getCastInstance(mData.mpINST_msg_lv, 262);
    getCastInstance(mData.mpINST_msg_numpager, 289);
    getCastInstance(mData.mpINST_window01, 4);
    getCastInstance(mData.mpINST_msg_title, 10);
    getCastInstance(mData.mpINST_msg_select, 29);
    getCastInstance(mData.mpINST_msg_list00, 31);
    getCastInstance(mData.mpINST_mask, 32);
    getCastInstance(mData.mpINST_Null_list00, 33);
    getCastInstance(mData.mpINST_fix_job, 35);
    getCastInstance(mData.mpINST_msg_num, 54);
    getCastInstance(mData.mpINST_close_btn, 97);
    getCastInstance(mData.mpINST_msg_tab, 124);
    getCastInstance(mData.mpINST_msg_ranklist, 252);
    getCastInstance(mData.mpINST_ctgry_base, 253);
    getCastInstance(mData.mpINST_cursor00, 254);
    getCastInstance(mData.mpINST_window_frame, 278);
    getCastInstance(mData.mpINST_fix_craftlv, 280);
    getCastInstance(mData.mpINST_msg_notice, 297);
    cGUIUtility::setVisible(mData.mpINST_msg_notice, false);
    getCastInstance(mData.mpINST_msg_count, 298);
    getCastInstance(mData.mpINST_cursor01s[0], 255);
    for (s32 tab_id = 1; tab_id < mTabNum; tab_id++) {
        getCastDupliInstance(mData.mpINST_cursor01s[tab_id], mData.mpINST_cursor01s[0]);
    }
    setObjectMessageFromId(10, 7, getGMDMsg(0, 0), 0, false);
    setObjectMessageFromId(10, 8, getGMDMsg(1, 0), 0, false);
    setObjectMessageFromId(29, 4, getGMDMsg(2, 0), 0, false);
    setObjectMessageFromId(29, 20, getGMDMsg(3, 0), 0, false);
    setObjectMessageFromId(29, 23, getGMDMsg(4, 0), 0, false);
    setObjectMessageFromId(29, 26, getGMDMsg(5, 0), 0, false);
    setObjectMessageFromId(29, 35, getGMDMsg(26, 0), 0, false);
    setObjectMessageFromId(29, 37, getGMDMsg(28, 0), 0, false);
    setObjectMessageFromId(252, 52, getGMDMsg(7, 0), 0, false);
    setObjectMessageFromId(252, 57, getGMDMsg(14, 0), 0, false);
    setObjectMessageFromId(252, 58, getGMDMsg(15, 0), 0, false);
    mData.mpOBJ_window_center_center = static_cast<cGUIObjTexture*>(getObjectFromId(mData.mpINST_window01, 11));
    mData.mpOBJ_msg_select_m_section04 = static_cast<cGUIObjMessage*>(getObjectFromId(mData.mpINST_msg_select, 32));
    mData.mpOBJ_msg_select_m_section06 = static_cast<cGUIObjMessage*>(getObjectFromId(mData.mpINST_msg_select, 36));
    mData.mpOBJ_msg_num_m_num = static_cast<cGUIObjMessage*>(getObjectFromId(mData.mpINST_msg_num, 2));
    mData.mpOBJ_msg_lv_m_lv = static_cast<cGUIObjMessage*>(getObjectFromId(mData.mpINST_msg_lv, 2));
    mData.mpOBJ_msg_count_m_num = static_cast<cGUIObjMessage*>(getObjectFromId(mData.mpINST_msg_count, 2));
    mData.mpOBJ_msg_count_m_sort = static_cast<cGUIObjMessage*>(getObjectFromId(mData.mpINST_msg_count, 3));
    mData.mpOBJ_msg_info_m_info = static_cast<cGUIObjMessage*>(getObjectFromId(296, 2));
    struct CategoryObjectParam {
        u32 mObjId;
        u32 mObjMouseOverId;
        u32 mMsgId;
    };
    static const CategoryObjectParam category_object_params[6] = {
        { 56, 14, 8 },
        { 39, 76, 9 },
        { 40, 77, 10 },
        { 41, 78, 11 },
        { 42, 79, 12 },
        { 43, 80, 13 },
    };
    for (u32 i = 0; i < 6; i++) {
        const CategoryObjectParam& category_object_param = category_object_params[i];
        getCastObjectMessage(mData.mpOBJ_msg_fix_ranklist_m_f_pawns[i], 252, category_object_param.mObjId, getGMDMsg(category_object_param.mMsgId, 0));
        mData.mpOBJ_msg_fix_ranklist_mouseovers[i] = static_cast<cGUIObjPolygon*>(getObjectFromId(252, category_object_param.mObjMouseOverId));
    }
    f32 tab_width = 1.0f;
    if (mData.mpOBJ_window_center_center != nullptr) {
        tab_width = mTab.getConvertWindowCenterX(mData.mpOBJ_window_center_center->getSize().x);
    }
    mTab.setup(this, mData.mpINST_msg_tab, mTabNum, tab_width, uGUIBase::cReferenceUITab::ALIGN_CENTER);
    for (s32 i = 0; i < mTabNum; i++) {
        mTab.setTabMessage(i, getGMDMsg(STR_TAB_name_ids[i], 0));
    }
    mButtonSearchConfig.setup(this, mData.mpINST_msg_btn00, getGMDMsg(16, 0), -1.0f);
    mNumPager.setup(this, mData.mpINST_msg_numpager, 0, 1, 0);
    mNumPager.addMouseWheelTouchListInstAnimation(32);
    mCloseButton.setup(this, getInstance(97, false), static_cast<uGUIBase::cReferenceUICloseBtn::CloseFunc>(&uGUIRimStone::evCtrlCancel));
    mButtonGuide.setup(this, getInstance(295, false), 0.0f);
    mButtonGuide.setVisible(false);
    const uGUIBase::cReferenceUIBtnGuide::stGuideBtnData tblRSGuide[1] = {
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_DECIDE),
    };
    for (u32 i = 0; i < 1; i++) {
        mTblGuide[i].copy(tblRSGuide[i]);
    }
    mButtonGuide.setGuideTable(mTblGuide);
    mButtonGuide.setDispBit(1);
    const f32 cursor_category_w = getVariableInitParamS32FromId(10);
    const f32 cursor_category_h = getVariableInitParamS32FromId(9);
    const MtFloat2 cursor_category_size(cursor_category_w, cursor_category_h);
    mCursorCategory.setup(this, mData.mpINST_cursor00, cursor_category_size, 0.0f);
    mCursorCategory.setVisible(false);
    const f32 list_line_spacing = getVariableInitParamS32FromId(3);
    {
        const f32 cursor_search_w = getVariableInitParamS32FromId(7);
        const f32 cursor_search_h = getVariableInitParamS32FromId(8);
        const MtFloat2 cursor_search_size(cursor_search_w, cursor_search_h);
        uGUIBase::cReferenceUIVlCursor& cursor = mCursorPawnLists[0];
        cursor.setup(this, mData.mpINST_cursor01s[0], cursor_search_size, list_line_spacing);
        cursor.setVisible(false);
    }
    const f32 cursor_other_w = getVariableInitParamS32FromId(5);
    const f32 cursor_other_h = getVariableInitParamS32FromId(6);
    const MtFloat2 cursor_other_size(cursor_other_w, cursor_other_h);
    for (s32 tab_id = 1; tab_id < mTabNum; tab_id++) {
        uGUIBase::cReferenceUIVlCursor& cursor = mCursorPawnLists[tab_id];
        cGUIUtility::setExecuteTree(mData.mpINST_cursor01s[tab_id], true);
        cursor.setup(this, mData.mpINST_cursor01s[tab_id], cursor_other_size, list_line_spacing);
        cursor.setVisible(false);
    }
    for (u32 i = 0; i < 10; i++) {
        uGUIRimStone::DispPawn& disp_pawn = mDispPawns[i];
        cGUIInstNull* pINST_Null_list00 = mData.mpINST_Null_list00;
        disp_pawn.setup(i, this, pINST_Null_list00, pINST_Null_list00 != nullptr ? ManageDuplicateAuto(pINST_Null_list00) : nullptr);
        disp_pawn.mInst.setRefPositionY(list_line_spacing * i);
        disp_pawn.mInst.setVisible(false);
    }
    cGUIUtility::setVisible(mData.mpINST_Null_list00, false);
    setupControls();
    cGUIUtility::setVisible(mData.mpINST_Null_all, false);
    mIsSetup = true;
    if (!sMenu::getInstance()->mPawnManager.isMove()) {
        setNextFunc(&uGUIRimStone::updateInit);
    }
}

u32 uGUIRimStone::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

__attribute__((weak)) void uGUIRimStone::DispPawn::setup(s32 index, uGUIRimStone* guiRimStone, cGUIInstNull* pINST_Null, cGUIInstance* pINST_duplicated) {
    DDON_STUB("uGUIRimStone::DispPawn::setup")
    /* stub */
}

void uGUIRimStone::setupControls() {
    mControlMgr.setup(this);
    mControlMgr.addControl(cGUIControlMgr::KIND_TAB, CONTROL_TAB, CONTROL_CATEGORY_TAB, mTabNum, 0);
    mControlMgr.setEvent(CONTROL_TAB, &uGUIRimStone::evCtrlTabMove, nGUIExt::TRG_LB, nullptr);
    mControlMgr.setEvent(CONTROL_TAB, &uGUIRimStone::evCtrlTabMove, nGUIExt::TRG_RB, nullptr);
    mControlMgr.setEvent(CONTROL_TAB, &uGUIRimStone::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
    mControlMgr.setEvent(CONTROL_TAB, &uGUIRimStone::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
    mControlMgr.setEvent(CONTROL_TAB, &uGUIRimStone::evCtrlTabMove, nGUIExt::MOUSE_LCLICK, 4u);
    const s32 tab_id = sMenu::getInstance()->getMenuPawnManager()->getMenuCursor(0);
    mControlMgr.setCurrentPos(CONTROL_TAB, tab_id);
    cControl* const control_tab = mControlMgr.getControl(CONTROL_TAB);
    if (control_tab != nullptr) {
        mTab.setupMouseTouchList(control_tab, -1);
    }
    
    mPageListSearchCategory.setup(this, &mControlMgr, &mCursorCategory, nullptr);
    mPageListSearchCategory.setupControlList(CONTROL_SELECT_CATEGORY, CONTROL_CATEGORY_SELECT_CATEGORY, CATEGORY_NUM);
    mPageListSearchCategory.setFlag(cGUIPageList::FLAG_SMENU, true);
    mPageListSearchCategory.updateMouseTouchList();
    
    uGUIBase::cReferenceUIVlCursor& search_pawn_cursor = mCursorPawnLists[TAB_SEARCH];
    mPageListSearchPawn.setup(this, &mControlMgr, &search_pawn_cursor, &mNumPager);
    mPageListSearchPawn.setupControlList(CONTROL_SEARCH_PAWN_LIST, CONTROL_CATEGORY_SEARCH, CONTROL_SEARCH_PAWN, 0, 2, 1);
    mPageListSearchPawn.setupControlPage(CONTROL_SEARCH_PAWN_PAGE, CONTROL_CATEGORY_SEARCH, 1);
    mPageListSearchPawn.setFlag(cGUIPageList::FLAG_SMENU, true);
    cControl* const control_search_pawn = mControlMgr.getControl(CONTROL_SEARCH_PAWN);
    if (control_search_pawn != nullptr) {
        control_search_pawn->setMessageEvent(&uGUIRimStone::evCtrlDecide, nGUIExt::MOUSE_LCLICK, nullptr);
    }
    
    uGUIBase::cReferenceUIVlCursor& main_pawn_cursor = mCursorPawnLists[TAB_MAIN];
    mPageListMainPawn.setup(this, &mControlMgr, &main_pawn_cursor, nullptr);
    mPageListMainPawn.setupControlList(CONTROL_MAIN_PAWN_LIST, CONTROL_CATEGORY_MAIN, 1);
    mPageListMainPawn.setFlag(cGUIPageList::FLAG_SMENU, true);
    
    uGUIBase::cReferenceUIVlCursor& support_pawn_cursor = mCursorPawnLists[TAB_SUPPORT];
    mPageListSupportPawn.setup(this, &mControlMgr, &support_pawn_cursor, nullptr);
    mPageListSupportPawn.setupControlList(CONTROL_SUPPORT_PAWN_LIST, CONTROL_CATEGORY_SUPPORT, 1);
    mPageListSupportPawn.setFlag(cGUIPageList::FLAG_SMENU, true);
    
    uGUIBase::cReferenceUIVlCursor& lost_pawn_cursor = mCursorPawnLists[TAB_LOST];
    mPageListLostPawn.setup(this, &mControlMgr, &lost_pawn_cursor, nullptr);
    mPageListLostPawn.setupControlList(CONTROL_LOST_PAWN_LIST, CONTROL_CATEGORY_LOST, 1);
    mPageListLostPawn.setFlag(cGUIPageList::FLAG_SMENU, true);
}

void uGUIRimStone::updateInit() {
    if (sMenu::getInstance()->mPawnManager.isMove()) {
        mControlMgr.setCurrentPos(0u, sMenu::getInstance()->mPawnManager.mMenuCursor[0]);
    }
    mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mControlMgr.getCurrentPos(0u)), true, true);
    updateMode();
    updateControls();
    updateWait();
    if (mData.mpINST_Null_all != nullptr) {
        mData.mpINST_Null_all->setVisible(true);
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(mpSeRes, 1u);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIRimStone::updateWait);
}

void uGUIRimStone::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpSeRes == nullptr) {
        return;
    }
    mpSeRes->release();
    mpSeRes = nullptr;
}

void uGUIRimStone::move() {
    this->uGUIBase::move();
}

bool uGUIRimStone::show() {
    if (mIsSetup) {
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIRimStone::updateInit);
        return true;
    } else {
        return false;
    }
}

s32 uGUIRimStone::getSMenuCursorX() {
    if (mControlMgr.getCurrentPos(0u) != 0) {
        return 0;
    } else {
        return mControlMgr.getCurrentPos(4u);
    }
}

s32 uGUIRimStone::getSMenuCursorY() {
    return getSMenuCursorYOrder(static_cast<s32>(mMode));
}

s32 uGUIRimStone::getSMenuCursorYOrder(s32 orderId) {
    static const s32 search_categorys[6] = {
        0,
        3,
        4,
        5,
        6,
        7,
    };
    switch (static_cast<unsigned int>(orderId - 1)) {
        case 0:
        {
            const s32 category = mControlMgr.getCurrentPos(1u);
            if (category > -1) {
                if (static_cast<unsigned int>(category) <= 5) {
                    return search_categorys[category];
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
            break;
        }
        case 2:
        {
            const s32 search_pawn_pos = mControlMgr.getCurrentPos(2u);
            if (search_pawn_pos == 1) {
                return static_cast<s32>(mControlMgr.mControl[3].mItemNum);
            } else {
                if (search_pawn_pos == 0) {
                    return mControlMgr.getCurrentPos(3u);
                } else {
                    return 0;
                }
            }
            break;
        }
        case 4:
        {
            return mControlMgr.getCurrentPos(3u);
        }
        case 7:
        {
            return mControlMgr.getCurrentPos(5u);
        }
        case 10:
        {
            return mControlMgr.getCurrentPos(6u);
        }
        case 13:
        {
            return mControlMgr.getCurrentPos(7u);
        }
        default:
        {
            return 0;
        }
    }
}

s32 uGUIRimStone::getSMenuTab() {
    return static_cast<const cGUIControlMgr&>(mControlMgr).getCurrentPos(0u);
}

void uGUIRimStone::updateMode() {
    const MODE mode_old = mMode;
    const MODE mode_new = checkMode();
    if (mode_new != mode_old) {
        setFlow(mode_new);
        const s32 tab_id = getTabId();
        switch (tab_id) {
            case TAB_SEARCH:
                setObjectMessage(mData.mpOBJ_msg_select_m_section06, getGMDMsg(27, 0), 0, false);
                break;
            case TAB_LOST:
                setObjectMessage(mData.mpOBJ_msg_select_m_section06, getGMDMsg(37, 0), 0, false);
                break;
        }
        switch (mode_new) {
            case MODE_SELECT_CATEGORY:
                mControlMgr.setCurrentPos(CONTROL_SEARCH_PAWN, 0);
                mControlMgr.setCurrentPos(CONTROL_SEARCH_PAWN_LIST, 0);
                mControlMgr.setCurrentPos(CONTROL_SEARCH_PAWN_PAGE, 0);
                mCursorPawnLists[TAB_SEARCH].setPosTargetY(mPageListSearchPawn.getCursorPosY(0), true);
                mPageListSearchPawn.setItemIndex(0);
                break;
            case MODE_MAIN_DISP_LIST:
                setObjectMessage(mData.mpOBJ_msg_count_m_sort, getGMDMsg(30, 0), 0, false);
                break;
            case MODE_SUPPORT_DISP_LIST:
                setObjectMessage(mData.mpOBJ_msg_count_m_sort, getGMDMsg(31, 0), 0, false);
                break;
            default:
                break;
        }
        mMode = mode_new;
    }
}

void uGUIRimStone::updateControls() {
    const u32 search_control_ids[] = {CONTROL_SEARCH_PAWN, CONTROL_SEARCH_PAWN_LIST, CONTROL_SEARCH_PAWN_PAGE};
    mControlMgr.offAllFocus();
    mControlMgr.setCategoryFocus(CONTROL_CATEGORY_TAB, true);
    switch (mMode) {
    case MODE_SELECT_CATEGORY:
        mControlMgr.setCategoryFocus(CONTROL_CATEGORY_SELECT_CATEGORY, true);
        if (mControlMgr.getControl(CONTROL_SELECT_CATEGORY) != nullptr) {
            mControlMgr.getControl(CONTROL_SELECT_CATEGORY)->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
    case MODE_SEARCH_WAIT_LIST:
        mPageListSearchPawn.clearMouseTouchList();
        break;
    case MODE_SEARCH_DISP_LIST_WITH_CONFIG:
    case MODE_SEARCH_DISP_LIST_NO_CONFIG: {
        const s32 new_layout_num = mMode == MODE_SEARCH_DISP_LIST_WITH_CONFIG ? CONTROL_LAYOUT_NUM : CONTROL_LAYOUT_BUTTON;
        const s32 current_layout_num = mControlMgr.getItemNum(CONTROL_SEARCH_PAWN);
        if (current_layout_num != new_layout_num) {
            const s32 layout_pos = mControlMgr.getCurrentPos(CONTROL_SEARCH_PAWN);
            mControlMgr.resetItemNum(CONTROL_SEARCH_PAWN, new_layout_num, 0);
            const s32 clamp_layout_pos = nDDOMath::clampValue(layout_pos, 0, new_layout_num - 1);
            mControlMgr.setCurrentPos(CONTROL_SEARCH_PAWN, clamp_layout_pos);
            if (layout_pos != mControlMgr.getCurrentPos(CONTROL_SEARCH_PAWN)) {
                mPageListSearchPawn.evMoveParent(INPUTEVENT_PAGELIST_MOVE_PARENT_UP);
            }
        }
        const s32 new_page_num = mPageListSearchPawn.getPageNum();
        const s32 current_page_num = mControlMgr.getItemNum(CONTROL_SEARCH_PAWN_PAGE);
        if (current_page_num != new_page_num) {
            const s32 page_pos = mControlMgr.getCurrentPos(CONTROL_SEARCH_PAWN_PAGE);
            mControlMgr.resetItemNum(CONTROL_SEARCH_PAWN_PAGE, new_page_num, 0);
            if (new_page_num > 0) {
                const s32 clamp_page_pos = nDDOMath::clampValue(page_pos, 0, new_page_num - 1);
                mControlMgr.setCurrentPos(CONTROL_SEARCH_PAWN_PAGE, clamp_page_pos);
            }
            if (page_pos != mControlMgr.getCurrentPos(CONTROL_SEARCH_PAWN_PAGE)) {
                mPageListSearchPawn.evMovePage();
            }
        }
        updateListControl(mPageListSearchPawn, CONTROL_SEARCH_PAWN_LIST, CONTROL_SEARCH_PAWN);
        mControlMgr.setCategoryFocus(CONTROL_CATEGORY_SELECT_CATEGORY, true);
        mControlMgr.setCategoryFocus(CONTROL_CATEGORY_SEARCH, true);
        if (mControlMgr.getControl(CONTROL_SELECT_CATEGORY) != nullptr) {
            mControlMgr.getControl(CONTROL_SELECT_CATEGORY)->orCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        for (u32 i = 0; i < 3; i++) {
            const u32 search_control_id = search_control_ids[i];
            if (mControlMgr.getControl(search_control_id) != nullptr) {
                mControlMgr.getControl(search_control_id)->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
        }
        break;
    }
    case MODE_SEARCH_NO_LIST_WITH_CONFIG: {
        mControlMgr.setCategoryFocus(CONTROL_CATEGORY_SELECT_CATEGORY, true);
        mControlMgr.setCategoryFocus(CONTROL_CATEGORY_SEARCH, true);
        if (mControlMgr.getControl(CONTROL_SELECT_CATEGORY) != nullptr) {
            mControlMgr.getControl(CONTROL_SELECT_CATEGORY)->orCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        const s32 current_layout_num = mControlMgr.getItemNum(CONTROL_SEARCH_PAWN);
        if (current_layout_num != CONTROL_LAYOUT_NUM) {
            mControlMgr.resetItemNum(CONTROL_SEARCH_PAWN, CONTROL_LAYOUT_NUM, 0);
        }
        mControlMgr.setCurrentPos(CONTROL_SEARCH_PAWN, CONTROL_LAYOUT_BUTTON);
        for (u32 i = 0; i < 3; i++) {
            const u32 search_control_id = search_control_ids[i];
            if (mControlMgr.getControl(search_control_id) != nullptr) {
                mControlMgr.getControl(search_control_id)->orCtrlF(cControl::CTRLF_DISABLEKEY);
            }
        }
        mPageListSearchPawn.clearMouseTouchList();
        break;
    }
    case MODE_SEARCH_NO_LIST_NO_CONFIG:
        mControlMgr.setCategoryFocus(CONTROL_CATEGORY_SELECT_CATEGORY, true);
        if (mControlMgr.getControl(CONTROL_SELECT_CATEGORY) != nullptr) {
            mControlMgr.getControl(CONTROL_SELECT_CATEGORY)->orCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        break;
    case MODE_MAIN_WAIT_LIST:
    case MODE_MAIN_NO_LIST:
        mPageListMainPawn.clearMouseTouchList();
        break;
    case MODE_MAIN_DISP_LIST:
        mControlMgr.setCategoryFocus(CONTROL_CATEGORY_MAIN, true);
        updateListControl(mPageListMainPawn, CONTROL_MAIN_PAWN_LIST, CONTROL_INVALID);
        break;
    case MODE_SUPPORT_WAIT_LIST:
    case MODE_SUPPORT_NO_LIST:
        mPageListSupportPawn.clearMouseTouchList();
        break;
    case MODE_SUPPORT_DISP_LIST:
        mControlMgr.setCategoryFocus(CONTROL_CATEGORY_SUPPORT, true);
        updateListControl(mPageListSupportPawn, CONTROL_SUPPORT_PAWN_LIST, CONTROL_INVALID);
        break;
    case MODE_LOST_WAIT_LIST:
    case MODE_LOST_NO_LIST:
        mPageListLostPawn.clearMouseTouchList();
        break;
    case MODE_LOST_DISP_LIST:
        mControlMgr.setCategoryFocus(CONTROL_CATEGORY_LOST, true);
        updateListControl(mPageListLostPawn, CONTROL_LOST_PAWN_LIST, CONTROL_INVALID);
        break;
    }
    cControl* const control_search_pawn = mControlMgr.getControl(CONTROL_SEARCH_PAWN);
    if (control_search_pawn != nullptr) {
        if (mMode == MODE_SEARCH_DISP_LIST_WITH_CONFIG || mMode == MODE_SEARCH_NO_LIST_WITH_CONFIG) {
            mButtonSearchConfig.addMouseTouchList(control_search_pawn, CONTROL_LAYOUT_BUTTON, -1, true);
        } else {
            control_search_pawn->clearMouseTouchList();
        }
    }
}

void uGUIRimStone::updateWait() {
    updateFocus();
    updateDisp();
    for (u32 i = 0; i < 10; i++) {
        mDispPawns[i].mInst.setVisible(false);
    }
    cGUIPageList *const page_lists[5] = {
        &mPageListSearchCategory, &mPageListSearchPawn, &mPageListMainPawn,
        &mPageListSupportPawn, &mPageListLostPawn
    };
    for (u32 i = 0; i < 5; i++) {
        cGUIPageList *const page_list = page_lists[i];
        if (page_list->isFlag(cGUIPageList::FLAG_VISIBLE)) {
            page_list->update();
        }
    }
    for (u32 i = 0; i < mRefrenceUIArray.length(); i++) {
        mRefrenceUIArray[i]->update();
    }
    mCursorCategory.update();
    for (u32 i = 0; i < 4; i++) {
        uGUIBase::cReferenceUIVlCursor& cursor = mCursorPawnLists[i];
        cursor.setPointerPosOfs(MtVector2(0.0f, 10.0f));
        cursor.update();
    }
}

void uGUIRimStone::updateFocus() {
    if (mRefrenceUIArray.mLength != 0) {
        for (unsigned int i0_3 = 0;;) {
            static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i0_3)])->setFocus(false);
            if ((i0_3 + 1u) < mRefrenceUIArray.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mCursorCategory.mpInstance != nullptr) {
        mCursorCategory.mpInstance->setVisible(false);
    }
    if (mCursorPawnLists.elems[0].mpInstance != nullptr) {
        mCursorPawnLists.elems[0].mpInstance->setVisible(false);
    }
    if (mCursorPawnLists.elems[1].mpInstance != nullptr) {
        mCursorPawnLists.elems[1].mpInstance->setVisible(false);
    }
    if (mCursorPawnLists.elems[2].mpInstance != nullptr) {
        mCursorPawnLists.elems[2].mpInstance->setVisible(false);
    }
    if (mCursorPawnLists.elems[3].mpInstance != nullptr) {
        mCursorPawnLists.elems[3].mpInstance->setVisible(false);
    }
    const s32 tab_id = mControlMgr.getCurrentPos(0u);
    if (tab_id == 0) {
        MODE t0 = mMode;
        setCategoryFocus(mControlMgr.getCurrentPos(1u), static_cast<CATEGORY_FOCUS_TYPE>(t0 != MODE_SELECT_CATEGORY));
    }
    cGUIInstAnimation* v11_5;
    if (static_cast<unsigned int>(mMode) <= 14) {
        if (((18720u >> (mMode & 31)) & 1u) == 0) {
            if (((24u >> (mMode & 31)) & 1u) != 0) {
                s32 v8_0 = mControlMgr.getCurrentPos(2u);
                if (v8_0 == 1) {
                    mButtonSearchConfig.uGUIBase::cReferenceUIButton::setFocus(true);
                    return;
                } else {
                    if (v8_0 != 0) {
                        return;
                    }
                    v11_5 = mCursorPawnLists.elems[0].mpInstance;
                }
            } else {
                if (mMode != MODE_SELECT_CATEGORY) {
                    return;
                } else {
                    v11_5 = mCursorCategory.mpInstance;
                }
            }
        } else {
            v11_5 = mCursorPawnLists.elems[(static_cast<unsigned int>(tab_id) <= 3) ? static_cast<unsigned int>(tab_id) : 0u].mpInstance;
        }
    } else {
        return;
    }
    if (v11_5 != nullptr) {
        v11_5->setVisible(true);
    }
    return;
}

void uGUIRimStone::updateDisp() {
    bool is_visible_list_search = false;
    bool is_visible_list_main = false;
    bool is_visible_list_support = false;
    bool is_visible_list_lost = false;
    bool is_visible_pawn_num = false;
    MT_CTSTR no_list_message = "";
    switch (mMode) {
    case MODE_SELECT_CATEGORY:
        no_list_message = getGMDMsg(36, 0);
        break;
    case MODE_SEARCH_DISP_LIST_WITH_CONFIG:
    case MODE_SEARCH_DISP_LIST_NO_CONFIG:
        is_visible_list_search = true;
        break;
    case MODE_SEARCH_NO_LIST_WITH_CONFIG:
    case MODE_SEARCH_NO_LIST_NO_CONFIG:
        no_list_message = getGMDMsg(32, 0);
        break;
    case MODE_MAIN_DISP_LIST: {
        const s32 pawn_num = mPageListMainPawn.getItemNum();
        MtStringEx<64> tmp;
        tmp.format("%u/%u", pawn_num, static_cast<sNetworkExt*>(sNetwork::getInstance())->getMyPawnMaxNum());
        setObjectMessage(mData.mpOBJ_msg_count_m_num, tmp, 0, false);
        is_visible_list_main = true;
        is_visible_pawn_num = true;
        break;
    }
    case MODE_MAIN_NO_LIST:
        no_list_message = getGMDMsg(33, 0);
        break;
    case MODE_SUPPORT_DISP_LIST: {
        const s32 pawn_num = mPageListSupportPawn.getItemNum();
        MtStringEx<64> tmp;
        tmp.format("%u/%u", pawn_num, static_cast<sNetworkExt*>(sNetwork::getInstance())->getRentedPawnMaxNum());
        setObjectMessage(mData.mpOBJ_msg_count_m_num, tmp, 0, false);
        is_visible_list_support = true;
        is_visible_pawn_num = true;
        break;
    }
    case MODE_SUPPORT_NO_LIST:
        no_list_message = getGMDMsg(34, 0);
        break;
    case MODE_LOST_DISP_LIST:
        is_visible_list_lost = true;
        break;
    case MODE_LOST_NO_LIST:
        no_list_message = getGMDMsg(38, 0);
        break;
    default:
        break;
    }
    const s32 tab_id = getTabId();
    mPageListSearchCategory.setFlag(cGUIPageList::FLAG_VISIBLE, tab_id == 0);
    mPageListSearchPawn.setFlag(cGUIPageList::FLAG_VISIBLE, is_visible_list_search);
    mPageListMainPawn.setFlag(cGUIPageList::FLAG_VISIBLE, is_visible_list_main);
    mPageListSupportPawn.setFlag(cGUIPageList::FLAG_VISIBLE, is_visible_list_support);
    mPageListLostPawn.setFlag(cGUIPageList::FLAG_VISIBLE, is_visible_list_lost);
    mNumPager.setVisible(is_visible_list_search || is_visible_list_lost);
    cGUIUtility::setVisible(mData.mpOBJ_msg_count_m_sort, is_visible_pawn_num);
    cGUIUtility::setVisible(mData.mpOBJ_msg_count_m_num, is_visible_pawn_num);
    setObjectMessage(mData.mpOBJ_msg_info_m_info, no_list_message, 0, false);
}

void uGUIRimStone::setCategoryFocus(s32 category, uGUIRimStone::CATEGORY_FOCUS_TYPE focusType) {
    static const f32 focus_frames[CATEGORY_FOCUS_TYPE_NUM] = {1.0f, 2.0f};
    const f32 focus_frame = static_cast<u32>(focusType) < CATEGORY_FOCUS_TYPE_NUM ? focus_frames[focusType] : 0.0f;
    for (s32 i = 0; i < CATEGORY_NUM; i++) {
        const f32 frame = i == category ? focus_frame : 0.0f;
        cGUIUtility::setCurrentFrame(mData.mpOBJ_msg_fix_ranklist_m_f_pawns[i], frame, true);
    }
}

void uGUIRimStone::moveInput() {
    if (!isWindowActive()) {
        return;
    }
    if (!(mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIRimStone::updateWait))) {
        return;
    }
    if (!sMenu::getInstance()->mPawnManager.mBusyFlag) {
        updateMode();
        updateControls();
        mControlMgr.moveInput();
        if (mMode != MODE_SEARCH_DISP_LIST_WITH_CONFIG) {
            if (mMode == MODE_SEARCH_DISP_LIST_NO_CONFIG) {
                mNumPager.execute();
            }
        } else {
            mNumPager.execute();
        }
        mCloseButton.execute();
    }
}

void uGUIRimStone::moveEvent() {
    const u32 event_id = getInputEvent();
    mPageListSearchCategory.moveEvent(event_id);
    mPageListSearchPawn.moveEvent(event_id);
    mPageListMainPawn.moveEvent(event_id);
    mPageListSupportPawn.moveEvent(event_id);
    mPageListLostPawn.moveEvent(event_id);
    switch (getInputEvent()) {
        case INPUTEVENT_TAB:
            evTabMove();
            break;
        case INPUTEVENT_NUMPAGER_CLICK_L:
        case INPUTEVENT_NUMPAGER_CLICK_R:
            mPageListSearchPawn.evMovePage();
            break;
        case INPUTEVENT_SMENU_DECIDE:
            if (mMode == MODE_SELECT_CATEGORY) {
                const s32 category = mControlMgr.getCurrentPos(CONTROL_SELECT_CATEGORY);
                mPageListSearchPawn.setCategory(category);
            }
            break;
    }
}

u32 uGUIRimStone::evCtrlTabMove(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIRimStone::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(4u);
    return 0;
}

void uGUIRimStone::updateListControl(cGUIPageList& pageList, uGUIRimStone::CONTROL_ID listControlId, uGUIRimStone::CONTROL_ID layoutControlId) {
    const s32 disp_item_num = pageList.getDispItemNum();
    if (static_cast<unsigned int>(listControlId) <= 15) {
        const s32 current_item_num = mControlMgr.mControl[listControlId].mItemNum;
        if (current_item_num != disp_item_num) {
            const s32 cursor_pos = mControlMgr.getCurrentPos(static_cast<u32>(listControlId));
            mControlMgr.resetItemNum(static_cast<u32>(listControlId), static_cast<u32>(disp_item_num), 0u);
            if (disp_item_num > 0) {
                mControlMgr.setCurrentPos(static_cast<u32>(listControlId), cursor_pos);
            }
            if (layoutControlId != CONTROL_INVALID) {
                if (mControlMgr.getCurrentPos(static_cast<u32>(layoutControlId)) == 0) {
                    if (cursor_pos != mControlMgr.getCurrentPos(static_cast<u32>(listControlId))) {
                        pageList.evMoveCursor();
                    }
                }
            } else {
                if (cursor_pos != mControlMgr.getCurrentPos(static_cast<u32>(listControlId))) {
                    pageList.evMoveCursor();
                }
            }
            pageList.updateMouseTouchList();
        } else {
            pageList.updateMouseTouchList();
        }
    } else {
        if (disp_item_num != 0) {
            const s32 cursor_pos = mControlMgr.getCurrentPos(static_cast<u32>(listControlId));
            mControlMgr.resetItemNum(static_cast<u32>(listControlId), static_cast<u32>(disp_item_num), 0u);
            if (disp_item_num > 0) {
                mControlMgr.setCurrentPos(static_cast<u32>(listControlId), cursor_pos);
            }
            if (layoutControlId != CONTROL_INVALID) {
                if (mControlMgr.getCurrentPos(static_cast<u32>(layoutControlId)) == 0) {
                    if (cursor_pos != mControlMgr.getCurrentPos(static_cast<u32>(listControlId))) {
                        pageList.evMoveCursor();
                    }
                }
            } else {
                if (cursor_pos != mControlMgr.getCurrentPos(static_cast<u32>(listControlId))) {
                    pageList.evMoveCursor();
                }
            }
            pageList.updateMouseTouchList();
        } else {
            pageList.updateMouseTouchList();
        }
    }
}

uGUIRimStone::MODE uGUIRimStone::checkMode() const {
    MODE mode = mMode;
    const s32 tab_id = getTabId();
    const s32 smenu_rno_manager = sMenu::getInstance()->mPawnManager.getMenuRno(cMenuPawnManager::PAWN_MANAGER_RNO_BASE);
    if (smenu_rno_manager == cMenuPawnManager::RNO_TAB_SELECT) {
        switch (tab_id) {
        case TAB_SEARCH: {
            const s32 smenu_rno_manager_search = sMenu::getInstance()->mPawnManager.getMenuRno(cMenuPawnManager::PAWN_MANAGER_RNO_SEARCH);
            if (smenu_rno_manager_search == cMenuPawnManager::TAB_MENU_RNO_INIT) {
                mode = MODE_SELECT_CATEGORY;
            } else {
                const s32 smenu_rno_search = sMenu::getInstance()->mPawnSearch.getMenuRno(cMenuPawnSearch::PAWN_SEARCH_RNO_BASE);
                switch (smenu_rno_search) {
                case cMenuPawnSearch::RNO_INIT:
                case cMenuPawnSearch::RNO_CATEGORY_SELECT:
                    mode = MODE_SELECT_CATEGORY;
                    break;
                case cMenuPawnSearch::RNO_REQ_REG:
                case cMenuPawnSearch::RNO_WAIT_REG:
                case cMenuPawnSearch::RNO_SEARCH_FILTER:
                    mode = MODE_SEARCH_WAIT_LIST;
                    break;
                case cMenuPawnSearch::RNO_LIST_REG: {
                    const s32 category = sMenu::getInstance()->mPawnSearch.getCategoryCursor();
                    const s32 item_num = mPageListSearchPawn.cGUIPageListSearchPawn::getItemNum();
                    if (category == cMenuPawnSearch::SEARCH_CATEGORY_NORMAL) {
                        mode = item_num > 0 ? MODE_SEARCH_DISP_LIST_WITH_CONFIG : MODE_SEARCH_NO_LIST_WITH_CONFIG;
                    } else {
                        mode = item_num > 0 ? MODE_SEARCH_DISP_LIST_NO_CONFIG : MODE_SEARCH_NO_LIST_NO_CONFIG;
                    }
                    break;
                }
                default:
                    break;
                }
            }
            break;
        }
        case TAB_MAIN: {
            const s32 smenu_rno_manager_main = sMenu::getInstance()->mPawnManager.getMenuRno(cMenuPawnManager::PAWN_MANAGER_RNO_MAIN);
            if (smenu_rno_manager_main == cMenuPawnManager::TAB_MENU_RNO_INIT) {
                mode = MODE_MAIN_WAIT_LIST;
            } else {
                const s32 smenu_rno_main = sMenu::getInstance()->mMyPawnList.getMenuRno(cMenuMyPawnList::MY_PAWN_LIST_RNO_BASE);
                switch (smenu_rno_main) {
                case cMenuMyPawnList::RNO_INIT:
                case cMenuMyPawnList::RNO_REQ:
                case cMenuMyPawnList::RNO_WAIT:
                    mode = MODE_MAIN_WAIT_LIST;
                    break;
                case cMenuMyPawnList::RNO_LIST: {
                    const s32 item_num = mPageListMainPawn.cGUIPageListMainPawn::getItemNum();
                    mode = item_num > 0 ? MODE_MAIN_DISP_LIST : MODE_MAIN_NO_LIST;
                    break;
                }
                default: break;
                }
            }
            break;
        }
        case TAB_SUPPORT: {
            const s32 smenu_rno_manager_support = sMenu::getInstance()->mPawnManager.getMenuRno(cMenuPawnManager::PAWN_MANAGER_RNO_SUPPORT);
            if (smenu_rno_manager_support == cMenuPawnManager::TAB_MENU_RNO_INIT) {
                mode = MODE_SUPPORT_WAIT_LIST;
            } else {
                const s32 smenu_rno_support = sMenu::getInstance()->mRentalPawnList.getMenuRno(cMenuRentalPawnList::RENTAL_PAWN_LIST_RNO_BASE);
                switch (smenu_rno_support) {
                case cMenuRentalPawnList::RNO_INIT:
                case cMenuRentalPawnList::RNO_REQ:
                case cMenuRentalPawnList::RNO_WAIT:
                    mode = MODE_SUPPORT_WAIT_LIST;
                    break;
                case cMenuRentalPawnList::RNO_LIST: {
                    const s32 item_num = mPageListSupportPawn.cGUIPageListSupportPawn::getItemNum();
                    mode = item_num > 0 ? MODE_SUPPORT_DISP_LIST : MODE_SUPPORT_NO_LIST;
                    break;
                }
                default: break;
                }
            }
            break;
        }
        case TAB_LOST: {
            const s32 smenu_rno_manager_lost = sMenu::getInstance()->mPawnManager.getMenuRno(cMenuPawnManager::PAWN_MANAGER_RNO_LOST);
            if (smenu_rno_manager_lost == cMenuPawnManager::TAB_MENU_RNO_INIT) {
                mode = MODE_LOST_WAIT_LIST;
            } else {
                const s32 smenu_rno_lost = sMenu::getInstance()->mLostPawnList.getMenuRno(cMenuLostPawnList::LOST_PAWN_LIST_RNO_BASE);
                switch (smenu_rno_lost) {
                case cMenuLostPawnList::RNO_INIT:
                case cMenuLostPawnList::RNO_REQ:
                case cMenuLostPawnList::RNO_WAIT:
                    mode = MODE_LOST_WAIT_LIST;
                    break;
                case cMenuLostPawnList::RNO_LIST: {
                    const s32 item_num = mPageListLostPawn.cGUIPageListLostPawn::getItemNum();
                    mode = item_num > 0 ? MODE_LOST_DISP_LIST : MODE_LOST_NO_LIST;
                    break;
                }
                default: break;
                }
            }
            break;
        }
        default: break;
        }
    }
    return mode;
}

s32 uGUIRimStone::cGUIPageListSearchPawn::getItemNum() const {
    uGUIRimStone* const owner = static_cast<uGUIRimStone*>(mOwner);
    return owner != nullptr ? owner->refSearchPawnList().length() : 0;
}

s32 uGUIRimStone::cGUIPageListMainPawn::getItemNum() const {
    uGUIRimStone* const owner = static_cast<uGUIRimStone*>(mOwner);
    return owner != nullptr ? owner->refMainPawnList().length() : 0;
}

s32 uGUIRimStone::cGUIPageListSupportPawn::getItemNum() const {
    uGUIRimStone* const owner = static_cast<uGUIRimStone*>(mOwner);
    return owner != nullptr ? owner->refSupportPawnList().length() : 0;
}

s32 uGUIRimStone::cGUIPageListLostPawn::getItemNum() const {
    uGUIRimStone* const owner = static_cast<uGUIRimStone*>(mOwner);
    return owner != nullptr ? owner->refLostPawnList().length() : 0;
}

__attribute__((weak)) void uGUIRimStone::DispPawn::setParam(uGUIRimStone& guiRimStone, const cPawnListParam& pawnListParam, s32 tabId, s32 category) {
    DDON_STUB("uGUIRimStone::DispPawn::setParam")
    /* stub */
}

s32 uGUIRimStone::cGUIPageListSearchCategory::getItemNum() const {
    return 6;
}

s32 uGUIRimStone::cGUIPageListSearchCategory::getPageItemNum() const {
    return 6;
}

f32 uGUIRimStone::cGUIPageListSearchCategory::getCursorPosY(s32 dispItemIndex) const {
    uGUIRimStone* owner = static_cast<uGUIRimStone*>(mOwner);
    if (owner) {
        return cGUIUtility::getPosY(owner->mData.mpOBJ_msg_fix_ranklist_mouseovers[dispItemIndex]);
    }
    return 0.0f;
}

void uGUIRimStone::cGUIPageListSearchCategory::getMouseCollision(cGUIInstance* & instance, cGUIObject* & object, s32 dispItemIndex) const {
    uGUIRimStone* const owner = static_cast<uGUIRimStone*>(mOwner);
    if (owner == nullptr) {
        return;
    }
    instance = static_cast<cGUIInstance*>(owner->mData.mpINST_msg_ranklist);
    object = static_cast<cGUIObject*>(owner->mData.mpOBJ_msg_fix_ranklist_mouseovers.elems[(static_cast<unsigned int>(dispItemIndex) <= 5) ? static_cast<unsigned int>(dispItemIndex) : 0u]);
}

u32 uGUIRimStone::cGUIPageListSearchCategory::evCtrlMouseSelect(cControl::Message* msg) {
    if (msg != nullptr) {
        uGUIRimStone* const owner = static_cast<uGUIRimStone*>(mOwner);
        if (owner != nullptr) {
            if (mControlMgr != nullptr) {
                if (msg->reason == nGUIExt::MOUSE_MCLICK) {
                    if (mControlMgr->mControl[1].mpScrollList != nullptr) {
                        if (msg->pSender == mControlMgr->mControl[1].mpScrollList->getCtrl()) {
                            if (static_cast<unsigned int>(owner->mMode - 3) <= 3) {
                                evMoveCursorLoop();
                                return 5;
                            }
                        }
                    } else {
                        if (msg->pSender == mControlMgr->mControl[1].mpCtrl) {
                            if (static_cast<unsigned int>(owner->mMode - 3) <= 3) {
                                evMoveCursorLoop();
                                return 5;
                            }
                        }
                    }
                }
            }
        }
        return this->cGUIPageList::evCtrlMouseSelect(msg);
    } else {
        return this->cGUIPageList::evCtrlMouseSelect(msg);
    }
}

u32 uGUIRimStone::cGUIPageListSearchCategory::evCtrlMouseDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        uGUIRimStone* const owner = static_cast<uGUIRimStone*>(mOwner);
        if (owner != nullptr) {
            if (mControlMgr != nullptr) {
                if (msg->reason == nGUIExt::MOUSE_LCLICK) {
                    if (mControlMgr->mControl[1].mpScrollList != nullptr) {
                        if (msg->pSender == mControlMgr->mControl[1].mpScrollList->getCtrl()) {
                            if (static_cast<unsigned int>(owner->mMode - 3) <= 3) {
                                if (msg->pSender != nullptr) {
                                    if (msg->pSender->getCurrentPos() != msg->pSender->mOldPos) {
                                        evMoveCursorLoop();
                                        return 8;
                                    }
                                }
                                return 0;
                            }
                        }
                    } else {
                        if (msg->pSender == mControlMgr->mControl[1].mpCtrl) {
                            if (static_cast<unsigned int>(owner->mMode - 3) <= 3) {
                                if (msg->pSender != nullptr) {
                                    if (msg->pSender->getCurrentPos() != msg->pSender->mOldPos) {
                                        evMoveCursorLoop();
                                        return 8;
                                    }
                                }
                                return 0;
                            }
                        }
                    }
                }
            }
        }
        return this->cGUIPageList::evCtrlMouseDecide(msg);
    } else {
        return this->cGUIPageList::evCtrlMouseDecide(msg);
    }
}

void uGUIRimStone::cGUIPageListSearchCategory::callbackShowItem(s32 dispItemIndex, s32 itemIndex) {
}

void uGUIRimStone::cGUIPageListSearchCategory::callbackHideItem(s32 dispItemIndex) {
}

s32 uGUIRimStone::cGUIPageListCommon::getPageItemNum() const {
    return 10;
}

void uGUIRimStone::cGUIPageListCommon::getMouseCollision(cGUIInstance* & instance, cGUIObject* & object, s32 dispItemIndex) const {
    uGUIRimStone* const owner = static_cast<uGUIRimStone*>(this->mOwner);
    if (owner != nullptr) {
        uGUIRimStone::DispPawn& disp_pawn = owner->mDispPawns[dispItemIndex];
        instance = disp_pawn.mpINST_msg_list00;
        object = disp_pawn.mpOBJ_msg_list_mouseover;
    }
}

void uGUIRimStone::cGUIPageListCommon::callbackShowItem(s32 dispItemIndex, s32 itemIndex) {
    uGUIRimStone* const owner = static_cast<uGUIRimStone*>(mOwner);
    if (owner != nullptr) {
        DispPawn& disp_pawn = owner->mDispPawns[dispItemIndex];
        disp_pawn.mInst.setRefExecute();
        cGUIUtility::setSequenceId(disp_pawn.mpINST_msg_list00, cGUIUtility::getSequenceId(owner->mData.mpINST_msg_list00), true);
        const s32 tab_id = getTabId();
        const s32 category = getCategory();
        const cPawnListVec& pawn_list = owner->refPawnList(tab_id);
        disp_pawn.setParam(*owner, *pawn_list[itemIndex], tab_id, category);
        disp_pawn.mInst.setVisible(true);
        disp_pawn.setIconPosition(owner->mData.mpINST_fix_job, owner->mData.mpINST_fix_craftlv);
        disp_pawn.setNameColor();
    }
}

void uGUIRimStone::cGUIPageListCommon::callbackHideItem(s32 dispItemIndex) {
    uGUIRimStone* owner = static_cast<uGUIRimStone*>(mOwner);
    if (owner) {
        owner->mDispPawns[dispItemIndex].mInst.setVisible(false);
    }
}

void uGUIRimStone::cGUIPageListSearchPawn::callbackShowItem(s32 dispItemIndex, s32 itemIndex) {
    this->uGUIRimStone::cGUIPageListCommon::callbackShowItem(dispItemIndex, itemIndex);
}

void uGUIRimStone::cGUIPageListMainPawn::callbackShowItem(s32 dispItemIndex, s32 itemIndex) {
    this->uGUIRimStone::cGUIPageListCommon::callbackShowItem(dispItemIndex, itemIndex);
}

void uGUIRimStone::cGUIPageListSupportPawn::callbackShowItem(s32 dispItemIndex, s32 itemIndex) {
    this->uGUIRimStone::cGUIPageListCommon::callbackShowItem(dispItemIndex, itemIndex);
}

void uGUIRimStone::cGUIPageListLostPawn::callbackShowItem(s32 dispItemIndex, s32 itemIndex) {
    this->uGUIRimStone::cGUIPageListCommon::callbackShowItem(dispItemIndex, itemIndex);
}

const MtDTI& uGUIRimStone::cGUIPageListSearchCategory::getDTI() const {
    return uGUIRimStone::cGUIPageListSearchCategory::DTI;
}

s32 uGUIRimStone::cGUIPageListCommon::getCategory() const {
    return 6;
}

const MtDTI& uGUIRimStone::cGUIPageListSearchPawn::getDTI() const {
    return uGUIRimStone::cGUIPageListSearchPawn::DTI;
}

s32 uGUIRimStone::cGUIPageListSearchPawn::getTabId() const {
    return 0;
}

s32 uGUIRimStone::cGUIPageListSearchPawn::getCategory() const {
    return mCategory;
}

const MtDTI& uGUIRimStone::cGUIPageListMainPawn::getDTI() const {
    return uGUIRimStone::cGUIPageListMainPawn::DTI;
}

s32 uGUIRimStone::cGUIPageListMainPawn::getTabId() const {
    return 1;
}

const MtDTI& uGUIRimStone::cGUIPageListSupportPawn::getDTI() const {
    return uGUIRimStone::cGUIPageListSupportPawn::DTI;
}

s32 uGUIRimStone::cGUIPageListSupportPawn::getTabId() const {
    return 2;
}

const MtDTI& uGUIRimStone::cGUIPageListLostPawn::getDTI() const {
    return uGUIRimStone::cGUIPageListLostPawn::DTI;
}

s32 uGUIRimStone::cGUIPageListLostPawn::getTabId() const {
    return 3;
}

const MtDTI& uGUIRimStone::getDTI() const {
    return uGUIRimStone::DTI;
}

inline uGUIRimStone::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRimStone::MyDTI uGUIRimStone::DTI("uGUIRimStone", &::uGUIBase::DTI, 14800ul, 0u, 0u);

inline uGUIRimStone::cGUIPageListCommon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRimStone::cGUIPageListCommon::MyDTI uGUIRimStone::cGUIPageListCommon::DTI("uGUIRimStone::cGUIPageListCommon", &::cGUIPageList::DTI, 72ul, 0u, 1u);

inline uGUIRimStone::cGUIPageListSearchCategory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRimStone::cGUIPageListSearchCategory::MyDTI uGUIRimStone::cGUIPageListSearchCategory::DTI("uGUIRimStone::cGUIPageListSearchCategory", &::cGUIPageList::DTI, 72ul, 0u, 0u);

inline uGUIRimStone::cGUIPageListSearchPawn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRimStone::cGUIPageListSearchPawn::MyDTI uGUIRimStone::cGUIPageListSearchPawn::DTI("uGUIRimStone::cGUIPageListSearchPawn", &::uGUIRimStone::cGUIPageListCommon::DTI, 72ul, 0u, 0u);

inline uGUIRimStone::cGUIPageListMainPawn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRimStone::cGUIPageListMainPawn::MyDTI uGUIRimStone::cGUIPageListMainPawn::DTI("uGUIRimStone::cGUIPageListMainPawn", &::uGUIRimStone::cGUIPageListCommon::DTI, 72ul, 0u, 0u);

inline uGUIRimStone::cGUIPageListSupportPawn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRimStone::cGUIPageListSupportPawn::MyDTI uGUIRimStone::cGUIPageListSupportPawn::DTI("uGUIRimStone::cGUIPageListSupportPawn", &::uGUIRimStone::cGUIPageListCommon::DTI, 72ul, 0u, 0u);

inline uGUIRimStone::cGUIPageListLostPawn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRimStone::cGUIPageListLostPawn::MyDTI uGUIRimStone::cGUIPageListLostPawn::DTI("uGUIRimStone::cGUIPageListLostPawn", &::uGUIRimStone::cGUIPageListCommon::DTI, 72ul, 0u, 0u);

