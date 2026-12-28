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

inline rImplicitSurface::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rImplicitSurface::MyDTI rImplicitSurface::DTI("rImplicitSurface", &::cResource::DTI, 144ul, 0u, 0u);

MtObject* rImplicitSurface::MyDTI::newInstance() const {
    return new (16u) rImplicitSurface;
}

void rImplicitSurface::usage() {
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

bool rImplicitSurface::load(MtStream& in) {
    MtDataReader r(in, 4096);
    MtDataReader* pr = &r;
    HEADER head;
    head.magic = pr->readU32();
    head.version = pr->readU32();
    if (head.magic != MAGIC || head.version != VERSION) {
        return false;
    }
    mPrimitiveInfoNum = pr->readU32();
    mpPrimitiveInfo = static_cast<PRIMITIVE_INFO*>(MtMemoryAllocator::getAllocator(rImplicitSurface::DTI)->memAlloc(sizeof(PRIMITIVE_INFO) * mPrimitiveInfoNum, 16));
    SO_HANDLE inputlayout = 0;
    for (u32 i = 0; i < mPrimitiveInfoNum; i++) {
        PRIMITIVE_INFO& info = mpPrimitiveInfo[i];
        info.aabb.maxpos = pr->readV3();
        info.aabb.minpos = pr->readV3();
        info.index_base = pr->readU32();
        info.index_count = pr->readU32();
        info.vertex_base = pr->readU32();
        info.vertex_stride = pr->readU32();
        inputlayout = sShader2::getInstance()->remapObjectHandle(pr->readU32());
        info.inputlayout = inputlayout;
    }
    u32 vertex_buffer_size = pr->readU32();
    mpVB = new (16u) nDraw::VertexBuffer(vertex_buffer_size, nDraw::USAGE_DEFAULT, nullptr);
    pr->read(mpVB->map(nDraw::MAP_WRITE_DISCARD), mpVB->mBufSize);
    mpVB->unmap();
    u32 index_buffer_size = pr->readU32();
    mpIB = new (16u) nDraw::IndexBuffer(index_buffer_size, nDraw::USAGE_DEFAULT, nullptr);
    pr->read(mpIB->map(nDraw::MAP_WRITE_DISCARD), mpIB->mBufSize);
    mpIB->unmap();
    return true;
}

const MtDTI& rImplicitSurface::getDTI() const {
    return rImplicitSurface::DTI;
}

MT_CTSTR rImplicitSurface::getExt() const {
    return "is";
}

