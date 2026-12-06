// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cJob01Action.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cAction.h"
#include "cHumanAction.h"
#include "cpInput.h"
#include "cpSequenceCtrl.h"
#include "uDDOModel.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cJob01Custom05::getDTI() const {
    return cJob01Custom05::DTI;
}

__attribute__((weak)) void cJob01Custom05::init() {
    DDON_STUB("cJob01Custom05::init")
    /* stub */
}

__attribute__((weak)) void cJob01Custom05::move() {
    DDON_STUB("cJob01Custom05::move")
    /* stub */
}

void cJob01Custom05::final() {
    this->cHumanActBase::final();
    if (mpModel->isMaster()) {
        mpHuman->getInputPtr()->endRendaCheck();
    }
    resetCstmResource();
}

__attribute__((weak)) MtObject* cJob01Custom05::MyDTI::newInstance() const {
    DDON_STUB("cJob01Custom05::MyDTI::newInstance")
    return nullptr;
}

