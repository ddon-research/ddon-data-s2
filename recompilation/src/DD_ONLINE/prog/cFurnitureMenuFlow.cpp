// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cFurnitureMenuFlow.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cFurniture.h"
#include "../../XFramework/cResource.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "nFurnitureMenuFlow.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nGUIMyRoom.h"
#include "../../generated/shared/nSound.constants.h"
#include "rFurnitureItem.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uGUIBase.h"
#include "uGUIBaseExt.h"
#include "uGUIMyRoom.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cFurnitureMenuFlow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFurnitureMenuFlow::MyDTI cFurnitureMenuFlow::DTI("cFurnitureMenuFlow", &::cUIObject::DTI, 232ul, 0u, 0u);

MtObject* cFurnitureMenuFlow::MyDTI::newInstance() const {
    return new (16u) cFurnitureMenuFlow;
}

cFurnitureMenuFlow::cFurnitureMenuFlow() : mStateId(), mFurnitureGroups(nullptr), mFurnitureGroupNames(nullptr), mFurnitureLayouts(nullptr), mFurnitureLayoutNames(nullptr), mGUIMyRoom(nullptr), mGUIMyRoomPopup(nullptr), mPawnJobId(255), mPawnJobLevel(0), mPawnCraftLevel(0), mCameraNo(0xffffffff), mItemId(0xffffffff), mItemIdRequest(0xffffffff) {
}

cFurnitureMenuFlow::~cFurnitureMenuFlow() {
    end();
}

void cFurnitureMenuFlow::end() {
    if (mGUIMyRoomPopup != nullptr) {
        mGUIMyRoomPopup->kill();
        mGUIMyRoomPopup = nullptr;
    }
    if (mGUIMyRoom != nullptr) {
        mGUIMyRoom->kill();
        mGUIMyRoom = nullptr;
    }
    mFurnitureListItems.release();
    mFurnitureGroupListItems.release();
    if (mFurnitureGroups != nullptr) {
        mFurnitureGroups->release();
        mFurnitureGroups = nullptr;
    }
    if (mFurnitureGroupNames != nullptr) {
        mFurnitureGroupNames->release();
        mFurnitureGroupNames = nullptr;
    }
    if (mFurnitureLayouts != nullptr) {
        mFurnitureLayouts->release();
        mFurnitureLayouts = nullptr;
    }
    if (mFurnitureLayoutNames != nullptr) {
        mFurnitureLayoutNames->release();
        mFurnitureLayoutNames = nullptr;
    }
    mStateId = STATE_ID_INVALID;
}

void cFurnitureMenuFlow::updatePtr() {
    if (mGUIMyRoom != nullptr) {
        if (!mGUIMyRoom->isEnable()) {
            mGUIMyRoom = nullptr;
        }
    }
    if (mGUIMyRoomPopup == nullptr) {
        return;
    }
    if (mGUIMyRoomPopup->isEnable()) {
        return;
    }
    mGUIMyRoomPopup = nullptr;
}

void cFurnitureMenuFlow::start(cFurniture& furniture, rFurnitureGroup* furnitureGroups, rGUIMessage* furnitureGroupNames, rFurnitureLayout* furnitureLayouts, rGUIMessage* furnitureLayoutNames, MT_CTSTR pawnName, u32 pawnJobId, u32 pawnJobLevel, u32 pawnCraftLevel) {
    if (furnitureGroups == nullptr || furnitureGroupNames == nullptr || furnitureLayouts == nullptr || furnitureLayoutNames == nullptr) {
        return;
    }
    uGUIMyRoom* const gui_my_room = new (16u) uGUIMyRoom;
    if (gui_my_room == nullptr) {
        return;
    }
    sUnit::getInstance()->addBottom(LINE_18, gui_my_room, sUnitExt::GPT_UI_SUB);
    mGUIMyRoom = gui_my_room;
    furnitureGroups->addRef();
    mFurnitureGroups = furnitureGroups;
    furnitureGroupNames->addRef();
    mFurnitureGroupNames = furnitureGroupNames;
    furnitureLayouts->addRef();
    mFurnitureLayouts = furnitureLayouts;
    furnitureLayoutNames->addRef();
    mFurnitureLayoutNames = furnitureLayoutNames;
    mPawnName = pawnName;
    mPawnJobId = pawnJobId;
    mPawnJobLevel = pawnJobLevel;
    mPawnCraftLevel = pawnCraftLevel;
    mFurnitureGroupListItems.init(furniture, furnitureGroups, furnitureGroupNames, furnitureLayouts, furnitureLayoutNames);
    mStateId = STATE_ID_MYROOM_LOAD;
}

