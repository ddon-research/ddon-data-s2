// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uGUICredit.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIObjTextureRef.h"
#include "../../XFramework/cGUIObject.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rTexture.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sMouse.h"
#include "../../XFramework/sRender.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const s32 x_pos_tbl[10] = {
    0,
    -270,
    330,
    -10,
    10,
    0,
    -250,
    390,
    -90,
    230,
};

const MtDTI& uGUICredit::getDTI() const {
    return uGUICredit::DTI;
}

void* uGUICredit::operator new(size_t sz, u32 align) {
    return uGUICredit::getAllocator()->memAlloc(sz, align, uGUICredit::DTI.getID());
}

__attribute__((noinline)) uGUICredit::~uGUICredit() {
    DDON_STUB("uGUICredit::~uGUICredit")
    /* stub */
}

__attribute__((weak)) bool uGUICredit::loadResource() {
    DDON_STUB("uGUICredit::loadResource")
    return {};
}

__attribute__((weak)) void uGUICredit::setup() {
    DDON_STUB("uGUICredit::setup")
    /* stub */
}

void uGUICredit::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

__attribute__((weak)) void uGUICredit::moveInput() {
    DDON_STUB("uGUICredit::moveInput")
    /* stub */
}

void uGUICredit::moveEvent() {
    if (mInputEventId != 66) {
        return;
    }
    if (mCreditType == 1) {
        sGame::getInstance()->fadeOut(30.0f, 0u);
        static_cast<sSoundExt*>(sSound::getInstance())->fadeOutStream(mpSoundRes, 31u, 0xFFFFFFFFFFFFFFFFul, 1000u, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICredit::updateFadeOut);
}

void uGUICredit::updateInit() {
    // Approximate from the ELF
    if (mCreditType == 1) {
        sGame::getInstance()->fadeIn(30.0f, 0u);
        static_cast<sSoundExt*>(sSound::getInstance())->requestStream(mpSoundRes, 34u, reinterpret_cast<const uintptr>(this), static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICredit::updateWait);
}

void uGUICredit::updateWait() {
    mSpdRate = 1.0f;
    if (mCreditType != 1) {
        if ((sMouse::mpInstance)->mState[sInputManager::getInstance()->mMouseCurrentType].az > 0) {
            mSpdRate = 12.0f;
        }
        if (sInputManager::getInstance()->getKeyCommon(nKeyCustom::KEY_CUSTOM_UI_MOUSE_DECIDE, nKeyCustom::GET_ON, nKeyCustom::MODE_CUSTOM, 0u) != 0) {
            mSpdRate = 0.0f;
        }
        if (sInputManager::getInstance()->getKeyCommon(nKeyCustom::KEY_CUSTOM_KEY_UP, nKeyCustom::GET_ON, nKeyCustom::MODE_CUSTOM, 0u) != 0) {
            mSpdRate = 6.0f;
        } else {
            if (sInputManager::getInstance()->getKeyCommon(nKeyCustom::KEY_CUSTOM_KEY_DOWN, nKeyCustom::GET_ON, nKeyCustom::MODE_CUSTOM, 0u) != 0) {
                mSpdRate = 0.25f;
            } else {
                if (sInputManager::getInstance()->getKeyCommon(nKeyCustom::KEY_CUSTOM_UI_Y, nKeyCustom::GET_ON, nKeyCustom::MODE_CUSTOM, 0u) != 0) {
                    mSpdRate = 0.0f;
                }
            }
        }
    }
    updateDisp();
}

void uGUICredit::updateFadeOut() {
    mSpdRate = 1.0f;
    if (mCreditType == 1) {
        if (sGame::getInstance()->isFadeEnd()) {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICredit::updateExit);
        } else {
            updateDisp();
        }
    } else {
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICredit::updateExit);
    }
}

void uGUICredit::updateExit() {
    setPS4ShareNG(false);
    end();
}

__attribute__((weak)) void uGUICredit::updateDisp() {
    DDON_STUB("uGUICredit::updateDisp")
    /* stub */
}

u32 uGUICredit::evCtrlSkip(cControl::Message* msg) {
    setInputEvent(66u);
    return 1;
}

inline uGUICredit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICredit::MyDTI uGUICredit::DTI("uGUICredit", &::uGUIBase::DTI, 6224ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICredit::MyDTI::newInstance() const {
    return new (16u) uGUICredit;
}

const MtDTI& uGUICredit::cElement::getDTI() const {
    return uGUICredit::cElement::DTI;
}

uGUICredit::cElement::~cElement() {
    // Approximate from the ELF
}

inline uGUICredit::cElement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICredit::cElement::MyDTI uGUICredit::cElement::DTI("uGUICredit::cElement", &::MtObject::DTI, 96ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICredit::cElement::MyDTI::newInstance() const {
    DDON_STUB("uGUICredit::cElement::MyDTI::newInstance")
    return nullptr;
}

template MtTypedArray<uGUICredit::cElement>::~MtTypedArray();

