// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cGUIPageList.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cUIObject.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cGUIPageList::getDTI() const {
    return cGUIPageList::DTI;
}

cGUIPageList::cGUIPageList() {
    mNumPager = nullptr;
    mCursor = nullptr;
    mControlMgr = nullptr;
    mOwner = nullptr;
    mListControlMgrId = 16;
    mParentControlMgrId = 16;
    mMoveParentPos = -1;
    mPageControlMgrId = 16;
    mItemIndex = 0;
    mFlags = 0;
    mCursorDefaultY = 0.0f;
}

cGUIPageList::~cGUIPageList() {
}

void cGUIPageList::setup(uGUIBase* owner, cGUIControlMgr* controlMgr, uGUIBase::cReferenceUIVlCursor* cursor, uGUIBase::cReferenceUINumPager* numPager) {
    if (owner == nullptr) {
        return;
    }
    if (controlMgr == nullptr) {
        return;
    }
    mOwner = owner;
    mControlMgr = controlMgr;
    mCursor = cursor;
    mNumPager = numPager;
    if (cursor == nullptr) {
        return;
    }
    mCursorDefaultY = cursor->mPosInit.y;
}

__attribute__((weak)) void cGUIPageList::setupControlList(u32 listControlMgrId, u32 categoryId, u32 listItemNum) {
    DDON_STUB("cGUIPageList::setupControlList")
    /* stub */
}

__attribute__((weak)) void cGUIPageList::setupControlList(u32 listControlMgrId, u32 categoryId, u32 parentControlMgrId, s32 moveParentPos, u32 parentItemNum, u32 listItemNum) {
    DDON_STUB("cGUIPageList::setupControlList")
    /* stub */
}

__attribute__((weak)) void cGUIPageList::setupControlPage(u32 pageControlMgrId, u32 categoryId, u32 pageNum) {
    DDON_STUB("cGUIPageList::setupControlPage")
    /* stub */
}

__attribute__((weak)) void cGUIPageList::setupControlPage(u32 pageControlMgrId, u32 categoryId, u32 parentControlMgrId, s32 moveParentPos, u32 parentItemNum, u32 listItemNum) {
    DDON_STUB("cGUIPageList::setupControlPage")
    /* stub */
}

__attribute__((weak)) void cGUIPageList::update() {
    DDON_STUB("cGUIPageList::update")
    /* stub */
}

__attribute__((weak)) s32 cGUIPageList::getPageNum() const {
    DDON_STUB("cGUIPageList::getPageNum")
    return {};
}

__attribute__((weak)) s32 cGUIPageList::getPageIndex() const {
    DDON_STUB("cGUIPageList::getPageIndex")
    return {};
}

__attribute__((weak)) s32 cGUIPageList::getDispItemNum() const {
    DDON_STUB("cGUIPageList::getDispItemNum")
    return {};
}

__attribute__((weak)) s32 cGUIPageList::getDispItemIndex() const {
    DDON_STUB("cGUIPageList::getDispItemIndex")
    return {};
}

f32 cGUIPageList::getCursorPosY(s32 dispItemIndex) const {
    if (mCursor != nullptr) {
        return mCursorDefaultY + (mCursor->mDistY * static_cast<float>(dispItemIndex));
    } else {
        return 0.0f;
    }
}

void cGUIPageList::getMouseCollision(cGUIInstance* & instance, cGUIObject* & object, s32 dispItemIndex) const {
    instance = nullptr;
    object = nullptr;
}

void cGUIPageList::clearMouseTouchList() {
    if (mControlMgr == nullptr) {
        return;
    }
    if (mListControlMgrId <= 15u) {
        if (mControlMgr->mControl[mListControlMgrId].mpScrollList != nullptr) {
            if (mControlMgr->mControl[mListControlMgrId].mpScrollList->getCtrl() != nullptr) {
                mControlMgr->mControl[mListControlMgrId].mpScrollList->getCtrl()->clearMouseTouchList();
            }
        } else {
            if (mControlMgr->mControl[mListControlMgrId].mpCtrl != nullptr) {
                mControlMgr->mControl[mListControlMgrId].mpCtrl->clearMouseTouchList();
            }
        }
    }
}

