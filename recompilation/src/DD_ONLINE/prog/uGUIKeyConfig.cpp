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

const MtDTI& uGUIKeyConfig::getDTI() const {
    return uGUIKeyConfig::DTI;
}

uGUIKeyConfig::~uGUIKeyConfig() {
    static_cast<sGUIExt*>(sGUI::getInstance())->mSpecialUIF = static_cast<sGUIExt*>(sGUI::getInstance())->mSpecialUIF & 0xFFFFFFF7u;
}

__attribute__((weak)) void uGUIKeyConfig::setCategoryListItems(const nGUIKeyConfig::cCategoryListItems& categoryListItems) {
    DDON_STUB("uGUIKeyConfig::setCategoryListItems")
    /* stub */
}

__attribute__((weak)) void uGUIKeyConfig::setKeyListItems(const nGUIKeyConfig::cKeyListItems& keyListItems) {
    DDON_STUB("uGUIKeyConfig::setKeyListItems")
    /* stub */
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

__attribute__((weak)) void uGUIKeyConfig::setCategoryState(u32 categoryListIndex, nGUIKeyConfig::CATEGORY_STATE categoryState) {
    DDON_STUB("uGUIKeyConfig::setCategoryState")
    /* stub */
}

__attribute__((weak)) void uGUIKeyConfig::setKey(u32 keyListIndex, nGUIKeyConfig::Key key) {
    DDON_STUB("uGUIKeyConfig::setKey")
    /* stub */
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

__attribute__((weak)) void uGUIKeyConfig::setKeyListKeysAndStates(const nGUIKeyConfig::cKeyListItems& keyListItems) {
    DDON_STUB("uGUIKeyConfig::setKeyListKeysAndStates")
    /* stub */
}

void uGUIKeyConfig::clearKeyHistory(u32 categoryListIndex) {
    if (mIsAttachedResource && categoryListIndex < 3) {
        uGUIKeyConfig::KeyHistory& key_history = mKeyHistorys[categoryListIndex];
        key_history.clear();
    }
}

u32 uGUIKeyConfig::getCategoryListIndex() const {
    if (mCategoryList.mScrollList.mpVCtrl != nullptr) {
        return static_cast<u32>(mCategoryList.mScrollList.mpVCtrl->getCurrentPos());
    } else {
        return 0;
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

__attribute__((weak)) void uGUIKeyConfig::onMoveEvent() {
    DDON_STUB("uGUIKeyConfig::onMoveEvent")
    /* stub */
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

__attribute__((weak)) void uGUIKeyConfig::onUpdateShow() {
    DDON_STUB("uGUIKeyConfig::onUpdateShow")
    /* stub */
}

void uGUIKeyConfig::setDefaultTexts() {
    setObjectMessageFromId(5u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 0u), 0u, false);
    setObjectMessageFromId(5u, 3u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 1u), 0u, false);
    setObjectMessageFromId(142u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 2u), 0u, false);
    setObjectMessageFromId(147u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 4u), 0u, false);
    setObjectMessageFromId(198u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 12u), 0u, false);
}

