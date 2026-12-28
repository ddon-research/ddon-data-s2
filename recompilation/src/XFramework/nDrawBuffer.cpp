// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nDrawBuffer.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "nDrawResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nDraw::Buffer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::Buffer::MyDTI nDraw::Buffer::DTI("nDraw::Buffer", &::nDraw::Resource::DTI, 48ul, 0u, 0u);

MtObject* nDraw::Buffer::MyDTI::newInstance() const {
    // workaround
    return new (::MtMemoryAllocator::getAllocator(::nDraw::Buffer::DTI)->memAlloc(sizeof(nDraw::Buffer), 16u, ::nDraw::Buffer::DTI.getID())) nDraw::Buffer(nDraw::USAGE_DEFAULT);
}

nDraw::Buffer::Buffer(nDraw::USAGE_TYPE usage) {
    mUsageType = usage;
    mBufSize = 0;
    mpBuffer = nullptr;
    mDirty = false;
}

nDraw::Buffer::~Buffer() {
}

void nDraw::Buffer::createProperty(MtPropertyList& s) {
    this->::nDraw::Resource::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U32, "UsageType", reinterpret_cast<MT_MFUNC>(&::nDraw::Buffer::getUsageType), reinterpret_cast<MT_MFUNC>(&::nDraw::Buffer::setDmyU32), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b82c90 __attribute__((used)) = &nDraw::Buffer::getUsageType;

MtUI* nDraw::Buffer::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nDraw::Buffer::resume() {
}

const MtDTI& nDraw::Buffer::getDTI() const {
    return nDraw::Buffer::DTI;
}

