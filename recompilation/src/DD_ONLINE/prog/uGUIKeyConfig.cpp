// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIKeyConfig.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nGUIKeyConfig.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "rKeyConfigTextTable.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sKeyboard.h"
#include "../../XFramework/sMouse.h"
#include "../../XFramework/sPad.h"
#include "uGUIBase.h"
#include "uGUIBaseExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern const nGUIBaseExt::ResInfo elf_ResInfos_24ea6f0[1] __asm__("_ZL8ResInfos") __attribute__((visibility("hidden")));

static const sKeyboard::KB_TYPE available_keys[89] = {
    static_cast<const sKeyboard::KB_TYPE>(16),
    static_cast<const sKeyboard::KB_TYPE>(17),
    static_cast<const sKeyboard::KB_TYPE>(18),
    static_cast<const sKeyboard::KB_TYPE>(8),
    static_cast<const sKeyboard::KB_TYPE>(9),
    static_cast<const sKeyboard::KB_TYPE>(13),
    static_cast<const sKeyboard::KB_TYPE>(32),
    static_cast<const sKeyboard::KB_TYPE>(37),
    static_cast<const sKeyboard::KB_TYPE>(38),
    static_cast<const sKeyboard::KB_TYPE>(39),
    static_cast<const sKeyboard::KB_TYPE>(40),
    static_cast<const sKeyboard::KB_TYPE>(49),
    static_cast<const sKeyboard::KB_TYPE>(50),
    static_cast<const sKeyboard::KB_TYPE>(51),
    static_cast<const sKeyboard::KB_TYPE>(52),
    static_cast<const sKeyboard::KB_TYPE>(53),
    static_cast<const sKeyboard::KB_TYPE>(54),
    static_cast<const sKeyboard::KB_TYPE>(55),
    static_cast<const sKeyboard::KB_TYPE>(56),
    static_cast<const sKeyboard::KB_TYPE>(57),
    static_cast<const sKeyboard::KB_TYPE>(48),
    static_cast<const sKeyboard::KB_TYPE>(97),
    static_cast<const sKeyboard::KB_TYPE>(98),
    static_cast<const sKeyboard::KB_TYPE>(99),
    static_cast<const sKeyboard::KB_TYPE>(100),
    static_cast<const sKeyboard::KB_TYPE>(101),
    static_cast<const sKeyboard::KB_TYPE>(102),
    static_cast<const sKeyboard::KB_TYPE>(103),
    static_cast<const sKeyboard::KB_TYPE>(104),
    static_cast<const sKeyboard::KB_TYPE>(105),
    static_cast<const sKeyboard::KB_TYPE>(96),
    static_cast<const sKeyboard::KB_TYPE>(65),
    static_cast<const sKeyboard::KB_TYPE>(66),
    static_cast<const sKeyboard::KB_TYPE>(67),
    static_cast<const sKeyboard::KB_TYPE>(68),
    static_cast<const sKeyboard::KB_TYPE>(69),
    static_cast<const sKeyboard::KB_TYPE>(70),
    static_cast<const sKeyboard::KB_TYPE>(71),
    static_cast<const sKeyboard::KB_TYPE>(72),
    static_cast<const sKeyboard::KB_TYPE>(73),
    static_cast<const sKeyboard::KB_TYPE>(74),
    static_cast<const sKeyboard::KB_TYPE>(75),
    static_cast<const sKeyboard::KB_TYPE>(76),
    static_cast<const sKeyboard::KB_TYPE>(77),
    static_cast<const sKeyboard::KB_TYPE>(78),
    static_cast<const sKeyboard::KB_TYPE>(79),
    static_cast<const sKeyboard::KB_TYPE>(80),
    static_cast<const sKeyboard::KB_TYPE>(81),
    static_cast<const sKeyboard::KB_TYPE>(82),
    static_cast<const sKeyboard::KB_TYPE>(83),
    static_cast<const sKeyboard::KB_TYPE>(84),
    static_cast<const sKeyboard::KB_TYPE>(85),
    static_cast<const sKeyboard::KB_TYPE>(86),
    static_cast<const sKeyboard::KB_TYPE>(87),
    static_cast<const sKeyboard::KB_TYPE>(88),
    static_cast<const sKeyboard::KB_TYPE>(89),
    static_cast<const sKeyboard::KB_TYPE>(90),
    static_cast<const sKeyboard::KB_TYPE>(189),
    static_cast<const sKeyboard::KB_TYPE>(222),
    static_cast<const sKeyboard::KB_TYPE>(192),
    static_cast<const sKeyboard::KB_TYPE>(219),
    static_cast<const sKeyboard::KB_TYPE>(221),
    static_cast<const sKeyboard::KB_TYPE>(186),
    static_cast<const sKeyboard::KB_TYPE>(187),
    static_cast<const sKeyboard::KB_TYPE>(188),
    static_cast<const sKeyboard::KB_TYPE>(190),
    static_cast<const sKeyboard::KB_TYPE>(191),
    static_cast<const sKeyboard::KB_TYPE>(112),
    static_cast<const sKeyboard::KB_TYPE>(113),
    static_cast<const sKeyboard::KB_TYPE>(114),
    static_cast<const sKeyboard::KB_TYPE>(115),
    static_cast<const sKeyboard::KB_TYPE>(116),
    static_cast<const sKeyboard::KB_TYPE>(117),
    static_cast<const sKeyboard::KB_TYPE>(118),
    static_cast<const sKeyboard::KB_TYPE>(119),
    static_cast<const sKeyboard::KB_TYPE>(120),
    static_cast<const sKeyboard::KB_TYPE>(121),
    static_cast<const sKeyboard::KB_TYPE>(122),
    static_cast<const sKeyboard::KB_TYPE>(123),
    static_cast<const sKeyboard::KB_TYPE>(27),
    static_cast<const sKeyboard::KB_TYPE>(33),
    static_cast<const sKeyboard::KB_TYPE>(34),
    static_cast<const sKeyboard::KB_TYPE>(36),
    static_cast<const sKeyboard::KB_TYPE>(35),
    static_cast<const sKeyboard::KB_TYPE>(45),
    static_cast<const sKeyboard::KB_TYPE>(46),
    static_cast<const sKeyboard::KB_TYPE>(1),
    static_cast<const sKeyboard::KB_TYPE>(2),
    static_cast<const sKeyboard::KB_TYPE>(4),
};

MtObject* uGUIKeyConfig::MyDTI::newInstance() const {
    return new (16u) uGUIKeyConfig;
}

uGUIKeyConfig::uGUIKeyConfig() : uGUIBaseExtWindow(1u, false), mMode(MODE_LEFT), mpINST_msg_txtguide(nullptr), mInputEventHandler(nullptr) {
    memset(&mButtonGuideDatas, 0, sizeof(mButtonGuideDatas));
    setEndType(ENDTYPE_KILL);
}

uGUIKeyConfig::~uGUIKeyConfig() {
    static_cast<sGUIExt*>(sGUI::getInstance())->mSpecialUIF = static_cast<sGUIExt*>(sGUI::getInstance())->mSpecialUIF & 0xFFFFFFF7u;
}

void uGUIKeyConfig::setCategoryListItems(const nGUIKeyConfig::cCategoryListItems& categoryListItems) {
    if (!isAttachedResource()) {
        return;
    }
    u32 cursor_pos = mControlMgr.getCurrentPos(1);
    uGUIBase::cScrollList& scroll_list = mCategoryList.refScrollList();
    scroll_list.clearInfo();
    const s32 item_spacing = mCategoryList.getItemSpacing();
    const u32 item_num = categoryListItems.getItemNum();
    for (u32 i = 0; i < item_num; i++) {
        cCategoryInfo* const info = new (16u) cCategoryInfo();
        if (info != nullptr) {
            const f32 item_top = i * item_spacing;
            const f32 item_bottom = item_top + item_spacing;
            const MT_CTSTR name = categoryListItems.getName(i);
            const nGUIKeyConfig::CATEGORY_STATE state = categoryListItems.getState(i);
            info->mTopPos = item_top;
            info->mBottomPos = item_bottom;
            info->setName(name);
            info->setState(state);
            scroll_list.addInfo(info);
        }
    }
    if (item_num == 0) {
        cursor_pos = 0;
    } else if (cursor_pos >= item_num) {
        cursor_pos = item_num - 1;
    }
    mCategoryList.reset(cursor_pos);
    mControlMgr.addControl(&scroll_list, 1, 0);
    scroll_list.setMsgEventFunc(&uGUIKeyConfig::evCtrlScrollListCategory);
}

