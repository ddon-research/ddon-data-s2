// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cLoopEffectCtrl.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cLoopEffectCtrl::getDTI() const {
    return cLoopEffectCtrl::DTI;
}

cLoopEffectCtrl::~cLoopEffectCtrl() {
    if (mpEfcHandle == nullptr) {
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandle, 1u);
    mpEfcHandle = nullptr;
}

void cLoopEffectCtrl::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mIsActive", &mIsActive, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffLoopTimer", &mEffLoopTimer, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffLoopTimerMax", &mEffLoopTimerMax, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEpvIndex", &mEpvIndex, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEpvElement", &mEpvElement, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpModel", reinterpret_cast<MtObject* *>(&mpModel), 0u, 0u);
}

inline cLoopEffectCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cLoopEffectCtrl::MyDTI cLoopEffectCtrl::DTI("cLoopEffectCtrl", &::MtObject::DTI, 48ul, 0u, 0u);

MtObject* cLoopEffectCtrl::MyDTI::newInstance() const {
    return new (16u) cLoopEffectCtrl;
}