__attribute__((weak)) void cGUIPageList::updateMouseTouchList() {
    DDON_STUB("cGUIPageList::updateMouseTouchList")
    /* stub */
}

bool cGUIPageList::moveEvent(u32 eventId) {
    // Approximate from the ELF
    if ((mFlags & 1u) != 0) {
        if (static_cast<int>(eventId) <= 57) {
            if (eventId == 4) {
                return evMoveCursor();
            } else {
                return false;
            }
        } else {
            switch (eventId - 58u) {
                case 0:
                {
                    return evMoveParent(eventId);
                }
                case 1:
                {
                    return evMoveParent(eventId);
                }
                case 2:
                {
                    return evMoveParent(eventId);
                }
                case 3:
                {
                    return evMoveCursor();
                }
                case 4:
                {
                    return evMoveCursorLoop();
                }
                case 5:
                {
                    return evMovePage();
                }
                case 6:
                {
                    return evMoveCursor();
                }
                case 7:
                {
                    return evMoveCursor();
                }
                default:
                {
                    return false;
                }
            }
        }
    } else {
        return false;
    }
}

u32 cGUIPageList::evCtrlMoveParent(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::TRG_DOWN) {
            return 59;
        } else {
            if (msg->reason == nGUIExt::BTN_START) {
                return 58;
            } else {
                return 0;
            }
        }
    } else {
        return 0;
    }
}

u32 cGUIPageList::evCtrlMoveCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            if (msg->pSender->getCurrentPos() != msg->pSender->getOldPos()) {
                if (msg->reason == nGUIExt::TRG_DOWN) {
                    return static_cast<u32>((msg->pSender->getCurrentPos() < msg->pSender->getOldPos()) ? 62 : 61);
                } else {
                    if (msg->reason == nGUIExt::BTN_START) {
                        return static_cast<u32>((msg->pSender->getOldPos() < msg->pSender->getCurrentPos()) ? 62 : 61);
                    } else {
                        return 61;
                    }
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 cGUIPageList::evCtrlMovePage(cControl::Message* msg) {
    return 63;
}

__attribute__((weak)) u32 cGUIPageList::evCtrlMouseSelect(cControl::Message* msg) {
    DDON_STUB("cGUIPageList::evCtrlMouseSelect")
    return {};
}

__attribute__((weak)) u32 cGUIPageList::evCtrlMouseDecide(cControl::Message* msg) {
    DDON_STUB("cGUIPageList::evCtrlMouseDecide")
    return {};
}

__attribute__((weak)) bool cGUIPageList::evMoveParent(u32 eventId) {
    DDON_STUB("cGUIPageList::evMoveParent")
    return {};
}

__attribute__((weak)) bool cGUIPageList::evMoveCursor() {
    DDON_STUB("cGUIPageList::evMoveCursor")
    return {};
}

__attribute__((weak)) bool cGUIPageList::evMoveCursorLoop() {
    DDON_STUB("cGUIPageList::evMoveCursorLoop")
    return {};
}

__attribute__((weak)) bool cGUIPageList::evMovePage() {
    DDON_STUB("cGUIPageList::evMovePage")
    return {};
}

s32 cGUIPageList::setItemIndex(s32 itemIndex) {
    // Approximate from the ELF
    const s32 item_num = getItemNum();
    if (item_num > 0) {
        mItemIndex = static_cast<s32>(((item_num - 1) < static_cast<int>((itemIndex <= -1) ? 0u : static_cast<unsigned int>(itemIndex))) ? static_cast<unsigned int>(item_num - 1) : ((itemIndex <= -1) ? 0u : static_cast<unsigned int>(itemIndex)));
        return mItemIndex;
    } else {
        mItemIndex = 0;
        return 0;
    }
}

__attribute__((weak)) s32 cGUIPageList::setDispItemIndex(s32 dispItemIndex) {
    DDON_STUB("cGUIPageList::setDispItemIndex")
    return {};
}

inline cGUIPageList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIPageList::MyDTI cGUIPageList::DTI("cGUIPageList", &::cUIObject::DTI, 72ul, 0u, 1u);

MtObject* cGUIPageList::MyDTI::newInstance() const {
    return nullptr;
}