bool uGUIKeyConfig::evCtrlScrollListCategory(cControl::Message* msg) {
    if (msg != nullptr) {
        if (static_cast<unsigned int>(msg->reason - 37) <= 1) {
            setMode(MODE_LEFT);
        }
    }
    return true;
}

__attribute__((weak)) void uGUIKeyConfig::setKeyListItems(const nGUIKeyConfig::cKeyListItems& keyListItems) {
    DDON_STUB("uGUIKeyConfig::setKeyListItems")
    /* stub */
}

u32 uGUIKeyConfig::getCategoryListIndex() const {
    if (mCategoryList.mScrollList.mpVCtrl != nullptr) {
        return static_cast<u32>(mCategoryList.mScrollList.mpVCtrl->getCurrentPos());
    } else {
        return 0;
    }
}

void uGUIKeyConfig::cKeyList::reset(s32 currentPos) {
    applyFocusToScrollList(mIsFocus);
    mScrollList.setupList(mMaskHeight, mMaskHeight, 0.0f, mMaskHeight, currentPos, 0.0f, true);
    cVerticalList* t0 = mScrollList.getCtrl();
    if (t0 == nullptr) {
        return;
    }
    t0->messageEvent[36] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIKeyConfig::evCtrlScrollListKeyMouseOver);
    t0->mpMessageEventData[36] = static_cast<void*>(&mScrollList);
    t0->mAutoDispatch = true;
}

bool uGUIKeyConfig::evCtrlScrollListKey(cControl::Message* msg) {
    if (msg != nullptr) {
        if (static_cast<unsigned int>(msg->reason - 37) <= 1) {
            const s32 click_vol = msg->click_vol;
            if (click_vol > -1) {
                const s32 layout_index = mControlMgr.getCurrentPos(2u);
                if (click_vol != layout_index) {
                    mControlMgr.setCurrentPos(2u, click_vol);
                }
                setMode(MODE_RIGHT);
                return true;
            } else {
                setMode(MODE_RIGHT);
                return true;
            }
        } else {
            return true;
        }
    } else {
        return true;
    }
}

void uGUIKeyConfig::setInputEventHandler(nGUIKeyConfig::cInputEventHandler* inputEventHandler) {
    mInputEventHandler = inputEventHandler;
}

void uGUIKeyConfig::setCategoryName(u32 categoryListIndex, MT_CTSTR categoryName) {
    if (!isAttachedResource()) {
        return;
    }
    mCategoryList.setName(categoryListIndex, categoryName);
}

void uGUIKeyConfig::cCategoryList::setName(u32 itemIndex, MT_CTSTR name) {
    cCategoryInfo* const info = static_cast<cCategoryInfo*>(itemIndex < mScrollList.mInfoArray.length() ? mScrollList.mInfoArray[itemIndex] : nullptr);
    if (info == nullptr) {
        return;
    }
    
    // workaround
    char* const t3 = const_cast<char*>(info->getName());
    const size_t t4 = 0x28;
    if (name != nullptr) {
        if (name != t3) {
            s32 t1 = static_cast<s32>(strlen(name));
            t1 = t1 <= static_cast<s32>(sizeof(nGUIKeyConfig::CategoryName::mStr) - 1)
                ? t1 : static_cast<s32>(sizeof(nGUIKeyConfig::CategoryName::mStr) - 1);
            *reinterpret_cast<u32*>(reinterpret_cast<char*>(info) + t4) = t1;
            if (t1 != 0) {
                memcpy(t3, name, static_cast<u32>(t1));
                reinterpret_cast<char*>(reinterpret_cast<size_t>(info) + static_cast<u32>(t1))[t4 + sizeof(u32)] = 0;
            } else {
                t3[0] = 0;
            }
        }
    } else {
        t3[0] = 0;
        *reinterpret_cast<u32*>(reinterpret_cast<char*>(info) + t4) = 0;
    }
    
    cCategoryItem* const item = static_cast<cCategoryItem*>(info->mpItem);
    if (item != nullptr) {
        // workaround
        const size_t t5 = 0x60;
        cGUIObjMessage* const t2 = *reinterpret_cast<cGUIObjMessage* const*>(reinterpret_cast<const char*>(item) + t5);
        if (t2 != nullptr && name != nullptr && name[0] != 0) {
            t2->setMessage(name, static_cast<u32>(strlen(name)));
        }
    }
}

void uGUIKeyConfig::setCategoryState(u32 categoryListIndex, nGUIKeyConfig::CATEGORY_STATE categoryState) {
    if (isAttachedResource()) {
        mCategoryList.setState(categoryListIndex, categoryState);
    }
}

void uGUIKeyConfig::setKey(u32 keyListIndex, nGUIKeyConfig::Key key) {
    if (isAttachedResource()) {
        mKeyList.setKey(keyListIndex, key);
    }
}

void uGUIKeyConfig::setKeyListStates(const nGUIKeyConfig::cKeyListItems& keyListItems) {
    if (!isAttachedResource()) {
        return;
    }
    const u32 category_list_index = getCategoryListIndex();
    const u32 item_num = keyListItems.getItemNum(category_list_index);
    for (u32 i = 0; i < item_num; i++) {
        const nGUIKeyConfig::KEY_STATE state = keyListItems.getState(i, category_list_index);
        mKeyList.setState(i, state);
        const s32 overlap_serial_number = keyListItems.getOverlapSerialNumber(i, category_list_index);
        mKeyList.setOverlapSerialNumber(i, overlap_serial_number);
    }
}

void uGUIKeyConfig::setKeyListKeysAndStates(const nGUIKeyConfig::cKeyListItems& keyListItems) {
    if (!isAttachedResource()) {
        return;
    }
    const u32 category_list_index = getCategoryListIndex();
    const u32 item_num = keyListItems.getItemNum(category_list_index);
    for (u32 i = 0; i < item_num; ++i) {
        const nGUIKeyConfig::Key key = keyListItems.getKey(i, category_list_index);
        mKeyList.setKey(i, key);
        const nGUIKeyConfig::KEY_STATE state = keyListItems.getState(i, category_list_index);
        mKeyList.setState(i, state);
        const s32 overlap_serial_number = keyListItems.getOverlapSerialNumber(i, category_list_index);
        mKeyList.setOverlapSerialNumber(i, overlap_serial_number);
    }
}

void uGUIKeyConfig::clearKeyHistory(u32 categoryListIndex) {
    if (mIsAttachedResource && categoryListIndex < 3) {
        uGUIKeyConfig::KeyHistory& key_history = mKeyHistorys[categoryListIndex];
        key_history.clear();
    }
}

u32 uGUIKeyConfig::getKeyListIndex() const {
    if (mKeyList.mScrollList.mpVCtrl != nullptr) {
        return static_cast<u32>(mKeyList.mScrollList.mpVCtrl->getCurrentPos());
    } else {
        return 0;
    }
}

const rGUIMessage* uGUIKeyConfig::getResMsgGroup() const {
    if (isAttachedResource()) {
        return mpGUIMsgs.elems[1];
    } else {
        return nullptr;
    }
}

const rGUIMessage* uGUIKeyConfig::getResMsgDetail() const {
    if (isAttachedResource()) {
        return mpGUIMsgs.elems[2];
    } else {
        return nullptr;
    }
}

rKeyConfigTextTable* uGUIKeyConfig::getResTextTable() {
    if (isAttachedResource()) {
        return static_cast<rKeyConfigTextTable*>(getRes(0u));
    } else {
        return nullptr;
    }
}

__attribute__((weak)) MT_CTSTR uGUIKeyConfig::getLoadArcTagName(u32 arcIndex) const {
    DDON_STUB("uGUIKeyConfig::getLoadArcTagName")
    return {};
}

__attribute__((weak)) const nGUIBaseExt::ResInfo* uGUIKeyConfig::getGuiResInfo() const {
    DDON_STUB("uGUIKeyConfig::getGuiResInfo")
    return nullptr;
}

t64 uGUIKeyConfig::getGuiResUpdateTime() const {
    return 1477271303;
}

__attribute__((weak)) const nGUIBaseExt::ResInfo* uGUIKeyConfig::getGmdResInfo(u32 gmdResIndex) const {
    DDON_STUB("uGUIKeyConfig::getGmdResInfo")
    return nullptr;
}

u32 uGUIKeyConfig::getGmdResNum() const {
    return 3;
}

const nGUIBaseExt::ResInfo* uGUIKeyConfig::getResInfo(u32 gmdResIndex) const {
    return (gmdResIndex == 0) ? elf_ResInfos_24ea6f0 : static_cast<const nGUIBaseExt::ResInfo*>(nullptr);
}

u32 uGUIKeyConfig::getResNum() const {
    return 1;
}

