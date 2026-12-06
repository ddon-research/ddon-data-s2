// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cControl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cInputTextKeyboardHook.h"
#include "../../XFramework/cUnit.h"
#include "nGUIExt.h"
#include "../../generated/shared/nKeyCustom.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sInputManager.h"
#include "sKeyboardInterface.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cControl::getDTI() const {
    return cControl::DTI;
}

void* cControl::operator new(size_t sz, u32 align) {
    return cControl::getAllocator()->memAlloc(sz, align, cControl::DTI.getID());
}

__attribute__((weak)) bool cControl::IsSameKeycode(const nInputTextKeyboardHook::Keycode& keycode, nKeyCustom::KB_CUSTOM kbCustom) {
    DDON_STUB("cControl::IsSameKeycode")
    return {};
}

__attribute__((weak)) bool cControl::IsTrigger(nGUIExt::MSG_REASON msgReason) {
    DDON_STUB("cControl::IsTrigger")
    return {};
}

__attribute__((weak)) bool cControl::IsRepeat(nGUIExt::MSG_REASON msgReason) {
    DDON_STUB("cControl::IsRepeat")
    return {};
}

__attribute__((weak)) void cControl::resetMessageEvent() {
    DDON_STUB("cControl::resetMessageEvent")
    /* stub */
}

__attribute__((weak)) void cControl::updateButton(nGUIExt::MSG_REASON Reason, cControl::BUTTON_INFO bt) {
    DDON_STUB("cControl::updateButton")
    /* stub */
}

__attribute__((weak)) void cControl::checkLoop(u32 uKeyOnF, s32 sMoveDir, nGUIExt::MSG_REASON Reason, s32& sAddPos) {
        if (mIsSetNoMoveEvent) {
            if (!mEnableLoop && !mEnableTrgLoop) {
                return;
            }
            if (getItemNum() < 2) {
                return;
            }
        }
        if (getItemNum() < 2 || sMoveDir == 0) {
            sAddPos = 0;
            return;
        }
        if (mEnableLoop && (uKeyOnF & (KONF_TRG | KONF_REP))) {
            return;
        }
        if (mEnableTrgLoop && (uKeyOnF & KONF_TRG)) {
            return;
        }
        if (sMoveDir < 0) {
            if (getCurrentPos() <= 0) {
                sAddPos = 0;
            }
        } else {
            if (getCurrentPos() >= getItemNum() - 1) {
                sAddPos = 0;
            }
        }
}

bool cControl::isTabType() const {
    return false;
}

s32 cControl::getInputDirection(nGUIExt::MSG_REASON Reason) const {
    return 0;
}

__attribute__((weak)) bool cControl::moveKey(nGUIExt::MSG_REASON reason) {
    DDON_STUB("cControl::moveKey")
    return {};
}

__attribute__((weak)) void cControl::moveKey() {
    DDON_STUB("cControl::moveKey")
    /* stub */
}

__attribute__((weak)) u32 cControl::moveMessageEvent(cControl::Message* pMsg) {
    DDON_STUB("cControl::moveMessageEvent")
    return {};
}

u32 cControl::addMouseTouchList(cGUIInstance* pInst, s32 sPos, u32 uMOType, u32 uAnmType) {
    return addMouseTouchList(pInst, static_cast<cGUIObject*>(nullptr), sPos, static_cast<cGUIObject*>(nullptr), uMOType, uAnmType, -1);
}

__attribute__((weak)) u32 cControl::addMouseTouchList(cGUIInstance* pInst, cGUIObject* pObj, s32 sPos, cGUIObject* pObjMO, u32 uMOType, u32 uAnmType, s32 sClickVol) {
    DDON_STUB("cControl::addMouseTouchList")
    return {};
}

u32 cControl::addMouseTouchListLight(cGUIInstance* pInstHit, cGUIObject* pObjHit, s32 sPos, s32 sClickVol) {
    return addMouseTouchList(pInstHit, pObjHit, sPos, static_cast<cGUIObject*>(nullptr), 1u, 1u, sClickVol);
}

void cControl::clearMouseTouchList() {
    // Approximate from the ELF
    if (mMouseExec.mMTI.mLength != 0) {
        u32 v0_0 = mMouseExec.mMTI.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mMouseExec.mMTI.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mMouseExec.mMTI.mpArray[i0_3];
                v1_0 = mMouseExec.mMTI.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mMouseExec.mMTI.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMouseExec.mMTI.mpArray));
    }
    mMouseExec.mMTI.mBufsiz = 0;
    mMouseExec.mMTI.mLength = 0;
    mMouseExec.mIsMouseOver = false;
    mMouseExec.mIsOOMT = false;
    mMouseExec.mMouseOverIndex = 0;
    mMouseExec.mMTI.mpArray = nullptr;
}

__attribute__((weak)) void cControl::eraseMouseTouchList(s32 sPos) {
    DDON_STUB("cControl::eraseMouseTouchList")
    /* stub */
}

