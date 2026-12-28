// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include "nDrawResource.h"
#include "../MT/MtCRC.h"
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "sRender.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nDraw::Resource::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::Resource::MyDTI nDraw::Resource::DTI("nDraw::Resource", &::MtObject::DTI, 24ul, 0u, 1u);

s32 nDraw::Resource::mRenderFrame;

s32 nDraw::Resource::mProtectFrame;

MtObject* nDraw::Resource::MyDTI::newInstance() const {
    return nullptr;
}

nDraw::Resource::Resource() {
    mRefFrame = -1;
    mRefCount = 1;
    mCRC = 0;
}

bool nDraw::Resource::addRef() {
    s32 rc = mRefCount;
    do {
        s32 rrc = rc + 1;
        s32 res = sceAtomicCompareAndSwap32(&mRefCount, rc, rrc);
        if (res == rc) {
            return true;
        }
        rc = mRefCount;
    } while (rc >= 0);
    return false;
}

bool nDraw::Resource::incRefCount() {
    s32 rc = mRefCount;
    do {
        s32 rrc = rc + 1;
        s32 res = sceAtomicCompareAndSwap32(&mRefCount, rc, rrc);
        if (res == rc) {
            return true;
        }
        rc = mRefCount;
    } while (rc >= 0);
    return false;
}

void nDraw::Resource::calcCRC(const void* pbuf, u32 bytes) {
    u32 t0 = 0xffffffff;
    if ((bytes & 3) != 0) {
        const u8* t1 = static_cast<const u8*>(pbuf);
        while (bytes != 0) {
            t0 = (t0 >> 8) ^ MtCRC::mCRCtable[(t0 & 0xff) ^ *t1++];
            bytes--;
        }
    } else {
        const u32* t1 = static_cast<const u32*>(pbuf);
        const u32 t2 = bytes >> 2;
        for (u32 t3 = 0; t3 < t2; t3++) {
            const u32 t4 = t1[t3];
            t0 = (t0 >> 8) ^ MtCRC::mCRCtable[(t0 & 0xff) ^ (t4 >> 24)];
            t0 = (t0 >> 8) ^ MtCRC::mCRCtable[(t0 ^ (t4 >> 16)) & 0xff];
            t0 = (t0 >> 8) ^ MtCRC::mCRCtable[(t0 ^ (t4 >> 8)) & 0xff];
            t0 = (t0 >> 8) ^ MtCRC::mCRCtable[(t0 ^ t4) & 0xff];
        }
    }
    mCRC = t0;
}

void nDraw::Resource::release() {
    s32 t0;
    do {
        t0 = mRefCount;
    } while (sceAtomicCompareAndSwap32(&mRefCount, t0, t0 - 1) != t0);
    const s32 rc = t0 - 1;
    if (rc != 0) {
        return;
    }
    if (mRefFrame >= mRenderFrame) {
        sRender::getInstance()->addProtectResource(this);
    } else {
        delete this;
    }
}

s32 nDraw::Resource::decRefCount() {
    s32 rc;
    do {
        rc = mRefCount;
    } while (sceAtomicCompareAndSwap32(&mRefCount, rc, rc - 1) != rc);
    return rc - 1;
}

void nDraw::Resource::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "RefCount", &mRefCount, 3u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mRefFrame", &mRefFrame, 3u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mCRC", &mCRC, 3u, 0u);
}

bool nDraw::Resource::terminate(s32 destruction_seed) {
    return sceAtomicCompareAndSwap32(&mRefCount, destruction_seed, INVALID_REF) == destruction_seed;
}

const MtDTI& nDraw::Resource::getDTI() const {
    return nDraw::Resource::DTI;
}

void nDraw::Resource::setDmyU32(u32) {
}

void nDraw::Resource::setDmyBool(bool) {
}

