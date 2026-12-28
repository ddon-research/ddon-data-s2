// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIEmblemEdit.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIPageList.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNet.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rEmblemColorTable.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "../../XFramework/uCoord.h"
#include "uGUIBase.h"
#include "uGUIKeyConfig.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uGUIEmblemEdit::MyDTI::newInstance() const {
    return new (16u) uGUIEmblemEdit;
}

MtObject* uGUIEmblemEdit::cTexture::MyDTI::newInstance() const {
    return new (16u) uGUIEmblemEdit::cTexture;
}

MtObject* uGUIEmblemEdit::cColor::MyDTI::newInstance() const {
    return new (16u) uGUIEmblemEdit::cColor;
}

uGUIEmblemEdit::uGUIEmblemEdit() : uGUIBase(1u, false), mpGUIRes(nullptr), mMode(MODE_INVALID), mpMatrixCtrl(nullptr), mpINST_cursor_list(nullptr), mpOBJ_cursor_list_Null_pointer(nullptr), mpINST_editbase(nullptr) {
    mpOBJ_base_edit_mouseovers.fill(nullptr);
    mpOBJ_base_color_mouseovers.fill(nullptr);
    orBaseF(BASEF_AAM | BASEF_WINDOW | BASEF_USE_MENU_CMN);
    setEndType(ENDTYPE_KILL);
    setBasePointerPriority(8u, 1u);
    setArcTag(rArchiveListArray::convTagId("uGUIEmblemEdit"), 0u, false);
}

uGUIEmblemEdit::~uGUIEmblemEdit() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
}

bool uGUIEmblemEdit::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_EMBLEM_EDIT_GUI"), 129u, 1424262940l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CLAN_EMBLEM_EDIT_GMD", 0u);
}

void uGUIEmblemEdit::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    setFlowAndInit(3u, false);
    mpINST_cursor_list = static_cast<cGUIInstAnimation*>(getInstance(149u, false));
    mpINST_editbase = static_cast<cGUIInstAnimation*>(getInstance(127u, false));
    setupObjects();
    setupRefrenceUIs();
    setupControls();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIEmblemEdit::updateInit);
}

void uGUIEmblemEdit::setupObjects() {
    struct FixedMessageParam {
        u32 mInstId;
        u32 mObjId;
        u32 mMsgId;
    };
    static const FixedMessageParam fixed_message_params[] = {
        {4, 2, 7},
        {4, 4, 8},
        {125, 5, 4},
        {10, 3, 0},
        {116, 3, 1},
        {117, 3, 2},
        {118, 3, 3},
    };
    for (u32 i = 0; i < sizeof(fixed_message_params) / sizeof(fixed_message_params[0]); i++) {
        const FixedMessageParam& fixed_message_param = fixed_message_params[i];
        setObjectMessageFromId(fixed_message_param.mInstId, fixed_message_param.mObjId, getGMDMsg(fixed_message_param.mMsgId, 0), 0, false);
    }
    getCastObject(mpOBJ_cursor_list_Null_pointer, 149, 7);
    static const u32 obj_editbase_base_edit_ids[] = {
        52, 53, 54, 55, 56, 57, 58, 59, 60,
    };
    for (u32 i = 0; i < sizeof(obj_editbase_base_edit_ids) / sizeof(obj_editbase_base_edit_ids[0]); i++) {
        const u32 obj_editbase_base_edit_id = obj_editbase_base_edit_ids[i];
        cGUIObjChildAnimationRoot* obj_editbase_base_edit;
        getCastObject(obj_editbase_base_edit, 127, obj_editbase_base_edit_id);
        if (obj_editbase_base_edit != nullptr) {
            getCastObject(mpOBJ_base_edit_mouseovers[i], obj_editbase_base_edit, 3);
        }
    }
    static const u32 obj_editbase_base_color_ids[] = {
        36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51,
    };
    for (u32 i = 0; i < sizeof(obj_editbase_base_color_ids) / sizeof(obj_editbase_base_color_ids[0]); i++) {
        const u32 obj_editbase_base_color_id = obj_editbase_base_color_ids[i];
        cGUIObjChildAnimationRoot* obj_editbase_base_color;
        getCastObject(obj_editbase_base_color, 127, obj_editbase_base_color_id);
        if (obj_editbase_base_color != nullptr) {
            getCastObject(mpOBJ_base_color_mouseovers[i], obj_editbase_base_color, 3);
        }
    }
}

