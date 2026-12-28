// Reconstructed from the game's DWARF debug information.
#include <new>
#include "sPhysicsExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/nPhysicsStruct.h"
#include "../../XFramework/nPhysicsSystem.h"
#include "../../XFramework/sCamera.h"
#include "../../XFramework/uCamera.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sPhysicsExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sPhysicsExt::MyDTI sPhysicsExt::DTI("sPhysicsExt", &::nPhysics::System::DTI, 38432ul, 0u, 0u);

MtObject* sPhysicsExt::MyDTI::newInstance() const {
    return new (16u) sPhysicsExt(nPhysics::INITIALIZE_PARAMETER());
}

void* sPhysicsExt::operator new(size_t sz, u32 align) {
    return sPhysicsExt::getAllocator()->memAlloc(sz, align, sPhysicsExt::DTI.getID());
}

sPhysicsExt::sPhysicsExt(const nPhysics::INITIALIZE_PARAMETER& parameter) : nPhysics::System(parameter) {
    mWorldCenterMode = 1;
    mContactArrayIndex = 0;
}

sPhysicsExt::~sPhysicsExt() {
}

void sPhysicsExt::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mWorldCenterMode", &mWorldCenterMode, 0u, 0u);
}

void sPhysicsExt::move() {
    if (mWorldCenterMode != 1) {
        return;
    }
    moveWorldCenterCamera();
}

void sPhysicsExt::moveWorldCenterCamera() {
    bool isSet = false;
    sCamera::Viewport* pVP = sCamera::getInstance()->getViewport(sCamera::VIEWPORT_0);
    if (pVP != nullptr) {
        uCamera* pCam = pVP->getCamera();
        if (pCam != nullptr) {
            setWorldCenter(pCam->getWorldPos());
            isSet = true;
        }
    }
    if (!isSet) {
        setWorldCenter(MtVector3::Zero);
    }
}

const MtDTI& sPhysicsExt::getDTI() const {
    return sPhysicsExt::DTI;
}

