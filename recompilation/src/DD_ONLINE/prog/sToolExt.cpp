// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "sToolExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sTool.h"
#include "../../XFramework/sToolBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sToolExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sToolExt::MyDTI sToolExt::DTI("sToolExt", &::sTool::DTI, 24ul, 0u, 0u);

MtObject* sToolExt::MyDTI::newInstance() const {
    return new (16u) sToolExt(0x10000u);
}

void* sToolExt::operator new(size_t sz, u32 align) {
    return sToolExt::getAllocator()->memAlloc(sz, align, sToolExt::DTI.getID());
}

void sToolExt::operator delete(void* p_addr) {
    sToolExt::getAllocator()->memFree(p_addr);
}

const MtDTI& sToolExt::getDTI() const {
    return sToolExt::DTI;
}