void uGUIKeyConfig::setupAfterLoad() {
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    setFlowAndInit(3u, false);
    setDefaultTexts();
    mCategoryList.setup(*this, mCategoryItems);
    mKeyList.setup(*this, mKeySettingItems);
    mButtons.setup(*this);
    setupRefrences();
    setupControls();
    rKeyConfigTextTable* const text_table = static_cast<rKeyConfigTextTable*>(getRes(0u));
    if (text_table != nullptr) {
        text_table->createSortedArray();
        cGUIInstNull* const inst_null_all = getInstNullDesign();
        if (inst_null_all != nullptr) {
            inst_null_all->setVisible(false);
            inst_null_all->setExecute(false);
        }
    } else {
        cGUIInstNull* const inst_null_all = getInstNullDesign();
        if (inst_null_all != nullptr) {
            inst_null_all->setVisible(false);
            inst_null_all->setExecute(false);
        }
    }
}

void uGUIKeyConfig::setDefaultTexts() {
    setObjectMessageFromId(5u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 0u), 0u, false);
    setObjectMessageFromId(5u, 3u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 1u), 0u, false);
    setObjectMessageFromId(142u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 2u), 0u, false);
    setObjectMessageFromId(147u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 4u), 0u, false);
    setObjectMessageFromId(198u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 12u), 0u, false);
}

void uGUIKeyConfig::cCategoryList::setup(uGUIKeyConfig& owner, uGUIKeyConfig::CategoryItems& items) {
    cGUIObjPolygon* obj_mask_center = nullptr;
    owner.getCastObject(obj_mask_center, 9, 2);
    cGUIInstAnimation* inst_scr_bar = nullptr;
    owner.getCastInstance(inst_scr_bar, 14);
    cGUIInstNull* inst_null_scroll = nullptr;
    owner.getCastInstance(inst_null_scroll, 8);
    if (obj_mask_center != nullptr && inst_scr_bar != nullptr && inst_null_scroll != nullptr) {
        mScrollList.mpOwner = &owner;
        mScrollList.mpSetupFunc = static_cast<uGUIBase::cScrollList::SetupFunc>(&uGUIKeyConfig::showCategoryListItem);
        mScrollList.mpHideFunc = static_cast<uGUIBase::cScrollList::HideFunc>(&uGUIKeyConfig::hideCategoryListItem);
        mScrollList.cScrollCtrl::setup(&owner, inst_scr_bar, inst_null_scroll, obj_mask_center);
        if (inst_scr_bar != nullptr) {
            inst_scr_bar->setVisible(false);
        }
        mScrollList.setSeqChangeCallSetupFunc(true);
        mScrollList.setDirectPosSet(true);
        mMaskHeight = obj_mask_center->getSize().y;
    }
    {
        cGUIInstAnimation* inst_cursor = nullptr;
        owner.getCastInstance(inst_cursor, 10);
        const s32 cursor_w = owner.getVariableInitParamS32FromId(11);
        const s32 cursor_h = owner.getVariableInitParamS32FromId(22);
        MtFloat2 cursor_size(cursor_w, cursor_h);
        mScrollList.setupCursor(inst_cursor, cursor_size, 0.0f);
        mItemSpacing = owner.getVariableInitParamS32FromId(1);
    }
    {
        cGUIInstNull* inst_null_list = nullptr;
        owner.getCastInstance(inst_null_list, 11);
        if (inst_null_list != nullptr) {
            for (u32 i = 0; i < CATEGORY_ITEM_NUM_MAX; i++) {
                cCategoryItem& item = items[i];
                item.setup(owner, inst_null_list);
                mScrollList.addItem(&item);
            }
            cGUIUtility::setVisible(inst_null_list, false);
            cGUIUtility::setExecute(inst_null_list, false);
        }
    }
    reset(0);
}

__attribute__((weak)) void uGUIKeyConfig::cKeyList::setup(uGUIKeyConfig& owner, uGUIKeyConfig::KeySettingItems& keySettingItems) {
    DDON_STUB("uGUIKeyConfig::cKeyList::setup")
    /* stub */
}

void uGUIKeyConfig::cButtons::setup(uGUIKeyConfig& owner) {
    struct ButtonParam {
        u32 mInstId;
        MT_CTSTR mString;
    };
    const ButtonParam button_params[] = {
        {86, owner.getGMDMsg(3, 0)},
        {199, owner.getGMDMsg(14, 0)},
        {200, owner.getGMDMsg(13, 0)},
        {183, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 50)},
    };
    for (u32 i = 0; i < BUTTON_NUM; i++) {
        const ButtonParam& button_param = button_params[i];
        cGUIInstAnimation* inst_msg_btn;
        inst_msg_btn = static_cast<cGUIInstAnimation*>(owner.getInstance(button_param.mInstId, false));
        if (inst_msg_btn != nullptr) {
            uGUIBase::cReferenceUIButton& button = mArray[i];
            button.setup(&owner, inst_msg_btn, button_param.mString, -1.0f);
        }
    }
    mArray[BUTTON_UNDO].setEnable(false);
}

void uGUIKeyConfig::setupRefrences() {
    getCastInstance(mpINST_msg_txtguide, 198);
    cGUIUtility::setVisible(mpINST_msg_txtguide, false);
    mCloseButton.setup(this, getInstance(58, false), static_cast<uGUIBase::cReferenceUICloseBtn::CloseFunc>(&uGUIKeyConfig::evCtrlClose));
    mButtonGuide.setup(this, getInstance(113, false), 0.0f);
    const uGUIBase::cReferenceUIBtnGuide::stGuideBtnData button_guide_datas[1] = { uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_SUBMENU_RL) };
    for (u32 i = 0; i < 1; ++i) {
        mButtonGuideDatas[i] = button_guide_datas[i];
    }
    mButtonGuide.setGuideTable(mButtonGuideDatas.data());
    cGUIInstAnimation* inst_msg_tip;
    getCastInstance(inst_msg_tip, 195);
    if (inst_msg_tip != nullptr) {
        cGUIUtility::setSequenceId(inst_msg_tip, 1000000, false);
        mToolTip.setup(this, inst_msg_tip, nullptr);
        mToolTip.setVisible(false);
    }
    cGUIInstAnimation* inst_msg_pulldown;
    getCastInstance(inst_msg_pulldown, 187);
    cGUIInstAnimation* inst_mask_pulldown;
    getCastInstance(inst_mask_pulldown, 191);
    cGUIInstAnimation* inst_window00;
    getCastInstance(inst_window00, 189);
    cGUIInstAnimation* inst_cursor000;
    getCastInstance(inst_cursor000, 178);
    cGUIInstAnimation* inst_mask_pulldownlist;
    getCastInstance(inst_mask_pulldownlist, 190);
    cGUIInstAnimation* inst_msg_list;
    getCastInstance(inst_msg_list, 188);
    cGUIInstNull* inst_null_pull_scroll;
    getCastInstance(inst_null_pull_scroll, 192);
    cGUIInstNull* inst_null_scroll01;
    getCastInstance(inst_null_scroll01, 193);
    cGUIInstAnimation* inst_scr_bar;
    getCastInstance(inst_scr_bar, 179);
    if (inst_msg_pulldown && inst_mask_pulldown && inst_window00 && inst_cursor000 && inst_mask_pulldownlist && inst_msg_list && inst_null_pull_scroll && inst_null_scroll01 && inst_scr_bar) {
        mPulldown.setup(this, inst_msg_pulldown, inst_mask_pulldown, inst_window00, inst_cursor000, inst_mask_pulldownlist, inst_msg_list, inst_null_pull_scroll, inst_null_scroll01, inst_scr_bar, 0.0f, 7);
        for (u32 i = 0; i < 2; ++i) {
            const u32 sort_type_msg_id = 7 + i * 2;
            const MT_CTSTR sort_type_msg = getGMDMsg(sort_type_msg_id, 0);
            mPulldown.addMessage(sort_type_msg, true);
        }
        mPulldown.setVisibleSize(2);
    }
}

