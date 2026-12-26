// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParabolicMoveCtrl.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cParabolicMoveCtrl::getDTI() const {
    return cParabolicMoveCtrl::DTI;
}

cParabolicMoveCtrl::cParabolicMoveCtrl() : mIsEnd(false), mSpeedY(10.0f), mSpeedXZ(MtVector3::Zero), mGravity(5.0f), mTimer(0.0f), mIsError(false) {
}

__attribute__((weak)) void cParabolicMoveCtrl::initParabolicParam(const MtVector3& startPos, const MtVector3& targetPos, f32 heightPlus, f32 gravity) {
    DDON_STUB("cParabolicMoveCtrl::initParabolicParam")
    /* stub */
}

__attribute__((weak)) void cParabolicMoveCtrl::updateParabolic(MtVector3& newPos, const MtVector3& oldPos, f32 deltaTime) {
    DDON_STUB("cParabolicMoveCtrl::updateParabolic")
    /* stub */
}

inline cParabolicMoveCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParabolicMoveCtrl::MyDTI cParabolicMoveCtrl::DTI("cParabolicMoveCtrl", &::MtObject::DTI, 64ul, 0u, 0u);

MtObject* cParabolicMoveCtrl::MyDTI::newInstance() const {
    return new (16u) cParabolicMoveCtrl;
}

