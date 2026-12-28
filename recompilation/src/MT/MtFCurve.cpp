// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "MtFCurve.h"
#include "MtAllocator.h"
#include "MtCollection.h"
#include "MtDTI.h"
#include "MtMath.h"
#include "MtMemoryAllocator.h"
#include "MtObject.h"
#include "MtProperty.h"
#include "MtPropertyList.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const MtMatrix bezier_mat(-1.0f, 3.0f, -3.0f, 1.0f, 3.0f, -6.0f, 3.0f, 0.0f, -3.0f, 3.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f);

static const MtMatrix hermite_mat(2.0f, -3.0f, 0.0f, 1.0f, 1.0f, -2.0f, 1.0f, 0.0f, -2.0f, 3.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f, 0.0f);

MtObject* MtFCurve::Key::MyDTI::newInstance() const {
    return new (16u) MtFCurve::Key;
}

MtFCurve::Key::~Key() {
}

void MtFCurve::Key::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "frame", &frame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "interpolation", &interpolation, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "value", &value, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "rtany", &rtany, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ltany", &ltany, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "right", &right, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "left", &left, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "rtanx", &rtanx, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ltanx", &ltanx, 0u, 0u);
}

MtObject* MtFCurve::MyDTI::newInstance() const {
    return new (16u) MtFCurve;
}

MtFCurve::MtFCurve() : mDefaultValue(0.0f) {
    mKeys.add(new (16u) Key());
    mKeys.add(new (16u) Key());
}

MtFCurve::~MtFCurve() {
    if (mKeys.mLength != 0) {
        u32 v0_0 = mKeys.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mKeys.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mKeys.mpArray[i0_3];
                v1_0 = mKeys.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mKeys.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mKeys.mpArray));
    }
    mKeys.mpArray = nullptr;
    mKeys.mBufsiz = 0;
    mKeys.mLength = 0;
}

void MtFCurve::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mKeys", static_cast<MtObject*>(&mKeys), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDefaultValue", &mDefaultValue, 0u, 0u);
}

__attribute__((weak)) f32 MtFCurve::getValue(f32 frame, MtFCurve::DescKey* pKey, MtFCurve::DescKey* pKeyNext, f32 DefaultValue) {
    DDON_STUB("MtFCurve::getValue")
    return {};
}

const MtDTI& MtFCurve::Key::getDTI() const {
    return MtFCurve::Key::DTI;
}

const MtDTI& MtFCurve::getDTI() const {
    return MtFCurve::DTI;
}

inline MtFCurve::Key::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtFCurve::Key::MyDTI MtFCurve::Key::DTI("MtFCurve::Key", &::MtObject::DTI, 48ul, 0u, 0u);

inline MtFCurve::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtFCurve::MyDTI MtFCurve::DTI("MtFCurve", &::MtObject::DTI, 48ul, 0u, 0u);

