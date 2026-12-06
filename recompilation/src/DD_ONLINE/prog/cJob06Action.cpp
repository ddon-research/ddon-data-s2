// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cJob06Action.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cAction.h"
#include "cContextInterface.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "cHmMagicChantAction.h"
#include "cHumanAction.h"
#include "../../XFramework/cUnit.h"
#include "cpChargeCtrl.h"
#include "cpEffectProvider.h"
#include "cpInput.h"
#include "cpJob06.h"
#include "cpLockOnTargetManager.h"
#include "cpStateManager.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uCameraGame.h"
#include "uDDOModel.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cJob06ProminentSphereControlSphere::getDTI() const {
    return cJob06ProminentSphereControlSphere::DTI;
}

__attribute__((weak)) void cJob06ProminentSphereControlSphere::init() {
    DDON_STUB("cJob06ProminentSphereControlSphere::init")
    /* stub */
}

__attribute__((weak)) void cJob06ProminentSphereControlSphere::move() {
    DDON_STUB("cJob06ProminentSphereControlSphere::move")
    /* stub */
}

void cJob06ProminentSphereControlSphere::moveAfter() {
    this->cAction::moveAfter();
    if (mpHuman->getChargeCtrlPtr() == nullptr) {
        return;
    }
    mpHuman->getChargeCtrlPtr()->mMgcShortChargeHosei = 1.0f;
    mpHuman->getChargeCtrlPtr()->mPysShortChargeHosei = 1.0f;
}

__attribute__((weak)) void cJob06ProminentSphereControlSphere::final() {
    DDON_STUB("cJob06ProminentSphereControlSphere::final")
    /* stub */
}

__attribute__((weak)) void cJob06ProminentSphereControlSphere::controlSphere() {
    DDON_STUB("cJob06ProminentSphereControlSphere::controlSphere")
    /* stub */
}

__attribute__((weak)) MtObject* cJob06ProminentSphereControlSphere::MyDTI::newInstance() const {
    DDON_STUB("cJob06ProminentSphereControlSphere::MyDTI::newInstance")
    return nullptr;
}