__attribute__((weak)) void cControl::eraseMouseTouchListVol(s32 sClickVol) {
    DDON_STUB("cControl::eraseMouseTouchListVol")
    /* stub */
}

__attribute__((weak)) void cControl::eraseMouseTouchListPosVol(s32 sPos, s32 sClickVol) {
    DDON_STUB("cControl::eraseMouseTouchListPosVol")
    /* stub */
}

void cControl::setMouseTouchListPos(u32 uIdx, s32 sPos) {
    // Approximate from the ELF
    if (uIdx < mMouseExec.mMTI.mLength) {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mMouseExec.mMTI.getBuffer()[static_cast<int>(uIdx)]) + 56) = static_cast<unsigned int>(sPos);
    }
}

__attribute__((weak)) void cControl::setMouseTouchListMask(u32 uIdx, cGUIObject* pObjMask) {
    DDON_STUB("cControl::setMouseTouchListMask")
    /* stub */
}

s32 cControl::getMouseOverPos() const {
    // Approximate from the ELF
    if (mMouseExec.mIsMouseOver) {
        if (mMouseExec.mMouseOverIndex < mMouseExec.mMTI.mLength) {
            if (mMouseExec.mMTI.mpArray[mMouseExec.mMouseOverIndex] != nullptr) {
                return static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mMouseExec.mMTI.mpArray[mMouseExec.mMouseOverIndex]) + 56));
            }
        }
    }
    return -1;
}

s32 cControl::getMouseOverClickVol() const {
    // Approximate from the ELF
    if (mMouseExec.mIsMouseOver) {
        if (mMouseExec.mMouseOverIndex < mMouseExec.mMTI.mLength) {
            if (mMouseExec.mMTI.mpArray[mMouseExec.mMouseOverIndex] != nullptr) {
                return static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mMouseExec.mMTI.mpArray[mMouseExec.mMouseOverIndex]) + 72));
            }
        }
    }
    return -1;
}

void cControl::setMouseTouchListLimitedReason(u32 uIdx, u32 limitedReasonFlags) {
    // Approximate from the ELF
    if (uIdx < mMouseExec.mMTI.mLength) {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mMouseExec.mMTI.getBuffer()[static_cast<int>(uIdx)]) + 88) = limitedReasonFlags;
    }
}

__attribute__((weak)) void cControl::setMouseTouchListData(u32 uIdx, MtObject* pData) {
    DDON_STUB("cControl::setMouseTouchListData")
    /* stub */
}

void cControl::setUsePresetSE(bool bUse) {
    mUsePresetSE = bUse;
}

void cControl::setPresetSE(u32 uIdx, u32 uSEId) {
    if (uIdx <= 49u) {
        mTblPresetSE[uIdx] = uSEId;
    }
}

u32 cControl::getPresetSEId(nGUIExt::MSG_REASON reason) const {
    if (static_cast<unsigned int>(reason) <= 49) {
        return mTblPresetSE[reason];
    } else {
        return 0;
    }
}

void cControl::reqPresetSE(cControl::Message* pMsg) {
    if (mUsePresetSE) {
        if (pMsg != nullptr) {
            if (pMsg->reason <= 49) {
                reqPresetSE(pMsg->reason);
            }
        }
    }
}

void cControl::reqPresetSE(nGUIExt::MSG_REASON reason) {
    if (mUsePresetSE) {
        if (reason <= 49) {
            if (mTblPresetSE[reason] != 0) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, mTblPresetSE[reason]);
            }
        }
    }
}

bool cControl::isCanUsePresetSE(cControl::Message* pMsg) {
    if (mUsePresetSE) {
        if (pMsg != nullptr) {
            return pMsg->reason <= 49;
        }
    }
    return false;
}

__attribute__((weak)) bool cControl::execute() {
    DDON_STUB("cControl::execute")
    return {};
}

bool cControl::isExecuteEnable() {
    if (mpParentGUI != nullptr) {
        if (mpParentGUI->isEnableControlExecution() && ((mCtrlF & 32u) == 0)) {
            return mFocus;
        }
    }
    return false;
}

bool cControl::isMouseMove() {
    return (mCtrlF & 16u) == 0;
}

void cControl::setFocus(bool flag) {
    // Approximate from the ELF
    mFocus = flag;
    cControl* t0 = mpChild;
    if (t0 != nullptr) {
        if (t0->getBindPos() != -1) {
            if (t0->getBindPos() == mCurrentPos) {
                t0->setFocus(flag);
            } else {
                t0->setFocus(false);
            }
        } else {
            t0->setFocus(flag);
        }
        if (t0->mpNext != nullptr) {
            for (cControl* v0_3 = t0->mpNext;;) {
                if (v0_3->getBindPos() != -1) {
                    if (v0_3->getBindPos() == mCurrentPos) {
                        v0_3->setFocus(mFocus);
                    } else {
                        v0_3->setFocus(false);
                    }
                } else {
                    v0_3->setFocus(flag);
                }
                if (v0_3->mpNext != nullptr) {
                    v0_3 = v0_3->mpNext;
                } else {
                    break;
                }
            }
        }
    }
}

