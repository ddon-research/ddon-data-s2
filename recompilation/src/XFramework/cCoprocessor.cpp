// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cCoprocessor.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline CoprocessorObject::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CoprocessorObject::MyDTI CoprocessorObject::DTI("CoprocessorObject", &::MtObject::DTI, 3824ul, 0u, 1u);

MtObject* CoprocessorObject::MyDTI::newInstance() const {
    return nullptr;
}

void CoprocessorObject::operator delete(void* p_addr) {
    MtMemoryAllocator::getAllocator(CoprocessorObject::DTI)->memFree(p_addr);
}

CoprocessorObject::CoprocessorObject() : mBehavior(4), mSizeLS(0) {
}

CoprocessorObject::~CoprocessorObject() {
}

void CoprocessorObject::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mBehavior", &mBehavior, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSizeLS", &mSizeLS, 1u, 0u);
}

MtUI* CoprocessorObject::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void CoprocessorObject::setBehavior(u32 behavior) {
    mBehavior = behavior;
}

void* CoprocessorObject::getJITBuffer(u32 id) {
    return mJITInfo[id].pEaBuffer;
}

void CoprocessorObject::getLazyPointer(u32 id) {
}

void* CoprocessorObject::waitGetLazyPointer(u32 id) {
    return mLazyInfo[id].pEaBuffer;
}

void CoprocessorObject::freeLazyPointer(u32 id) {
}

void CoprocessorObject::putLazyPointer(u32 id) {
}

void CoprocessorObject::waitPutLazyPointer(u32 id) {
}

const MtDTI& CoprocessorObject::getDTI() const {
    return CoprocessorObject::DTI;
}

