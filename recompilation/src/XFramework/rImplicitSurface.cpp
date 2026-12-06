// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rImplicitSurface.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtStream.h"
#include "cResource.h"
#include "nDrawIndexBuffer.h"
#include "nDrawVertexBuffer.h"
#include "sShader2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void rImplicitSurface::usage() {
}

const MtDTI& rImplicitSurface::getDTI() const {
    return rImplicitSurface::DTI;
}

rImplicitSurface::~rImplicitSurface() {
    if (mpVB != nullptr) {
        mpVB->release();
        mpVB = nullptr;
    }
    if (mpIB != nullptr) {
        mpIB->release();
        mpIB = nullptr;
    }
    if (mpPrimitiveInfo == nullptr) {
        return;
    }
    MtMemoryAllocator::getAllocator(rImplicitSurface::DTI)->memFree(static_cast<void*>(mpPrimitiveInfo));
    mpPrimitiveInfo = nullptr;
}

void rImplicitSurface::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPrimitiveInfoNum", &mPrimitiveInfoNum, 1u, 0u);
}

MtUI* rImplicitSurface::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

__attribute__((weak)) bool rImplicitSurface::load(MtStream& in) {
    DDON_STUB("rImplicitSurface::load")
    return {};
}

MT_CTSTR rImplicitSurface::getExt() const {
    return "is";
}

inline rImplicitSurface::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rImplicitSurface::MyDTI rImplicitSurface::DTI("rImplicitSurface", &::cResource::DTI, 144ul, 0u, 0u);

MtObject* rImplicitSurface::MyDTI::newInstance() const {
    return new (16u) rImplicitSurface;
}

