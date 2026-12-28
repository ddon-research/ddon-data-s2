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

inline nDraw::CommandCache::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::CommandCache::MyDTI nDraw::CommandCache::DTI("nDraw::CommandCache", &::nDraw::Resource::DTI, 712ul, 0u, 0u);

MtObject* nDraw::CommandCache::MyDTI::newInstance() const {
    return new (16u) CommandCache(nullptr, 0u, nullptr);
}

__attribute__((weak)) void nDraw::CommandCache::copyCommand(const cDraw::TAG* tags, u32 tag_num, const nDraw::SHADER_STATE* states) {
    DDON_STUB("nDraw::CommandCache::copyCommand")
    /* stub */
}

nDraw::CommandCache::~CommandCache() {
    ::MtMemoryAllocator::getAllocator(::nDraw::CommandCache::DTI)->memFree(mpBuffer);
}

void nDraw::CommandCache::addGlobalFunc(SO_HANDLE handle, const nDraw::SHADER_STATE* states) {
        static const SO_HANDLE prim_func[8] = {
        0xEA1AC58Cu, 0x8281550Au, 0x4ACD7512u, 0x9E02261Au, 0xD88B4402u, 0x84F11433u, 0x055E34F1u, 0xB37AD4DBu,
    };
    for (u32 i = 0; i < 8; i++) {
        if (((prim_func[i] ^ handle) & 0xFFFu) == 0) {
            return;
        }
    }
    const nDraw::OBJECT_INFO* info = sShader2::getInstance()->getObjectInfos();
    const nDraw::FUNCTION* pfunc = static_cast<const nDraw::FUNCTION*>(sShader2::getInstance()->getObject(handle));
    if (pfunc->ret.sname == nullptr && (pfunc->attr & 0x1000u) == 0) {
        u32 index = handle & 0xFFFu;
        bool bexist = false;
        for (u32 j = 0; j < mGlobalFuncNum; j++) {
            if (mGlobalFunc[j] == index) {
                bexist = true;
                break;
            }
        }
        if (!bexist) {
            mGlobalFunc[mGlobalFuncNum++] = static_cast<u16>(index);
        }
    }
    const nDraw::OBJECT_INFO* pinfo = &info[states[handle & 0xFFFu].crc & 0xFFFu];
    for (u32 i = 0; i < pinfo->function_num; i++) {
        addGlobalFunc(pinfo->indices[i], states);
    }
}

__attribute__((weak)) u32 nDraw::CommandCache::calcCommandSize(const cDraw::TAG* tags, u32 tag_num, u32& index_stack_count, nDraw::CommandCache::INDEX_STACK* index_stack, nDraw::CommandCache::LIST_STACK* list_stack) {
    DDON_STUB("nDraw::CommandCache::calcCommandSize")
    return {};
}

const MtDTI& nDraw::CommandCache::getDTI() const {
    return nDraw::CommandCache::DTI;
}

inline nDraw::CommandCache::CommandCache(const cDraw::TAG* tags, u32 tag_num, const nDraw::SHADER_STATE* states) {
    mLimitDetect = false;
    mpBuffer = nullptr;
    mBufSize = 0;
    mBufPt = 0;
    mTags = nullptr;
    mTagNum = 0;
    mValidTagNum = 0;
    mGlobalFuncNum = 0;
    mPatchNum = 0;
    mVisibleFlags = nullptr;
    copyCommand(tags, tag_num, states);
}

inline void* nDraw::CommandCache::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nDraw::CommandCache::DTI)->memAlloc(sz, align, ::nDraw::CommandCache::DTI.getID());
}

