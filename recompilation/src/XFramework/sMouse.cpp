// Reconstructed from the game's DWARF debug information.
#include <new>
#include <libsysmodule.h>
#include <string.h>
#include "sMouse.h"
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cSystem.h"
#include "../generated/shared/mouse.h"
#include "sApp.h"
#include "sMain.h"
#include "sRender.h"
#include "sUserManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using __int32_t = int;
using int32_t = __int32_t;
extern "C" int sceMouseClose(int32_t);
extern "C" int sceMouseInit();
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int sceMouseRead(int32_t, SceMouseData*, int32_t);

inline sMouse::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sMouse::MyDTI sMouse::DTI("sMouse", &::cSystem::DTI, 2728ul, 0u, 0u);

sMouse* sMouse::mpInstance;

MtObject* sMouse::MyDTI::newInstance() const {
    return new (16u) sMouse;
}

sMouse::sMouse() {
    // workaround
    extern int sceMouseOpen(s32, s32, s32, const void*) __asm__("sceMouseOpen");
    sMouse::mpInstance = this;
    mCurrentVisible = true;
    mCurrentClip = false;
    mActive = true;
    memset(mState, 0, sizeof(mState));
    mIsConnected[0] = false;
    for (u32 i = 0; i < MOUSE_MAX_NUM; i++) {
        mState[i].visible = true;
    }
    mRepeatStartTime = 500;
    mRepeatTime = 100;
    mMouseBaseSpeed = 2.0f;
    s32 ret = ::sceSysmoduleLoadModule(SCE_SYSMODULE_MOUSE);
    if (ret != 0) {
        return;
    }
    ret = ::sceMouseInit();
    if (ret != 0) {
        return;
    }
    mMouseHandle = sceMouseOpen(sUserManager::getInstance()->getInitialUserId(), 0, 0, nullptr);
    if (mMouseHandle < 0) {
        return;
    }
    memset(m_mouseData, 0, sizeof(m_mouseData));
    mIsSystemIntercepted = false;
}

sMouse::~sMouse() {
    sceMouseClose(mMouseHandle);
    sceSysmoduleUnloadModule(static_cast<uint16_t>(169));
    sMouse::mpInstance = nullptr;
}

void sMouse::setPosition(const MtPoint& pos, sMouse::TYPE type) {
    mState[type].pos.x = pos.x;
    mState[type].pos.y = pos.y;
}

void sMouse::updateState(sMouse::STATE* pstate) {
    u8 button = 0;
    memset(m_mouseData, 0, sizeof(m_mouseData));
    s32 ret = ::sceMouseRead(mMouseHandle, m_mouseData, MOUSE_MAX_CACHE);
    if (ret < 0) {
        return;
    }
    mIsSystemIntercepted = false;
    if (ret == 1 && !m_mouseData[0].connected) {
        for (s32 i = 0; i < MOUSE_MAX_NUM; i++) {
            mIsConnected[i] = false;
        }
        return;
    }
    if (ret == 0) {
        if (!mIsConnected[0]) {
            mIsConnected[0] = true;
        }
    }
    for (s32 i = 0; i < MOUSE_MAX_CACHE; i++) {
        if (!m_mouseData[i].connected) {
            break;
        }
        if (m_mouseData[i].buttons & 0x80000000u) {
            mIsSystemIntercepted = true;
            return;
        }
        button = m_mouseData[i].buttons;
        pstate->ax += m_mouseData[i].xAxis;
        pstate->ay += m_mouseData[i].yAxis;
        pstate->az += m_mouseData[i].wheel;
    }
    if (ret == 0) {
        button |= pstate->old;
    }
    pstate->on |= button;
    pstate->pos.x += pstate->ax;
    pstate->pos.y += pstate->ay;
}

void sMouse::move() {
    for (u32 i = 0; i < MAX_TYPE; i++) {
        mState[i].old = mState[i].on;
        mState[i].ax = mState[i].ay = mState[i].az = 0;
        mState[i].on = 0;
    }
    STATE* pstate = &mState[TYPE_DEFAULT];
    if (::sApp::getInstance()->isActive() && mActive) {
        updateState(pstate);
    }
    if (pstate->clip) {
        MtRect crt = ::sRender::getInstance()->getPresentRect();
        if (pstate->pos.x < crt.l || pstate->pos.x > crt.r || pstate->pos.y < crt.t || pstate->pos.y > crt.b) {
            pstate->pos.x = ::MtMath::mini(pstate->pos.x, crt.r - 1);
            pstate->pos.x = ::MtMath::maxi(pstate->pos.x, crt.l);
            pstate->pos.y = ::MtMath::mini(pstate->pos.y, crt.b - 1);
            pstate->pos.y = ::MtMath::maxi(pstate->pos.y, crt.t);
        }
    }
    for (u32 i = 0; i < MAX_TYPE; i++) {
        STATE* ps = &mState[i];
        ps->change = ps->on ^ ps->old;
        ps->trg = ps->change & ps->on;
        ps->release = ps->change & ps->old;
        ps->rep = 0;
        for (u32 j = 0; j < 8; j++) {
            if (ps->on & (1 << j)) {
                if (ps->rep_timer[j] != 0) {
                    if (::sMain::getInstance()->getTimer() - ps->rep_timer[j] >= mRepeatStartTime) {
                        ps->rep_timer[j] = ::sMain::getInstance()->getTimer() + mRepeatTime - mRepeatStartTime;
                        ps->rep |= 1 << j;
                    }
                } else {
                    ps->rep_timer[j] = ::sMain::getInstance()->getTimer();
                    ps->rep |= 1 << j;
                }
            } else {
                ps->rep_timer[j] = 0;
            }
        }
    }
}

void sMouse::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mRepeatStartTime", &mRepeatStartTime, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRepeatTime", &mRepeatTime, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mActive", &mActive, 2u, 0u);
}

MtUI* sMouse::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

sMouse::TYPE sMouse::getCurrentType() {
    return TYPE_DEFAULT;
}

bool sMouse::isMouseConnected(s32 no) {
    if (no > 0) {
        return false;
    } else {
        return mIsConnected[no];
    }
}

const MtDTI& sMouse::getDTI() const {
    return sMouse::DTI;
}

