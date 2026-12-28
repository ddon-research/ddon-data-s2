// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cStateEm015720.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cState.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEm015720.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cStateEm015720Base::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEm015720Base::MyDTI cStateEm015720Base::DTI("cStateEm015720Base", &::cState::DTI, 24ul, 0u, 0u);

inline cStateEm015720SBC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEm015720SBC::MyDTI cStateEm015720SBC::DTI("cStateEm015720SBC", &::cStateEm015720Base::DTI, 24ul, 0u, 0u);

MtObject* cStateEm015720Base::MyDTI::newInstance() const {
    return new (16u) cStateEm015720Base;
}

void cStateEm015720Base::init() {
    this->cState::init();
}

void cStateEm015720Base::move() {
    this->cState::move();
}

void cStateEm015720Base::final() {
    this->cState::final();
}

MtObject* cStateEm015720SBC::MyDTI::newInstance() const {
    return new (16u) cStateEm015720SBC;
}

void cStateEm015720SBC::init() {
    this->cState::init();
    static_cast<uEm015720*>(mpModel)->setEnemySbc(true);
}

void cStateEm015720SBC::move() {
    cStateEm015720Base::move();
    uEm015720* pEnemy = static_cast<uEm015720*>(mpModel);
    MtVector3 pos = pEnemy->mPos;
    MtVector3 angle = pEnemy->getAngle();
    pEnemy->setSbcPosAngle(pos, angle);
}

void cStateEm015720SBC::final() {
    this->cState::final();
    static_cast<uEm015720*>(mpModel)->setEnemySbc(false);
}

const MtDTI& cStateEm015720Base::getDTI() const {
    return cStateEm015720Base::DTI;
}

const MtDTI& cStateEm015720SBC::getDTI() const {
    return cStateEm015720SBC::DTI;
}

