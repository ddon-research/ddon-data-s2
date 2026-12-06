// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cJob02Action.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cAction.h"
#include "cContextPlayerInfo.h"
#include "cHumanAction.h"
#include "cpEffectProvider.h"
#include "cpInput.h"
#include "cpMotionSe.h"
#include "cpSequenceCtrl.h"
#include "../../generated/shared/nDDOMath.h"
#include "nHumanMsg.h"
#include "rEffectProvider.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cJob02AttackL::getDTI() const {
    return cJob02AttackL::DTI;
}

__attribute__((weak)) void cJob02AttackL::init() {
    DDON_STUB("cJob02AttackL::init")
    /* stub */
}

__attribute__((weak)) void cJob02AttackL::move() {
    DDON_STUB("cJob02AttackL::move")
    /* stub */
}

void cJob02AttackL::final() {
    this->cHumanActBase::final();
    if (!mpModel->isMaster()) {
        return;
    }
    mpHuman->getInputPtr()->endRendaCheck();
}

MtObject* cJob02AttackL::MyDTI::newInstance() const {
    return new (16u) cJob02AttackL;
}

