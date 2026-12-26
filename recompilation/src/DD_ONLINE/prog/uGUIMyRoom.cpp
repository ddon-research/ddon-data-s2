// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIMyRoom.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtStlAllocator.h"
#include "../../MT/MtStlCustom.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nGUIMyRoom.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "uGUIBase.h"
#include "uGUIBaseExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIMyRoom::getDTI() const {
    return uGUIMyRoom::DTI;
}

void* uGUIMyRoom::operator new(size_t sz, u32 align) {
    return uGUIMyRoom::getAllocator()->memAlloc(sz, align, uGUIMyRoom::DTI.getID());
}

uGUIMyRoom::uGUIMyRoom() : mListInputEventHandler(nullptr) {
}

uGUIMyRoom::~uGUIMyRoom() {
}

void uGUIMyRoom::setPawnInfo(MT_CTSTR name, u32 jobId, u32 jobLevel, u32 craftLevel) {
    if (isAttachedResource()) {
        auto* t1 = reinterpret_cast<u8*>(&mPartnerPawnInfo);
        auto* t2 = *reinterpret_cast<cGUIObjMessage**>(t1);
        if (t2 != nullptr) {
            if (name != nullptr) {
                t2->setMessage(name, static_cast<u32>(strlen(name)));
            } else {
                (*reinterpret_cast<void (***)(cGUIObjMessage*)>(t2))[25](t2);
            }
        }
        reinterpret_cast<uGUIBase::cReferenceUIIconJob*>(t1 + 0x18)->set(jobId);
    
        MtStringEx<32> t3;
        t3.format("%u", jobLevel);
        auto* t4 = *reinterpret_cast<cGUIObjMessage**>(t1 + 0x8);
        if (t4 != nullptr) {
            t4->setMessage(reinterpret_cast<MT_CTSTR>(&t3) + sizeof(u32), *reinterpret_cast<const u32*>(&t3));
        }
    
        MtStringEx<32> t5;
        t5.format("%u", craftLevel);
        auto* t6 = *reinterpret_cast<cGUIObjMessage**>(t1 + 0x10);
        if (t6 != nullptr) {
            t6->setMessage(reinterpret_cast<MT_CTSTR>(&t5) + sizeof(u32), *reinterpret_cast<const u32*>(&t5));
        }
    }
}

void uGUIMyRoom::setListItems(const nGUIMyRoom::cListItems& listItems) {
    if (!isAttachedResource()) {
        return;
    }
    u32 cursor_pos = mControlMgr.getCurrentPos(1);
    mList.setItems(listItems, mControlMgr, 1, 0);
    const u32 item_num = listItems.getItemNum();
    if (item_num == 0) {
        cursor_pos = 0;
    } else if (cursor_pos >= item_num) {
        cursor_pos = item_num - 1;
    }
    mControlMgr.resetItemNum(1, item_num, cursor_pos);
}

void uGUIMyRoom::setInputEventHandler(nGUIMyRoom::cListInputEventHandler* listInputEventHandler) {
    mListInputEventHandler = listInputEventHandler;
}

u32 uGUIMyRoom::getItemIndex() const {
    if (mList.mScrollList.mpVCtrl != nullptr) {
        return static_cast<u32>(mList.mScrollList.mpVCtrl->getCurrentPos());
    } else {
        return 0;
    }
}

void uGUIMyRoom::setupAfterLoad() {
    uGUIMyRoomBase::setupAfterLoad();
    mTitle.setup(*this);
    mPartnerPawnInfo.setup(*this);
    mList.setup(*this);
    setupRefrences();
    setupControls();
}

void uGUIMyRoom::onMoveInput() {
    mControlMgr.offAllFocus();
    mControlMgr.setCategoryFocus(0u, true);
    mControlMgr.moveInput();
    mCloseButton.execute();
}

__attribute__((weak)) void uGUIMyRoom::onMoveEvent() {
    DDON_STUB("uGUIMyRoom::onMoveEvent")
    /* stub */
}

void uGUIMyRoom::onShow() {
    if (mpINST_Null_main != nullptr) {
        mpINST_Null_main->setVisible(true);
        if (mpINST_Null_main != nullptr) {
            mpINST_Null_main->setExecute(true);
        }
    }
    if (mListInputEventHandler == nullptr) {
        return;
    }
    s32 t0 = mControlMgr.getCurrentPos(1u);
    mListInputEventHandler->onListInputEventSelect(*this, static_cast<u32>(t0));
}

void uGUIMyRoom::onHide() {
    if (mpINST_Null_main == nullptr) {
        return;
    }
    mpINST_Null_main->setVisible(false);
    if (mpINST_Null_main == nullptr) {
        return;
    }
    mpINST_Null_main->setExecute(false);
}

void uGUIMyRoom::onUpdateShow() {
    mList.mScrollList.uGUIBase::cScrollList::update(getDeltaTime());
    u32 i = 0;
    if (mRefrenceUIArray.mLength != 0) {
        do {
            static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i)])->update();
            i += 1u;
        } while (i < mRefrenceUIArray.mLength);
    }
}

