// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cpRootComponent.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cDelegate.h"
#include "cpComponent.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpRootComponent::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpRootComponent::MyDTI cpRootComponent::DTI("cpRootComponent", &::cpComponent::DTI, 128ul, 0u, 0u);

MtObject* cpRootComponent::MyDTI::newInstance() const {
    return new (16u) cpRootComponent;
}

void* cpRootComponent::operator new(size_t sz, u32 align) {
    return cpRootComponent::getAllocator()->memAlloc(sz, align, cpRootComponent::DTI.getID());
}

cpRootComponent::cpRootComponent() {
}

cpRootComponent::~cpRootComponent() {
    DDON_STUB("cpRootComponent::~cpRootComponent")
    /* stub */
}

void cpRootComponent::setup() {
    this->cpComponent::setup();
}

void cpRootComponent::move() {
}

void cpRootComponent::kill() {
}

const MtDTI& cpRootComponent::getDTI() const {
    return cpRootComponent::DTI;
}

