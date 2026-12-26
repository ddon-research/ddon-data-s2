// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpResetCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cBakeModel.h"
#include "cComponentManager.h"
#include "../../XFramework/cUnit.h"
#include "cpBakeJoint.h"
#include "cpComponent.h"
#include "cpEquip.h"
#include "cpSoftBody.h"
#include "cpTinyChain.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sWorldOffset.h"
#include "uArmor.h"
#include "../../XFramework/uCamera.h"
#include "../../XFramework/uCoord.h"
#include "uDDOActorModel.h"
#include "uResetFlag.h"
#include "../../XFramework/uSimSoftBody.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpResetCtrl::getDTI() const {
    return cpResetCtrl::DTI;
}

void* cpResetCtrl::operator new(size_t sz, u32 align) {
    return cpResetCtrl::getAllocator()->memAlloc(sz, align, cpResetCtrl::DTI.getID());
}

cpResetCtrl::cpResetCtrl() {
    mpResetFlag = nullptr;
}

cpResetCtrl::~cpResetCtrl() {
}

void cpResetCtrl::setup() {
    this->cpComponent::setup();
}

__attribute__((weak)) void cpResetCtrl::move() {
    DDON_STUB("cpResetCtrl::move")
    /* stub */
}

void cpResetCtrl::createProperty(MtPropertyList& s) {
    this->cpComponent::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpResetFlag", reinterpret_cast<MtObject* *>(&mpResetFlag), 0u, 0u);
}

inline cpResetCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpResetCtrl::MyDTI cpResetCtrl::DTI("cpResetCtrl", &::cpComponent::DTI, 88ul, 0u, 0u);

MtObject* cpResetCtrl::MyDTI::newInstance() const {
    return new (16u) cpResetCtrl;
}