u32 uGUIMyRoom::evCtrlDecide(cControl::Message* msg) {
    // Approximate from the ELF
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            if (mList.mScrollList.mpVCtrl != nullptr) {
                if (static_cast<unsigned int>(mList.mScrollList.mpVCtrl->getCurrentPos()) < mList.mScrollList.mInfoArray.mLength) {
                    if (mList.mScrollList.mInfoArray.mpArray[mList.mScrollList.mpVCtrl->getCurrentPos()] != nullptr) {
                        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mList.mScrollList.mInfoArray.mpArray[mList.mScrollList.mpVCtrl->getCurrentPos()]) + 36)) != 0) {
                            msg->changeSE = msg->pSender->getPresetSEId(nGUIExt::NOT_SELECT);
                        }
                    }
                }
            } else {
                if (mList.mScrollList.mInfoArray.mLength > 0u) {
                    if ((*mList.mScrollList.mInfoArray.mpArray) != nullptr) {
                        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*mList.mScrollList.mInfoArray.mpArray) + 36)) != 0) {
                            msg->changeSE = msg->pSender->getPresetSEId(nGUIExt::NOT_SELECT);
                        }
                    }
                }
            }
        }
    }
    setInputEvent(66u);
    return 0;
}

u32 uGUIMyRoom::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

bool uGUIMyRoom::evCtrlScrollList(cControl::Message* msg) {
    // Approximate from the ELF
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            if (msg->pSender != nullptr) {
                if (mList.mScrollList.mpVCtrl != nullptr) {
                    if (static_cast<unsigned int>(mList.mScrollList.mpVCtrl->getCurrentPos()) < mList.mScrollList.mInfoArray.mLength) {
                        if (mList.mScrollList.mInfoArray.mpArray[mList.mScrollList.mpVCtrl->getCurrentPos()] != nullptr) {
                            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mList.mScrollList.mInfoArray.mpArray[mList.mScrollList.mpVCtrl->getCurrentPos()]) + 36)) != 0) {
                                msg->changeSE = msg->pSender->getPresetSEId(nGUIExt::CLICK_NOT_SELECT);
                            }
                        }
                    }
                } else {
                    if (mList.mScrollList.mInfoArray.mLength > 0u) {
                        if ((*mList.mScrollList.mInfoArray.mpArray) != nullptr) {
                            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*mList.mScrollList.mInfoArray.mpArray) + 36)) != 0) {
                                msg->changeSE = msg->pSender->getPresetSEId(nGUIExt::CLICK_NOT_SELECT);
                            }
                        }
                    }
                }
            }
        }
    }
    return true;
}

__attribute__((weak)) void uGUIMyRoom::showListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIMyRoom::showListItem")
    /* stub */
}

void uGUIMyRoom::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase != nullptr) {
        static_cast<uGUIMyRoom::cList::cItem*>(pItemBase)->hide();
    }
}

MtObject* uGUIMyRoom::MyDTI::newInstance() const {
    return new (16u) uGUIMyRoom;
}

void uGUIMyRoom::cPartnerPawnInfo::setup(uGUIMyRoom& owner) {
    mpOBJ_window_m_membername = static_cast<cGUIObjMessage*>(owner.getObjectFromId(2u, 0x15u));
    mpOBJ_window_m_lvnum00 = static_cast<cGUIObjMessage*>(owner.getObjectFromId(2u, 0x17u));
    mpOBJ_window_m_lvnum01 = static_cast<cGUIObjMessage*>(owner.getObjectFromId(2u, 0x2eu));
    
    cGUIInstAnimation* inst_fix_job = static_cast<cGUIInstAnimation*>(owner.getInstance(0x15au, false));
    if (inst_fix_job != nullptr) {
        mIconJob.setup(&owner, inst_fix_job);
    }
    
    cGUIInstAnimation* inst_fix_craftlv = static_cast<cGUIInstAnimation*>(owner.getInstance(0x159u, false));
    if (inst_fix_craftlv != nullptr) {
        mIconCraftLv.setup(&owner, inst_fix_craftlv);
    }
}

uGUIMyRoom::cList::cList() {
    DDON_STUB("uGUIMyRoom::cList::cList")
    /* stub */
}

void uGUIMyRoom::cList::setup(uGUIMyRoom& owner) {
    cGUIObjPolygon* obj_mask00_mask00 = nullptr;
    owner.getCastObject(obj_mask00_mask00, 370, 2);
    cGUIInstAnimation* inst_scr_bar00 = nullptr;
    owner.getCastInstance(inst_scr_bar00, 371);
    cGUIInstNull* inst_null_list00 = nullptr;
    owner.getCastInstance(inst_null_list00, 263);
    if (obj_mask00_mask00 != nullptr && inst_scr_bar00 != nullptr && inst_null_list00 != nullptr) {
        mScrollList.mpOwner = &owner;
        mScrollList.mpSetupFunc = static_cast<uGUIBase::cScrollList::SetupFunc>(&uGUIMyRoom::showListItem);
        mScrollList.mpHideFunc = static_cast<uGUIBase::cScrollList::HideFunc>(&uGUIMyRoom::hideListItem);
        mScrollList.cScrollCtrl::setup(&owner, inst_scr_bar00, inst_null_list00, obj_mask00_mask00);
        if (inst_scr_bar00 != nullptr) {
            inst_scr_bar00->setVisible(false);
        }
        mScrollList.setSeqChangeCallSetupFunc(true);
        mMaskHeight = obj_mask00_mask00->getSize().y;
    }
    {
        cGUIInstAnimation* inst_cursor00 = nullptr;
        owner.getCastInstance(inst_cursor00, 265);
        const s32 cursor_list_y = owner.getVariableInitParamS32FromId(24);
        const s32 cursor_w = owner.getVariableInitParamS32FromId(19);
        const s32 cursor_h = owner.getVariableInitParamS32FromId(20);
        MtFloat2 cursor_size(cursor_w, cursor_h);
        mScrollList.setupCursor(inst_cursor00, cursor_size, cursor_list_y);
        mItemSpacing = cursor_list_y;
    }
    {
        cGUIInstNull* inst_null_list01 = nullptr;
        owner.getCastInstance(inst_null_list01, 19);
        if (inst_null_list01 != nullptr) {
            for (u32 i = 0; i < ITEM_NUM_MAX; i++) {
                cItem& item = mItems[i];
                item.setup(owner, inst_null_list01);
                mScrollList.addItem(&item);
            }
            cGUIUtility::setVisible(inst_null_list01, false);
            cGUIUtility::setExecute(inst_null_list01, false);
        }
    }
    reset();
}

