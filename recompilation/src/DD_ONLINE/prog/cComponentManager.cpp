// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cComponentManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cDelegate.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpRootComponent.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cComponentManager::getDTI() const {
    return cComponentManager::DTI;
}

__attribute__((noinline)) cComponentManager::cComponentManager() {
    mpRootComponent = new (16u) cpRootComponent();
    if (mpRootComponent != nullptr) {
        mpRootComponent->setOwner(this);
    }
    mpOwner = nullptr;
}

cComponentManager::~cComponentManager() {
    deleteComponent();
}

void cComponentManager::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASS, "Components", reinterpret_cast<MT_MFUNC>(&::cComponentManager::getComponent), reinterpret_cast<MT_MFUNC>(&::cComponentManager::setComponent), 160u, reinterpret_cast<MT_MFUNC>(&::cComponentManager::getComponentNum), reinterpret_cast<MT_MFUNC>(&::cComponentManager::setComponentNum));
}

void cComponentManager::setOwner(MtObject* pOwner) {
    if (mpRootComponent != nullptr) {
        mpRootComponent->setOwner(pOwner);
    }
    mpOwner = pOwner;
}

__attribute__((weak)) void cComponentManager::setupComponentPtr() {
    DDON_STUB("cComponentManager::setupComponentPtr")
    /* stub */
}

__attribute__((weak)) void cComponentManager::setup() {
    DDON_STUB("cComponentManager::setup")
    /* stub */
}

__attribute__((weak)) void cComponentManager::move() {
    DDON_STUB("cComponentManager::move")
    /* stub */
}

__attribute__((weak)) void cComponentManager::sync() {
    DDON_STUB("cComponentManager::sync")
    /* stub */
}

__attribute__((weak)) void cComponentManager::moveAfter() {
    DDON_STUB("cComponentManager::moveAfter")
    /* stub */
}

__attribute__((weak)) void cComponentManager::kill() {
    DDON_STUB("cComponentManager::kill")
    /* stub */
}

__attribute__((weak)) void cComponentManager::updatePtr() {
    DDON_STUB("cComponentManager::updatePtr")
    /* stub */
}

__attribute__((weak)) void cComponentManager::updateEfcHandle() {
    DDON_STUB("cComponentManager::updateEfcHandle")
    /* stub */
}

__attribute__((weak)) void cComponentManager::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    DDON_STUB("cComponentManager::applyWorldOffset")
    /* stub */
}

cpComponent* cComponentManager::find(const MtDTI& DTI, bool IsKindOf) {
    if (mpRootComponent != nullptr) {
        return mpRootComponent->find(DTI, true, true);
    } else {
        return nullptr;
    }
}

__attribute__((weak)) void cComponentManager::deleteComponent() {
    DDON_STUB("cComponentManager::deleteComponent")
    /* stub */
}

__attribute__((weak)) cpComponent* cComponentManager::getComponent(u32 index) {
    DDON_STUB("cComponentManager::getComponent")
    return nullptr;
}

__attribute__((weak)) u32 cComponentManager::getComponentNum() {
    DDON_STUB("cComponentManager::getComponentNum")
    return {};
}

__attribute__((weak)) void cComponentManager::setComponent(cpComponent* pComp, u32 index) {
}

__attribute__((weak)) void cComponentManager::setComponentNum(u32) {
}

inline cComponentManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cComponentManager::MyDTI cComponentManager::DTI("cComponentManager", &::MtObject::DTI, 24ul, 0u, 0u);

__attribute__((weak)) MtObject* cComponentManager::MyDTI::newInstance() const {
    DDON_STUB("cComponentManager::MyDTI::newInstance")
    return nullptr;
}