void uGUIKeyConfig::setupControls() {
    mControlMgr.setup(this);
    mControlMgr.offChildPosTransfar();
    mControlMgr.addControl(cGUIControlMgr::KIND_HLIST, CONTROL_ID_BASE, CONTROL_CATEGORY_DEFAULT, 1, 0);
    mControlMgr.setEvent(CONTROL_ID_BASE, &uGUIKeyConfig::evCtrlDecide, nGUIExt::TRG_DECIDE, this);
    mControlMgr.setEvent(CONTROL_ID_BASE, &uGUIKeyConfig::evCtrlCancel, nGUIExt::TRG_CANCEL, this);
    mControlMgr.setEvent(CONTROL_ID_BASE, &uGUIKeyConfig::evCtrlSubMenuKeyList, nGUIExt::TRG_CHKOUT, this);
    mControlMgr.addControl(cGUIControlMgr::KIND_VLIST, CONTROL_ID_LAYOUT, CONTROL_CATEGORY_DEFAULT, LAYOUT_NUM, LAYOUT_PULLDOWN);
    mControlMgr.setEvent(CONTROL_ID_LAYOUT, &uGUIKeyConfig::evCtrlLayoutMove, nGUIExt::TRG_UP, this);
    mControlMgr.setEvent(CONTROL_ID_LAYOUT, &uGUIKeyConfig::evCtrlLayoutMove, nGUIExt::TRG_DOWN, this);
    mControlMgr.setEvent(CONTROL_ID_LAYOUT, &uGUIKeyConfig::evCtrlLayoutClick, nGUIExt::MOUSE_LCLICK, this);
    mControlMgr.setEvent(CONTROL_ID_LAYOUT, &uGUIKeyConfig::evCtrlLayoutClick, nGUIExt::MOUSE_MCLICK, this);
    {
        cControl* const control = mControlMgr.getControl(CONTROL_ID_LAYOUT);
        if (control != nullptr) {
            mPulldown.addMouseTouchList(control, LAYOUT_PULLDOWN, -1, true);
        }
    }
    mControlMgr.addChildControl(CONTROL_ID_LAYOUT, LAYOUT_BUTTON, 0, cGUIControlMgr::KIND_HLIST, CONTROL_ID_BUTTON, BUTTON_NUM, BUTTON_CLOSE);
    mControlMgr.setEvent(CONTROL_ID_BUTTON, &uGUIKeyConfig::evCtrlButtonMove, nGUIExt::TRG_LEFT, this);
    mControlMgr.setEvent(CONTROL_ID_BUTTON, &uGUIKeyConfig::evCtrlButtonMove, nGUIExt::TRG_RIGHT, this);
    mControlMgr.setEvent(CONTROL_ID_BUTTON, &uGUIKeyConfig::evCtrlButtonClick, nGUIExt::MOUSE_LCLICK, this);
    mControlMgr.setEvent(CONTROL_ID_BUTTON, &uGUIKeyConfig::evCtrlButtonClick, nGUIExt::MOUSE_MCLICK, this);
    {
        cControl* const control = mControlMgr.getControl(CONTROL_ID_BUTTON);
        if (control != nullptr) {
            for (u32 button_id = 0; button_id < BUTTON_NUM; button_id++) {
                mButtons.addMouseTouchList(button_id, control);
            }
        }
    }
}

void uGUIKeyConfig::onMoveInput() {
    mControlMgr.offAllFocus();
    if (mPulldown.isWakeup()) {
        mPulldown.execute();
        return;
    }
    switch (mMode) {
    case MODE_INPUT:
        moveInputKey();
        return;
    case MODE_WAIT:
        moveWait();
        return;
    }
    mControlMgr.setCategoryFocus(CONTROL_CATEGORY_DEFAULT, true);
    const ControlModeParam control_mode_params[] = {
        { CONTROL_ID_CATEGORY, MODE_LEFT },
        { CONTROL_ID_LAYOUT, MODE_RIGHT },
        { CONTROL_ID_PULLDOWN, MODE_RIGHT },
        { CONTROL_ID_KEY_LIST, MODE_RIGHT },
        { CONTROL_ID_BUTTON, MODE_RIGHT },
    };
    for (u32 i = 0; i < 5; i++) {
        const ControlModeParam& control_mode_param = control_mode_params[i];
        cControl* const control = mControlMgr.getControl(control_mode_param.mControlId);
        if (control == nullptr) {
            continue;
        }
        if (mMode == control_mode_param.mMode) {
            control->clrCtrlF(8);
        } else {
            control->orCtrlF(8);
        }
    }
    mControlMgr.moveInput();
    mCloseButton.execute();
}

__attribute__((weak)) void uGUIKeyConfig::moveInputKey() {
    DDON_STUB("uGUIKeyConfig::moveInputKey")
    /* stub */
}

void uGUIKeyConfig::onMoveEvent() {
    if (mPulldown.isWakeup()) {
        mPulldown.moveEvent();
        if (mPulldown.isDecide()) {
            if (mInputEventHandler != nullptr) {
                const nGUIKeyConfig::SORT_TYPE sort_type = getSortType();
                mInputEventHandler->onChangeSortType(*this, sort_type);
            }
        }
    } else {
        mCategoryList.moveEvent();
        mKeyList.moveEvent();
        const u32 input_event_id = getInputEvent();
        switch (input_event_id) {
        case INPUTEVENT_CLOSE:
            evClose();
            break;
        case INPUTEVENT_DECIDE:
            evDecide();
            break;
        case INPUTEVENT_CANCEL:
            evCancel();
            break;
        case INPUTEVENT_SUBMENU_KEY_LIST:
            evSubMenuKeyList();
            break;
        case INPUTEVENT_LAYOUT_MOVE_TO_KEY_LIST_TOP:
            evLayoutMoveToKeyListTop();
            break;
        case INPUTEVENT_LAYOUT_MOVE_TO_KEY_LIST_BOTTOM:
            evLayoutMoveToKeyListBottom();
            break;
        case INPUTEVENT_SCROLLLIST_UP:
        case INPUTEVENT_SCROLLLIST_DOWN:
        case INPUTEVENT_SCROLLLIST_LEFT:
        case INPUTEVENT_SCROLLLIST_RIGHT:
        case INPUTEVENT_SCROLLLIST_MOUSE_SELECT:
            evScrollListMoveCursor();
            break;
        case INPUTEVENT_SCROLLLIST_MOUSE_DECIDE:
            evScrollListMoveCursor();
            evDecide();
            break;
        }
    }
}

void uGUIKeyConfig::evDecide() {
    if (mMode == MODE_LEFT) {
        setMode(MODE_RIGHT);
        mControlMgr.setCurrentPos(CONTROL_ID_LAYOUT, LAYOUT_KEY_LIST);
    } else if (mMode == MODE_RIGHT) {
        const s32 layout_index = mControlMgr.getCurrentPos(CONTROL_ID_LAYOUT);
        switch (layout_index) {
        case LAYOUT_PULLDOWN:
            mPulldown.wakeup();
            break;
        case LAYOUT_KEY_LIST: {
            const nGUIKeyConfig::KEY_STATE key_state = mKeyList.getState();
            if (key_state == nGUIKeyConfig::KEY_STATE_POSSIBLE_OK || key_state == nGUIKeyConfig::KEY_STATE_POSSIBLE_NG || key_state == nGUIKeyConfig::KEY_STATE_POSSIBLE_OK_DIFFERED_FROM_CURRENT || key_state == nGUIKeyConfig::KEY_STATE_POSSIBLE_OK_DIFFERED_FROM_DEFAULT) {
                startInputKey();
            } else {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getGMDMsg(6, 0), 1, nullptr, nullptr, 0, 0, true);
            }
            break;
        }
        case LAYOUT_BUTTON: {
            const s32 button_index = mControlMgr.getCurrentPos(CONTROL_ID_BUTTON);
            switch (button_index) {
            case BUTTON_INITIALIZE:
                if (mInputEventHandler != nullptr) {
                    const u32 category_list_index = getCategoryListIndex();
                    mInputEventHandler->onInitialize(*this, category_list_index);
                }
                break;
            case BUTTON_BLANK_ALL:
                if (mInputEventHandler != nullptr) {
                    const u32 category_list_index = getCategoryListIndex();
                    mInputEventHandler->onBlankAll(*this, category_list_index);
                }
                break;
            case BUTTON_UNDO: {
                const u32 category_list_index = getCategoryListIndex();
                KeyHistoryParam key_history_param;
                KeyHistory& key_history = mKeyHistorys[category_list_index];
                if (key_history.pop(key_history_param)) {
                    const u32 key_list_index = key_history_param.mKeyListIndex;
                    nGUIKeyConfig::Key key = key_history_param.mKey;
                    mKeyList.setKey(key_list_index, key);
                    if (mInputEventHandler != nullptr) {
                        mInputEventHandler->onUndo(*this, category_list_index, key_list_index, key);
                    }
                }
                break;
            }
            case BUTTON_CLOSE:
                if (mInputEventHandler != nullptr) {
                    mInputEventHandler->onClose(*this);
                }
                break;
            default:
                break;
            }
            break;
        }
        default:
            break;
        }
    }
}

void uGUIKeyConfig::onShow() {
    cGUIInstNull* const inst_null_all = getInstNullDesign();
    if (inst_null_all == nullptr) {
        return;
    }
    inst_null_all->setVisible(true);
    inst_null_all->setExecute(true);
}

