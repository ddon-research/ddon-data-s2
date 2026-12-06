// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cJob07Action.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cAction.h"
#include "cContextPlayerInfo.h"
#include "cHumanAction.h"
#include "cStaminaCtrl.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpInput.h"
#include "cpJob07.h"
#include "cpSequenceCtrl.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cJob07Custom10WindmillSword::getDTI() const {
    return cJob07Custom10WindmillSword::DTI;
}

__attribute__((weak)) void cJob07Custom10WindmillSword::init() {
    DDON_STUB("cJob07Custom10WindmillSword::init")
    /* stub */
}

__attribute__((weak)) void cJob07Custom10WindmillSword::move() {
    DDON_STUB("cJob07Custom10WindmillSword::move")
    /* stub */
}

void cJob07Custom10WindmillSword::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
}

__attribute__((weak)) MtObject* cJob07Custom10WindmillSword::MyDTI::newInstance() const {
    DDON_STUB("cJob07Custom10WindmillSword::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cJob07CustomBase::getDTI() const {
    return cJob07CustomBase::DTI;
}

__attribute__((weak)) void cJob07CustomBase::preInit() {
    DDON_STUB("cJob07CustomBase::preInit")
    /* stub */
}

__attribute__((weak)) void cJob07CustomBase::init() {
    DDON_STUB("cJob07CustomBase::init")
    /* stub */
}

__attribute__((weak)) void cJob07CustomBase::move() {
    DDON_STUB("cJob07CustomBase::move")
    /* stub */
}

inline cJob07CustomBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob07CustomBase::MyDTI cJob07CustomBase::DTI("cJob07CustomBase", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

__attribute__((weak)) MtObject* cJob07CustomBase::MyDTI::newInstance() const {
    DDON_STUB("cJob07CustomBase::MyDTI::newInstance")
    return nullptr;
}

