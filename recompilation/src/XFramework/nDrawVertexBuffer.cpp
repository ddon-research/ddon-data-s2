// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nDrawVertexBuffer.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "nDrawBuffer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& nDraw::VertexBuffer::getDTI() const {
    return nDraw::VertexBuffer::DTI;
}

void* nDraw::VertexBuffer::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nDraw::VertexBuffer::DTI)->memAlloc(sz, align, ::nDraw::VertexBuffer::DTI.mID);
}

nDraw::VertexBuffer::VertexBuffer(u32 size, nDraw::USAGE_TYPE usage, const void* pinitvalues) : nDraw::Buffer(usage) {
    mBufSize = size;
    void* t0 = ::MtMemory::mpAllocatorType[6]->memAlloc(size, 4u);
    mpBuffer = t0;
    if (pinitvalues == nullptr) {
        return;
    }
    ::memcpy(t0, pinitvalues, size);
}

__attribute__((weak)) void nDraw::VertexBuffer::suspend() {
}

__attribute__((weak)) void nDraw::VertexBuffer::resume() {
}

void* nDraw::VertexBuffer::map(nDraw::MAP_TYPE type) {
    return mpBuffer;
}

__attribute__((weak)) void nDraw::VertexBuffer::unmap() {
}

nDraw::VertexBuffer::~VertexBuffer() {
    if (mpBuffer != nullptr) {
        ::MtMemory::mpAllocatorType[6]->memFree(mpBuffer);
    }
    mpBuffer = nullptr;
    mpVertexBuffer = nullptr;
}

inline nDraw::VertexBuffer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::VertexBuffer::MyDTI nDraw::VertexBuffer::DTI("nDraw::VertexBuffer", &::nDraw::Buffer::DTI, 56ul, 0u, 0u);

__attribute__((weak)) MtObject* nDraw::VertexBuffer::MyDTI::newInstance() const {
    return new (16u) nDraw::VertexBuffer(0u, nDraw::USAGE_DEFAULT, nullptr);
}