__attribute__((weak)) void uGUIMyRoom::cList::setItems(const nGUIMyRoom::cListItems& listItems, cGUIControlMgr& controlMgr, u32 controlId, u32 categoryId) {
    DDON_STUB("uGUIMyRoom::cList::setItems")
    /* stub */
}

const MtDTI& uGUIMyRoom::cList::cItem::getDTI() const {
    return uGUIMyRoom::cList::cItem::DTI;
}

void uGUIMyRoom::cList::cItem::setup(uGUIMyRoom& owner, cGUIInstNull* inst_null_list01) {
    if (inst_null_list01 != nullptr) {
        cGUIInstNull* inst_copy = static_cast<cGUIInstNull*>(owner.ManageDuplicate(inst_null_list01, inst_null_list01->getParent()));
        if (inst_copy != nullptr) {
            mpINST_Null_list01 = inst_copy;
            cGUIInstAnimation* inst_msg_list00 = static_cast<cGUIInstAnimation*>(inst_copy->getDuplicateInstanceFromId(11u));
            if (inst_msg_list00 != nullptr) {
                mpInstFocus = inst_msg_list00;
                mpInstMouseCollision = inst_msg_list00;
                mpOBJ_msg_list_m_list = static_cast<cGUIObjMessage*>(owner.getObjectFromId(inst_msg_list00, 2u));
                cGUIObjPolygon* obj_msg_list_mouseover = static_cast<cGUIObjPolygon*>(owner.getObjectFromId(inst_msg_list00, 12u));
                if (obj_msg_list_mouseover != nullptr) {
                    mpObjMouseCollision = obj_msg_list_mouseover;
                    const s32 mouse_collision_width = owner.getVariableInitParamS32FromId(22u);
                    const f32 t2 = static_cast<f32>(mouse_collision_width);
                    const f32 t3 = obj_msg_list_mouseover->getSize().y;
                    MtFloat2 t1;
                    t1.x = t2;
                    t1.y = t3;
                    obj_msg_list_mouseover->setSize(t1);
                }
            }
        }
    }
}

MtObject* uGUIMyRoom::cList::cItem::MyDTI::newInstance() const {
    return new (16u) uGUIMyRoom::cList::cItem;
}

const MtDTI& uGUIMyRoom::cList::cInfo::getDTI() const {
    return uGUIMyRoom::cList::cInfo::DTI;
}

MtObject* uGUIMyRoom::cList::cInfo::MyDTI::newInstance() const {
    return new (16u) uGUIMyRoom::cList::cInfo;
}

uGUIMyRoomPopup::~uGUIMyRoomPopup() {
}

const MtDTI& uGUIMyRoomBase::getDTI() const {
    return uGUIMyRoomBase::DTI;
}

uGUIMyRoomBase::~uGUIMyRoomBase() {
}

__attribute__((weak)) MT_CTSTR uGUIMyRoomBase::getLoadArcTagName(u32 arcIndex) const {
    DDON_STUB("uGUIMyRoomBase::getLoadArcTagName")
    return {};
}

__attribute__((weak)) const nGUIBaseExt::ResInfo* uGUIMyRoomBase::getGuiResInfo() const {
    DDON_STUB("uGUIMyRoomBase::getGuiResInfo")
    return nullptr;
}

t64 uGUIMyRoomBase::getGuiResUpdateTime() const {
    return 1473313874;
}

__attribute__((weak)) const nGUIBaseExt::ResInfo* uGUIMyRoomBase::getGmdResInfo(u32 gmdResIndex) const {
    DDON_STUB("uGUIMyRoomBase::getGmdResInfo")
    return nullptr;
}

u32 uGUIMyRoomBase::getGmdResNum() const {
    return 1;
}

void uGUIMyRoomBase::setupAfterLoad() {
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    setFlowAndInit(3u, false);
    mpINST_Null_main = static_cast<cGUIInstNull*>(getInstance(347u, false));
    cGUIInstance* t0 = getInstance(348u, false);
    mpINST_Null_pop = static_cast<cGUIInstNull*>(t0);
    if (mpINST_Null_main != nullptr) {
        mpINST_Null_main->setVisible(false);
        if (mpINST_Null_main != nullptr) {
            mpINST_Null_main->setExecute(false);
        }
        if (mpINST_Null_pop != nullptr) {
            mpINST_Null_pop->setVisible(false);
            if (mpINST_Null_pop != nullptr) {
                mpINST_Null_pop->setExecute(false);
            }
        }
    } else {
        if (mpINST_Null_pop != nullptr) {
            t0->setVisible(false);
            if (mpINST_Null_pop != nullptr) {
                mpINST_Null_pop->setExecute(false);
            }
        }
    }
}

MtObject* uGUIMyRoomBase::MyDTI::newInstance() const {
    return new (16u) uGUIMyRoomBase;
}

const MtDTI& uGUIMyRoomPopup::getDTI() const {
    return uGUIMyRoomPopup::DTI;
}

void* uGUIMyRoomPopup::operator new(size_t sz, u32 align) {
    return uGUIMyRoomPopup::getAllocator()->memAlloc(sz, align, uGUIMyRoomPopup::DTI.getID());
}

