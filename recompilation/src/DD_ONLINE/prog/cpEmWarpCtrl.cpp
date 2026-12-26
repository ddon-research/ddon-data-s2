// Reconstructed from the game's DWARF debug information.
#include <new>
#include <ymath.h>
#include "cpEmWarpCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpLayout.h"
#include "cpPathFinding.h"
#include "cpScrCollision.h"
#include "rEmWarpParam.h"
#include "../../XFramework/sCollision.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpEmWarpCtrl::getDTI() const {
    return cpEmWarpCtrl::DTI;
}

void* cpEmWarpCtrl::operator new(size_t sz, u32 align) {
    return cpEmWarpCtrl::getAllocator()->memAlloc(sz, align, cpEmWarpCtrl::DTI.getID());
}

cpEmWarpCtrl::cpEmWarpCtrl() {
    mpModel = nullptr;
    mprEmWarpParam = nullptr;
    mWarpTargetPos = MtVector3::Zero;
    for (u32 i = 0; i < EM_ACT_WARP_POINT_MAX; i++) {
        mCandidatePos[i] = MtVector3::Zero;
        mCandidatePosCond[i] = POS_COND_UNKNOWN;
    }
}

cpEmWarpCtrl::~cpEmWarpCtrl() {
    if (mprEmWarpParam == nullptr) {
        return;
    }
    mprEmWarpParam->release();
    mprEmWarpParam = nullptr;
}

void cpEmWarpCtrl::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

void cpEmWarpCtrl::setResource(rEmWarpParam* pRes) {
    if (mprEmWarpParam != nullptr) {
        mprEmWarpParam->release();
        mprEmWarpParam = nullptr;
    }
    mprEmWarpParam = pRes;
    if (pRes == nullptr) {
        return;
    }
    pRes->addRef();
}

void cpEmWarpCtrl::setup() {
    this->cpComponent::setup();
    mpModel = static_cast<uDDOModel*>(getOwner());
}

void cpEmWarpCtrl::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mWarpTargetPos.x = offset.x + mWarpTargetPos.x;
    mWarpTargetPos.y = offset.y + mWarpTargetPos.y;
    mWarpTargetPos.z = offset.z + mWarpTargetPos.z;
    mCandidatePos[0].x = offset.x + mCandidatePos[0].x;
    mCandidatePos[0].y = offset.y + mCandidatePos[0].y;
    mCandidatePos[0].z = offset.z + mCandidatePos[0].z;
    mCandidatePos[1].x = offset.x + mCandidatePos[1].x;
    mCandidatePos[1].y = offset.y + mCandidatePos[1].y;
    mCandidatePos[1].z = offset.z + mCandidatePos[1].z;
    mCandidatePos[2].x = offset.x + mCandidatePos[2].x;
    mCandidatePos[2].y = offset.y + mCandidatePos[2].y;
    mCandidatePos[2].z = offset.z + mCandidatePos[2].z;
    mCandidatePos[3].x = offset.x + mCandidatePos[3].x;
    mCandidatePos[3].y = offset.y + mCandidatePos[3].y;
    mCandidatePos[3].z = offset.z + mCandidatePos[3].z;
    mCandidatePos[4].x = offset.x + mCandidatePos[4].x;
    mCandidatePos[4].y = offset.y + mCandidatePos[4].y;
    mCandidatePos[4].z = offset.z + mCandidatePos[4].z;
    mCandidatePos[5].x = offset.x + mCandidatePos[5].x;
    mCandidatePos[5].y = offset.y + mCandidatePos[5].y;
    mCandidatePos[5].z = offset.z + mCandidatePos[5].z;
    mCandidatePos[6].x = offset.x + mCandidatePos[6].x;
    mCandidatePos[6].y = offset.y + mCandidatePos[6].y;
    mCandidatePos[6].z = offset.z + mCandidatePos[6].z;
    mCandidatePos[7].x = offset.x + mCandidatePos[7].x;
    mCandidatePos[7].y = offset.y + mCandidatePos[7].y;
    mCandidatePos[7].z = offset.z + mCandidatePos[7].z;
}

__attribute__((weak)) MtVector3 cpEmWarpCtrl::searchWarpPoint(u32 index, u32 range) {
    DDON_STUB("cpEmWarpCtrl::searchWarpPoint")
    __builtin_unreachable();
}

inline cpEmWarpCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpEmWarpCtrl::MyDTI cpEmWarpCtrl::DTI("cpEmWarpCtrl", &::cpComponent::DTI, 272ul, 0u, 0u);

MtObject* cpEmWarpCtrl::MyDTI::newInstance() const {
    return new (16u) cpEmWarpCtrl;
}

