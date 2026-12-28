// Reconstructed from the game's DWARF debug information.
#include <new>
#include "sMouseExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sMouse.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sMouseExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sMouseExt::MyDTI sMouseExt::DTI("sMouseExt", &::sMouse::DTI, 2768ul, 0u, 0u);

MtObject* sMouseExt::MyDTI::newInstance() const {
    return new (16u) sMouseExt;
}

void* sMouseExt::operator new(size_t sz, u32 align) {
    return sMouseExt::getAllocator()->memAlloc(sz, align, sMouseExt::DTI.getID());
}

sMouseExt::sMouseExt() {
    mStateExt.rep_timer[1] = 0;
    mStateExt.rep_timer[0] = 0;
    mStateExt.rep = 0;
    mStateExt.trg = 0;
    mStateExt.release = 0;
    mStateExt.on = 0;
    mStateExt.old = 0;
}

sMouseExt::~sMouseExt() {
}

void sMouseExt::createProperty(MtPropertyList& s) {
    this->sMouse::createProperty(s);
}

MtUI* sMouseExt::createUI(MtProperty& prop) {
    return this->sMouse::createUI(prop);
}

void sMouseExt::move() {
    ::sMouse::move();
    STATE_EXT* ps = &mStateExt;
    s32 axis_z = getAxisZ(TYPE_DEFAULT);
    ps->old = ps->on;
    ps->on = 0;
    if (axis_z < 0) {
        ps->on |= BUTTON_EX_WB;
    } else if (axis_z > 0) {
        ps->on |= BUTTON_EX_WF;
    }
    ps->change = ps->on ^ ps->old;
    ps->trg = ps->change & ps->on;
    ps->release = ps->change & ps->old;
    ps->rep = 0;
    for (u32 j = 0; j < 2; j++) {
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

sMouse::TYPE sMouseExt::getCurrentType() {
    return TYPE_DEFAULT;
}

bool sMouseExt::isConnect() {
    return isMouseConnected(0);
}

const MtDTI& sMouseExt::getDTI() const {
    return sMouseExt::DTI;
}

