// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uResetFlag.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cUnit.h"
#include "sGame.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uResetFlag::getDTI() const {
    return uResetFlag::DTI;
}

uResetFlag::~uResetFlag() {
}

void uResetFlag::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mResetSoftBody", &mResetSoftBody, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPauseSoftBody", &mPauseSoftBody, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGrassWind", &mGrassWind, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSoftBodyLength", &mSoftBodyLength, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJointExLength", &mJointExLength, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTreeHIGH_LOD", &mTreeHIGH_LOD, 0u, 0u);
}

MtUI* uResetFlag::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uResetFlag::move() {
    mResetSoftBody = false;
    if (sGame::getInstance() == nullptr) {
        return;
    }
    sGame::getInstance()->mEventTreeHIGH = mTreeHIGH_LOD;
}

void uResetFlag::moveAfter() {
    mResetSoftBody = false;
}

inline uResetFlag::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uResetFlag::MyDTI uResetFlag::DTI("uResetFlag", &::cUnit::DTI, 88ul, 0u, 0u);

MtObject* uResetFlag::MyDTI::newInstance() const {
    return new (16u) uResetFlag;
}

