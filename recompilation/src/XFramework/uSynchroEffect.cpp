// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uSynchroEffect.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "cEffect.h"
#include "uGrassWind.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uSynchroGrassWindDirection::getDTI() const {
    return uSynchroGrassWindDirection::DTI;
}

void* uSynchroGrassWindDirection::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uSynchroGrassWindDirection::DTI)->memAlloc(sz, align, uSynchroGrassWindDirection::DTI.mID);
}

uSynchroGrassWindDirection::~uSynchroGrassWindDirection() {
    DDON_STUB("uSynchroGrassWindDirection::~uSynchroGrassWindDirection")
    /* stub */
}

__attribute__((weak)) void uSynchroGrassWindDirection::move() {
}

void uSynchroGrassWindDirection::moveAfter() {
    if (mSynchronization.isRelation()) {
        this->uGrassWindDirection::move();
    } else {
        kill();
    }
}

inline uSynchroGrassWindDirection::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSynchroGrassWindDirection::MyDTI uSynchroGrassWindDirection::DTI("uSynchroGrassWindDirection", &::uGrassWindDirection::DTI, 4288ul, 0u, 2u);

__attribute__((weak)) MtObject* uSynchroGrassWindDirection::MyDTI::newInstance() const {
    DDON_STUB("uSynchroGrassWindDirection::MyDTI::newInstance")
    return nullptr;
}