void uGUIMyRoomPopup::setTitle(MT_CTSTR title) {
    if (!isAttachedResource()) {
        return;
    }
    cGUIObjMessage* t0 = mTitle.mpOBJ_msg_poptitile_m_poptitle;
    if (t0 == nullptr) {
        return;
    }
    if (title != nullptr) {
        t0->setMessage(title, static_cast<unsigned int>(strlen(title)));
    } else {
        t0->clearMessage();
    }
}

void uGUIMyRoomPopup::setListItems(const nGUIMyRoom::cPopupListItems& listItems) {
    if (this->isAttachedResource()) {
        u32 pos = this->mControlMgr.getCurrentPos(2u);
        this->mList.setItems(listItems, this->getGMDMsg(2u, 0u), this->mControlMgr, 2u, 1u, 0);
        u32 num = listItems.getItemNum();
        this->mControlMgr.resetItemNum(2u, num, num != 0u ? (pos < num ? pos : num - 1u) : 0u);
    }
}

void uGUIMyRoomPopup::setInputEventHandler(nGUIMyRoom::cPopupListInputEventHandler* popupListInputEventHandler) {
    mPopupListInputEventHandler = popupListInputEventHandler;
}

void uGUIMyRoomPopup::setupAfterLoad() {
    uGUIMyRoomBase::setupAfterLoad();
    setActiveBar(0x15du);
    mTitle.setup(*this);
    mButtons.setup(*this);
    mList.setup(*this);
    setupControls();
}

void uGUIMyRoomPopup::onMoveInput() {
    mControlMgr.offAllFocus();
    
    if (mList.mActiveInfo != nullptr) {
        auto* const t1 = reinterpret_cast<u8*>(mList.mActiveInfo->mpItem);
        // workaround
        if (t1 != nullptr && *reinterpret_cast<const cList::cItem::MODE*>(t1 + 0x58) == cList::cItem::MODE_PULLDOWN) {
            reinterpret_cast<cReferenceUIPullDown*>(t1 + 0xe0)->execute();
        }
    } else {
        mControlMgr.setCategoryFocus(CONTROL_CATEGORY_DEFAULT, true);
        mControlMgr.moveInput();
    }
}

__attribute__((weak)) void uGUIMyRoomPopup::onMoveEvent() {
    DDON_STUB("uGUIMyRoomPopup::onMoveEvent")
    /* stub */
}

void uGUIMyRoomPopup::onShow() {
    if (mpINST_Null_pop != nullptr) {
        mpINST_Null_pop->setVisible(true);
        if (mpINST_Null_pop != nullptr) {
            mpINST_Null_pop->setExecute(true);
        }
    }
    if (mPopupListInputEventHandler == nullptr) {
        return;
    }
    s32 t0 = mControlMgr.getCurrentPos(2u);
    if (static_cast<unsigned int>(t0) < mList.mScrollList.mInfoArray.mLength) {
        if (mList.mScrollList.mInfoArray.getBuffer()[t0] != nullptr) {
            mPopupListInputEventHandler->onPopupListInputEventSelect(*this, static_cast<u32>(t0), static_cast<uGUIMyRoomPopup::cList::cInfo*>(mList.mScrollList.mInfoArray.getBuffer()[t0])->getListIndex());
        } else {
            mPopupListInputEventHandler->onPopupListInputEventSelect(*this, static_cast<u32>(t0), 0u);
        }
    } else {
        mPopupListInputEventHandler->onPopupListInputEventSelect(*this, static_cast<u32>(t0), 0u);
    }
}

void uGUIMyRoomPopup::onHide() {
    if (mpINST_Null_pop == nullptr) {
        return;
    }
    mpINST_Null_pop->setVisible(false);
    if (mpINST_Null_pop == nullptr) {
        return;
    }
    mpINST_Null_pop->setExecute(false);
}

void uGUIMyRoomPopup::onUpdateShow() {
    mList.mScrollList.uGUIBase::cScrollList::update(getDeltaTime());
    updateFocus();
    u32 i = 0;
    if (mRefrenceUIArray.mLength != 0) {
        do {
            static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i)])->update();
            i += 1u;
        } while (i < mRefrenceUIArray.mLength);
    }
}

void uGUIMyRoomPopup::setupControls() {
    mControlMgr.setup(this);
    mControlMgr.offChildPosTransfar();
    mControlMgr.addControl(cGUIControlMgr::KIND_HLIST, CONTROL_ID_BASE, CONTROL_CATEGORY_DEFAULT, 1, 0);
    mControlMgr.setEvent(CONTROL_ID_BASE, &uGUIMyRoomPopup::evCtrlDecide, nGUIExt::TRG_DECIDE, this);
    mControlMgr.setEvent(CONTROL_ID_BASE, &uGUIMyRoomPopup::evCtrlCancel, nGUIExt::TRG_CANCEL, this);
    mControlMgr.addControl(cGUIControlMgr::KIND_VLIST, CONTROL_ID_LAYOUT, CONTROL_CATEGORY_DEFAULT, LAYOUT_NUM, LAYOUT_ID_LIST);
    mControlMgr.setEvent(CONTROL_ID_LAYOUT, &uGUIMyRoomPopup::evCtrlMoveLayout, nGUIExt::TRG_UP, this);
    mControlMgr.setEvent(CONTROL_ID_LAYOUT, &uGUIMyRoomPopup::evCtrlMoveLayout, nGUIExt::TRG_DOWN, this);
    mControlMgr.addChildControl(CONTROL_ID_LAYOUT, LAYOUT_ID_BUTTON, 0, cGUIControlMgr::KIND_HLIST, CONTROL_ID_BUTTON, BUTTON_NUM, BUTTON_ID_DECIDE);
    mControlMgr.setEvent(CONTROL_ID_BUTTON, &uGUIMyRoomPopup::evCtrlMoveButton, nGUIExt::TRG_LEFT, this);
    mControlMgr.setEvent(CONTROL_ID_BUTTON, &uGUIMyRoomPopup::evCtrlMoveButton, nGUIExt::TRG_RIGHT, this);
    mControlMgr.setEvent(CONTROL_ID_BUTTON, &uGUIMyRoomPopup::evCtrlButtonMouseDecide, nGUIExt::MOUSE_LCLICK, this);
    cControl* const control = mControlMgr.getControl(CONTROL_ID_BUTTON);
    if (control != nullptr) {
        for (u32 button_id = 0; button_id < BUTTON_NUM; button_id++) {
            mButtons.addMouseTouchList(button_id, control);
        }
    }
}

