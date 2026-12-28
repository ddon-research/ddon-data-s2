// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cCursor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "sInputManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cCursor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCursor::MyDTI cCursor::DTI("cCursor", &::MtObject::DTI, 32ul, 0u, 0u);

MtObject* cCursor::MyDTI::newInstance() const {
    return new (16u) cCursor;
}

cCursor::cCursor() {
    mIsClamp = false;
    mIsStop = false;
    mIsLoop = false;
    mIsTrg = false;
    mIsArrowOnly = false;
    mMaxY = 0;
    mMinY = 0;
    mMaxX = 0;
    mMinX = 0;
}

cCursor::~cCursor() {
}

void cCursor::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mIsStop", &mIsStop, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsLoop", &mIsLoop, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsTrg", &mIsTrg, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsArrowOnly", &mIsArrowOnly, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxX", &mMaxX, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMinX", &mMinX, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxY", &mMaxY, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMinY", &mMinY, 0u, 0u);
}

void cCursor::setupX(s32 min, s32 max, bool loop, bool trg, bool arrowOnly, bool clamp) {
    mMinX = min;
    mMaxX = max;
    mIsLoop = loop;
    mIsTrg = trg;
    mIsArrowOnly = arrowOnly;
    mIsClamp = clamp;
}

void cCursor::setupY(s32 min, s32 max, bool loop, bool trg, bool arrowOnly, bool clamp) {
    mMinY = min;
    mMaxY = max;
    mIsLoop = loop;
    mIsTrg = trg;
    mIsArrowOnly = arrowOnly;
    mIsClamp = clamp;
}

s32 cCursor::updateX(s32& cursor) {
    if (mIsStop) {
        return 0;
    }
    s32 ret = 0;
    u32 input;
    if (mIsTrg) {
        input = sInputManager::getInstance()->getSystemKeyTrigger(nKeyCustom::KEY_CUSTOM_KEY_LEFT, 0);
        if (!mIsArrowOnly) {
            input |= sInputManager::getInstance()->getSystemKeyTrigger(nKeyCustom::KEY_CUSTOM_LSTICK_LEFT, 0);
        }
    } else {
        input = sInputManager::getInstance()->getSystemKeyRepeat(nKeyCustom::KEY_CUSTOM_KEY_LEFT, 0);
        if (!mIsArrowOnly) {
            input |= sInputManager::getInstance()->getSystemKeyRepeat(nKeyCustom::KEY_CUSTOM_LSTICK_LEFT, 0);
        }
    }
    if (input) {
        cursor--;
        ret = -1;
        if (cursor < mMinX) {
            if (mIsLoop) {
                cursor = mMaxX;
            } else {
                cursor = mMinX;
            }
        }
    } else {
        if (mIsTrg) {
            input = sInputManager::getInstance()->getSystemKeyTrigger(nKeyCustom::KEY_CUSTOM_KEY_RIGHT, 0);
            if (!mIsArrowOnly) {
                input |= sInputManager::getInstance()->getSystemKeyTrigger(nKeyCustom::KEY_CUSTOM_LSTICK_RIGHT, 0);
            }
        } else {
            input = sInputManager::getInstance()->getSystemKeyRepeat(nKeyCustom::KEY_CUSTOM_KEY_RIGHT, 0);
            if (!mIsArrowOnly) {
                input |= sInputManager::getInstance()->getSystemKeyRepeat(nKeyCustom::KEY_CUSTOM_LSTICK_RIGHT, 0);
            }
        }
        if (input) {
            cursor++;
            ret = 1;
            if (cursor > mMaxX) {
                if (mIsLoop) {
                    cursor = mMinX;
                } else {
                    cursor = mMaxX;
                }
            }
        }
    }
    if (mIsClamp) {
        if (cursor < mMinX) {
            cursor = mMinX;
        } else if (cursor > mMaxX) {
            cursor = mMaxX;
        }
    }
    return ret;
}

s32 cCursor::updateY(s32& cursor) {
    if (mIsStop) {
        return 0;
    }
    s32 ret = 0;
    u32 input;
    if (mIsTrg) {
        input = sInputManager::getInstance()->getSystemKeyTrigger(nKeyCustom::KEY_CUSTOM_KEY_UP, 0);
        if (!mIsArrowOnly) {
            input |= sInputManager::getInstance()->getSystemKeyTrigger(nKeyCustom::KEY_CUSTOM_LSTICK_UP, 0);
        }
    } else {
        input = sInputManager::getInstance()->getSystemKeyRepeat(nKeyCustom::KEY_CUSTOM_KEY_UP, 0);
        if (!mIsArrowOnly) {
            input |= sInputManager::getInstance()->getSystemKeyRepeat(nKeyCustom::KEY_CUSTOM_LSTICK_UP, 0);
        }
    }
    if (input) {
        cursor--;
        ret = -1;
        if (cursor < mMinY) {
            if (mIsLoop) {
                cursor = mMaxY;
            } else {
                cursor = mMinY;
            }
        }
    } else {
        if (mIsTrg) {
            input = sInputManager::getInstance()->getSystemKeyTrigger(nKeyCustom::KEY_CUSTOM_KEY_DOWN, 0);
            if (!mIsArrowOnly) {
                input |= sInputManager::getInstance()->getSystemKeyTrigger(nKeyCustom::KEY_CUSTOM_LSTICK_DOWN, 0);
            }
        } else {
            input = sInputManager::getInstance()->getSystemKeyRepeat(nKeyCustom::KEY_CUSTOM_KEY_DOWN, 0);
            if (!mIsArrowOnly) {
                input |= sInputManager::getInstance()->getSystemKeyRepeat(nKeyCustom::KEY_CUSTOM_LSTICK_DOWN, 0);
            }
        }
        if (input) {
            cursor++;
            ret = 1;
            if (cursor > mMaxY) {
                if (mIsLoop) {
                    cursor = mMinY;
                } else {
                    cursor = mMaxY;
                }
            }
        }
    }
    if (mIsClamp) {
        if (cursor < mMinY) {
            cursor = mMinY;
        } else if (cursor > mMaxY) {
            cursor = mMaxY;
        }
    }
    return ret;
}

const MtDTI& cCursor::getDTI() const {
    return cCursor::DTI;
}

