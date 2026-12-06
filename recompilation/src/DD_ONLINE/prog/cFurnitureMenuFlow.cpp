// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cFurnitureMenuFlow.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cFurniture.h"
#include "../../XFramework/cResource.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "nFurnitureMenuFlow.h"
#include "nGUIMyRoom.h"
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

const MtDTI& cFurnitureMenuFlow::getDTI() const {
    return cFurnitureMenuFlow::DTI;
}

cFurnitureMenuFlow::cFurnitureMenuFlow() {
    DDON_STUB("cFurnitureMenuFlow::cFurnitureMenuFlow")
    /* stub */
}

cFurnitureMenuFlow::~cFurnitureMenuFlow() {
    DDON_STUB("cFurnitureMenuFlow::~cFurnitureMenuFlow")
    /* stub */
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

__attribute__((weak)) void cFurnitureMenuFlow::start(cFurniture& furniture, rFurnitureGroup* furnitureGroups, rGUIMessage* furnitureGroupNames, rFurnitureLayout* furnitureLayouts, rGUIMessage* furnitureLayoutNames, MT_CTSTR pawnName, u32 pawnJobId, u32 pawnJobLevel, u32 pawnCraftLevel) {
    DDON_STUB("cFurnitureMenuFlow::start")
    /* stub */
}

__attribute__((weak)) void cFurnitureMenuFlow::end() {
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

__attribute__((weak)) void cFurnitureMenuFlow::move(cFurniture& furniture) {
    DDON_STUB("cFurnitureMenuFlow::move")
    /* stub */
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

__attribute__((weak)) void cFurnitureMenuFlow::onListInputEventDecide(uGUIMyRoom& guiMyRoom, u32 itemIndex) {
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

__attribute__((weak)) void cFurnitureMenuFlow::moveStateMyRoomPopupLoad(uGUIMyRoomPopup& guiMyRoomPopup, uGUIMyRoom& guiMyRoom, cFurniture& furniture) {
    DDON_STUB("cFurnitureMenuFlow::moveStateMyRoomPopupLoad")
    /* stub */
}

inline cFurnitureMenuFlow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFurnitureMenuFlow::MyDTI cFurnitureMenuFlow::DTI("cFurnitureMenuFlow", &::cUIObject::DTI, 232ul, 0u, 0u);

__attribute__((weak)) MtObject* cFurnitureMenuFlow::MyDTI::newInstance() const {
    DDON_STUB("cFurnitureMenuFlow::MyDTI::newInstance")
    return nullptr;
}

