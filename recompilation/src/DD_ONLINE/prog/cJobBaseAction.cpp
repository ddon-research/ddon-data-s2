// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cJobBaseAction.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cAction.h"
#include "cHumanAction.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cJobActBase::getDTI() const {
    return cJobActBase::DTI;
}

void cJobActBase::init() {
    this->cHumanActBase::init();
    mpModel->setMotion(1041u, 10.0f, 0.0f, 1.0f, 0u);
}

void cJobActBase::move() {
    this->cHumanActBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJobActBase::final() {
    this->cHumanActBase::final();
}

inline cJobActBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJobActBase::MyDTI cJobActBase::DTI("cJobActBase", &::cHumanActBase::DTI, 72ul, 0u, 0u);

MtObject* cJobActBase::MyDTI::newInstance() const {
    return new (16u) cJobActBase;
}