u32 uGUIMyRoomPopup::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

void uGUIMyRoomPopup::evDecide() {
    const LAYOUT_ID layout_id = static_cast<LAYOUT_ID>(mControlMgr.getCurrentPos(CONTROL_ID_LAYOUT));
    switch (layout_id) {
        case LAYOUT_ID_LIST:
            mList.onDecide(*this, mPopupListInputEventHandler);
            break;
        case LAYOUT_ID_BUTTON: {
            const u32 button_id = mControlMgr.getCurrentPos(CONTROL_ID_BUTTON);
            switch (button_id) {
                case BUTTON_ID_DECIDE:
                    if (mPopupListInputEventHandler != nullptr) {
                        mPopupListInputEventHandler->onPopupListInputEventDecide(*this);
                    }
                    break;
                case BUTTON_ID_CANCEL:
                    evCancel();
                    break;
            }
            break;
        }
        default:
            break;
    }
}

u32 uGUIMyRoomPopup::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIMyRoomPopup::evCtrlMoveLayout(cControl::Message* msg) {
    if (msg != nullptr) {
        const s32 old_layout_id = mControlMgr.getOldPos(1u);
        const s32 current_layout_id = mControlMgr.getCurrentPos(1u);
        if (old_layout_id != current_layout_id) {
            if (current_layout_id == 0) {
                if (msg->reason == nGUIExt::TRG_DOWN) {
                    setInputEvent(70u);
                } else {
                    if (msg->reason == nGUIExt::BTN_START) {
                        setInputEvent(71u);
                    } else {
                        setInputEvent(68u);
                    }
                }
            } else {
                setInputEvent(68u);
            }
        } else {
            setInputEvent(68u);
        }
        return 0;
    } else {
        setInputEvent(68u);
        return 0;
    }
}

u32 uGUIMyRoomPopup::evCtrlMoveButton(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

u32 uGUIMyRoomPopup::evCtrlButtonMouseDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            const s32 click_vol = msg->click_vol;
            if (click_vol > -1) {
                const s32 layout_id = mControlMgr.getCurrentPos(1u);
                if (click_vol != layout_id) {
                    mControlMgr.setCurrentPos(1u, click_vol);
                }
                setInputEvent(66u);
                return 0;
            } else {
                setInputEvent(69u);
                return 0;
            }
        } else {
            setInputEvent(69u);
            return 0;
        }
    } else {
        setInputEvent(69u);
        return 0;
    }
}

bool uGUIMyRoomPopup::evCtrlScrollList(cControl::Message* msg) {
    if (msg != nullptr) {
        if (static_cast<unsigned int>(msg->reason - 37) <= 1) {
            const s32 click_vol = msg->click_vol;
            if (click_vol > -1) {
                const s32 layout_id = mControlMgr.getCurrentPos(1u);
                if (click_vol != layout_id) {
                    mControlMgr.setCurrentPos(1u, click_vol);
                }
                return true;
            } else {
                return true;
            }
        } else {
            return true;
        }
    } else {
        return true;
    }
}

__attribute__((weak)) void uGUIMyRoomPopup::updateFocus() {
    DDON_STUB("uGUIMyRoomPopup::updateFocus")
    /* stub */
}

void uGUIMyRoomPopup::showListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase != nullptr && pInfoBase != nullptr) {
        static_cast<uGUIMyRoomPopup::cList::cItem*>(pItemBase)->show(*static_cast<uGUIMyRoomPopup::cList::cInfo*>(pInfoBase));
    }
    mFocusUpdateDelayFrame = 1;
}

void uGUIMyRoomPopup::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase != nullptr) {
        pItemBase->mpRefUIFocus = nullptr;
        // workaround
        auto* const t1 = reinterpret_cast<u8*>(pItemBase);
        reinterpret_cast<cReferenceUIPullDown*>(t1 + 0xe0)->deleteMsgList();
        auto* const t2 = *reinterpret_cast<cGUIInstNull**>(t1 + 0x60);
        if (t2 != nullptr) {
            t2->setVisible(false);
        }
    }
}

MtObject* uGUIMyRoomPopup::MyDTI::newInstance() const {
    return new (16u) uGUIMyRoomPopup;
}

