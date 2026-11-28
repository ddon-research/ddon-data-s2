// Reconstructed from the game's DWARF debug information.
#include <new>
#include "ItemSort.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtMemoryAllocator.h"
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

inline CDataItemSort::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataItemSort::MyDTI CDataItemSort::DTI("CDataItemSort", &::CPacketDataBase::DTI, 1040ul, 0u, 0u);

__attribute__((weak)) MtObject* CDataItemSort::MyDTI::newInstance() const {
    void* t1 = CDataItemSort::getAllocator()->memAlloc(sizeof(CDataItemSort), 16u, CDataItemSort::DTI.getID());
    // workaround
    new (t1) CPacketDataBase();
    CDataItemSort* t2 = new (t1) CDataItemSort(*static_cast<CDataItemSort*>(t1));
    t2->m_ucStorageType = 0;
    for (u32 t3 = 0; t3 < sizeof(t2->m_ucBin); ++t3) {
        t2->m_ucBin[t3] = 0;
        }
    return t2;
}

