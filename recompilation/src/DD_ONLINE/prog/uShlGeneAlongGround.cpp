// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlGeneAlongGround.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cpShlShotCtrl.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uShlBase.h"
#include "uShlGenerator.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cShlParamGeneAlongGround::getDTI() const {
    return cShlParamGeneAlongGround::DTI;
}

MtDTI& cShlParamGeneAlongGround::getShlDTI() const {
    return uShlGeneAlongGround::DTI;
}

cShlParamGeneAlongGround::~cShlParamGeneAlongGround() {
}

void cShlParamGeneAlongGround::createProperty(MtPropertyList& s) {
    this->cShlParamGenerator::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mGroundCheckYMax", &mGroundCheckYMax, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGroundCheckYMin", &mGroundCheckYMin, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWallCheck", &mWallCheck, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWallCheckHeight", &mWallCheckHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWallCheckCreateForOnce", &mWallCheckCreateForOnce, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCliffSafeOffset", &mCliffSafeOffset, 0u, 0u);
}

void cShlParamGeneAlongGround::copy(const cShlParamBase* pParamBase) {
    cShlParamGenerator::copy(pParamBase);
    const cShlParamGeneAlongGround* pParam = static_cast<const cShlParamGeneAlongGround*>(pParamBase);
    mGroundCheckYMax = pParam->mGroundCheckYMax;
    mGroundCheckYMin = pParam->mGroundCheckYMin;
    mWallCheck = pParam->mWallCheck;
    mWallCheckHeight = pParam->mWallCheckHeight;
    mWallCheckCreateForOnce = pParam->mWallCheckCreateForOnce;
    mCliffSafeOffset = pParam->mCliffSafeOffset;
}

MtObject* cShlParamGeneAlongGround::MyDTI::newInstance() const {
    return new (16u) cShlParamGeneAlongGround;
}

const MtDTI& uShlGeneAlongGround::getDTI() const {
    return uShlGeneAlongGround::DTI;
}

uShlGeneAlongGround::~uShlGeneAlongGround() {
}

void uShlGeneAlongGround::setup() {
    this->uShlGenerator::setup();
    mLastGeneratPos = mPos;
}

void uShlGeneAlongGround::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uShlBase::applyWorldOffset(offset, absolute_offset);
    mLastGeneratPos.x = offset.x + mLastGeneratPos.x;
    mLastGeneratPos.y = offset.y + mLastGeneratPos.y;
    mLastGeneratPos.z = offset.z + mLastGeneratPos.z;
}

void uShlGeneAlongGround::setShl(u32 shlNo, const MtVector3& offset, f32 degX, f32 degY) {
    cpShlShotCtrl::cShlShotReqInfo info;
    info.copyParam(mShotReqInfo);
    info.mIsInherit = true;
    info.mShotGroup = getShlParamGroup();
    info.mShotIndex = shlNo;
    info.mIsUseShotCoordMatrix = false;
    
    MtMatrix mat;
    mat.setRotateXFast(nDDOMath::clampRadian(degX * 0.0174532942f));
    mat.mulRotateYFast(nDDOMath::clampRadian(degY * 0.0174532942f));
    MtVector3 pos;
    MtVector3 OrgPos;
    MtVector3 CliffSafePos;
    if ((getShlParam()->generatorOption & 4) && mIsLockon) {
        uDDOModel* pTgt = getTarget();
        if (pTgt) {
            mWmat.setPos(pTgt->getWorldPos());
        } else if (mpOwner) {
            mWmat.setPos(mpOwner->getWorldPos());
        }
    }
    mat = mat * mWmat;
    pos = offset.transformNormal(mat);
    pos += mLastGeneratPos;
    CliffSafePos = pos;
    if (getShlParam()) {
        MtVector3 cliffSafeOffset = MtVector3::AxisZ * getShlParam()->getCliffSafeOffSet();
        CliffSafePos = cliffSafeOffset.transformNormal(mat);
        CliffSafePos += mLastGeneratPos;
    }
    mat.m[3] = MtVector4(pos, 1.0f);
    
    OrgPos = mPos;
    if (getShlParam()->generatorOption & 0x10) {
        pos = mInitPos;
        OrgPos = mInitPos;
    }
    if (getShlParam()->generatorOption & 8) {
        MtMatrix rotMat;
        nDDOMath::calcRotateVectorYZ(rotMat, MtVector3::AxisY, mInitDir);
        MtVector3 offsetVec = offset.transformNormal(rotMat);
        pos = OrgPos + offsetVec;
    }
    if (enableCreateShell(pos, CliffSafePos)) {
        info.mPos = pos;
        info.mDirection = mat.m[2];
        getShlShotCtrlPtr()->requestShotShell(info, false);
        mLastGeneratPos = pos;
    }
}

__attribute__((weak)) bool uShlGeneAlongGround::enableCreateShell(MtVector3& pos, const MtVector3& cliff_safe_pos) {
    DDON_STUB("uShlGeneAlongGround::enableCreateShell")
    return {};
}

MtObject* uShlGeneAlongGround::MyDTI::newInstance() const {
    return new (16u) uShlGeneAlongGround;
}

inline uShlGeneAlongGround::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlGeneAlongGround::MyDTI uShlGeneAlongGround::DTI("uShlGeneAlongGround", &::uShlGenerator::DTI, 10976ul, 0u, 0u);

inline cShlParamGeneAlongGround::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamGeneAlongGround::MyDTI cShlParamGeneAlongGround::DTI("cShlParamGeneAlongGround", &::cShlParamGenerator::DTI, 432ul, 0u, 0u);

