// Reconstructed from the game's DWARF debug information.
#include <new>
#include <libsysmodule.h>
#include <string.h>
#include "sKeyboard.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtString.h"
#include "cSystem.h"
#include "../generated/shared/ime_types.h"
#include "sApp.h"
#include "sMain.h"
#include "sMouse.h"
#include "sUserManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sKeyboard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sKeyboard::MyDTI sKeyboard::DTI("sKeyboard", &::cSystem::DTI, 2688ul, 0u, 0u);

alignas(1) unsigned char sKeyboard_mKbAssign_bytes[144] __asm__("_ZN9sKeyboard9mKbAssignE") = {0x00, 0x00, 0x00, 0x00, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5a, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x30, 0x0d, 0x1b, 0x08, 0x09, 0x20, 0xbd, 0xde, 0xc0, 0xdb, 0xdc, 0xdd, 0xbb, 0xba, 0x00, 0xbc, 0xbe, 0xbf, 0x00, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7a, 0x7b, 0x2a, 0x91, 0x13, 0x2d, 0x24, 0x21, 0x2e, 0x23, 0x22, 0x27, 0x25, 0x28, 0x26, 0x90, 0x6f, 0x6a, 0x6d, 0x6b, 0x0d, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x60, 0x6e, 0x00, 0x5d, 0x00, 0x00, 0x7c, 0x7d, 0x7e, 0x7f, 0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xe2, 0x00, 0xdc, 0x1c, 0x1d, 0x00, 0x00, 0x00, 0x00};

sKeyboard* sKeyboard::mpInstance;

MtObject* sKeyboard::MyDTI::newInstance() const {
    return new (16u) sKeyboard;
}

sKeyboard::sKeyboard() {
    mpInstance = this;
    mRepeatStartTime = 500;
    mRepeatTime = 100;
    mActive = true;
    memset(mVKTable, 0, sizeof(mVKTable));
    memset(mState, 0, sizeof(mState));
    s32 ret = sceSysmoduleLoadModule(SCE_SYSMODULE_LIBIME);
    memset(&mKeyboardParam, 0, sizeof(mKeyboardParam));
    mKeyboardParam.option = 0x1fu;
    mKeyboardParam.arg = this;
    mKeyboardParam.handler = keyboardEvent;
    memset(mState, 0, sizeof(mState));
    mIsDisconnected = false;
    mTryConnection = true;
    mIsSystemIntercepted = false;
}

__attribute__((weak)) void sKeyboard::keyboardEvent(void* arg, const SceImeEvent* e) {
    DDON_STUB("sKeyboard::keyboardEvent")
    /* stub */
}

sKeyboard::~sKeyboard() {
    s32 ret = sceSysmoduleUnloadModule(SCE_SYSMODULE_LIBIME);
    mpInstance = nullptr;
}

__attribute__((weak)) void sKeyboard::updateState(sKeyboard::STATE* pstate) {
    DDON_STUB("sKeyboard::updateState")
    /* stub */
}

void sKeyboard::clearKeyState() {
    memset(static_cast<void*>(&mState[0]), 0, 2240ul);
}

void sKeyboard::move() {
    for (u32 i = 0; i < MAX_TYPE; i++) {
        for (u32 j = 0; j < 8; j++) {
            mState[i].old[j] = mState[i].on[j];
        }
    }
    u32 currentType = 0;
    STATE* pstate;
    if (sApp::getInstance()->isActive()) {
        updateState(pstate);
    }
    u64 timer = sMain::getInstance()->getTimer();
    for (u32 i = 0; i < MAX_TYPE; i++) {
        STATE* ps = &mState[i];
        for (u32 j = 0; j < 8; j++) {
            ps->change[j] = ps->on[j] ^ ps->old[j];
            ps->trg[j] = ps->on[j] & ps->change[j];
            ps->release[j] = ps->old[j] & ps->change[j];
            ps->rep[j] = 0;
        }
        for (u32 j = 0; j < 256; j++) {
            if (ps->on[j / 32] & (1 << (j % 32))) {
                if (ps->rep_timer[j] != 0) {
                    if (timer - ps->rep_timer[j] >= mRepeatStartTime) {
                        ps->rep_timer[j] = timer + mRepeatTime - mRepeatStartTime;
                        ps->rep[j / 32] |= 1 << (j % 32);
                    }
                } else {
                    ps->rep_timer[j] = timer;
                    ps->rep[j / 32] |= 1 << (j % 32);
                }
            } else {
                ps->rep_timer[j] = 0;
            }
        }
    }
}

sKeyboard::TYPE sKeyboard::getCurrentType() {
    return TYPE_DEFAULT;
}

void sKeyboard::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mRepeatStartTime", &mRepeatStartTime, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRepeatTime", &mRepeatTime, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mActive", &mActive, 2u, 0u);
}

MtUI* sKeyboard::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

const MtDTI& sKeyboard::getDTI() const {
    return sKeyboard::DTI;
}

inline void* sKeyboard::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::sKeyboard::DTI)->memAlloc(sz, align, ::sKeyboard::DTI.getID());
}

