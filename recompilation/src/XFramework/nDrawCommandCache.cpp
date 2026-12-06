// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nDrawCommandCache.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCRC.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "cDraw.h"
#include "nDraw.h"
#include "nDrawResource.h"
#include "nDrawShader.h"
#include "sRender.h"
#include "sShader2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& nDraw::CommandCache::getDTI() const {
    return nDraw::CommandCache::DTI;
}

nDraw::CommandCache::~CommandCache() {
    ::MtMemoryAllocator::getAllocator(::nDraw::CommandCache::DTI)->memFree(mpBuffer);
}

__attribute__((weak)) void nDraw::CommandCache::copyCommand(const cDraw::TAG* tags, u32 tag_num, const nDraw::SHADER_STATE* states) {
    DDON_STUB("nDraw::CommandCache::copyCommand")
    /* stub */
}

__attribute__((weak)) u32 nDraw::CommandCache::calcCommandSize(const cDraw::TAG* tags, u32 tag_num, u32& index_stack_count, nDraw::CommandCache::INDEX_STACK* index_stack, nDraw::CommandCache::LIST_STACK* list_stack) {
    DDON_STUB("nDraw::CommandCache::calcCommandSize")
    return {};
}

__attribute__((weak)) void nDraw::CommandCache::addGlobalFunc(SO_HANDLE handle, const nDraw::SHADER_STATE* states) {
    DDON_STUB("nDraw::CommandCache::addGlobalFunc")
    /* stub */
}

inline nDraw::CommandCache::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::CommandCache::MyDTI nDraw::CommandCache::DTI("nDraw::CommandCache", &::nDraw::Resource::DTI, 712ul, 0u, 0u);

__attribute__((weak)) MtObject* nDraw::CommandCache::MyDTI::newInstance() const {
    DDON_STUB("nDraw::CommandCache::MyDTI::newInstance")
    return nullptr;
}

