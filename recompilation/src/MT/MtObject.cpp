// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtObject.h"
#include "MtAllocator.h"
#include "MtDTI.h"
#include "MtMemory.h"
#include "MtPropertyList.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtUI* MtObject::createUI(MtProperty& prop) {
    return nullptr;
}

void* MtObject::operator new(size_t s) {
    return MtMemory::mpAllocatorType[1]->memAlloc(s, 16u);
}

__attribute__((weak)) void MtObject::operator delete(void* padr) {
    MtMemory::mpAllocatorType[1]->memFree(padr);
}

void* MtObject::operator new[](size_t s) {
    return MtMemory::mpAllocatorType[1]->memAlloc(s, 16u);
}

void MtObject::operator delete[](void* padr) {
    MtMemory::mpAllocatorType[1]->memFree(padr);
}

bool MtObject::isEnableInstance() const {
    return true;
}

const MtDTI& MtObject::getDTI() const {
    return MtObject::DTI;
}

inline MtObject::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps) : MtDTI(class_name, ps, 8ul, 0u, 1u, 0u) {}

MtObject::MyDTI MtObject::DTI("MtObject", static_cast<MtDTI*>(nullptr));

__attribute__((weak)) MtObject* MtObject::MyDTI::newInstance() const {
    DDON_STUB("MtObject::MyDTI::newInstance")
    return nullptr;
}

