// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nDrawQuery.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "nDrawBuffer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* nDraw::Query::MyDTI::newInstance() const {
    return new (16u) Query(TYPE_OCCLUSION);
}

nDraw::Query::~Query() {
}

void nDraw::Query::suspend() {
}

void nDraw::Query::resume() {
}

MtObject* nDraw::OcclusionQuery::MyDTI::newInstance() const {
    return new (16u) ::nDraw::OcclusionQuery;
}

void* nDraw::OcclusionQuery::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nDraw::OcclusionQuery::DTI)->memAlloc(sz, align, ::nDraw::OcclusionQuery::DTI.mID);
}

nDraw::OcclusionQuery::OcclusionQuery() : nDraw::Query(nDraw::Query::TYPE_OCCLUSION) {
}

nDraw::OcclusionQuery::~OcclusionQuery() {
}

u32 nDraw::OcclusionQuery::get(s32* frame) {
    return 0xFFFFFFFF;
}

const MtDTI& nDraw::Query::getDTI() const {
    return nDraw::Query::DTI;
}

const MtDTI& nDraw::OcclusionQuery::getDTI() const {
    return nDraw::OcclusionQuery::DTI;
}

inline nDraw::Query::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::Query::MyDTI nDraw::Query::DTI("nDraw::Query", &::nDraw::Buffer::DTI, 120ul, 0u, 0u);

inline nDraw::OcclusionQuery::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::OcclusionQuery::MyDTI nDraw::OcclusionQuery::DTI("nDraw::OcclusionQuery", &::nDraw::Query::DTI, 120ul, 0u, 0u);

inline nDraw::Query::Query(nDraw::Query::QUERY_TYPE type) : nDraw::Buffer(nDraw::USAGE_RENDERTARGET) {
    mType = type;
    mBusy = false;
    mReadBuffer = 0;
    mWriteBuffer = 0;
}

inline void* nDraw::Query::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nDraw::Query::DTI)->memAlloc(sz, align, ::nDraw::Query::DTI.getID());
}