void uGUIKeyConfig::onHide() {
    cGUIInstNull* const inst_null_all = getInstNullDesign();
    if (inst_null_all == nullptr) {
        return;
    }
    inst_null_all->setVisible(false);
    inst_null_all->setExecute(false);
}

void uGUIKeyConfig::onUpdateShow() {
    if (mMode == MODE_INPUT) {
        if (!mIsWindowActive) {
            cancelInputKey();
        }
    }
    
    updateButtonGuide();
    updateFocus();
    updateRefrences();
    
    const f32 delta_time = getDeltaTime();
    mCategoryList.update(delta_time);
    mKeyList.update(delta_time);
    
    updateToolTip();
}

void uGUIKeyConfig::updateFocus() {
    bool is_focus_category_list = false;
    bool is_focus_key_list = false;
    for (u32 i = 0; i < mRefrenceUIArray.length(); i++) {
        mRefrenceUIArray[i]->setFocus(false);
    }
    switch (mMode) {
    case MODE_LEFT:
        is_focus_category_list = true;
        break;
    case MODE_RIGHT: {
        const LAYOUT_INDEX layout_index = static_cast<LAYOUT_INDEX>(mControlMgr.getCurrentPos(CONTROL_ID_LAYOUT));
        switch (layout_index) {
        case LAYOUT_PULLDOWN:
            mPulldown.uGUIBase::cReferenceUIPullDown::setFocus(true);
            break;
        case LAYOUT_KEY_LIST:
            is_focus_key_list = true;
            break;
        case LAYOUT_BUTTON: {
            const u32 button_index = static_cast<u32>(mControlMgr.getCurrentPos(CONTROL_ID_BUTTON));
            mButtons.setFocus(button_index, true);
            break;
        }
        default:
            break;
        }
        break;
    }
    case MODE_INPUT:
    case MODE_WAIT:
        is_focus_key_list = true;
        break;
    default:
        break;
    }
    mCategoryList.setFocus(is_focus_category_list);
    mKeyList.setFocus(is_focus_key_list);
    const u32 category_list_index = getCategoryListIndex();
    const KeyHistory& key_history = mKeyHistorys[category_list_index];
    const bool is_enable_undo = key_history.getNum() != 0;
    mButtons.setEnable(BUTTON_UNDO, is_enable_undo);
}

void uGUIKeyConfig::updateToolTip() {
    bool is_visible_tool_tip = false;
    if (mKeyList.isFocus()) {
        MtVector2 tmp;
        if (mKeyList.getToolTipPos(tmp)) {
            if (mMode == MODE_RIGHT) {
                const s32 overlap_serial_number = mKeyList.getOverlapSerialNumber();
                if (overlap_serial_number != -1) {
                    MtStringEx<16> tmp_num;
                    tmp_num.format("%d", overlap_serial_number);
                    MtStringEx<256> tmp_msg;
                    tmp_msg.format(getGMDMsg(10, 0), tmp_num.ptr());
                    mToolTip.setMessage(tmp_msg.ptr());
                    is_visible_tool_tip = true;
                }
            } else if (mMode == MODE_INPUT) {
                const u32 option = mKeyList.getOption();
                if (option & 1) {
                    mToolTip.setMessage(getGMDMsg(11, 0));
                    is_visible_tool_tip = true;
                }
            }
            if (is_visible_tool_tip) {
                const f32 w = mToolTip.getMessageWidth();
                const f32 h = mToolTip.getMessageHeight();
                mToolTip.setPositionX(tmp.x - w * 0.5f);
                mToolTip.setPositionY(tmp.y - h * 0.5f);
            }
        }
    }
    mToolTip.setVisible(is_visible_tool_tip);
}

u32 uGUIKeyConfig::evCtrlClose(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIKeyConfig::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIKeyConfig::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUIKeyConfig::evCtrlSubMenuKeyList(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

u32 uGUIKeyConfig::evCtrlLayoutMove(cControl::Message* msg) {
    if (msg != nullptr) {
        const s32 old_layout_index = mControlMgr.getOldPos(2u);
        const s32 current_layout_index = mControlMgr.getCurrentPos(2u);
        if (old_layout_index != current_layout_index) {
            if (current_layout_index == 1) {
                if (msg->reason == nGUIExt::TRG_DOWN) {
                    setInputEvent(71u);
                } else {
                    if (msg->reason == nGUIExt::BTN_START) {
                        setInputEvent(72u);
                    } else {
                        setInputEvent(70u);
                    }
                }
            } else {
                setInputEvent(70u);
            }
        } else {
            setInputEvent(70u);
        }
        return 0;
    } else {
        setInputEvent(70u);
        return 0;
    }
}

u32 uGUIKeyConfig::evCtrlLayoutClick(cControl::Message* msg) {
    if (msg != nullptr) {
        if (static_cast<unsigned int>(msg->reason - 37) <= 1) {
            setMode(MODE_RIGHT);
            if (msg->reason != nGUIExt::MOUSE_LCLICK) {
                setInputEvent(70u);
            } else {
                setInputEvent(67u);
            }
        } else {
            setInputEvent(70u);
        }
    } else {
        setInputEvent(70u);
    }
    return 0;
}

u32 uGUIKeyConfig::evCtrlButtonMove(cControl::Message* msg) {
    setInputEvent(73u);
    return 0;
}

u32 uGUIKeyConfig::evCtrlButtonClick(cControl::Message* msg) {
    if (msg != nullptr) {
        if (static_cast<unsigned int>(msg->reason - 37) <= 1) {
            const s32 click_vol = msg->click_vol;
            if (click_vol > -1) {
                const s32 layout_index = mControlMgr.getCurrentPos(2u);
                if (click_vol != layout_index) {
                    mControlMgr.setCurrentPos(2u, click_vol);
                }
                setMode(MODE_RIGHT);
                if (msg->reason != nGUIExt::MOUSE_LCLICK) {
                    setInputEvent(73u);
                } else {
                    setInputEvent(67u);
                }
                return 0;
            } else {
                setMode(MODE_RIGHT);
                if (msg->reason != nGUIExt::MOUSE_LCLICK) {
                    setInputEvent(73u);
                } else {
                    setInputEvent(67u);
                }
                return 0;
            }
        } else {
            setInputEvent(73u);
            return 0;
        }
    } else {
        setInputEvent(73u);
        return 0;
    }
}

void uGUIKeyConfig::setMode(uGUIKeyConfig::MODE mode) {
    if (mMode != mode) {
        if (mMode == MODE_INPUT) {
            static_cast<sGUIExt*>(sGUI::getInstance())->clearSpUIF(sGUIExt::SPUIF_KEYCONFIG_INPUT);
            mKeyList.setIsInput(false);
            cGUIUtility::setVisible(mpINST_msg_txtguide, false);
        }
        if (mode == MODE_INPUT) {
            static_cast<sGUIExt*>(sGUI::getInstance())->setSpUIF(sGUIExt::SPUIF_KEYCONFIG_INPUT);
            mKeyList.setIsInput(true);
            cGUIUtility::setVisible(mpINST_msg_txtguide, true);
            mBackupKey = mKeyList.getKey();
            mTriggerKey.setBlank();
        }
        mMode = mode;
    }
}

u32 uGUIKeyConfig::evCtrlScrollListKeyMouseOver(cControl::Message* msg) {
    if (mMode == MODE_RIGHT) {
        if (mControlMgr.getCurrentPos(2u) != 1) {
            mControlMgr.setCurrentPos(2u, 1);
        }
        if (msg->pSender != nullptr) {
            msg->pSender->setCurrentPos(msg->mouse_hit_id, false);
        }
        mKeyList.mScrollList.mIsInputEvent = true;
        mKeyList.mScrollList.mClickVol = msg->click_vol;
        setInputEvent(13u);
    }
    return 0;
}

void uGUIKeyConfig::showCategoryListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    cCategoryItem* const item = static_cast<cCategoryItem*>(pItemBase);
    cCategoryInfo* const info = static_cast<cCategoryInfo*>(pInfoBase);
    if (item != nullptr && info != nullptr) {
        item->show(*info);
    }
}

void uGUIKeyConfig::cCategoryItem::show(uGUIKeyConfig::cCategoryInfo& info) {
    const MT_CTSTR name = info.getName();
    setName(name);
    const nGUIKeyConfig::CATEGORY_STATE state = info.getState();
    setState(state);
    cGUIUtility::setPosY(mpINST_Null_list, info.mTopPos);
    cGUIUtility::setVisible(mpINST_Null_list, true);
}

void uGUIKeyConfig::hideCategoryListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cCategoryItem* const item = static_cast<cCategoryItem*>(pItemBase);
    if (item->mpOBJ_msg_list_m_txt != nullptr) {
        item->mpOBJ_msg_list_m_txt->clearMessage();
    }
    if (item->mpINST_Null_list == nullptr) {
        return;
    }
    item->mpINST_Null_list->setVisible(false);
}