__attribute__((weak)) void uGUIEmblemEdit::setupRefrenceUIs() {
    DDON_STUB("uGUIEmblemEdit::setupRefrenceUIs")
    /* stub */
}

void uGUIEmblemEdit::setupControls() {
    mControlMgr.setup(this);
    mControlMgr.offChildPosTransfar();
    
    mPageListPartsType.setupControlList(CONTROL_PARTS, CONTROL_CATEGORY_DEFAULT, CONTROL_POS_V, POS_V_PARTS, POS_V_NUM, PARTS_TYPE_NUM);
    mPageListPartsType.updateMouseTouchList();
    
    mControlMgr.setEvent(CONTROL_POS_V, &uGUIEmblemEdit::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
    mControlMgr.setEvent(CONTROL_POS_V, &uGUIEmblemEdit::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
    
    mControlMgr.addChildControl(CONTROL_POS_V, POS_V_BUTTON, 0, cGUIControlMgr::KIND_HLIST, CONTROL_BUTTON, BUTTON_NUM, 0);
    mControlMgr.setEvent(CONTROL_BUTTON, &uGUIEmblemEdit::evCtrlMove, nGUIExt::TRG_LEFT, nullptr);
    mControlMgr.setEvent(CONTROL_BUTTON, &uGUIEmblemEdit::evCtrlMove, nGUIExt::TRG_RIGHT, nullptr);
    mControlMgr.setEvent(CONTROL_BUTTON, &uGUIEmblemEdit::evCtrlDecide, nGUIExt::MOUSE_DECIDE, 4u);
    
    cControl* const control_button = mControlMgr.getControl(CONTROL_BUTTON);
    if (control_button != nullptr) {
        for (u32 i = 0; i < BUTTON_NUM; ++i) {
            uGUIBase::cReferenceUIButton& button = mButtons[i];
            button.addMouseTouchList(control_button, i, 1, false);
        }
    }
    
    mControlMgr.addControl(cGUIControlMgr::KIND_TAB, CONTROL_TAB, CONTROL_CATEGORY_DEFAULT, 1, 0);
    mControlMgr.setEvent(CONTROL_TAB, &uGUIEmblemEdit::evCtrlTabMove, nGUIExt::TRG_LB, nullptr);
    mControlMgr.setEvent(CONTROL_TAB, &uGUIEmblemEdit::evCtrlTabMove, nGUIExt::TRG_RB, nullptr);
    mControlMgr.setEvent(CONTROL_TAB, &uGUIEmblemEdit::evCtrlTabMove, nGUIExt::MOUSE_DECIDE, 4u);
    
    cControl* const control_tab = mControlMgr.getControl(CONTROL_TAB);
    if (control_tab != nullptr) {
        mTab.setupMouseTouchList(control_tab, -1);
    }
    
    uGUIBase::cMatrix* const matrix = createControl<uGUIBase::cMatrix>(1, 1, nullptr, 1, 1);
    if (matrix != nullptr) {
        matrix->setUsePresetSE(true);
        matrix->setTrgLoop(true);
        matrix->setMessageEvent(&uGUIEmblemEdit::evCtrlPartsMove, nGUIExt::TRG_UP, nullptr);
        matrix->setMessageEvent(&uGUIEmblemEdit::evCtrlPartsMove, nGUIExt::TRG_DOWN, nullptr);
        matrix->setMessageEvent(&uGUIEmblemEdit::evCtrlPartsMove, nGUIExt::TRG_LEFT, nullptr);
        matrix->setMessageEvent(&uGUIEmblemEdit::evCtrlPartsMove, nGUIExt::TRG_RIGHT, nullptr);
        matrix->setMessageEvent(&uGUIEmblemEdit::evCtrlPartsDecide, nGUIExt::TRG_DECIDE, nullptr);
        matrix->setMessageEvent(&uGUIEmblemEdit::evCtrlPartsCancel, nGUIExt::TRG_CANCEL, nullptr);
        matrix->setMessageEvent(&uGUIEmblemEdit::evCtrlPartsDecide, nGUIExt::MOUSE_DECIDE, nullptr);
        matrix->setFocus(true);
        matrix->orCtrlF(cControl::CTRLF_DISABLEKEY);
        mpMatrixCtrl = matrix;
    }
}

void uGUIEmblemEdit::updateInit() {
    mEmblem.applyParam((sMenu::mpInstance)->mMenuEditClanEmblem.mEmblem);
    initParts(mControlMgr.getCurrentPos(1u));
    if (mMode != MODE_MENU) {
        mControlMgr.enablePadControl(0u);
        mControlMgr.enablePadControl(1u);
        mControlMgr.enablePadControl(2u);
        mTab.setCtrlable(false);
        mControlMgr.disablePadControl(3u);
        if (mpMatrixCtrl != nullptr) {
            mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF | 8u;
        }
        mMode = MODE_MENU;
    }
    updateWait();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIEmblemEdit::updateWait);
}

void uGUIEmblemEdit::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIEmblemEdit::move() {
    this->uGUIBase::move();
}

s32 uGUIEmblemEdit::getSMenuCursorY() {
    const s32 pos_v = mControlMgr.getCurrentPos(0u);
    if (pos_v == 1) {
        const s32 button_id = mControlMgr.getCurrentPos(2u);
        if (button_id == 1) {
            return 5;
        } else {
            if (button_id == 0) {
                return 4;
            } else {
                return 10;
            }
        }
    } else {
        if (pos_v == 0) {
            const s32 parts_type = mControlMgr.getCurrentPos(1u);
            switch (static_cast<unsigned int>(parts_type)) {
                case 0:
                {
                    return 0;
                }
                case 1:
                {
                    return 1;
                }
                case 2:
                {
                    return 2;
                }
                case 3:
                {
                    return 3;
                }
                default:
                {
                    return 10;
                }
            }
        } else {
            return 10;
        }
    }
}

u32 uGUIEmblemEdit::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

void uGUIEmblemEdit::cGUIPageListPartsType::setupParam(uGUIEmblemEdit* owner) {
    if (owner == nullptr) {
        return;
    }
    mPartsParams.elems[0].mpINST_msg_menu = static_cast<cGUIInstAnimation*>(owner->getInstance(10u, false));
    mPartsParams.elems[0].mpOBJ_msg_menu00_mouseover01 = static_cast<cGUIObjPolygon*>(owner->getObjectFromId(10u, 10u));
    mPartsParams.elems[1].mpINST_msg_menu = static_cast<cGUIInstAnimation*>(owner->getInstance(116u, false));
    mPartsParams.elems[1].mpOBJ_msg_menu00_mouseover01 = static_cast<cGUIObjPolygon*>(owner->getObjectFromId(116u, 10u));
    mPartsParams.elems[2].mpINST_msg_menu = static_cast<cGUIInstAnimation*>(owner->getInstance(117u, false));
    mPartsParams.elems[2].mpOBJ_msg_menu00_mouseover01 = static_cast<cGUIObjPolygon*>(owner->getObjectFromId(117u, 10u));
    mPartsParams.elems[3].mpINST_msg_menu = static_cast<cGUIInstAnimation*>(owner->getInstance(118u, false));
    mPartsParams.elems[3].mpOBJ_msg_menu00_mouseover01 = static_cast<cGUIObjPolygon*>(owner->getObjectFromId(118u, 10u));
}

u32 uGUIEmblemEdit::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            if (msg->click_vol > -1) {
                mControlMgr.setCurrentPos(0u, msg->click_vol);
            }
        }
    }
    setInputEvent((mControlMgr.getCurrentPos(0u) == 0) ? 67u : 4u);
    return 0;
}

