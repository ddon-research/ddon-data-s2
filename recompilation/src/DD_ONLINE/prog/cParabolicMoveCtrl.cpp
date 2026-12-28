// Reconstructed from the game's DWARF debug information.
#include <new>
#include <float.h>
#include "cParabolicMoveCtrl.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cParabolicMoveCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParabolicMoveCtrl::MyDTI cParabolicMoveCtrl::DTI("cParabolicMoveCtrl", &::MtObject::DTI, 64ul, 0u, 0u);

MtObject* cParabolicMoveCtrl::MyDTI::newInstance() const {
    return new (16u) cParabolicMoveCtrl;
}

cParabolicMoveCtrl::cParabolicMoveCtrl() : mIsEnd(false), mSpeedY(10.0f), mSpeedXZ(MtVector3::Zero), mGravity(5.0f), mTimer(0.0f), mIsError(false) {
}

void cParabolicMoveCtrl::initParabolicParam(const MtVector3& startPos, const MtVector3& targetPos, f32 heightPlus, f32 gravity) {
    mTimer = 0.0f;
    if (gravity < FLT_EPSILON) {
        mIsError = true;
        return;
    }
    f32 height = targetPos.y - startPos.y;
    f32 tmpHeight = height;
    if (tmpHeight < 0.0f) {
        tmpHeight = 0.0f;
    }
    f32 heightMax = tmpHeight + heightPlus;
    f32 v_y0 = sqrtf(2.0f * gravity * heightMax);
    MtVector3 targetDir = targetPos - startPos;
    targetDir.y = 0.0f;
    f32 disXZ = targetDir.length();
    f32 a = 1.0f / gravity;
    f32 b = v_y0;
    f32 c = b * b - 2.0f * height * gravity;
    if (c < 0.0f) {
        c = -c;
    }
    c = sqrtf(c);
    f32 t0 = a * (b + c);
    f32 t1 = a * (b - c);
    f32 t = t0 > t1 ? t0 : t1;
    f32 v1 = disXZ * (1.0f / t);
    mSpeedY = v_y0;
    mGravity = gravity;
    mSpeedXZ = MtVector3::Zero;
    if (disXZ > 0.0f) {
        mSpeedXZ = targetDir.normalizeFast() * v1;
    }
    mTimer = t;
}

void cParabolicMoveCtrl::updateParabolic(MtVector3& newPos, const MtVector3& oldPos, f32 deltaTime) {
    newPos = oldPos;
    if (mIsError || deltaTime < FLT_EPSILON) {
        return;
    }
    mTimer -= deltaTime;
    if (mTimer < 0.0f) {
        mTimer = 0.0f;
        mIsEnd = true;
    }
    newPos += mSpeedXZ * deltaTime;
    newPos.y += mSpeedY * deltaTime;
    mSpeedY -= mGravity * deltaTime;
}

const MtDTI& cParabolicMoveCtrl::getDTI() const {
    return cParabolicMoveCtrl::DTI;
}