void cControl::setLoop(bool flag) {
    mEnableLoop = flag;
}

void cControl::setTrgLoop(bool flag) {
    mEnableTrgLoop = flag;
}

__attribute__((weak)) void cControl::setCurrentPos(s32 sPos, bool bDisableLoop) {
    DDON_STUB("cControl::setCurrentPos")
    /* stub */
}

__attribute__((weak)) u32 cControl::resetItemNum(s32 num, const u32* tags, s32 pos) {
    u32* t1 = mTags;
    u32 oldTag = mCurrentPos;
    if (t1 != nullptr) {
        oldTag = t1[mCurrentPos];
    }
    
    if (num > 0) {
        if (t1 != nullptr) {
            MtMemoryAllocator::getAllocator(cUnit::DTI)->memFree(mTags);
            mTags = nullptr;
        }
        mItemNum = num;
        if (tags != nullptr) {
            mTags = static_cast<u32*>(MtMemoryAllocator::getAllocator(cUnit::DTI)->memAlloc(sizeof(u32) * mItemNum, 16));
            memcpy(mTags, tags, sizeof(u32) * mItemNum);
        }
        setCurrentPos(pos, false);
    }
    return oldTag;
}

void cControl::setParent(cControl* parent, s32 bind_pos) {
    // Approximate from the ELF
    if (parent->mpChild != nullptr) {
        cControl* v0_0 = parent->mpChild;
        for (;;) {
            if (v0_0->mpNext != nullptr) {
                v0_0 = v0_0->mpNext;
            } else {
                break;
            }
        }
        v0_0->mpNext = this;
    } else {
        parent->mpChild = this;
    }
    mpParent = parent;
    mBindPos = bind_pos;
}

__attribute__((weak)) f32 cControl::getRatioMultiLine(s32 DispRange) const {
    DDON_STUB("cControl::getRatioMultiLine")
    return {};
}

f32 cControl::getRatio() const {
    if (mItemNum > 1) {
        return static_cast<float>(mCurrentPos) / static_cast<float>(mItemNum - 1);
    } else {
        return 0.0f;
    }
}

s32 cControl::getDetailPos() const {
    // Approximate from the ELF
    if (mMouseExec.mIsMouseOver) {
        if (mMouseExec.mMouseOverIndex < mMouseExec.mMTI.mLength) {
            if (mMouseExec.mMTI.mpArray[mMouseExec.mMouseOverIndex] != nullptr) {
                if (static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mMouseExec.mMTI.mpArray[mMouseExec.mMouseOverIndex]) + 56)) <= -1) {
                    return getCurrentPos();
                } else {
                    return static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mMouseExec.mMTI.mpArray[mMouseExec.mMouseOverIndex]) + 56));
                }
            } else {
                return getCurrentPos();
            }
        } else {
            return getCurrentPos();
        }
    } else {
        return getCurrentPos();
    }
}

cControl::cControl(s32 num, const u32* tags, s32 visible) {
    DDON_STUB("cControl::cControl")
    /* stub */
}

cControl::~cControl() {
    // Approximate from the ELF
    if (mTags == nullptr) {
        return;
    }
    MtMemoryAllocator::getAllocator(cUnit::DTI)->memFree(static_cast<void*>(mTags));
}

inline cControl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cControl::MyDTI cControl::DTI("cControl", &::MtObject::DTI, 3144ul, 0u, 1u);

MtObject* cControl::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& cControl::cMouseExecution::getDTI() const {
    return cControl::cMouseExecution::DTI;
}

cControl::cMouseExecution::~cMouseExecution() {
}

__attribute__((weak)) void cControl::cMouseExecution::move() {
    DDON_STUB("cControl::cMouseExecution::move")
    /* stub */
}

inline cControl::cMouseExecution::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cControl::cMouseExecution::MyDTI cControl::cMouseExecution::DTI("cControl::cMouseExecution", &::MtObject::DTI, 56ul, 0u, 1u);

MtObject* cControl::cMouseExecution::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& cControl::cMouseExecution::cMouseTouchInfo::getDTI() const {
    return cControl::cMouseExecution::cMouseTouchInfo::DTI;
}

inline cControl::cMouseExecution::cMouseTouchInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cControl::cMouseExecution::cMouseTouchInfo::MyDTI cControl::cMouseExecution::cMouseTouchInfo::DTI("cControl::cMouseExecution::cMouseTouchInfo", &::MtObject::DTI, 96ul, 0u, 1u);

MtObject* cControl::cMouseExecution::cMouseTouchInfo::MyDTI::newInstance() const {
    return nullptr;
}

template MtTypedArray<cControl::cMouseExecution::cMouseTouchInfo>::~MtTypedArray();