void uGUIMyRoomPopup::cList::setup(uGUIMyRoomPopup& owner) {
    cGUIObjPolygon* obj_mask01_mask00 = nullptr;
    owner.getCastObject(obj_mask01_mask00, 369, 2);
    cGUIInstAnimation* inst_scr_bar01 = nullptr;
    owner.getCastInstance(inst_scr_bar01, 366);
    cGUIInstNull* inst_null_list02 = nullptr;
    owner.getCastInstance(inst_null_list02, 373);
    if (obj_mask01_mask00 != nullptr && inst_scr_bar01 != nullptr && inst_null_list02 != nullptr) {
        mScrollList.mpOwner = &owner;
        mScrollList.mpSetupFunc = static_cast<uGUIBase::cScrollList::SetupFunc>(&uGUIMyRoomPopup::showListItem);
        mScrollList.mpHideFunc = static_cast<uGUIBase::cScrollList::HideFunc>(&uGUIMyRoomPopup::hideListItem);
        mScrollList.cScrollCtrl::setup(&owner, inst_scr_bar01, inst_null_list02, obj_mask01_mask00);
        if (inst_scr_bar01 != nullptr) {
            inst_scr_bar01->setVisible(false);
        }
        mScrollList.setSeqChangeCallSetupFunc(true);
        mMaskHeight = obj_mask01_mask00->getSize().y;
    }
    {
        const s32 cursor_list_y = owner.getVariableInitParamS32FromId(25);
        mItemSpacing = cursor_list_y;
    }
    {
        cGUIInstNull* inst_null_list03 = nullptr;
        owner.getCastInstance(inst_null_list03, 374);
        if (inst_null_list03 != nullptr) {
            for (u32 i = 0; i < ITEM_NUM_MAX; i++) {
                cItem& item = mItems[i];
                item.setup(owner, inst_null_list03);
                mScrollList.addItem(&item);
            }
            cGUIUtility::setVisible(inst_null_list03, false);
            cGUIUtility::setExecute(inst_null_list03, false);
        }
    }
    resetList();
}

void uGUIMyRoomPopup::cList::setItems(const nGUIMyRoom::cPopupListItems& listItems, MT_CTSTR removeString, cGUIControlMgr& controlMgr, u32 controlId, u32 parentId, s32 movePos) {
    mScrollList.clearInfo();
    const s32 item_spacing = static_cast<s32>(mItemSpacing);
    const u32 item_num = listItems.getItemNum();
    for (u32 item_i = 0; item_i < item_num; item_i++) {
        uGUIMyRoomPopup::cList::cInfo* const info = new (16u) uGUIMyRoomPopup::cList::cInfo;
        if (info != nullptr) {
            const f32 item_top = item_i * item_spacing;
            const f32 item_bottom = item_top + item_spacing;
            const MT_CTSTR item_str = listItems.getItemString(item_i);
            const u32 item_list_index = listItems.getItemListIndex(item_i);
            const u32 item_list_size = listItems.getItemListSize(item_i);
            info->mTopPos = item_top;
            info->mBottomPos = item_bottom;
            info->setString(item_str);
            info->setListIndex(item_list_index);
            info->setListSize(item_list_size);
            for (u32 item_list_i = 0; item_list_i < item_list_size; item_list_i++) {
                MT_CTSTR item_list_str = listItems.getItemListString(item_i, item_list_i);
                if (item_list_str == nullptr) {
                    item_list_str = removeString;
                }
                info->setListString(item_list_i, item_list_str);
            }
            mScrollList.addInfo(info);
        }
    }
    resetList();
    controlMgr.addChildControl(parentId, movePos, 0, &mScrollList, controlId);
    mScrollList.setMsgEventFunc(&uGUIMyRoomPopup::evCtrlScrollList);
}

const MtDTI& uGUIMyRoomPopup::cList::cInfo::getDTI() const {
    return uGUIMyRoomPopup::cList::cInfo::DTI;
}

uGUIMyRoomPopup::cList::cInfo::~cInfo() {
    DDON_STUB("uGUIMyRoomPopup::cList::cInfo::~cInfo")
    /* stub */
}

void uGUIMyRoomPopup::cList::cInfo::addMouseTouchList(cControl* control, s32 pos) {
    if (control == nullptr) {
        return;
    }
    if (static_cast<cItem*>(mpItem) == nullptr) {
        return;
    }
    if (static_cast<cItem*>(mpItem)->mMode == uGUIMyRoomPopup::cList::cItem::MODE_PULLDOWN) {
        static_cast<cItem*>(mpItem)->mPulldown.addMouseTouchList(control, pos, 0, true);
    } else {
        if (static_cast<cItem*>(mpItem)->mMode == uGUIMyRoomPopup::cList::cItem::MODE_CHECKBOX) {
            cGUIInstAnimation* t0 = static_cast<cItem*>(mpItem)->mCheckbox.mpInstance;
            control->addMouseTouchListLight(static_cast<cGUIInstance*>(t0), static_cast<cGUIObject*>((&static_cast<cItem*>(mpItem)->mCheckbox)->getMouseOverObject()), pos, 0);
        }
    }
}

__attribute__((weak)) void uGUIMyRoomPopup::cList::cInfo::setListSize(u32 listSize) {
    DDON_STUB("uGUIMyRoomPopup::cList::cInfo::setListSize")
    /* stub */
}

void uGUIMyRoomPopup::cList::cInfo::setListString(u32 listIndex, MT_CTSTR str) {
    if (listIndex < mList.size()) {
        mList[listIndex] = str;
    }
}

MtObject* uGUIMyRoomPopup::cList::cInfo::MyDTI::newInstance() const {
    return new (16u) uGUIMyRoomPopup::cList::cInfo;
}

const MtDTI& uGUIMyRoomPopup::cList::cItem::getDTI() const {
    return uGUIMyRoomPopup::cList::cItem::DTI;
}

