// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cpScrCollision.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtPropertyList.h"
#include "cDelegate.h"
#include "../../XFramework/cUnit.h"
#include "cWallHitInfo.h"
#include "cpComponent.h"
#include "../../XFramework/nCollision.h"
#include "../../XFramework/rCollision.h"
#include "../../XFramework/rCollisionHeightField.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cpScrCollision::MyDTI::newInstance() const {
    return new (16u) cpScrCollision;
}

void* cpScrCollision::operator new(size_t sz, u32 align) {
    return cpScrCollision::getAllocator()->memAlloc(sz, align, cpScrCollision::DTI.getID());
}

cpScrCollision::cpScrCollision() {
    mIsHitLandOld = true;
    mIsHitLand = true;
    mCap.p0 = MtVector3(0.0f, 20.0f, 0.0f);
    mCap.p1 = MtVector3(0.0f, 150.0f, 0.0f);
    mCap.r = 20.0f;
    mFallLimit = 50.0f;
    mLastNormal = 1.0f;
    mSupportVector = MtVector3::Zero;
    mResult = 0;
    mFilter = 537329664;
    mIsSleep = false;
    mpModel = nullptr;
    mIsHitWall = false;
    mIsHitCeiling = false;
    mFlag = 0;
    mIsHitLandOld = false;
    mIsHitWallOld = false;
    mIsHitCeilingOld = false;
    mIsHitLand = false;
    mIsNoAngleCapsule = false;
    mIsAdjustSlopeHit = false;
    mScrtHitAttr = 0;
    mScrAdjustAttribute = 0;
    mIsEnableFall = true;
    mIsLandCastConvex = false;
    mCastConvexSphereRadius = 1.0f;
    mHitNormal = MtVector3::AxisZ;
    mScrHitInfoHit = 0;
}

__attribute__((noinline)) cpScrCollision::~cpScrCollision() {
    DDON_STUB("cpScrCollision::~cpScrCollision")
    /* stub */
}

void cpScrCollision::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

__attribute__((weak)) void cpScrCollision::setup() {
    DDON_STUB("cpScrCollision::setup")
    /* stub */
}

__attribute__((weak)) u32 cpScrCollision::scrAdjust(MtVector3& NewPos, MtVector3& OldPos) {
    DDON_STUB("cpScrCollision::scrAdjust")
    return {};
}

void cpScrCollision::move() {
}

void cpScrCollision::kill() {
}

void cpScrCollision::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

u32 cpScrCollision::callbackAdjustPosition(const sCollision::ScrCollisionInfo& NowScrCollisionInfo, const sCollision::SbcInfo& info, u32 param) {
    const sCollision::SBC_HANDLE_HF t0 = info.HitHeightFieldHandle;
    if (t0 != 0xFFFFFFFFu) {
        sCollision* t1 = sCollision::getInstance();
        sCollision::cSbcHeightField::cHeightField* t2 = t1->getSbcHeightFieldByHandle(t0);
        rCollisionHeightField* t4 = t2->getHeightFieldResource();
        const s32 t6 = info.HitHeightFieldU;
        const s32 t7 = info.HitHeightFieldV;
        const u32 t8 = info.HitHeightFieldTriID;
        nCollision::ScrMaterialInfo& t9 = t4->getGridMaterial(static_cast<u32>(t6), static_cast<u32>(t7), t8);
        u32 t11 = t9.attribute;
        if ((t9.attribute & 0x180000u) != 0) {
            mIsAdjustSlopeHit = true;
        }
        mScrAdjustAttribute = t11;
        return 0;
    } else {
        rCollision::PartsInfo* t12 = info.pPartsInfo;
        if (t12 != nullptr) {
            rCollision::MaterialInfo* t13 = info.pMaterialInfo;
            u32 t14 = info.getSbcAttribute();
            if ((t13->attribute & 0x180000u) != 0) {
                mIsAdjustSlopeHit = true;
            }
            mScrAdjustAttribute = t14;
            return 0;
        } else {
            uScrollCollisionGeometry* t15 = info.pHitScrGeometry;
            if (t15 != nullptr) {
                u32 t16 = info.getBasicCollisionAttribute();
                if ((t16 & 0x180000u) != 0) {
                    mIsAdjustSlopeHit = true;
                }
                mScrAdjustAttribute = t16;
                return 0;
            } else {
                bool t18 = info.isHitDynamicSbc();
                if (t18) {
                    u32 t20 = info.getDynamicSbcAttribute();
                    if ((t20 & 0x180000u) != 0) {
                        mIsAdjustSlopeHit = true;
                    }
                    mScrAdjustAttribute = t20;
                    return 0;
                } else {
                    mIsAdjustSlopeHit = true;
                    mScrAdjustAttribute = 0x3FFFFFFF;
                    return 0;
                }
            }
        }
    }
}

void cpScrCollision::updateGroundInfo() {
    mGroundAttrInfoEff.update(mpModel);
    if (mpModel != nullptr) {
        mGroundAttrInfoScr.mFilter = mpModel->getScrFilter();
        mGroundAttrInfoScr.update(mpModel);
    } else {
        mGroundAttrInfoScr.update(static_cast<uDDOModel*>(nullptr));
    }
    mGroundAttrInfoWaterDepth.update(mpModel);
}

__attribute__((weak)) void cGroundAttrInfo::update(uDDOModel* pParent) {
    mTriangle.clearHitInfo();
    mHitFlag = 0;
    if (pParent && mEnable) {
        MtLineSegment Seg;
        MtVector3 top(mTop);
        MtVector3 bottom(mBottom);
        sCollision::Param Param(0x7fffffff, 0x3fffffff, nullptr, 0, 10, nullptr, true, 1, 0, true);
        Param.setCollisionTarget(mType, mFilter, 1, true);
        Seg.p0 = top.transformCoord(pParent->getWorldMatrix(-1));
        Seg.p1 = bottom.transformCoord(pParent->getWorldMatrix(-1));
        mHitFlag = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(Seg, false, &mTriangle, Param);
    }
}

void cpScrCollision::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mAdjustPos.x = offset.x + mAdjustPos.x;
    mAdjustPos.y = offset.y + mAdjustPos.y;
    mAdjustPos.z = offset.z + mAdjustPos.z;
}

MtObject* cGroundAttrInfo::MyDTI::newInstance() const {
    return new (16u) cGroundAttrInfo;
}

void cGroundAttrInfo::createProperty(MtPropertyList& s) {
}

const MtDTI& cGroundAttrInfo::getDTI() const {
    return cGroundAttrInfo::DTI;
}

const MtDTI& cpScrCollision::getDTI() const {
    return cpScrCollision::DTI;
}

inline cpScrCollision::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpScrCollision::MyDTI cpScrCollision::DTI("cpScrCollision", &::cpComponent::DTI, 1232ul, 0u, 0u);

inline cGroundAttrInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGroundAttrInfo::MyDTI cGroundAttrInfo::DTI("cGroundAttrInfo", &::MtObject::DTI, 288ul, 0u, 0u);

