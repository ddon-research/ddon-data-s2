// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include "cSystem.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSynchronize.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cSystem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSystem::MyDTI cSystem::DTI("cSystem", &::MtObject::DTI, 24ul, 0u, 1u);

bool cSystem::mJobSafe;

MtObject* cSystem::MyDTI::newInstance() const {
    return nullptr;
}

void cSystem::operator delete(void* p_addr) {
    MtMemoryAllocator::getAllocator(cSystem::DTI)->memFree(p_addr);
}

cSystem::cSystem() {
    mThreadSafe = true;
}

cSystem::~cSystem() {
}

void cSystem::setJobSafe(bool f) {
    cSystem::mJobSafe = f;
    MtAllocator::mJobSafe = cSystem::mJobSafe;
}

void cSystem::createProperty(MtPropertyList& s) {
}

MtUI* cSystem::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

const MtDTI& cSystem::getDTI() const {
    return cSystem::DTI;
}

