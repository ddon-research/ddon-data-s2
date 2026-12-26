// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rGraphPatch.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtStream.h"
#include "cResource.h"
#include "nGraphComponent.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& rGraphPatch::getDTI() const {
    return rGraphPatch::DTI;
}

rGraphPatch::~rGraphPatch() {
    DDON_STUB("rGraphPatch::~rGraphPatch")
    /* stub */
}

bool rGraphPatch::create() {
    mComponentList.destroyAll();
    return true;
}

__attribute__((weak)) bool rGraphPatch::load(MtStream& in) {
    DDON_STUB("rGraphPatch::load")
    return {};
}

__attribute__((weak)) bool rGraphPatch::save(MtStream& out) {
    DDON_STUB("rGraphPatch::save")
    return {};
}

void rGraphPatch::clear() {
    mComponentList.destroyAll();
}

bool rGraphPatch::convert(MtStream& out) {
    return true;
}

MT_CTSTR rGraphPatch::getExt() const {
    return "gpt";
}

inline rGraphPatch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rGraphPatch::MyDTI rGraphPatch::DTI("rGraphPatch", &::cResource::DTI, 144ul, 0u, 0u);

u32 rGraphPatch::GRAPH_PATCH_VERSION = 590888;

__attribute__((weak)) MtObject* rGraphPatch::MyDTI::newInstance() const {
    DDON_STUB("rGraphPatch::MyDTI::newInstance")
    return nullptr;
}