void uGUIKeyConfig::showKeyListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    cKeyItem* const item = static_cast<cKeyItem*>(pItemBase);
    if (item && pInfoBase) {
        item->show(static_cast<cKeyInfo*>(pInfoBase));
    }
}

void uGUIKeyConfig::hideKeyListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    cKeyItem* const item = static_cast<cKeyItem*>(pItemBase);
    if (item) {
        item->hide();
    }
}

void uGUIKeyConfig::cList::reset(s32 currentPos) {
    applyFocusToScrollList(mIsFocus);
    mScrollList.setupList(mMaskHeight, mMaskHeight, 0.0f, mMaskHeight, currentPos, 0.0f, true);
}

void uGUIKeyConfig::cList::applyFocusToScrollList(bool isFocus) {
    mScrollList.mIsDecide = !isFocus;
    mScrollList.setListFocus(false);
    if (mScrollList.mpOwner != nullptr) {
        u32 t0 = mScrollList.mpOwner->getBasePointerPriority();
        mScrollList.mIsAutoDispPointer = isFocus;
        mScrollList.mPointerPrio = t0;
    } else {
        mScrollList.mIsAutoDispPointer = isFocus;
        mScrollList.mPointerPrio = 10;
    }
}

MtObject* uGUIKeyConfig::cCategoryInfo::MyDTI::newInstance() const {
    return new (16u) uGUIKeyConfig::cCategoryInfo;
}

MtObject* uGUIKeyConfig::cCategoryItem::MyDTI::newInstance() const {
    return new (16u) uGUIKeyConfig::cCategoryItem;
}

void uGUIKeyConfig::cCategoryItem::setup(uGUIKeyConfig& owner, cGUIInstNull* inst_null_list) {
    if (inst_null_list == nullptr) {
        return;
    }
    cGUIInstNull* inst_copy = static_cast<cGUIInstNull*>(owner.ManageDuplicate(static_cast<cGUIInstance*>(inst_null_list), inst_null_list->getParent()));
    if (inst_copy == nullptr) {
        return;
    }
    mpINST_Null_list = inst_copy;
    cGUIInstAnimation* inst_msg_list = static_cast<cGUIInstAnimation*>(inst_copy->getDuplicateInstanceFromId(7u));
    if (inst_msg_list != nullptr) {
        mpInstFocus = inst_msg_list;
        mpInstMouseCollision = static_cast<cGUIInstance*>(inst_msg_list);
        cGUIObject* t0 = owner.getObjectFromId(static_cast<cGUIInstance*>(inst_msg_list), 2u);
        if ((mpOBJ_msg_list_m_txt = static_cast<cGUIObjMessage*>(t0)) != nullptr) {
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 296) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 296)) & 247;
            cGUIObject* t1 = owner.getObjectFromId(static_cast<cGUIInstance*>(inst_msg_list), 3u);
            if (t1 != nullptr) {
                mpObjMouseCollision = t1;
                cGUIInstance* t2 = inst_copy->getDuplicateInstanceFromId(148u);
                if (t2 != nullptr) {
                    mpOBJ_fix_check_f_check = static_cast<cGUIObjTexture*>(owner.getObjectFromId(t2, 2u));
                }
            } else {
                cGUIInstance* t2 = inst_copy->getDuplicateInstanceFromId(148u);
                if (t2 != nullptr) {
                    mpOBJ_fix_check_f_check = static_cast<cGUIObjTexture*>(owner.getObjectFromId(t2, 2u));
                }
            }
        } else {
            cGUIObject* t1 = owner.getObjectFromId(static_cast<cGUIInstance*>(inst_msg_list), 3u);
            if (t1 != nullptr) {
                mpObjMouseCollision = t1;
                cGUIInstance* t2 = inst_copy->getDuplicateInstanceFromId(148u);
                if (t2 != nullptr) {
                    mpOBJ_fix_check_f_check = static_cast<cGUIObjTexture*>(owner.getObjectFromId(t2, 2u));
                }
            } else {
                cGUIInstance* t2 = inst_copy->getDuplicateInstanceFromId(148u);
                if (t2 != nullptr) {
                    mpOBJ_fix_check_f_check = static_cast<cGUIObjTexture*>(owner.getObjectFromId(t2, 2u));
                }
            }
        }
    } else {
        cGUIInstance* t2 = inst_copy->getDuplicateInstanceFromId(148u);
        if (t2 != nullptr) {
            mpOBJ_fix_check_f_check = static_cast<cGUIObjTexture*>(owner.getObjectFromId(t2, 2u));
        }
    }
}

void uGUIKeyConfig::cCategoryList::applyFocusToScrollList(bool isFocus) {
    mScrollList.setFocusCursor(isFocus);
    mScrollList.mIsDecide = !isFocus;
    mScrollList.setListFocus(false);
    if (mScrollList.mpOwner != nullptr) {
        u32 t0 = mScrollList.mpOwner->getBasePointerPriority();
        mScrollList.mIsAutoDispPointer = isFocus;
        mScrollList.mPointerPrio = t0;
    } else {
        mScrollList.mIsAutoDispPointer = isFocus;
        mScrollList.mPointerPrio = 10;
    }
}

MtObject* uGUIKeyConfig::cKeyInfo::MyDTI::newInstance() const {
    uGUIKeyConfig::cKeyInfo* t1 = static_cast<uGUIKeyConfig::cKeyInfo*>(
        MtMemoryAllocator::getAllocator(uGUIKeyConfig::cKeyInfo::DTI)->memAlloc(
            sizeof(uGUIKeyConfig::cKeyInfo), 16u, uGUIKeyConfig::cKeyInfo::DTI.getID()));
    t1->mIsMouseCheck = false;
    t1->mItemType = 0;
    t1->mIsVisible = false;
    t1->mMouseTopPos = 0.0f;
    t1->mMouseBottomPos = 0.0f;
    t1->mTopPos = 0.0f;
    t1->mBottomPos = 0.0f;
    t1->mpItem = nullptr;
    t1->mIsCheckScroll = true;
    t1->mIsDisable = false;
    new (t1) uGUIKeyConfig::cKeyInfo(*t1);
    return t1;
}

MtObject* uGUIKeyConfig::cKeyItem::MyDTI::newInstance() const {
    return nullptr;
}

MtObject* uGUIKeyConfig::cKeySettingInfo::MyDTI::newInstance() const {
    return new (16u) uGUIKeyConfig::cKeySettingInfo;
}

void uGUIKeyConfig::cKeySettingInfo::addMouseTouchList(cControl* control, s32 pos) {
    if (mpItem == nullptr) {
        return;
    }
    if (control == nullptr) {
        return;
    }
    control->addMouseTouchListLight(mpItem->mpInstMouseCollision, mpItem->mpObjMouseCollision, pos, 1);
}

MtObject* uGUIKeyConfig::cKeySettingItem::MyDTI::newInstance() const {
    return new (16u) uGUIKeyConfig::cKeySettingItem;
}

