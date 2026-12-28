// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rSoundSimpleCurve.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtSerializer.h"
#include "../../XFramework/cResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rSoundSimpleCurve::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundSimpleCurve::MyDTI rSoundSimpleCurve::DTI("rSoundSimpleCurve", &::cResource::DTI, 160ul, 0u, 0u);

inline rSoundSimpleCurve::Element::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundSimpleCurve::Element::MyDTI rSoundSimpleCurve::Element::DTI("rSoundSimpleCurve::Element", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* rSoundSimpleCurve::MyDTI::newInstance() const {
    return new (16u) rSoundSimpleCurve;
}

MtObject* rSoundSimpleCurve::Element::MyDTI::newInstance() const {
    return new (16u) rSoundSimpleCurve::Element;
}

rSoundSimpleCurve::Element::~Element() {
}

void rSoundSimpleCurve::Element::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mX", &mX, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mY", &mY, 0u, 0u);
}

MtUI* rSoundSimpleCurve::Element::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

rSoundSimpleCurve::~rSoundSimpleCurve() {
    if (mElementArray.mLength != 0) {
        u32 v0_0 = mElementArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mElementArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mElementArray.mpArray[i0_3];
                v1_0 = mElementArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mElementArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mElementArray.mpArray));
    }
    mElementArray.mpArray = nullptr;
    mElementArray.mBufsiz = 0;
    mElementArray.mLength = 0;
    f32* t0 = mpX;
    MtMemoryAllocator::getAllocator(rSoundSimpleCurve::DTI)->memFree(static_cast<void*>(t0));
    f32* t1 = mpY;
    MtMemoryAllocator::getAllocator(rSoundSimpleCurve::DTI)->memFree(static_cast<void*>(t1));
}

void rSoundSimpleCurve::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mElementArray", static_cast<MtObject*>(&mElementArray), 0u, 0u);
    this->cResource::createProperty(s);
}

MtUI* rSoundSimpleCurve::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

void rSoundSimpleCurve::updateData() {
    f32* t0 = mpX;
    if (t0 != nullptr) {
        if (mpY != nullptr) {
            u32 elNum = getElementNum();
            if ((static_cast<unsigned int>(MtMemoryAllocator::getAllocator(rSoundSimpleCurve::DTI)->memSize(static_cast<void*>(t0))) >> 2) < (elNum + 2u)) {
                f32* t1 = mpX;
                MtMemoryAllocator::getAllocator(rSoundSimpleCurve::DTI)->memFree(static_cast<void*>(t1));
                void* t2 = MtMemoryAllocator::getAllocator(rSoundSimpleCurve::DTI)->memAlloc((elNum * 4u) + 8u, 16u);
                mpX = static_cast<f32*>(t2);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t2) + 0) = 0;
            }
            f32* t3 = mpY;
            if ((static_cast<unsigned int>(MtMemoryAllocator::getAllocator(rSoundSimpleCurve::DTI)->memSize(static_cast<void*>(t3))) >> 2) < (elNum + 2u)) {
                f32* t4 = mpY;
                MtMemoryAllocator::getAllocator(rSoundSimpleCurve::DTI)->memFree(static_cast<void*>(t4));
                void* t5 = MtMemoryAllocator::getAllocator(rSoundSimpleCurve::DTI)->memAlloc((elNum * 4u) + 8u, 16u);
                mpY = static_cast<f32*>(t5);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t5) + 0) = 0;
            }
            u32 v3_0;
            if (elNum == 0) {
                v3_0 = 1;
            } else {
                MtObject* * v0_0 = mElementArray.getBuffer();
                for (unsigned int i0_1 = 0;;) {
                    MtObject* t6 = v0_0[static_cast<int>(i0_1)];
                    if (t6 != nullptr) {
                        Element* pElement = static_cast<Element*>(t6);
                        mpX[i0_1 + 1u] = pElement->mX;
                        mpY[i0_1 + 1u] = pElement->mY;
                    }
                    if (elNum != (i0_1 + 1u)) {
                        i0_1 += 1u;
                    } else {
                        break;
                    }
                }
                v3_0 = elNum + 1u;
            }
            mpX[v3_0] = 1.0f;
            mpY[v3_0] = 1.0f;
        }
    }
}

bool rSoundSimpleCurve::load(MtStream& in) {
    MtSerializer sz(65536);
    if (sz.deserializeBinary(in, static_cast<u16>(1), static_cast<MtObject*>(this), MtSerializer::MODE_STATE) != nullptr) {
        updateData();
        return true;
    } else {
        return false;
    }
}

bool rSoundSimpleCurve::save(MtStream& out) {
    MtSerializer sz(65536);
    return sz.serializeBinary(out, static_cast<u16>(1), static_cast<MtObject*>(this), MtSerializer::MODE_STATE, static_cast<const MtDTI*>(&rSoundSimpleCurve::DTI));
}

f32 rSoundSimpleCurve::getValue(f32 xPos, bool reverse, u32 curveStyle) {
    f32 ret = 0.0f;
    switch (curveStyle) {
    case CURVE_STYLE_LINEAR:
        ret = getValueLinear(xPos, reverse);
        break;
    case CURVE_STYLE_HERMITE:
        ret = getValueHermite(xPos, reverse);
        break;
    }
    return ret;
}

f32 rSoundSimpleCurve::getValueHermite(f32 xPos, bool reverse) {
    if (reverse) {
        xPos = 1.0f - xPos;
    }
    if (xPos < 0.0f || xPos > 1.0f) {
        return -1.0f;
    }
    if (mpX == nullptr || mpY == nullptr) {
        return -1.0f;
    }
    u32 len = getElementNumAll();
    s32 n = 0;
    for (u32 i = 0; i < len; i++) {
        if (mpX[i] >= xPos) {
            n = i - 1;
            break;
        }
    }
    f32 y0 = mpY[n];
    f32 y1 = mpY[n + 1];
    f32 dt = mpX[n + 1] - mpX[n];
    f32 d0, d1;
    if (n != 0) {
        f32 ym = mpY[n - 1];
        d0 = (y1 - (ym + (y0 - ym) * (1.0f - dt / (mpX[n] - mpX[n - 1])))) * 0.5f;
    } else {
        d0 = y1 - y0;
    }
    if (mpX[n + 1] != 1.0f) {
        f32 y2 = mpY[n + 2];
        d1 = (y1 + (y2 - y1) * (dt / (mpX[n + 2] - mpX[n + 1])) - y0) * 0.5f;
    } else {
        d1 = y1 - y0;
    }
    f32 t1 = (xPos - mpX[n]) / dt;
    f32 t2 = t1 * t1;
    f32 t3 = t1 * t2;
    f32 v = (2.0f * y0 + -2.0f * y1 + d0 + d1) * t3 + (-3.0f * y0 + 3.0f * y1 + -2.0f * d0 - d1) * t2 + d0 * t1 + y0;
    v = v < 1.0f ? v : 1.0f;
    return v > 0.0f ? v : 0.0f;
}

const MtDTI& rSoundSimpleCurve::Element::getDTI() const {
    return rSoundSimpleCurve::Element::DTI;
}

const MtDTI& rSoundSimpleCurve::getDTI() const {
    return rSoundSimpleCurve::DTI;
}

MT_CTSTR rSoundSimpleCurve::getExt() const {
    return "sscr";
}

MT_CTSTR rSoundSimpleCurve::getName() const {
    return "rSoundSimpleCurve";
}

template MtTypedArray<rSoundSimpleCurve::Element>::~MtTypedArray();

