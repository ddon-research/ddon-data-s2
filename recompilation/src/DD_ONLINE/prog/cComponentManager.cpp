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

inline cComponentManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cComponentManager::MyDTI cComponentManager::DTI("cComponentManager", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* cComponentManager::MyDTI::newInstance() const {
    return new (16u) cComponentManager;
}

cComponentManager::cComponentManager() {
    cpRootComponent* t0 = new (16u) cpRootComponent;
    if ((mpRootComponent = t0) != nullptr) {
        t0->setOwner(static_cast<MtObject*>(this));
    }
    mpOwner = nullptr;
}

cComponentManager::~cComponentManager() {
    deleteComponent();
}

void cComponentManager::deleteComponent() {
    MtArray components;
    for (cpComponent::Iterator Itr(getRootComponent()); !Itr.isEnd(); Itr.next()) {
        components.add(Itr.getComponent());
    }
    components.deleteAll(true);
}

void cComponentManager::setOwner(MtObject* pOwner) {
    if (mpRootComponent != nullptr) {
        mpRootComponent->setOwner(pOwner);
    }
    mpOwner = pOwner;
}

void cComponentManager::setupComponentPtr() {
    for (cpComponent::Iterator Itr(getRootComponent()); !Itr.isEnd(); Itr.next()) {
        cpComponent* pComp = Itr.getComponent();
        if (pComp != nullptr) {
            pComp->setupComponentPtr();
        }
    }
}

cpComponent* cComponentManager::find(const MtDTI& DTI, bool IsKindOf) {
    if (mpRootComponent != nullptr) {
        return mpRootComponent->find(DTI, true, true);
    } else {
        return nullptr;
    }
}

void cComponentManager::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASS, "Components", reinterpret_cast<MT_MFUNC>(&::cComponentManager::getComponent), reinterpret_cast<MT_MFUNC>(&::cComponentManager::setComponent), 160u, reinterpret_cast<MT_MFUNC>(&::cComponentManager::getComponentNum), reinterpret_cast<MT_MFUNC>(&::cComponentManager::setComponentNum));
}

cpComponent* cComponentManager::getComponent(u32 index) {
    if (getRootComponent() == nullptr) {
        return nullptr;
    }
    for (cpComponent::Iterator Itr(getRootComponent()); !Itr.isEnd(); Itr.next()) {
        if (Itr.getIndex() == static_cast<s32>(index)) {
            return Itr.getComponent();
        }
    }
    return nullptr;
}

void cComponentManager::setComponent(cpComponent* pComp, u32 index) {
}

u32 cComponentManager::getComponentNum() {
    if (getRootComponent() == nullptr) {
        return 0;
    }
    u32 Num = 0;
    for (cpComponent::Iterator Itr(getRootComponent()); !Itr.isEnd(); Itr.next()) {
        ++Num;
    }
    return Num;
}

void cComponentManager::setComponentNum(u32) {
}

void cComponentManager::setup() {
    for (cpComponent::Iterator Itr(getRootComponent()); !Itr.isEnd(); Itr.next()) {
        cpComponent* pComp = Itr.getComponent();
        if (pComp != nullptr) {
            pComp->setup();
        }
    }
}

void cComponentManager::move() {
    for (cpComponent::Iterator Itr(getRootComponent()); !Itr.isEnd(); Itr.next()) {
        cpComponent* pComp = Itr.getComponent();
        if (pComp != nullptr) {
            pComp->move();
        }
    }
}

void cComponentManager::sync() {
    cpRootComponent* pComp = mpRootComponent;
    if (pComp != nullptr) {
        pComp->compSync();
    }
}

void cComponentManager::moveAfter() {
    cpRootComponent* pComp = mpRootComponent;
    if (pComp != nullptr) {
        pComp->compMoveAfter();
    }
}

void cComponentManager::kill() {
    for (cpComponent::Iterator Itr(getRootComponent()); !Itr.isEnd(); Itr.next()) {
        cpComponent* pComp = Itr.getComponent();
        if (pComp != nullptr) {
            pComp->kill();
        }
    }
}

void cComponentManager::updatePtr() {
    if (mpOwner != nullptr && mpOwner->isKindOf(cUnit::DTI)) {
        cUnit* pUnit = static_cast<cUnit*>(mpOwner);
        if (pUnit == nullptr || !pUnit->isEnable()) {
            mpOwner = nullptr;
        }
    }
    for (cpComponent::Iterator Itr(getRootComponent()); !Itr.isEnd(); Itr.next()) {
        cpComponent* pComp = Itr.getComponent();
        if (pComp != nullptr) {
            pComp->updatePtr();
        }
    }
}

void cComponentManager::updateEfcHandle() {
    for (cpComponent::Iterator Itr(getRootComponent()); !Itr.isEnd(); Itr.next()) {
        cpComponent* pComp = Itr.getComponent();
        if (pComp != nullptr) {
            pComp->updateEfcHandle();
        }
    }
}

void cComponentManager::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    for (cpComponent::Iterator Itr(getRootComponent()); !Itr.isEnd(); Itr.next()) {
        cpComponent* pComp = Itr.getComponent();
        if (pComp != nullptr) {
            pComp->applyWorldOffset(offset, absolute_offset);
        }
    }
}

const MtDTI& cComponentManager::getDTI() const {
    return cComponentManager::DTI;
}