void uGUIMyRoomPopup::cList::cItem::setup(uGUIMyRoomPopup& owner, cGUIInstNull* inst_null_list03) {
    if (inst_null_list03 != nullptr) {
        cGUIInstNull* inst_copy;
        inst_copy = static_cast<cGUIInstNull*>(owner.ManageDuplicateAuto(inst_null_list03));
        if (inst_copy != nullptr) {
            mpINST_Null_list03 = inst_copy;
            mDefaultNullPriority = inst_copy->getPriority();
            cGUIInstAnimation* inst_msg_popcheck = static_cast<cGUIInstAnimation*>(inst_copy->getDuplicateInstanceFromId(0x160u));
            if (inst_msg_popcheck != nullptr) {
                mpOBJ_msg_popcheck_m_popcheck = static_cast<cGUIObjMessage*>(owner.getObjectFromId(inst_msg_popcheck, 0xdu));
            }
            cGUIInstAnimation* inst_msg_poppulldown = static_cast<cGUIInstAnimation*>(inst_copy->getDuplicateInstanceFromId(0x162u));
            if (inst_msg_poppulldown != nullptr) {
                mpInstRootPulldown = inst_msg_poppulldown;
                mpOBJ_msg_poppulldown_m_poppulldowm = static_cast<cGUIObjMessage*>(owner.getObjectFromId(inst_msg_poppulldown, 0xeu));
            }
            cGUIInstAnimation* inst_checkbox = static_cast<cGUIInstAnimation*>(inst_copy->getDuplicateInstanceFromId(0x161u));
            if (inst_checkbox != nullptr) {
                mpInstRootCheckbox = inst_checkbox;
                mCheckbox.setup(&owner, inst_checkbox);
            }
            cGUIInstAnimation* inst_msg_pulldown = static_cast<cGUIInstAnimation*>(inst_copy->getDuplicateInstanceFromId(0x163u));
            cGUIInstAnimation* inst_mask_pulldown = static_cast<cGUIInstAnimation*>(inst_copy->getDuplicateInstanceFromId(0x167u));
            cGUIInstAnimation* inst_window00 = static_cast<cGUIInstAnimation*>(inst_copy->getDuplicateInstanceFromId(0x165u));
            cGUIInstAnimation* inst_cursor000 = static_cast<cGUIInstAnimation*>(inst_copy->getDuplicateInstanceFromId(0x174u));
            cGUIInstAnimation* inst_mask_pulldownlist = static_cast<cGUIInstAnimation*>(inst_copy->getDuplicateInstanceFromId(0x166u));
            cGUIInstAnimation* inst_msg_list = static_cast<cGUIInstAnimation*>(inst_copy->getDuplicateInstanceFromId(0x164u));
            cGUIInstNull* inst_null_pull_scroll = static_cast<cGUIInstNull*>(inst_copy->getDuplicateInstanceFromId(0x169u));
            cGUIInstNull* inst_null_scroll01 = static_cast<cGUIInstNull*>(inst_copy->getDuplicateInstanceFromId(0x16cu));
            cGUIInstAnimation* inst_scr_bar = static_cast<cGUIInstAnimation*>(inst_copy->getDuplicateInstanceFromId(0x16au));
            if (inst_msg_pulldown != nullptr && inst_mask_pulldown != nullptr && inst_window00 != nullptr && inst_cursor000 != nullptr && inst_mask_pulldownlist != nullptr && inst_msg_list != nullptr && inst_null_pull_scroll != nullptr && inst_null_scroll01 != nullptr && inst_scr_bar != nullptr) {
                mPulldown.setup(&owner, inst_msg_pulldown, inst_mask_pulldown, inst_window00, inst_cursor000, inst_mask_pulldownlist, inst_msg_list, inst_null_pull_scroll, inst_null_scroll01, inst_scr_bar, 0.0f, PULLDOWN_VISIBLE_SIZE);
            }
        }
    }
}

bool uGUIMyRoomPopup::cList::cItem::moveEvent(uGUIMyRoomPopup& owner, uGUIMyRoomPopup::cList& list, uGUIMyRoomPopup::cList::cInfo& info, nGUIMyRoom::cPopupListInputEventHandler* popupListInputEventHandler) {
    // Approximate from the ELF
    if (mMode == MODE_PULLDOWN) {
        mPulldown.moveEvent();
        if (mPulldown.isDecide()) {
            const u32 item_list_index = mPulldown.getIdx();
            info.mListIndex = item_list_index;
            if (popupListInputEventHandler != nullptr) {
                if (list.mScrollList.mpVCtrl != nullptr) {
                    const u32 item_index = list.mScrollList.mpVCtrl->getCurrentPos();
                    popupListInputEventHandler->onPopupListInputEventChange(owner, item_index, item_list_index);
                    if (mPulldown.mState == uGUIBase::cReferenceUIPullDown::STATE_NONE) {
                        info.mBottomPos = info.mTopPos + mDefaultItemSpacing;
                        mDefaultItemSpacing = 0.0f;
                        if (mpINST_Null_list03 != nullptr) {
                            mpINST_Null_list03->setPriority(mDefaultNullPriority);
                        }
                        list.mScrollList.setupList(list.mMaskHeight, list.mMaskHeight, false);
                        list.mScrollList.setSliderPos(list.mScrollList.getSliderPos(), true);
                        list.mScrollList.setListPos(true);
                        return false;
                    } else {
                        return true;
                    }
                } else {
                    popupListInputEventHandler->onPopupListInputEventChange(owner, 0u, item_list_index);
                    if (mPulldown.mState == uGUIBase::cReferenceUIPullDown::STATE_NONE) {
                        info.mBottomPos = info.mTopPos + mDefaultItemSpacing;
                        mDefaultItemSpacing = 0.0f;
                        if (mpINST_Null_list03 != nullptr) {
                            mpINST_Null_list03->setPriority(mDefaultNullPriority);
                        }
                        list.mScrollList.setupList(list.mMaskHeight, list.mMaskHeight, false);
                        list.mScrollList.setSliderPos(list.mScrollList.getSliderPos(), true);
                        list.mScrollList.setListPos(true);
                        return false;
                    } else {
                        return true;
                    }
                }
            } else {
                if (mPulldown.mState == uGUIBase::cReferenceUIPullDown::STATE_NONE) {
                    info.mBottomPos = info.mTopPos + mDefaultItemSpacing;
                    mDefaultItemSpacing = 0.0f;
                    if (mpINST_Null_list03 != nullptr) {
                        mpINST_Null_list03->setPriority(mDefaultNullPriority);
                    }
                    list.mScrollList.setupList(list.mMaskHeight, list.mMaskHeight, false);
                    list.mScrollList.setSliderPos(list.mScrollList.getSliderPos(), true);
                    list.mScrollList.setListPos(true);
                    return false;
                } else {
                    return true;
                }
            }
        } else {
            if (mPulldown.mState == uGUIBase::cReferenceUIPullDown::STATE_NONE) {
                info.mBottomPos = info.mTopPos + mDefaultItemSpacing;
                mDefaultItemSpacing = 0.0f;
                if (mpINST_Null_list03 != nullptr) {
                    mpINST_Null_list03->setPriority(mDefaultNullPriority);
                }
                list.mScrollList.setupList(list.mMaskHeight, list.mMaskHeight, false);
                list.mScrollList.setSliderPos(list.mScrollList.getSliderPos(), true);
                list.mScrollList.setListPos(true);
                return false;
            } else {
                return true;
            }
        }
    } else {
        return true;
    }
}

