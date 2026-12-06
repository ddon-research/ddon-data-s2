// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "ItemSort.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtObject.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& CDataItemSort::getDTI() const {
    return CDataItemSort::DTI;
}

void* CDataItemSort::operator new(size_t sz, u32 align) {
    return CDataItemSort::getAllocator()->memAlloc(sz, align, CDataItemSort::DTI.getID());
}

__attribute__((weak)) void CDataItemSort::operator delete(void* p_addr) {
    CDataItemSort::getAllocator()->memFree(p_addr);
}

CDataItemSort::CDataItemSort() {
    memset(static_cast<void*>(&m_ucStorageType), 0, 1025ul);
}

inline CDataItemSort::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataItemSort::MyDTI CDataItemSort::DTI("CDataItemSort", &::CPacketDataBase::DTI, 1040ul, 0u, 0u);

MtObject* CDataItemSort::MyDTI::newInstance() const {
    return new (16u) CDataItemSort;
}