void uGUIKeyConfig::cKeySettingItem::setup(uGUIKeyConfig& owner, cGUIInstNull* inst_null) {
    if (inst_null == nullptr) {
        return;
    }
    cGUIInstNull* inst_copy = static_cast<cGUIInstNull*>(owner.ManageDuplicate(static_cast<cGUIInstance*>(inst_null), inst_null->getParent()));
    if (inst_copy == nullptr) {
        return;
    }
    mpINST_Null_keylist = inst_copy;
    cGUIInstance* t0 = inst_copy->getDuplicateInstanceFromId(154u);
    if (t0 != nullptr) {
        mpOBJ_msg_number_m_number = static_cast<cGUIObjMessage*>(owner.getObjectFromId(t0, 3u));
        cGUIInstance* t1 = inst_copy->getDuplicateInstanceFromId(151u);
        if (t1 != nullptr) {
            mpOBJ_msg_key_detail_m_key_detail = static_cast<cGUIObjMessage*>(owner.getObjectFromId(t1, 10u));
            cGUIInstance* t2 = inst_copy->getDuplicateInstanceFromId(152u);
            if (t2 != nullptr) {
                mpInstFocus = static_cast<cGUIInstAnimation*>(t2);
                mDefaultSeqID = 1;
                mFocusSeqID = 5;
                mSelectSeqID = 1;
                mDisableSeqID = 1;
                mpInstMouseCollision = t2;
                mpINST_msg_fix_key_icon = static_cast<cGUIInstAnimation*>(t2);
                mpOBJ_msg_fix_key_icon_m_key = static_cast<cGUIObjMessage*>(owner.getObjectFromId(t2, 16u));
                mpOBJ_msg_fix_key_icon_f_basecolor = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t2, 13u));
                cGUIObject* t3 = owner.getObjectFromId(t2, 25u);
                if (t3 != nullptr) {
                    mpObjMouseCollision = t3;
                    cGUIInstance* t4 = inst_copy->getDuplicateInstanceFromId(185u);
                    if (t4 != nullptr) {
                        mpOBJ_msg_fix_keycategory_f_base_frame = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t4, 16u));
                        mpOBJ_msg_fix_keycategory_f_base = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t4, 15u));
                        mpOBJ_msg_fix_keycategory_m_keycategory = static_cast<cGUIObjMessage*>(owner.getObjectFromId(t4, 3u));
                    }
                    mpINST_Null_tip = static_cast<cGUIInstNull*>(inst_copy->getDuplicateInstanceFromId(196u));
                    mpInstPointerTarget = inst_copy->getDuplicateInstanceFromId(180u);
                } else {
                    cGUIInstance* t4 = inst_copy->getDuplicateInstanceFromId(185u);
                    if (t4 != nullptr) {
                        mpOBJ_msg_fix_keycategory_f_base_frame = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t4, 16u));
                        mpOBJ_msg_fix_keycategory_f_base = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t4, 15u));
                        mpOBJ_msg_fix_keycategory_m_keycategory = static_cast<cGUIObjMessage*>(owner.getObjectFromId(t4, 3u));
                    }
                    mpINST_Null_tip = static_cast<cGUIInstNull*>(inst_copy->getDuplicateInstanceFromId(196u));
                    mpInstPointerTarget = inst_copy->getDuplicateInstanceFromId(180u);
                }
            } else {
                cGUIInstance* t4 = inst_copy->getDuplicateInstanceFromId(185u);
                if (t4 != nullptr) {
                    mpOBJ_msg_fix_keycategory_f_base_frame = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t4, 16u));
                    mpOBJ_msg_fix_keycategory_f_base = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t4, 15u));
                    mpOBJ_msg_fix_keycategory_m_keycategory = static_cast<cGUIObjMessage*>(owner.getObjectFromId(t4, 3u));
                }
                mpINST_Null_tip = static_cast<cGUIInstNull*>(inst_copy->getDuplicateInstanceFromId(196u));
                mpInstPointerTarget = inst_copy->getDuplicateInstanceFromId(180u);
            }
        } else {
            cGUIInstance* t2 = inst_copy->getDuplicateInstanceFromId(152u);
            if (t2 != nullptr) {
                mpInstFocus = static_cast<cGUIInstAnimation*>(t2);
                mDefaultSeqID = 1;
                mFocusSeqID = 5;
                mSelectSeqID = 1;
                mDisableSeqID = 1;
                mpInstMouseCollision = t2;
                mpINST_msg_fix_key_icon = static_cast<cGUIInstAnimation*>(t2);
                mpOBJ_msg_fix_key_icon_m_key = static_cast<cGUIObjMessage*>(owner.getObjectFromId(t2, 16u));
                mpOBJ_msg_fix_key_icon_f_basecolor = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t2, 13u));
                cGUIObject* t3 = owner.getObjectFromId(t2, 25u);
                if (t3 != nullptr) {
                    mpObjMouseCollision = t3;
                    cGUIInstance* t4 = inst_copy->getDuplicateInstanceFromId(185u);
                    if (t4 != nullptr) {
                        mpOBJ_msg_fix_keycategory_f_base_frame = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t4, 16u));
                        mpOBJ_msg_fix_keycategory_f_base = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t4, 15u));
                        mpOBJ_msg_fix_keycategory_m_keycategory = static_cast<cGUIObjMessage*>(owner.getObjectFromId(t4, 3u));
                    }
                    mpINST_Null_tip = static_cast<cGUIInstNull*>(inst_copy->getDuplicateInstanceFromId(196u));
                    mpInstPointerTarget = inst_copy->getDuplicateInstanceFromId(180u);
                } else {
                    cGUIInstance* t4 = inst_copy->getDuplicateInstanceFromId(185u);
                    if (t4 != nullptr) {
                        mpOBJ_msg_fix_keycategory_f_base_frame = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t4, 16u));
                        mpOBJ_msg_fix_keycategory_f_base = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t4, 15u));
                        mpOBJ_msg_fix_keycategory_m_keycategory = static_cast<cGUIObjMessage*>(owner.getObjectFromId(t4, 3u));
                    }
                    mpINST_Null_tip = static_cast<cGUIInstNull*>(inst_copy->getDuplicateInstanceFromId(196u));
                    mpInstPointerTarget = inst_copy->getDuplicateInstanceFromId(180u);
                }
            } else {
                cGUIInstance* t4 = inst_copy->getDuplicateInstanceFromId(185u);
                if (t4 != nullptr) {
                    mpOBJ_msg_fix_keycategory_f_base_frame = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t4, 16u));
                    mpOBJ_msg_fix_keycategory_f_base = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t4, 15u));
                    mpOBJ_msg_fix_keycategory_m_keycategory = static_cast<cGUIObjMessage*>(owner.getObjectFromId(t4, 3u));
                }
                mpINST_Null_tip = static_cast<cGUIInstNull*>(inst_copy->getDuplicateInstanceFromId(196u));
                mpInstPointerTarget = inst_copy->getDuplicateInstanceFromId(180u);
            }
        }
    } else {
        cGUIInstance* t1 = inst_copy->getDuplicateInstanceFromId(151u);
        if (t1 != nullptr) {
            mpOBJ_msg_key_detail_m_key_detail = static_cast<cGUIObjMessage*>(owner.getObjectFromId(t1, 10u));
            cGUIInstance* t2 = inst_copy->getDuplicateInstanceFromId(152u);
            if (t2 != nullptr) {
                mpInstFocus = static_cast<cGUIInstAnimation*>(t2);
                mDefaultSeqID = 1;
                mFocusSeqID = 5;
                mSelectSeqID = 1;
                mDisableSeqID = 1;
                mpInstMouseCollision = t2;
                mpINST_msg_fix_key_icon = static_cast<cGUIInstAnimation*>(t2);
                mpOBJ_msg_fix_key_icon_m_key = static_cast<cGUIObjMessage*>(owner.getObjectFromId(t2, 16u));
                mpOBJ_msg_fix_key_icon_f_basecolor = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t2, 13u));
                cGUIObject* t3 = owner.getObjectFromId(t2, 25u);
                if (t3 != nullptr) {
                    mpObjMouseCollision = t3;
                    cGUIInstance* t4 = inst_copy->getDuplicateInstanceFromId(185u);
                    if (t4 != nullptr) {
                        mpOBJ_msg_fix_keycategory_f_base_frame = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t4, 16u));
                        mpOBJ_msg_fix_keycategory_f_base = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t4, 15u));
                        mpOBJ_msg_fix_keycategory_m_keycategory = static_cast<cGUIObjMessage*>(owner.getObjectFromId(t4, 3u));
                    }
                    mpINST_Null_tip = static_cast<cGUIInstNull*>(inst_copy->getDuplicateInstanceFromId(196u));
                    mpInstPointerTarget = inst_copy->getDuplicateInstanceFromId(180u);
                } else {
                    cGUIInstance* t4 = inst_copy->getDuplicateInstanceFromId(185u);
                    if (t4 != nullptr) {
                        mpOBJ_msg_fix_keycategory_f_base_frame = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t4, 16u));
                        mpOBJ_msg_fix_keycategory_f_base = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t4, 15u));
                        mpOBJ_msg_fix_keycategory_m_keycategory = static_cast<cGUIObjMessage*>(owner.getObjectFromId(t4, 3u));
                    }
                    mpINST_Null_tip = static_cast<cGUIInstNull*>(inst_copy->getDuplicateInstanceFromId(196u));
                    mpInstPointerTarget = inst_copy->getDuplicateInstanceFromId(180u);
                }
            } else {
                cGUIInstance* t4 = inst_copy->getDuplicateInstanceFromId(185u);
                if (t4 != nullptr) {
                    mpOBJ_msg_fix_keycategory_f_base_frame = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t4, 16u));
                    mpOBJ_msg_fix_keycategory_f_base = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t4, 15u));
                    mpOBJ_msg_fix_keycategory_m_keycategory = static_cast<cGUIObjMessage*>(owner.getObjectFromId(t4, 3u));
                }
                mpINST_Null_tip = static_cast<cGUIInstNull*>(inst_copy->getDuplicateInstanceFromId(196u));
                mpInstPointerTarget = inst_copy->getDuplicateInstanceFromId(180u);
            }
        } else {
            cGUIInstance* t2 = inst_copy->getDuplicateInstanceFromId(152u);
            if (t2 != nullptr) {
                mpInstFocus = static_cast<cGUIInstAnimation*>(t2);
                mDefaultSeqID = 1;
                mFocusSeqID = 5;
                mSelectSeqID = 1;
                mDisableSeqID = 1;
                mpInstMouseCollision = t2;
                mpINST_msg_fix_key_icon = static_cast<cGUIInstAnimation*>(t2);
                mpOBJ_msg_fix_key_icon_m_key = static_cast<cGUIObjMessage*>(owner.getObjectFromId(t2, 16u));
                mpOBJ_msg_fix_key_icon_f_basecolor = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t2, 13u));
                cGUIObject* t3 = owner.getObjectFromId(t2, 25u);
                if (t3 != nullptr) {
                    mpObjMouseCollision = t3;
                    cGUIInstance* t4 = inst_copy->getDuplicateInstanceFromId(185u);
                    if (t4 != nullptr) {
                        mpOBJ_msg_fix_keycategory_f_base_frame = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t4, 16u));
                        mpOBJ_msg_fix_keycategory_f_base = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t4, 15u));
                        mpOBJ_msg_fix_keycategory_m_keycategory = static_cast<cGUIObjMessage*>(owner.getObjectFromId(t4, 3u));
                    }
                    mpINST_Null_tip = static_cast<cGUIInstNull*>(inst_copy->getDuplicateInstanceFromId(196u));
                    mpInstPointerTarget = inst_copy->getDuplicateInstanceFromId(180u);
                } else {
                    cGUIInstance* t4 = inst_copy->getDuplicateInstanceFromId(185u);
                    if (t4 != nullptr) {
                        mpOBJ_msg_fix_keycategory_f_base_frame = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t4, 16u));
                        mpOBJ_msg_fix_keycategory_f_base = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t4, 15u));
                        mpOBJ_msg_fix_keycategory_m_keycategory = static_cast<cGUIObjMessage*>(owner.getObjectFromId(t4, 3u));
                    }
                    mpINST_Null_tip = static_cast<cGUIInstNull*>(inst_copy->getDuplicateInstanceFromId(196u));
                    mpInstPointerTarget = inst_copy->getDuplicateInstanceFromId(180u);
                }
            } else {
                cGUIInstance* t4 = inst_copy->getDuplicateInstanceFromId(185u);
                if (t4 != nullptr) {
                    mpOBJ_msg_fix_keycategory_f_base_frame = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t4, 16u));
                    mpOBJ_msg_fix_keycategory_f_base = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(t4, 15u));
                    mpOBJ_msg_fix_keycategory_m_keycategory = static_cast<cGUIObjMessage*>(owner.getObjectFromId(t4, 3u));
                }
                mpINST_Null_tip = static_cast<cGUIInstNull*>(inst_copy->getDuplicateInstanceFromId(196u));
                mpInstPointerTarget = inst_copy->getDuplicateInstanceFromId(180u);
            }
        }
    }
}