void cFurnitureMenuFlow::move(cFurniture& furniture) {
    const STATE_ID state_id = mStateId;
    if (state_id != STATE_ID_INVALID) {
        uGUIMyRoom* const gui_my_room = mGUIMyRoom;
        if (gui_my_room == nullptr) {
            end();
        } else {
            switch (state_id) {
            case STATE_ID_MYROOM_LOAD:
                moveStateMyRoomLoad(*gui_my_room, furniture);
                break;
            case STATE_ID_MYROOM_INPUT:
                break;
            default:
            {
                uGUIMyRoomPopup* const gui_my_room_popup = mGUIMyRoomPopup;
                if (gui_my_room_popup == nullptr) {
                    end();
                    break;
                }
                switch (state_id) {
                case STATE_ID_MYROOM_POPUP_LOAD:
                    moveStateMyRoomPopupLoad(*gui_my_room_popup, *gui_my_room, furniture);
                    break;
                case STATE_ID_MYROOM_POPUP_INPUT:
                    moveStateMyRoomPopupInput(*gui_my_room_popup, *gui_my_room, furniture);
                    break;
                case STATE_ID_MYROOM_POPUP_CANCEL:
                    moveStateMyRoomPopupCancel(*gui_my_room_popup, *gui_my_room, furniture);
                    break;
                case STATE_ID_MYROOM_POPUP_DECIDE:
                    moveStateMyRoomPopupDecide(*gui_my_room_popup, *gui_my_room, furniture);
                    break;
                case STATE_ID_MYROOM_POPUP_WAIT:
                    moveStateMyRoomPopupWait(*gui_my_room_popup, *gui_my_room, furniture);
                    break;
                default:
                    break;
                }
                break;
            }
            }
        }
    }
    if (mCameraNo != 0xffffffff) {
        static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraCmnEvtResource(mCameraNo, nullptr, false);
    }
}

void cFurnitureMenuFlow::moveStateMyRoomPopupLoad(uGUIMyRoomPopup& guiMyRoomPopup, uGUIMyRoom& guiMyRoom, cFurniture& furniture) {
    if (guiMyRoomPopup.isAttachedResource()) {
        const u32 furniture_group_list_item_index = guiMyRoom.getItemIndex();
        const MT_CTSTR furniture_group_name = mFurnitureGroupListItems.getItemString(furniture_group_list_item_index);
        const u32 furniture_group_id = mFurnitureGroupListItems.getGroupId(furniture_group_list_item_index);
        mFurnitureListItems.init(furniture_group_id, furniture, mFurnitureLayouts, mFurnitureLayoutNames);
        guiMyRoomPopup.setTitle(furniture_group_name);
        guiMyRoomPopup.setListItems(mFurnitureListItems);
        guiMyRoomPopup.setInputEventHandler(this);
        guiMyRoomPopup.show();
        mStateId = STATE_ID_MYROOM_POPUP_INPUT;
    }
}

bool cFurnitureMenuFlow::isMove() const {
    return mStateId != STATE_ID_INVALID;
}

bool cFurnitureMenuFlow::isRoomWearCamera() const {
    return mCameraNo == 128;
}

void cFurnitureMenuFlow::onListInputEventSelect(uGUIMyRoom& guiMyRoom, u32 itemIndex) {
    mCameraNo = mFurnitureGroupListItems.getCameraNo(itemIndex);
}

void cFurnitureMenuFlow::onListInputEventDecide(uGUIMyRoom& guiMyRoom, u32 itemIndex) {
    uGUIMyRoomPopup* const gui_my_room_popup = new (16u) uGUIMyRoomPopup();
    if (gui_my_room_popup == nullptr) {
        return;
    }
    
    const u32 move_line = sUnit::getInstance()->getNextMoveLineId(guiMyRoom.getMoveLine());
    const u64 unit_group = guiMyRoom.getUnitGroup();
    // workaround
    const u32 next_base_pointer_priority = guiMyRoom.getBasePointerPriority() - *reinterpret_cast<const u32*>(reinterpret_cast<const unsigned char*>(static_cast<const uGUIBase*>(&guiMyRoom)) + 0x6a0);
    sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(move_line), gui_my_room_popup, unit_group);
    *reinterpret_cast<u32*>(reinterpret_cast<unsigned char*>(static_cast<uGUIBase*>(gui_my_room_popup)) + 0x69c) = next_base_pointer_priority;
    mGUIMyRoomPopup = gui_my_room_popup;
    guiMyRoom.pauseInput(true);
    mStateId = STATE_ID_MYROOM_POPUP_LOAD;
}

void cFurnitureMenuFlow::onListInputEventCancel(uGUIMyRoom& guiMyRoom) {
    mCameraNo = 0xFFFFFFFF;
    end();
}

void cFurnitureMenuFlow::onPopupListInputEventSelect(uGUIMyRoomPopup& guiMyRoomPopup, u32 itemIndex, u32 itemListIndex) {
    mItemId = mFurnitureListItems.getItemId(itemIndex, itemListIndex);
    mItemIdRequest = 0xFFFFFFFF;
}

void cFurnitureMenuFlow::onPopupListInputEventChange(uGUIMyRoomPopup& guiMyRoomPopup, u32 itemIndex, u32 itemListIndex) {
    mItemIdRequest = mFurnitureListItems.getItemId(itemIndex, itemListIndex);
}

void cFurnitureMenuFlow::onPopupListInputEventDecide(uGUIMyRoomPopup& guiMyRoomPopup) {
    guiMyRoomPopup.pauseInput(true);
    mStateId = STATE_ID_MYROOM_POPUP_DECIDE;
}

void cFurnitureMenuFlow::onPopupListInputEventCancel(uGUIMyRoomPopup& guiMyRoomPopup) {
    guiMyRoomPopup.pauseInput(true);
    mStateId = STATE_ID_MYROOM_POPUP_CANCEL;
}

const MtDTI& cFurnitureMenuFlow::getDTI() const {
    return cFurnitureMenuFlow::DTI;
}

