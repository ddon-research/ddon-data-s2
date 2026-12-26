// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEmOm.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cStateEnemy.h"
#include "cStateEnemy2Leg.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpStateManager.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uEmOm::getDTI() const {
    return uEmOm::DTI;
}

uEmOm::~uEmOm() {
}

void uEmOm::setup() {
    this->uEnemy::setup();
    if (!isMaster()) {
        return;
    }
    if (getActionRequestPtr() == nullptr) {
        return;
    }
    getActionRequestPtr()->mRequestActionReq = 99;
}

__attribute__((weak)) void uEmOm::setupActionList() {
    DDON_STUB("uEmOm::setupActionList")
    /* stub */
}

inline uEmOm::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEmOm::MyDTI uEmOm::DTI("uEmOm", &::uEnemy::DTI, 23744ul, 0u, 0u);

MtObject* uEmOm::MyDTI::newInstance() const {
    return new (16u) uEmOm;
}