bool uGUIMyRoomPopup::cList::cItem::onDecide(uGUIMyRoomPopup& owner, uGUIMyRoomPopup::cList& list, uGUIMyRoomPopup::cList::cInfo& info, nGUIMyRoom::cPopupListInputEventHandler* popupListInputEventHandler) {
    if (mMode == MODE_PULLDOWN) {
        if (!mPulldown.mIsForbid && (mPulldown.mState == uGUIBase::cReferenceUIPullDown::STATE_NONE)) {
            mPulldown.mState = uGUIBase::cReferenceUIPullDown::STATE_OPEN_INIT;
            const f32 bottom_pos = info.mBottomPos;
            mDefaultItemSpacing = bottom_pos - info.mTopPos;
            info.mBottomPos = bottom_pos + mPulldown.mListSizeH;
            if (mpINST_Null_list03 != nullptr) {
                mpINST_Null_list03->setPriority(mDefaultNullPriority + 1u);
            }
            list.mScrollList.setupList(list.mMaskHeight, list.mMaskHeight, false);
            list.mScrollList.setSliderPos(list.mScrollList.getSliderPos(), true);
            list.mScrollList.setListPos(true);
            return true;
        }
    } else {
        if (mMode == MODE_CHECKBOX) {
            if (!mCheckbox.mIsForbid) {
                mCheckbox.mCheck = !mCheckbox.mCheck;
                mCheckbox._update();
            }
            info.mListIndex = mCheckbox.mCheck;
            if (popupListInputEventHandler != nullptr) {
                if (list.mScrollList.mpVCtrl != nullptr) {
                    const u32 item_index = list.mScrollList.mpVCtrl->getCurrentPos();
                    popupListInputEventHandler->onPopupListInputEventChange(owner, item_index, mCheckbox.mCheck);
                    return false;
                }
                popupListInputEventHandler->onPopupListInputEventChange(owner, 0u, mCheckbox.mCheck);
            }
        }
    }
    return false;
}

__attribute__((weak)) void uGUIMyRoomPopup::cList::cItem::show(uGUIMyRoomPopup::cList::cInfo& info) {
    DDON_STUB("uGUIMyRoomPopup::cList::cItem::show")
    /* stub */
}

MtObject* uGUIMyRoomPopup::cList::cItem::MyDTI::newInstance() const {
    return new (16u) uGUIMyRoomPopup::cList::cItem;
}

inline uGUIMyRoomBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMyRoomBase::MyDTI uGUIMyRoomBase::DTI("uGUIMyRoomBase", &::uGUIBaseExtWindow::DTI, 3520ul, 0u, 0u);

inline uGUIMyRoom::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMyRoom::MyDTI uGUIMyRoom::DTI("uGUIMyRoom", &::uGUIMyRoomBase::DTI, 5632ul, 0u, 0u);

inline uGUIMyRoom::cList::cInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMyRoom::cList::cInfo::MyDTI uGUIMyRoom::cList::cInfo::DTI("uGUIMyRoom::cList::cInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

inline uGUIMyRoom::cList::cItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMyRoom::cList::cItem::MyDTI uGUIMyRoom::cList::cItem::DTI("uGUIMyRoom::cList::cItem", &::uGUIBase::cScrollListItemBase::DTI, 104ul, 0u, 0u);

inline uGUIMyRoomPopup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMyRoomPopup::MyDTI uGUIMyRoomPopup::DTI("uGUIMyRoomPopup", &::uGUIMyRoomBase::DTI, 19392ul, 0u, 0u);

inline uGUIMyRoomPopup::cList::cInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMyRoomPopup::cList::cInfo::MyDTI uGUIMyRoomPopup::cList::cInfo::DTI("uGUIMyRoomPopup::cList::cInfo", &::uGUIBase::cScrollListInfoBase::DTI, 88ul, 0u, 0u);

inline uGUIMyRoomPopup::cList::cItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMyRoomPopup::cList::cItem::MyDTI uGUIMyRoomPopup::cList::cItem::DTI("uGUIMyRoomPopup::cList::cItem", &::uGUIBase::cScrollListItemBase::DTI, 1792ul, 0u, 0u);

inline uGUIMyRoom::cTitle::cTitle() {
    mpOBJ_msg_title_m_title00 = nullptr;
    mpOBJ_msg_title_m_title01 = nullptr;
}