void uGUIKeyConfig::cKeySettingItem::show(uGUIKeyConfig::cKeyInfo* info) {
    uGUIKeyConfig::cKeySettingInfo* const setting_info = static_cast<uGUIKeyConfig::cKeySettingInfo*>(info);
    if (setting_info != nullptr) {
        const s32 serial_number = setting_info->getSerialNumber();
        setSerialNumber(serial_number);
        const nGUIKeyConfig::Key key = setting_info->getKey();
        setKey(key);
        const s32 group_id = setting_info->mGroupId;
        const MT_CTSTR group_name = setting_info->getGroupName();
        setGroup(group_id, group_name);
        const MT_CTSTR detail = setting_info->getDetail();
        setDetail(detail);
        const nGUIKeyConfig::KEY_STATE state = setting_info->mState;
        bool is_input = setting_info->mIsInput;
        setState(state, is_input);
        cGUIUtility::setPosY(mpINST_Null_keylist, info->mMouseTopPos);
        cGUIUtility::setVisible(mpINST_Null_keylist, true);
    }
}

void uGUIKeyConfig::cKeySettingItem::setKey(nGUIKeyConfig::Key key) {
    MtStringEx<64> tag;
    if (key.isValid()) {
        if (key.isShift()) {
            tag = "<ICON KB_SHIFT>";
        } else if (key.isCtrl()) {
            tag = "<ICON KB_CTRL>";
        } else if (key.isAlt()) {
            tag = "<ICON KB_ALT>";
        }
        tag += cGUIUtility::getRawKeyIconTag(key.mType);
    } else {
        tag = "<ICON KB_BLANK>";
    }
    cGUIUtility::setMessage(mpOBJ_msg_fix_key_icon_m_key, tag);
}

void uGUIKeyConfig::cKeySettingItem::hide() {
    if (mpOBJ_msg_number_m_number != nullptr) {
        mpOBJ_msg_number_m_number->clearMessage();
    }
    if (mpOBJ_msg_key_detail_m_key_detail != nullptr) {
        mpOBJ_msg_key_detail_m_key_detail->clearMessage();
    }
    if (mpOBJ_msg_fix_key_icon_m_key != nullptr) {
        mpOBJ_msg_fix_key_icon_m_key->clearMessage();
    }
    if (mpOBJ_msg_fix_keycategory_m_keycategory != nullptr) {
        mpOBJ_msg_fix_keycategory_m_keycategory->clearMessage();
    }
    if (mpINST_Null_keylist == nullptr) {
        return;
    }
    mpINST_Null_keylist->setVisible(false);
}

const MtDTI& uGUIKeyConfig::cKeySettingItem::getDTI() const {
    return uGUIKeyConfig::cKeySettingItem::DTI;
}

const MtDTI& uGUIKeyConfig::getDTI() const {
    return uGUIKeyConfig::DTI;
}

const MtDTI& uGUIKeyConfig::cKeySettingInfo::getDTI() const {
    return uGUIKeyConfig::cKeySettingInfo::DTI;
}

const MtDTI& uGUIKeyConfig::cCategoryInfo::getDTI() const {
    return uGUIKeyConfig::cCategoryInfo::DTI;
}

const MtDTI& uGUIKeyConfig::cCategoryItem::getDTI() const {
    return uGUIKeyConfig::cCategoryItem::DTI;
}

const MtDTI& uGUIKeyConfig::cKeyInfo::getDTI() const {
    return uGUIKeyConfig::cKeyInfo::DTI;
}

inline uGUIKeyConfig::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIKeyConfig::MyDTI uGUIKeyConfig::DTI("uGUIKeyConfig", &::uGUIBaseExtWindow::DTI, 13312ul, 0u, 0u);

inline uGUIKeyConfig::cCategoryInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIKeyConfig::cCategoryInfo::MyDTI uGUIKeyConfig::cCategoryInfo::DTI("uGUIKeyConfig::cCategoryInfo", &::uGUIBase::cScrollListInfoBase::DTI, 96ul, 0u, 0u);

inline uGUIKeyConfig::cCategoryItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIKeyConfig::cCategoryItem::MyDTI uGUIKeyConfig::cCategoryItem::DTI("uGUIKeyConfig::cCategoryItem", &::uGUIBase::cScrollListItemBase::DTI, 112ul, 0u, 0u);

inline uGUIKeyConfig::cKeyInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIKeyConfig::cKeyInfo::MyDTI uGUIKeyConfig::cKeyInfo::DTI("uGUIKeyConfig::cKeyInfo", &::uGUIBase::cScrollListInfoBase::DTI, 40ul, 0u, 0u);

inline uGUIKeyConfig::cKeyItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIKeyConfig::cKeyItem::MyDTI uGUIKeyConfig::cKeyItem::DTI("uGUIKeyConfig::cKeyItem", &::uGUIBase::cScrollListItemBase::DTI, 88ul, 0u, 1u);

inline uGUIKeyConfig::cKeySettingInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIKeyConfig::cKeySettingInfo::MyDTI uGUIKeyConfig::cKeySettingInfo::DTI("uGUIKeyConfig::cKeySettingInfo", &::uGUIKeyConfig::cKeyInfo::DTI, 88ul, 0u, 0u);

inline uGUIKeyConfig::cKeySettingItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIKeyConfig::cKeySettingItem::MyDTI uGUIKeyConfig::cKeySettingItem::DTI("uGUIKeyConfig::cKeySettingItem", &::uGUIKeyConfig::cKeyItem::DTI, 168ul, 0u, 0u);

inline u32 uGUIKeyConfig::cKeySettingInfo::getOption() const {
    // unproven
    return mOption;
}

inline bool uGUIKeyConfig::cKeySettingInfo::isInput() const {
    // unproven
    return mIsInput;
}

