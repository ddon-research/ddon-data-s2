// Reconstructed from the game's DWARF debug information.
#include <new>
#include "sSkeletonTool.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtMemoryAllocator.h"
#include "../../../../MT/MtObject.h"
#include "../../../../XFramework/sTool.h"
#include "../../../../XFramework/sToolBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sSkeletonTool::getDTI() const {
    return sSkeletonTool::DTI;
}

inline sSkeletonTool::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSkeletonTool::MyDTI sSkeletonTool::DTI("sSkeletonTool", &::sTool::DTI, 24ul, 0u, 0u);

__attribute__((weak)) MtObject* sSkeletonTool::MyDTI::newInstance() const {
    DDON_STUB("sSkeletonTool::MyDTI::newInstance")
    return nullptr;
}