__attribute__((weak)) void uGUIKeyConfig::setupRefrences() {
    DDON_STUB("uGUIKeyConfig::setupRefrences")
    /* stub */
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

u32 uGUIKeyConfig::evCtrlClose(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIKeyConfig::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

__attribute__((weak)) void uGUIKeyConfig::evDecide() {
    DDON_STUB("uGUIKeyConfig::evDecide")
    /* stub */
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

bool uGUIKeyConfig::evCtrlScrollListCategory(cControl::Message* msg) {
    if (msg != nullptr) {
        if (static_cast<unsigned int>(msg->reason - 37) <= 1) {
            setMode(MODE_LEFT);
        }
    }
    return true;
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

void uGUIKeyConfig::updateFocus() {
    // Approximate from the ELF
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
    MODE v2_0 = mMode;
    s32 v5_0;
    if (static_cast<unsigned int>(v2_0 - 2) <= 1) {
        mCategoryList.mIsFocus = false;
        mKeyList.mIsFocus = true;
        if (mCategoryList.mScrollList.mpVCtrl == nullptr) {
            v5_0 = 0;
        } else {
            v5_0 = mCategoryList.mScrollList.mpVCtrl->getCurrentPos();
        }
        mButtons.mArray.elems[2].setEnable(mKeyHistorys.elems[(static_cast<unsigned int>(v5_0) <= 2) ? static_cast<unsigned int>(v5_0) : 0u].mNum != 0);
        return;
    }
    if (v2_0 == MODE_RIGHT) {
        s32 v3_0 = mControlMgr.getCurrentPos(2u);
        if (v3_0 != 2) {
            if (v3_0 != 1) {
                if (v3_0 == 0) {
                    mPulldown.uGUIBase::cReferenceUIPullDown::setFocus(true);
                    mCategoryList.mIsFocus = false;
                    mKeyList.mIsFocus = false;
                    if (mCategoryList.mScrollList.mpVCtrl == nullptr) {
                        v5_0 = 0;
                    } else {
                        v5_0 = mCategoryList.mScrollList.mpVCtrl->getCurrentPos();
                    }
                    mButtons.mArray.elems[2].setEnable(mKeyHistorys.elems[(static_cast<unsigned int>(v5_0) <= 2) ? static_cast<unsigned int>(v5_0) : 0u].mNum != 0);
                    return;
                }
            } else {
                mCategoryList.mIsFocus = false;
                mKeyList.mIsFocus = true;
                if (mCategoryList.mScrollList.mpVCtrl == nullptr) {
                    v5_0 = 0;
                } else {
                    v5_0 = mCategoryList.mScrollList.mpVCtrl->getCurrentPos();
                }
                mButtons.mArray.elems[2].setEnable(mKeyHistorys.elems[(static_cast<unsigned int>(v5_0) <= 2) ? static_cast<unsigned int>(v5_0) : 0u].mNum != 0);
                return;
            }
        } else {
            s32 t0 = mControlMgr.getCurrentPos(5u);
            if (static_cast<unsigned int>(t0) <= 3) {
                mButtons.mArray.elems[static_cast<unsigned int>(t0)].setFocus(true);
                mCategoryList.mIsFocus = false;
                mKeyList.mIsFocus = false;
                if (mCategoryList.mScrollList.mpVCtrl == nullptr) {
                    v5_0 = 0;
                } else {
                    v5_0 = mCategoryList.mScrollList.mpVCtrl->getCurrentPos();
                }
                mButtons.mArray.elems[2].setEnable(mKeyHistorys.elems[(static_cast<unsigned int>(v5_0) <= 2) ? static_cast<unsigned int>(v5_0) : 0u].mNum != 0);
                return;
            }
        }
    } else {
        if (v2_0 == MODE_LEFT) {
            mCategoryList.mIsFocus = true;
            mKeyList.mIsFocus = false;
            if (mCategoryList.mScrollList.mpVCtrl == nullptr) {
                v5_0 = 0;
            } else {
                v5_0 = mCategoryList.mScrollList.mpVCtrl->getCurrentPos();
            }
            mButtons.mArray.elems[2].setEnable(mKeyHistorys.elems[(static_cast<unsigned int>(v5_0) <= 2) ? static_cast<unsigned int>(v5_0) : 0u].mNum != 0);
            return;
        }
    }
    mCategoryList.mIsFocus = false;
    mKeyList.mIsFocus = false;
    if (mCategoryList.mScrollList.mpVCtrl == nullptr) {
        v5_0 = 0;
    } else {
        v5_0 = mCategoryList.mScrollList.mpVCtrl->getCurrentPos();
    }
    mButtons.mArray.elems[2].setEnable(mKeyHistorys.elems[(static_cast<unsigned int>(v5_0) <= 2) ? static_cast<unsigned int>(v5_0) : 0u].mNum != 0);
}

__attribute__((weak)) void uGUIKeyConfig::updateToolTip() {
    DDON_STUB("uGUIKeyConfig::updateToolTip")
    /* stub */
}

__attribute__((weak)) void uGUIKeyConfig::moveInputKey() {
    DDON_STUB("uGUIKeyConfig::moveInputKey")
    /* stub */
}

void uGUIKeyConfig::showCategoryListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    cCategoryItem* const item = static_cast<cCategoryItem*>(pItemBase);
    cCategoryInfo* const info = static_cast<cCategoryInfo*>(pInfoBase);
    if (item != nullptr && info != nullptr) {
        item->show(*info);
    }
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

MtObject* uGUIKeyConfig::MyDTI::newInstance() const {
    return new (16u) uGUIKeyConfig;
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

const MtDTI& uGUIKeyConfig::cCategoryItem::getDTI() const {
    return uGUIKeyConfig::cCategoryItem::DTI;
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

void uGUIKeyConfig::cCategoryItem::show(uGUIKeyConfig::cCategoryInfo& info) {
    // Approximate from the ELF
    cGUIObjMessage* t0 = mpOBJ_msg_list_m_txt;
    if (t0 == nullptr) {
        const nGUIKeyConfig::CATEGORY_STATE state = info.getState();
        if (state != nGUIKeyConfig::CATEGORY_STATE_NO_OVERLAP) {
            if (state != nGUIKeyConfig::CATEGORY_STATE_OVERLAPPED) {
                cGUIObjTexture* t8 = mpOBJ_fix_check_f_check;
                if (t8 == nullptr) {
                    cGUIInstNull* t11 = mpINST_Null_list;
                    if (t11 != nullptr) {
                        f32 t12 = info.mTopPos;
                        t11->setPositionY(t12);
                        cGUIInstNull* t15 = mpINST_Null_list;
                        if (t15 != nullptr) {
                            t15->setVisible(true);
                        }
                    }
                } else {
                    t8->setVisible(false);
                    cGUIInstNull* t11 = mpINST_Null_list;
                    if (t11 != nullptr) {
                        f32 t12 = info.mTopPos;
                        t11->setPositionY(t12);
                        cGUIInstNull* t15 = mpINST_Null_list;
                        if (t15 != nullptr) {
                            t15->setVisible(true);
                        }
                    }
                }
            } else {
                float t4 = 1.0f;
                cGUIObjTexture* t5 = mpOBJ_fix_check_f_check;
                if (t5 == nullptr) {
                    cGUIObjTexture* t8 = mpOBJ_fix_check_f_check;
                    if (t8 == nullptr) {
                        cGUIInstNull* t11 = mpINST_Null_list;
                        if (t11 != nullptr) {
                            f32 t12 = info.mTopPos;
                            t11->setPositionY(t12);
                            cGUIInstNull* t15 = mpINST_Null_list;
                            if (t15 != nullptr) {
                                t15->setVisible(true);
                            }
                        }
                    } else {
                        t8->setVisible(true);
                        cGUIInstNull* t11 = mpINST_Null_list;
                        if (t11 != nullptr) {
                            f32 t12 = info.mTopPos;
                            t11->setPositionY(t12);
                            cGUIInstNull* t15 = mpINST_Null_list;
                            if (t15 != nullptr) {
                                t15->setVisible(true);
                            }
                        }
                    }
                } else {
                    t5->setCurrentFrame(t4, true);
                    cGUIObjTexture* t8 = mpOBJ_fix_check_f_check;
                    if (t8 == nullptr) {
                        cGUIInstNull* t11 = mpINST_Null_list;
                        if (t11 != nullptr) {
                            f32 t12 = info.mTopPos;
                            t11->setPositionY(t12);
                            cGUIInstNull* t15 = mpINST_Null_list;
                            if (t15 != nullptr) {
                                t15->setVisible(true);
                            }
                        }
                    } else {
                        t8->setVisible(true);
                        cGUIInstNull* t11 = mpINST_Null_list;
                        if (t11 != nullptr) {
                            f32 t12 = info.mTopPos;
                            t11->setPositionY(t12);
                            cGUIInstNull* t15 = mpINST_Null_list;
                            if (t15 != nullptr) {
                                t15->setVisible(true);
                            }
                        }
                    }
                }
            }
        } else {
            cGUIObjTexture* t5 = mpOBJ_fix_check_f_check;
            if (t5 == nullptr) {
                cGUIObjTexture* t8 = mpOBJ_fix_check_f_check;
                if (t8 == nullptr) {
                    cGUIInstNull* t11 = mpINST_Null_list;
                    if (t11 != nullptr) {
                        f32 t12 = info.mTopPos;
                        t11->setPositionY(t12);
                        cGUIInstNull* t15 = mpINST_Null_list;
                        if (t15 != nullptr) {
                            t15->setVisible(true);
                        }
                    }
                } else {
                    t8->setVisible(true);
                    cGUIInstNull* t11 = mpINST_Null_list;
                    if (t11 != nullptr) {
                        f32 t12 = info.mTopPos;
                        t11->setPositionY(t12);
                        cGUIInstNull* t15 = mpINST_Null_list;
                        if (t15 != nullptr) {
                            t15->setVisible(true);
                        }
                    }
                }
            } else {
                t5->setCurrentFrame(0.0f, true);
                cGUIObjTexture* t8 = mpOBJ_fix_check_f_check;
                if (t8 == nullptr) {
                    cGUIInstNull* t11 = mpINST_Null_list;
                    if (t11 != nullptr) {
                        f32 t12 = info.mTopPos;
                        t11->setPositionY(t12);
                        cGUIInstNull* t15 = mpINST_Null_list;
                        if (t15 != nullptr) {
                            t15->setVisible(true);
                        }
                    }
                } else {
                    t8->setVisible(true);
                    cGUIInstNull* t11 = mpINST_Null_list;
                    if (t11 != nullptr) {
                        f32 t12 = info.mTopPos;
                        t11->setPositionY(t12);
                        cGUIInstNull* t15 = mpINST_Null_list;
                        if (t15 != nullptr) {
                            t15->setVisible(true);
                        }
                    }
                }
            }
        }
    } else {
        char t1 = info.mName.mStr[0];
        if (t1 == 0) {
            const nGUIKeyConfig::CATEGORY_STATE state = info.getState();
            if (state != nGUIKeyConfig::CATEGORY_STATE_NO_OVERLAP) {
                if (state != nGUIKeyConfig::CATEGORY_STATE_OVERLAPPED) {
                    cGUIObjTexture* t8 = mpOBJ_fix_check_f_check;
                    if (t8 == nullptr) {
                        cGUIInstNull* t11 = mpINST_Null_list;
                        if (t11 != nullptr) {
                            f32 t12 = info.mTopPos;
                            t11->setPositionY(t12);
                            cGUIInstNull* t15 = mpINST_Null_list;
                            if (t15 != nullptr) {
                                t15->setVisible(true);
                            }
                        }
                    } else {
                        t8->setVisible(false);
                        cGUIInstNull* t11 = mpINST_Null_list;
                        if (t11 != nullptr) {
                            f32 t12 = info.mTopPos;
                            t11->setPositionY(t12);
                            cGUIInstNull* t15 = mpINST_Null_list;
                            if (t15 != nullptr) {
                                t15->setVisible(true);
                            }
                        }
                    }
                } else {
                    float t4 = 1.0f;
                    cGUIObjTexture* t5 = mpOBJ_fix_check_f_check;
                    if (t5 == nullptr) {
                        cGUIObjTexture* t8 = mpOBJ_fix_check_f_check;
                        if (t8 == nullptr) {
                            cGUIInstNull* t11 = mpINST_Null_list;
                            if (t11 != nullptr) {
                                f32 t12 = info.mTopPos;
                                t11->setPositionY(t12);
                                cGUIInstNull* t15 = mpINST_Null_list;
                                if (t15 != nullptr) {
                                    t15->setVisible(true);
                                }
                            }
                        } else {
                            t8->setVisible(true);
                            cGUIInstNull* t11 = mpINST_Null_list;
                            if (t11 != nullptr) {
                                f32 t12 = info.mTopPos;
                                t11->setPositionY(t12);
                                cGUIInstNull* t15 = mpINST_Null_list;
                                if (t15 != nullptr) {
                                    t15->setVisible(true);
                                }
                            }
                        }
                    } else {
                        t5->setCurrentFrame(t4, true);
                        cGUIObjTexture* t8 = mpOBJ_fix_check_f_check;
                        if (t8 == nullptr) {
                            cGUIInstNull* t11 = mpINST_Null_list;
                            if (t11 != nullptr) {
                                f32 t12 = info.mTopPos;
                                t11->setPositionY(t12);
                                cGUIInstNull* t15 = mpINST_Null_list;
                                if (t15 != nullptr) {
                                    t15->setVisible(true);
                                }
                            }
                        } else {
                            t8->setVisible(true);
                            cGUIInstNull* t11 = mpINST_Null_list;
                            if (t11 != nullptr) {
                                f32 t12 = info.mTopPos;
                                t11->setPositionY(t12);
                                cGUIInstNull* t15 = mpINST_Null_list;
                                if (t15 != nullptr) {
                                    t15->setVisible(true);
                                }
                            }
                        }
                    }
                }
            } else {
                cGUIObjTexture* t5 = mpOBJ_fix_check_f_check;
                if (t5 == nullptr) {
                    cGUIObjTexture* t8 = mpOBJ_fix_check_f_check;
                    if (t8 == nullptr) {
                        cGUIInstNull* t11 = mpINST_Null_list;
                        if (t11 != nullptr) {
                            f32 t12 = info.mTopPos;
                            t11->setPositionY(t12);
                            cGUIInstNull* t15 = mpINST_Null_list;
                            if (t15 != nullptr) {
                                t15->setVisible(true);
                            }
                        }
                    } else {
                        t8->setVisible(true);
                        cGUIInstNull* t11 = mpINST_Null_list;
                        if (t11 != nullptr) {
                            f32 t12 = info.mTopPos;
                            t11->setPositionY(t12);
                            cGUIInstNull* t15 = mpINST_Null_list;
                            if (t15 != nullptr) {
                                t15->setVisible(true);
                            }
                        }
                    }
                } else {
                    t5->setCurrentFrame(0.0f, true);
                    cGUIObjTexture* t8 = mpOBJ_fix_check_f_check;
                    if (t8 == nullptr) {
                        cGUIInstNull* t11 = mpINST_Null_list;
                        if (t11 != nullptr) {
                            f32 t12 = info.mTopPos;
                            t11->setPositionY(t12);
                            cGUIInstNull* t15 = mpINST_Null_list;
                            if (t15 != nullptr) {
                                t15->setVisible(true);
                            }
                        }
                    } else {
                        t8->setVisible(true);
                        cGUIInstNull* t11 = mpINST_Null_list;
                        if (t11 != nullptr) {
                            f32 t12 = info.mTopPos;
                            t11->setPositionY(t12);
                            cGUIInstNull* t15 = mpINST_Null_list;
                            if (t15 != nullptr) {
                                t15->setVisible(true);
                            }
                        }
                    }
                }
            }
        } else {
            size_t t2 = strlen(&info.mName.mStr[0]);
            t0->setMessage(&info.mName.mStr[0], static_cast<unsigned int>(t2));
            const nGUIKeyConfig::CATEGORY_STATE state = info.getState();
            if (state != nGUIKeyConfig::CATEGORY_STATE_NO_OVERLAP) {
                if (state != nGUIKeyConfig::CATEGORY_STATE_OVERLAPPED) {
                    cGUIObjTexture* t8 = mpOBJ_fix_check_f_check;
                    if (t8 == nullptr) {
                        cGUIInstNull* t11 = mpINST_Null_list;
                        if (t11 != nullptr) {
                            f32 t12 = info.mTopPos;
                            t11->setPositionY(t12);
                            cGUIInstNull* t15 = mpINST_Null_list;
                            if (t15 != nullptr) {
                                t15->setVisible(true);
                            }
                        }
                    } else {
                        t8->setVisible(false);
                        cGUIInstNull* t11 = mpINST_Null_list;
                        if (t11 != nullptr) {
                            f32 t12 = info.mTopPos;
                            t11->setPositionY(t12);
                            cGUIInstNull* t15 = mpINST_Null_list;
                            if (t15 != nullptr) {
                                t15->setVisible(true);
                            }
                        }
                    }
                } else {
                    float t4 = 1.0f;
                    cGUIObjTexture* t5 = mpOBJ_fix_check_f_check;
                    if (t5 == nullptr) {
                        cGUIObjTexture* t8 = mpOBJ_fix_check_f_check;
                        if (t8 == nullptr) {
                            cGUIInstNull* t11 = mpINST_Null_list;
                            if (t11 != nullptr) {
                                f32 t12 = info.mTopPos;
                                t11->setPositionY(t12);
                                cGUIInstNull* t15 = mpINST_Null_list;
                                if (t15 != nullptr) {
                                    t15->setVisible(true);
                                }
                            }
                        } else {
                            t8->setVisible(true);
                            cGUIInstNull* t11 = mpINST_Null_list;
                            if (t11 != nullptr) {
                                f32 t12 = info.mTopPos;
                                t11->setPositionY(t12);
                                cGUIInstNull* t15 = mpINST_Null_list;
                                if (t15 != nullptr) {
                                    t15->setVisible(true);
                                }
                            }
                        }
                    } else {
                        t5->setCurrentFrame(t4, true);
                        cGUIObjTexture* t8 = mpOBJ_fix_check_f_check;
                        if (t8 == nullptr) {
                            cGUIInstNull* t11 = mpINST_Null_list;
                            if (t11 != nullptr) {
                                f32 t12 = info.mTopPos;
                                t11->setPositionY(t12);
                                cGUIInstNull* t15 = mpINST_Null_list;
                                if (t15 != nullptr) {
                                    t15->setVisible(true);
                                }
                            }
                        } else {
                            t8->setVisible(true);
                            cGUIInstNull* t11 = mpINST_Null_list;
                            if (t11 != nullptr) {
                                f32 t12 = info.mTopPos;
                                t11->setPositionY(t12);
                                cGUIInstNull* t15 = mpINST_Null_list;
                                if (t15 != nullptr) {
                                    t15->setVisible(true);
                                }
                            }
                        }
                    }
                }
            } else {
                cGUIObjTexture* t5 = mpOBJ_fix_check_f_check;
                if (t5 == nullptr) {
                    cGUIObjTexture* t8 = mpOBJ_fix_check_f_check;
                    if (t8 == nullptr) {
                        cGUIInstNull* t11 = mpINST_Null_list;
                        if (t11 != nullptr) {
                            f32 t12 = info.mTopPos;
                            t11->setPositionY(t12);
                            cGUIInstNull* t15 = mpINST_Null_list;
                            if (t15 != nullptr) {
                                t15->setVisible(true);
                            }
                        }
                    } else {
                        t8->setVisible(true);
                        cGUIInstNull* t11 = mpINST_Null_list;
                        if (t11 != nullptr) {
                            f32 t12 = info.mTopPos;
                            t11->setPositionY(t12);
                            cGUIInstNull* t15 = mpINST_Null_list;
                            if (t15 != nullptr) {
                                t15->setVisible(true);
                            }
                        }
                    }
                } else {
                    t5->setCurrentFrame(0.0f, true);
                    cGUIObjTexture* t8 = mpOBJ_fix_check_f_check;
                    if (t8 == nullptr) {
                        cGUIInstNull* t11 = mpINST_Null_list;
                        if (t11 != nullptr) {
                            f32 t12 = info.mTopPos;
                            t11->setPositionY(t12);
                            cGUIInstNull* t15 = mpINST_Null_list;
                            if (t15 != nullptr) {
                                t15->setVisible(true);
                            }
                        }
                    } else {
                        t8->setVisible(true);
                        cGUIInstNull* t11 = mpINST_Null_list;
                        if (t11 != nullptr) {
                            f32 t12 = info.mTopPos;
                            t11->setPositionY(t12);
                            cGUIInstNull* t15 = mpINST_Null_list;
                            if (t15 != nullptr) {
                                t15->setVisible(true);
                            }
                        }
                    }
                }
            }
        }
    }
}

MtObject* uGUIKeyConfig::cCategoryItem::MyDTI::newInstance() const {
    return new (16u) uGUIKeyConfig::cCategoryItem;
}

const MtDTI& uGUIKeyConfig::cCategoryInfo::getDTI() const {
    return uGUIKeyConfig::cCategoryInfo::DTI;
}

MtObject* uGUIKeyConfig::cCategoryInfo::MyDTI::newInstance() const {
    return new (16u) uGUIKeyConfig::cCategoryInfo;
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

const MtDTI& uGUIKeyConfig::cKeySettingItem::getDTI() const {
    return uGUIKeyConfig::cKeySettingItem::DTI;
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

__attribute__((weak)) void uGUIKeyConfig::cKeySettingItem::show(uGUIKeyConfig::cKeyInfo* info) {
    DDON_STUB("uGUIKeyConfig::cKeySettingItem::show")
    /* stub */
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

MtObject* uGUIKeyConfig::cKeySettingItem::MyDTI::newInstance() const {
    return new (16u) uGUIKeyConfig::cKeySettingItem;
}

MtObject* uGUIKeyConfig::cKeyItem::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& uGUIKeyConfig::cKeyInfo::getDTI() const {
    return uGUIKeyConfig::cKeyInfo::DTI;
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

__attribute__((weak)) void uGUIKeyConfig::cKeyList::setup(uGUIKeyConfig& owner, uGUIKeyConfig::KeySettingItems& keySettingItems) {
    DDON_STUB("uGUIKeyConfig::cKeyList::setup")
    /* stub */
}

const MtDTI& uGUIKeyConfig::cKeySettingInfo::getDTI() const {
    return uGUIKeyConfig::cKeySettingInfo::DTI;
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

MtObject* uGUIKeyConfig::cKeySettingInfo::MyDTI::newInstance() const {
    return new (16u) uGUIKeyConfig::cKeySettingInfo;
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

inline bool uGUIKeyConfig::cKeySettingInfo::isInput() const {
    // unproven
    return mIsInput;
}