u32 uGUIEmblemEdit::evCtrlMove(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIEmblemEdit::evCtrlTabMove(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUIEmblemEdit::evCtrlPartsMove(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

u32 uGUIEmblemEdit::evCtrlPartsDecide(cControl::Message* msg) {
    setInputEvent(70u);
    return 0;
}

u32 uGUIEmblemEdit::evCtrlPartsCancel(cControl::Message* msg) {
    setInputEvent(71u);
    return 0;
}

void uGUIEmblemEdit::resetMatrixControl(s32 partsType, s32 itemNum, s32 columnNum, s32 cursorPos) {
    if (mpMatrixCtrl == nullptr) {
        return;
    }
    mpMatrixCtrl->clearMouseTouchList();
    mpMatrixCtrl->resetItemNum(itemNum, columnNum, nullptr, cursorPos, 0);
    switch (partsType) {
        case PARTS_TYPE_TEXTURE_MARK:
        case PARTS_TYPE_TEXTURE_BASE:
            for (s32 i = 0; i < itemNum; i++) {
                mpMatrixCtrl->addMouseTouchListLight(mpINST_editbase, mpOBJ_base_edit_mouseovers[i], i, -1);
            }
            break;
        case PARTS_TYPE_COLOR_MAIN:
        case PARTS_TYPE_COLOR_SUB:
            for (s32 i = 0; i < itemNum; i++) {
                mpMatrixCtrl->addMouseTouchListLight(mpINST_editbase, mpOBJ_base_color_mouseovers[i], i, -1);
            }
            break;
    }
}

void uGUIEmblemEdit::moveInput() {
    if (!isWindowActive()) {
        return;
    }
    if (!(mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIEmblemEdit::updateWait))) {
        return;
    }
    mControlMgr.offAllFocus();
    mControlMgr.setCategoryFocus(0u, true);
    mControlMgr.moveInput();
    if (mpMatrixCtrl != nullptr) {
        mpMatrixCtrl->execute();
    }
    mCloseButton.execute();
}

void uGUIEmblemEdit::updateWait() {
    updateFocus();
    (&mPageListPartsType)->update();
    if (mRefrenceUIArray.mLength != 0) {
        for (unsigned int i0_3 = 0;;) {
            static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i0_3)])->update();
            if ((i0_3 + 1u) < mRefrenceUIArray.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    mCursor.uGUIBase::cReferenceUIVlCursor::update();
    updatePartsCursor();
    f32 t0 = getDeltaTime();
    mTextures.elems[0].mEmblem.updateArcLoader(t0);
    mTextures.elems[1].mEmblem.updateArcLoader(t0);
    mTextures.elems[2].mEmblem.updateArcLoader(t0);
    mTextures.elems[3].mEmblem.updateArcLoader(t0);
    mTextures.elems[4].mEmblem.updateArcLoader(t0);
    mTextures.elems[5].mEmblem.updateArcLoader(t0);
    mTextures.elems[6].mEmblem.updateArcLoader(t0);
    mTextures.elems[7].mEmblem.updateArcLoader(t0);
    mTextures.elems[8].mEmblem.updateArcLoader(t0);
    mEmblem.updateArcLoader(t0);
}

void uGUIEmblemEdit::moveEvent() {
    const u32 event_id = getInputEvent();
    if (event_id == 0) {
        return;
    }
    mPageListPartsType.moveEvent(event_id);
    switch (event_id - 58u) {
        case 0:
        {
            evMove();
            break;
        }
        case 1:
        {
            evMove();
            break;
        }
        case 3:
        {
            evMove();
            break;
        }
        case 4:
        {
            evMove();
            break;
        }
        case 6:
        {
            evMove();
            break;
        }
        case 7:
        {
            evMove();
            if (mMode != MODE_PARTS) {
                mControlMgr.disablePadControl(0u);
                mControlMgr.disablePadControl(1u);
                mControlMgr.disablePadControl(2u);
                mTab.setCtrlable(true);
                mControlMgr.enablePadControl(3u);
                if (mpMatrixCtrl != nullptr) {
                    mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF & 0xFFFFFFF7u;
                }
                mMode = MODE_PARTS;
            }
            break;
        }
        case 9:
        {
            if (mMode != MODE_PARTS) {
                mControlMgr.disablePadControl(0u);
                mControlMgr.disablePadControl(1u);
                mControlMgr.disablePadControl(2u);
                mTab.setCtrlable(true);
                mControlMgr.enablePadControl(3u);
                if (mpMatrixCtrl != nullptr) {
                    mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF & 0xFFFFFFF7u;
                }
                mMode = MODE_PARTS;
            }
            break;
        }
        case 10:
        {
            evTabMove();
            break;
        }
        case 12:
        {
            evPartsDecide();
            break;
        }
        case 13:
        {
            evPartsCancel();
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUIEmblemEdit::evMove() {
    if (mControlMgr.getCurrentPos(0u) != 0) {
        if (mMode != MODE_MENU) {
            initParts(mControlMgr.getCurrentPos(1u));
            if (mMode != MODE_MENU) {
                mControlMgr.enablePadControl(0u);
                mControlMgr.enablePadControl(1u);
                mControlMgr.enablePadControl(2u);
                mTab.setCtrlable(false);
                mControlMgr.disablePadControl(3u);
                if (mpMatrixCtrl != nullptr) {
                    mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF | 8u;
                }
                mMode = MODE_MENU;
            }
        }
    } else {
        initParts(mControlMgr.getCurrentPos(1u));
        if (mMode != MODE_MENU) {
            mControlMgr.enablePadControl(0u);
            mControlMgr.enablePadControl(1u);
            mControlMgr.enablePadControl(2u);
            mTab.setCtrlable(false);
            mControlMgr.disablePadControl(3u);
            if (mpMatrixCtrl != nullptr) {
                mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF | 8u;
            }
            mMode = MODE_MENU;
        }
    }
}

void uGUIEmblemEdit::evTabMove() {
    s32 page_parts_num_max = 1;
    s32 page_col_num = 1;
    s32 parts_num = 1;
    const s32 parts_type = mControlMgr.getCurrentPos(CONTROL_PARTS);
    switch (parts_type) {
        case PARTS_TYPE_TEXTURE_MARK:
        case PARTS_TYPE_TEXTURE_BASE:
            page_parts_num_max = PARTS_TEXTURE_NUM;
            page_col_num = PARTS_TEXTURE_COLUMN;
            parts_num = parts_type == PARTS_TYPE_TEXTURE_MARK ? static_cast<sGUIExt*>(sGUI::getInstance())->getClanEmblemMarkNum() : static_cast<sGUIExt*>(sGUI::getInstance())->getClanEmblemBaseNum();
            break;
        case PARTS_TYPE_COLOR_MAIN:
        case PARTS_TYPE_COLOR_SUB: {
            rEmblemColorTable* const table = getEmblemColorTableRes();
            if (table != nullptr) {
                page_parts_num_max = PARTS_COLOR_NUM;
                page_col_num = PARTS_COLOR_COLUMN;
                parts_num = table->getDataNum();
            }
            break;
        }
    }
    const s32 page_index = mControlMgr.getCurrentPos(CONTROL_TAB);
    const s32 page_top_parts_index = page_index * page_parts_num_max;
    const s32 page_parts_num = parts_num - page_top_parts_index > page_parts_num_max ? page_parts_num_max : parts_num - page_top_parts_index;
    const s32 cursor_pos = std::min(page_parts_num - 1, mpMatrixCtrl != nullptr ? mpMatrixCtrl->getCurrentPos() : 0);
    mTab.setFocus(page_index, true, true);
    resetMatrixControl(parts_type, page_parts_num, page_col_num, cursor_pos);
    updateParts(parts_type);
    setMode(MODE_PARTS);
}

void uGUIEmblemEdit::evPartsDecide() {
    nNet::stClanEmblem& emblem_param = sMenu::getInstance()->mMenuEditClanEmblem.mEmblem;
    const s32 page_index = mControlMgr.getCurrentPos(CONTROL_TAB);
    const s32 page_parts_id = (mpMatrixCtrl != nullptr ? mpMatrixCtrl->getCurrentPos() : 0) + 1;
    const s32 parts_type = mControlMgr.getCurrentPos(CONTROL_PARTS);
    switch (parts_type) {
        case PARTS_TYPE_TEXTURE_MARK:
            emblem_param.mark = page_index * PARTS_TEXTURE_NUM + page_parts_id;
            break;
        case PARTS_TYPE_TEXTURE_BASE:
            emblem_param.base = page_index * PARTS_TEXTURE_NUM + page_parts_id;
            break;
        case PARTS_TYPE_COLOR_MAIN:
            emblem_param.baseMainColor = page_index * PARTS_COLOR_NUM + page_parts_id;
            break;
        case PARTS_TYPE_COLOR_SUB:
            emblem_param.baseSubColor = page_index * PARTS_COLOR_NUM + page_parts_id;
            break;
    }
    mEmblem.applyParam(emblem_param);
    setMode(MODE_PARTS);
}

void uGUIEmblemEdit::evPartsCancel() {
    initParts(mControlMgr.getCurrentPos(1u));
    if (mMode == MODE_MENU) {
        return;
    }
    mControlMgr.enablePadControl(0u);
    mControlMgr.enablePadControl(1u);
    mControlMgr.enablePadControl(2u);
    mTab.setCtrlable(false);
    mControlMgr.disablePadControl(3u);
    if (mpMatrixCtrl != nullptr) {
        mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF | 8u;
    }
    mMode = MODE_MENU;
}

void uGUIEmblemEdit::initParts(s32 partsType) {
    s32 item_num = 1;
    s32 page_item_num_max = 1;
    s32 page_col_num = 1;
    s32 item_index = 0;
    u32 flow_id = 3u;
    
    nNet::stClanEmblem& emblem_param = sMenu::getInstance()->mMenuEditClanEmblem.mEmblem;
    
    switch (partsType) {
    case PARTS_TYPE_TEXTURE_MARK:
    case PARTS_TYPE_TEXTURE_BASE:
    {
        const bool is_mark = (partsType == PARTS_TYPE_TEXTURE_MARK);
        for (u32 i = 0; i < PARTS_TEXTURE_NUM; ++i) {
            cTexture& texture = mTextures.elems[i];
            uGUIBase::cReferenceUIClanEmblem& emblem = texture.mEmblem;
            emblem.setVisible(uGUIBase::cReferenceUIClanEmblem::INST_TYPE_EMBLEM, is_mark);
            emblem.setVisible(uGUIBase::cReferenceUIClanEmblem::INST_TYPE_PATTERN, !is_mark);
            emblem.setVisible(uGUIBase::cReferenceUIClanEmblem::INST_TYPE_BASE, false);
            texture.mInst.setVisible(true);
        }
        for (u32 i = 0; i < PARTS_COLOR_NUM; ++i) {
            mColors.elems[i].mInst.setVisible(false);
        }
    
        item_num = is_mark
            ? static_cast<sGUIExt*>(sGUI::getInstance())->getClanEmblemMarkNum()
            : static_cast<sGUIExt*>(sGUI::getInstance())->getClanEmblemBaseNum();
        page_item_num_max = PARTS_TEXTURE_NUM;
        page_col_num = PARTS_TEXTURE_COLUMN;
        item_index = (is_mark ? emblem_param.mark : emblem_param.base) - 1;
        flow_id = is_mark ? 3u : 11u;
        break;
    }
    case PARTS_TYPE_COLOR_MAIN:
    case PARTS_TYPE_COLOR_SUB:
    {
        for (u32 i = 0; i < PARTS_TEXTURE_NUM; ++i) {
            mTextures.elems[i].mInst.setVisible(false);
        }
        for (u32 i = 0; i < PARTS_COLOR_NUM; ++i) {
            mColors.elems[i].mInst.setVisible(true);
        }
    
        item_num = static_cast<sGUIExt*>(sGUI::getInstance())->getClanEmblemColorNum(this);
        page_item_num_max = PARTS_COLOR_NUM;
        page_col_num = PARTS_COLOR_COLUMN;
        item_index = ((partsType == PARTS_TYPE_COLOR_MAIN) ? emblem_param.baseMainColor : emblem_param.baseSubColor) - 1;
        flow_id = 12u;
        break;
    }
    default:
        break;
    }
    
    setFlowAndInit(flow_id, false);
    
    if (item_index < 0 || item_index >= item_num) {
        item_index = 0;
    }
    
    const s32 page_num = (item_num + page_item_num_max - 1) / page_item_num_max;
    const s32 page_index = item_index / page_item_num_max;
    const s32 cursor_pos = item_index % page_item_num_max;
    
    const s32 page_item_index_start = page_index * page_item_num_max;
    const s32 page_item_num = (item_num - page_item_index_start) < page_item_num_max ? (item_num - page_item_index_start) : page_item_num_max;
    
    mControlMgr.resetItemNum(CONTROL_TAB, page_num, page_index);
    mTab.setVisibleTabMax(page_num);
    mTab.setFocus(page_index, true, true);
    resetMatrixControl(partsType, page_item_num, page_col_num, cursor_pos);
    updateParts(partsType);
}

void uGUIEmblemEdit::updateParts(s32 partsType) {
    const s32 page_index = mControlMgr.getCurrentPos(CONTROL_TAB);
    
    switch (partsType) {
    case PARTS_TYPE_TEXTURE_MARK: {
        const s32 mark_id_start = page_index * mTextures.size();
        for (u32 i = 0; i < mTextures.size(); ++i) {
            const s32 mark_id = mark_id_start + i + 1;
            mTextures[i].mEmblem.setEmblemMark(mark_id);
        }
        break;
    }
    case PARTS_TYPE_TEXTURE_BASE: {
        const s32 base_id_start = page_index * mTextures.size();
        for (u32 i = 0; i < mTextures.size(); ++i) {
            const s32 base_id = base_id_start + i + 1;
            mTextures[i].mEmblem.setEmblemBase(base_id);
        }
        break;
    }
    case PARTS_TYPE_COLOR_MAIN:
    case PARTS_TYPE_COLOR_SUB: {
        rEmblemColorTable* const table = getEmblemColorTableRes();
        if (table == nullptr) {
            break;
        }
        const s32 color_index_start = page_index * mColors.size();
        for (u32 i = 0; i < mColors.size(); ++i) {
            cColor& color = mColors[i];
            color.mColor = MtColor::White;
            if (color.mpOBJ_fix_color_f_color == nullptr) {
                continue;
            }
            const u32 index = color_index_start + i;
            if (index < table->getDataNum()) {
                color.mColor = table->getData(index)->mColor;
            }
            setPolygonColor(color.mpOBJ_fix_color_f_color, color.mColor, 4);
        }
        break;
    }
    default:
        break;
    }
}

void uGUIEmblemEdit::updateFocus() {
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
    if (mCursor.mpInstance != nullptr) {
        mCursor.mpInstance->setVisible(false);
    }
    if (mMode == MODE_MENU) {
        s32 t0 = mControlMgr.getCurrentPos(0u);
        if (t0 == 1) {
            s32 t1 = mControlMgr.getCurrentPos(2u);
            mButtons.elems[(static_cast<unsigned int>(t1) <= 1) ? static_cast<unsigned int>(t1) : 0u].setFocus(true);
        } else {
            if (t0 == 0) {
                if (mCursor.mpInstance != nullptr) {
                    mCursor.mpInstance->setVisible(true);
                }
            }
        }
    }
}

void uGUIEmblemEdit::updatePartsCursor() {
    const s32 cursor_pos = mpMatrixCtrl != nullptr ? mpMatrixCtrl->getCurrentPos() : 0;
    const s32 parts_type = mControlMgr.getCurrentPos(CONTROL_PARTS);
    switch (parts_type) {
    case PARTS_TYPE_TEXTURE_MARK:
    case PARTS_TYPE_TEXTURE_BASE: {
        cTexture& textrue = mTextures[cursor_pos];
        cGUIUtility::setPosX(mpINST_cursor_list, textrue.mInst.getPositionX());
        cGUIUtility::setPosY(mpINST_cursor_list, textrue.mInst.getPositionY());
        break;
    }
    case PARTS_TYPE_COLOR_MAIN:
    case PARTS_TYPE_COLOR_SUB: {
        cColor& color = mColors[cursor_pos];
        cGUIUtility::setPosX(mpINST_cursor_list, color.mInst.getPositionX());
        cGUIUtility::setPosY(mpINST_cursor_list, color.mInst.getPositionY());
        break;
    }
    }
    if (mMode == MODE_PARTS) {
        MtVector2 pointer_pos = getObjectScreenPos(mpOBJ_cursor_list_Null_pointer, getPos());
        static_cast<sGUIExt*>(sGUI::getInstance())->setPointerPosReq(this, pointer_pos, getBasePointerPriority(), getPrioGrp(), nullptr);
    }
}

MtObject* uGUIEmblemEdit::cGUIPageListPartsType::MyDTI::newInstance() const {
    return new (16u) uGUIEmblemEdit::cGUIPageListPartsType;
}

s32 uGUIEmblemEdit::cGUIPageListPartsType::getItemNum() const {
    return 4;
}

s32 uGUIEmblemEdit::cGUIPageListPartsType::getPageItemNum() const {
    return 4;
}

void uGUIEmblemEdit::cGUIPageListPartsType::getMouseCollision(cGUIInstance* & instance, cGUIObject* & object, s32 dispItemIndex) const {
    instance = static_cast<cGUIInstance*>(mPartsParams.elems[(static_cast<unsigned int>(dispItemIndex) <= 3) ? static_cast<unsigned int>(dispItemIndex) : 0u].mpINST_msg_menu);
    object = static_cast<cGUIObject*>(mPartsParams.elems[(static_cast<unsigned int>(dispItemIndex) <= 3) ? static_cast<unsigned int>(dispItemIndex) : 0u].mpOBJ_msg_menu00_mouseover01);
}

void uGUIEmblemEdit::cGUIPageListPartsType::callbackShowItem(s32 dispItemIndex, s32 itemIndex) {
    u32 seq_id = 1;
    MODE mode = MODE_MENU;
    s32 pos_v = POS_V_PARTS;
    s32 cursor_pos = -1;
    
    uGUIEmblemEdit* const owner = static_cast<uGUIEmblemEdit*>(mOwner);
    if (owner != nullptr) {
        mode = owner->mMode;
        pos_v = owner->mControlMgr.getCurrentPos(CONTROL_POS_V);
        cursor_pos = owner->mControlMgr.getCurrentPos(CONTROL_PARTS);
    }
    
    if (cursor_pos == dispItemIndex) {
        if (mode == MODE_PARTS) {
            seq_id = 5;
        } else if (pos_v == POS_V_PARTS) {
            seq_id = 4;
        } else {
            seq_id = 1;
        }
    }
    
    PartsParam& parts_param = mPartsParams[dispItemIndex];
    cGUIUtility::setSequenceId(parts_param.mpINST_msg_menu, seq_id, true);
}

void uGUIEmblemEdit::cGUIPageListPartsType::callbackHideItem(s32 dispItemIndex) {
}

const MtDTI& uGUIEmblemEdit::cGUIPageListPartsType::getDTI() const {
    return uGUIEmblemEdit::cGUIPageListPartsType::DTI;
}

const MtDTI& uGUIEmblemEdit::getDTI() const {
    return uGUIEmblemEdit::DTI;
}

uGUIEmblemEdit::cTexture::~cTexture() {
    DDON_STUB("uGUIEmblemEdit::cTexture::~cTexture")
    /* stub */
}

const MtDTI& uGUIEmblemEdit::cTexture::getDTI() const {
    return uGUIEmblemEdit::cTexture::DTI;
}

const MtDTI& uGUIEmblemEdit::cColor::getDTI() const {
    return uGUIEmblemEdit::cColor::DTI;
}

inline uGUIEmblemEdit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIEmblemEdit::MyDTI uGUIEmblemEdit::DTI("uGUIEmblemEdit", &::uGUIBase::DTI, 9456ul, 0u, 0u);

inline uGUIEmblemEdit::cTexture::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIEmblemEdit::cTexture::MyDTI uGUIEmblemEdit::cTexture::DTI("uGUIEmblemEdit::cTexture", &::MtObject::DTI, 312ul, 0u, 0u);

inline uGUIEmblemEdit::cColor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIEmblemEdit::cColor::MyDTI uGUIEmblemEdit::cColor::DTI("uGUIEmblemEdit::cColor", &::MtObject::DTI, 72ul, 0u, 0u);

inline uGUIEmblemEdit::cGUIPageListPartsType::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIEmblemEdit::cGUIPageListPartsType::MyDTI uGUIEmblemEdit::cGUIPageListPartsType::DTI("uGUIEmblemEdit::cGUIPageListPartsType", &::cGUIPageList::DTI, 136ul, 0u, 0u);

template const char* MtStringEx<4>::format(const char*, ...);

