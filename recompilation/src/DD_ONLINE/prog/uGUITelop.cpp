// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUITelop.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUITelop::getDTI() const {
    return uGUITelop::DTI;
}

void* uGUITelop::operator new(size_t sz, u32 align) {
    return uGUITelop::getAllocator()->memAlloc(sz, align, uGUITelop::DTI.getID());
}

uGUITelop::uGUITelop() : uGUIBase(0, false) {
    mType = TYPE_CUTIN;
    mCntSkip = 0.0f;
    mCurrentPage = 0;
    memset(&mData, 0, sizeof(mData));
    memset(mPage, 0, sizeof(mPage));
    mpGUIRes = nullptr;
    mpMessageResource = nullptr;
    mMessageIndex = 0;
    mReserve = false;
    setEndType(ENDTYPE_KILL);
    setArcTag(rArchiveListArray::convTagId("uGUITelop"), 0, false);
}

uGUITelop::~uGUITelop() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpMessageResource != nullptr) {
        mpMessageResource->release();
        mpMessageResource = nullptr;
    }
}

void uGUITelop::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "MessageResource", "resource", reinterpret_cast<MT_MFUNC>(&::uGUITelop::getMessageResource), reinterpret_cast<MT_MFUNC>(&::uGUITelop::setMessageResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "MessageIndex", reinterpret_cast<MT_MFUNC>(&::uGUITelop::getMessageIndex), reinterpret_cast<MT_MFUNC>(&::uGUITelop::setMessageIndex), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mCntSkip", &mCntSkip, 0u, 0u);
}

bool uGUITelop::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_TELOP_GUI"), 129u, 1401260344l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUITelop::setup() {
    DDON_STUB("uGUITelop::setup")
    /* stub */
}

void uGUITelop::move() {
    if (mReserve) {
        if (mIsEndLoadResource) {
            if (mpMessageResource != nullptr) {
                if (mpMessageResource->isUsage()) {
                    mReserve = false;
                    setMessage(mpMessageResource->getMessage(mMessageIndex), 0u);
                }
            }
        }
    }
    this->uGUIBase::move();
}

static auto ddon_emit_0x01b07ce0 __attribute__((used)) = &uGUITelop::getMessageResource;

void uGUITelop::setMessageResource(rGUIMessage* pRes) {
    if (mpMessageResource != nullptr) {
        mpMessageResource->release();
        mpMessageResource = nullptr;
    }
    mpMessageResource = pRes;
    mReserve = true;
    if (pRes == nullptr) {
        return;
    }
    pRes->addRef();
}

__attribute__((weak)) void uGUITelop::setNameNpc(MT_CTSTR msg, u32 uPage) {
    DDON_STUB("uGUITelop::setNameNpc")
    /* stub */
}

__attribute__((weak)) void uGUITelop::setMessage(MT_CTSTR msg, u32 uPage) {
    DDON_STUB("uGUITelop::setMessage")
    /* stub */
}

void uGUITelop::setCntSkipChk(f32 fCnt, u32 uPage) {
    if (uPage <= 63u) {
        mPage[uPage].mEnable = true;
        mPage[uPage].mCntSkipChk = fCnt;
    }
}

static auto ddon_emit_0x01b07cf0 __attribute__((used)) = &uGUITelop::getMessageIndex;

void uGUITelop::setMessageIndex(u32 n) {
    mMessageIndex = n;
    mReserve = true;
}

u32 uGUITelop::getPageNum() {
    unsigned int i0_1 = 0;
    for (bool* v0_2 = &mPage[0].mEnable; i0_1 <= 63u; i0_1 += 1u, v0_2 += 32) {
        if (!(*v0_2)) {
            return i0_1;
        }
    }
    return 64;
}

u32 uGUITelop::getFinalPageIdx() {
    unsigned int i0_1 = 0;
    for (bool* v0_2 = &mPage[0].mEnable; i0_1 <= 63u; i0_1 += 1u, v0_2 += 32) {
        if (!(*v0_2)) {
            return i0_1;
        }
    }
    return 0;
}

void uGUITelop::ejectPage() {
    mCntSkip = 0.0f;
    mCurrentPage++;
    if (mCurrentPage >= PAGE_MAX || !mPage[mCurrentPage].mEnable) {
        setNextFunc(&uGUITelop::updateExit);
        return;
    }
    setObjectMessage(mData.mpObjMsgName, mPage[mCurrentPage].mNameNpc, 0, false);
    setObjectMessage(mData.mpObjMsgMsg, mPage[mCurrentPage].mMessage, 0, false);
    adjustPositionName();
}

void uGUITelop::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITelop::updateWait);
}

void uGUITelop::updateWait() {
    if (mType != 1) {
        return;
    }
    if (mCurrentPage <= 63u) {
        if (mPage[mCurrentPage].mEnable) {
            f32 t0 = mPage[mCurrentPage].mCntSkipChk;
            if (t0 >= 0.0f) {
                mCntSkip = mCntSkip + (sMain::getInstance()->mDeltaTime / sMain::getInstance()->mFps);
                if (mCntSkip >= t0) {
                    ejectPage();
                }
            }
        } else {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITelop::updateExit);
        }
    } else {
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITelop::updateExit);
    }
}

void uGUITelop::updateExit() {
    end();
}

inline uGUITelop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUITelop::MyDTI uGUITelop::DTI("uGUITelop", &::uGUIBase::DTI, 4384ul, 0u, 0u);

MtObject* uGUITelop::MyDTI::newInstance() const {
    return new (16u) uGUITelop;
}

