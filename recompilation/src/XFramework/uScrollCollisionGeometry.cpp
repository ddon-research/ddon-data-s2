// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uScrollCollisionGeometry.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeomAABB.h"
#include "../MT/MtGeomCapsule.h"
#include "../MT/MtGeomOBB.h"
#include "../MT/MtGeomSphere.h"
#include "../MT/MtGeomTriangle.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "nCollision.h"
#include "nCollisionNode.h"
#include "rCollision.h"
#include "rCollisionObj.h"
#include "rGeometry2.h"
#include "rGeometry3.h"
#include "sCollision.h"
#include "uCoord.h"
#include "uScrollCollision.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uScrollCollisionGeometry::cGeometryInfo::MyDTI::newInstance() const {
    return new (16u) uScrollCollisionGeometry::cGeometryInfo(nullptr, 0);
}

uScrollCollisionGeometry::cGeometryInfo::~cGeometryInfo() {
    if (mpGeomConvex == nullptr) {
        return;
    }
    delete mpGeomConvex;
    mpGeomConvex = nullptr;
}

void uScrollCollisionGeometry::cGeometryInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpOwner", reinterpret_cast<MtObject* *>(&mpOwner), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mElementIndex", &mElementIndex, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Type", reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometry::cGeometryInfo::getGeomConvexType), reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometry::cGeometryInfo::setGeomConvexType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Active", reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometry::cGeometryInfo::isActive), reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometry::cGeometryInfo::setActive), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "Geometry", reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometry::cGeometryInfo::getGeomConvex), reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometry::cGeometryInfo::setGeomConvex), 132u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "Attribute", &mGeomMaterialInfo.attribute, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "UserAttr0", &mGeomMaterialInfo.attr[0], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "UserAttr1", &mGeomMaterialInfo.attr[1], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "UserAttr2", &mGeomMaterialInfo.attr[2], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "UserAttr3", &mGeomMaterialInfo.attr[3], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Attribute(List)", &mGeomMaterialInfo.attribute, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "UserAttr0(List)", &mGeomMaterialInfo.attr[0], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "UserAttr1(List)", &mGeomMaterialInfo.attr[1], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "UserAttr2(List)", &mGeomMaterialInfo.attr[2], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "UserAttr3(List)", &mGeomMaterialInfo.attr[3], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpOwner", reinterpret_cast<MtObject* *>(&mpOwner), 0u, 0u);
}

u32 uScrollCollisionGeometry::cGeometryInfo::getGeomConvexType() const {
    return mpGeomConvex->mType;
}

void uScrollCollisionGeometry::cGeometryInfo::setGeomConvexType(u32 GeometryType) {
    const u32 OldType = mpGeomConvex->getType();
    const bool FlgEqualType = OldType == GeometryType;
    if (FlgEqualType) {
        return;
    }
    MtSphere s;
    mpGeomConvex->getBoundingSphere(s);
    if (mpGeomConvex != nullptr) {
        delete mpGeomConvex;
        mpGeomConvex = nullptr;
    }
    switch (GeometryType) {
    case MtGeometry::TYPE_AABB: {
        const MtVector3 minpos = s.getPosFast() - s.r;
        const MtVector3 maxpos = s.getPosFast() + s.r;
        mpGeomConvex = new (16) MtGeomAABB(minpos, maxpos);
        break;
    }
    case MtGeometry::TYPE_OBB: {
        const MtVector3 r4(s.r);
        MtMatrix mat;
        mat.setTranslate(s.getPosFast());
        MtOBB obb(r4, mat);
        mpGeomConvex = new (16) MtGeomOBB(obb);
        break;
    }
    case MtGeometry::TYPE_SPHERE:
        mpGeomConvex = new (16) MtGeomSphere(s);
        break;
    case MtGeometry::TYPE_CAPSULE: {
        const MtVector3 p0 = s.getPosFast() - MtVector3(0.0f, s.r * 0.5f, 0.0f);
        const MtVector3 p1 = s.getPosFast() + MtVector3(0.0f, s.r * 0.5f, 0.0f);
        mpGeomConvex = new (16) MtGeomCapsule(p0, p1, s.r);
        break;
    }
    case MtGeometry::TYPE_TRIANGLE: {
        const MtVector3 p0 = s.getPosFast() + MtVector3(s.r, 0.0f, 0.0f);
        const MtVector3 p1 = s.getPosFast() + MtVector3(0.0f, s.r, 0.0f);
        const MtVector3 p2 = s.getPosFast() + MtVector3(0.0f, 0.0f, s.r);
        mpGeomConvex = new (16) MtGeomTriangle(p0, p1, p2);
        break;
    }
    }
}

bool uScrollCollisionGeometry::cGeometryInfo::isActive() const {
    return mFlgActive;
}

void uScrollCollisionGeometry::cGeometryInfo::setActive(bool FlgActive) {
    mFlgActive = FlgActive;
}

MtGeomConvex* uScrollCollisionGeometry::cGeometryInfo::getGeomConvex() {
    return mpGeomConvex;
}

void uScrollCollisionGeometry::cGeometryInfo::setGeomConvex(MtGeomConvex* pNewGeomConvex) {
    if (pNewGeomConvex == mpGeomConvex) {
        return;
    }
    if (mpGeomConvex != nullptr) {
        delete mpGeomConvex;
        mpGeomConvex = nullptr;
    }
    mpGeomConvex = pNewGeomConvex;
}

void uScrollCollisionGeometry::cGeometryInfo::copyGeomConvex(MtGeomConvex& NewGeomConvex) {
    setGeomConvexType(NewGeomConvex.mType);
    mpGeomConvex->copy(NewGeomConvex);
}

rCollision::MaterialInfo& uScrollCollisionGeometry::cGeometryInfo::getGeomConvexMaterial() {
    return mGeomMaterialInfo;
}

const rCollision::MaterialInfo& uScrollCollisionGeometry::cGeometryInfo::getGeomConvexMaterialConst() const {
    return mGeomMaterialInfo;
}

void uScrollCollisionGeometry::cGeometryInfo::setGeomConvexMaterial(const rCollision::MaterialInfo& Material) {
    mGeomMaterialInfo = Material;
}

MtObject* uScrollCollisionGeometry::MyDTI::newInstance() const {
    return new (16u) uScrollCollisionGeometry;
}

void* uScrollCollisionGeometry::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uScrollCollisionGeometry::DTI)->memAlloc(sz, align, uScrollCollisionGeometry::DTI.mID);
}

void uScrollCollisionGeometry::usage() {
}

uScrollCollisionGeometry::uScrollCollisionGeometry() {
    mpPlusData = nullptr;
    mpOwner = nullptr;
    mColliderGeometryArray.setAutoDelete(true);
    mColliderGeometryArray.add(new (16u) cGeometryInfo(this, 0));
    mpScrollRegisterInfo = nullptr;
    mpImportResource = nullptr;
    mGeometry3UseGroupIndex = 0;
    mReserveMatrix = MtMatrix::Identity;
    mFlgReserveResetSet = true;
    mFlgReserveMatrixSet = false;
    mFlgAutoSync = false;
    mFlgAutoSyncEnableMove = false;
    mFlgUpdateOnce = false;
    mFlgAlwayUpdate = false;
    mpAutoSyncBeforeParentQt = nullptr;
    mpAutoSyncBeforeParentPos = nullptr;
    mFlgStopSet = true;
    mFlgStopSetControl = false;
    mFlgOwnerUnit = false;
    mFlgOwnerUCoord = false;
    mFlgEnableOwner = false;
    setDraw(false);
}

uScrollCollisionGeometry::~uScrollCollisionGeometry() {
    if (mColliderGeometryArray.mLength != 0) {
        u32 v0_0 = mColliderGeometryArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mColliderGeometryArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mColliderGeometryArray.mpArray[i0_3];
                v1_0 = mColliderGeometryArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mColliderGeometryArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mColliderGeometryArray.mpArray));
    }
    mColliderGeometryArray.mpArray = nullptr;
    mColliderGeometryArray.mBufsiz = 0;
    mColliderGeometryArray.mLength = 0;
    MtVector3* t0 = mpAutoSyncBeforeParentPos;
    if (t0 != nullptr) {
        MtMemoryAllocator::getAllocator(uScrollCollisionGeometry::DTI)->memFree(static_cast<void*>(t0));
        mpAutoSyncBeforeParentPos = nullptr;
    }
    MtQuaternion* t1 = mpAutoSyncBeforeParentQt;
    if (t1 != nullptr) {
        MtMemoryAllocator::getAllocator(uScrollCollisionGeometry::DTI)->memFree(static_cast<void*>(t1));
        mpAutoSyncBeforeParentQt = nullptr;
    }
    if (mpImportResource != nullptr) {
        mpImportResource->release();
        mpImportResource = nullptr;
    }
}

void uScrollCollisionGeometry::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mFlgEnableOwner", &mFlgEnableOwner, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpOwner", &mpOwner, 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpPlusData", &mpPlusData, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFlgAlwayUpdate", &mFlgAlwayUpdate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFlgUpdateOnce", &mFlgUpdateOnce, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFlgStopSet", &mFlgStopSet, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFlgStopSetControl", &mFlgStopSetControl, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColliderGeometryArray", static_cast<MtObject*>(&mColliderGeometryArray), 0u, 0u);
    mScrFilter.createPropertySupport(s, static_cast<MtObject*>(this), "ScrollType", "ScrollGroup", "ScrollGroupIndex");
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "ScrollType(Bit)", reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometry::getScrType), reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometry::setScrType), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "MatrixReset", static_cast<MT_MFUNC>(&::uScrollCollisionGeometry::resetScrMoveMatrix), 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mFlgAutoSync", reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometry::isEnableAutoSync), reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometry::setEnableAutoSync), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mFlgAutoSyncEnableMove", &mFlgAutoSyncEnableMove, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFlgReserveMatrixSet", &mFlgReserveMatrixSet, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFlgReserveResetSet", &mFlgReserveResetSet, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mReserveMatrix", &mReserveMatrix, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_MATRIX, "MoveMatrix", reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometry::getMatrixForUI), reinterpret_cast<MT_MFUNC>(&::uScrollCollisionGeometry::setScrMoveMatrixForUI), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mScrMatrix", static_cast<MtObject*>(&mScrMatrix), 0u, 0u);
}

u32 uScrollCollisionGeometry::getScrType() {
    return mScrFilter.mScrType;
}

void uScrollCollisionGeometry::setScrType(u32 type) {
    mScrFilter.mScrType = type;
}

void uScrollCollisionGeometry::resetScrMoveMatrix() {
    mScrMatrix.setMatrixForGame(static_cast<const MtMatrix*>(nullptr), true, true);
}

bool uScrollCollisionGeometry::isEnableAutoSync() {
    return mFlgAutoSync;
}

void uScrollCollisionGeometry::setEnableAutoSync(bool FlgEnableSet) {
    mFlgAutoSync = FlgEnableSet;
    if (!FlgEnableSet) {
        return;
    }
    if (mpAutoSyncBeforeParentPos == nullptr) {
        mpAutoSyncBeforeParentPos = static_cast<MtVector3*>(memAlloc(sizeof(MtVector3)));
        *mpAutoSyncBeforeParentPos = MtVector3::Zero;
    }
    if (mpAutoSyncBeforeParentQt == nullptr) {
        mpAutoSyncBeforeParentQt = static_cast<MtQuaternion*>(memAlloc(sizeof(MtQuaternion)));
        *mpAutoSyncBeforeParentQt = MtQuaternion::Identity;
    }
}

MtMatrix uScrollCollisionGeometry::getMatrixForUI() {
    return mScrMatrix.getMatrix();
}

void uScrollCollisionGeometry::setScrMoveMatrixForUI(const MtMatrix& MoveMatrix) {
    if (MtCollisionUtil::isMatrixNearEQ(MoveMatrix, MtMatrix::Identity, 1.1920929e-07f)) {
        mReserveMatrix = MoveMatrix;
    } else {
        setScrMoveMatrix(MoveMatrix, mFlgStopSet);
    }
}

void uScrollCollisionGeometry::setup() {
    mpScrollRegisterInfo = (sCollision::mpInstance)->sCollision::registerScrollCollisionNode(*this);
    updateBoundingAABB();
}

void uScrollCollisionGeometry::updateBoundingAABB() {
    mBoundingAABB.setEmpty();
    const u32 GeometryNum = mColliderGeometryArray.length();
    for (u32 i = 0; i < GeometryNum; i++) {
        cGeometryInfo& NowGeometryInfo = *mColliderGeometryArray[i];
        if (!NowGeometryInfo.isActive()) {
            continue;
        }
        NowGeometryInfo.updateBoundingAABB();
        mBoundingAABB.inflate(NowGeometryInfo.getBoundingAABB());
    }
    if (mScrMatrix.isMove()) {
        MtOBB obb;
        mBoundingAABB.convertOBB(obb);
        obb = obb.transformFast(mScrMatrix.getMatrix());
        obb.getBoundingAABB(mBoundingAABB);
    }
}

void uScrollCollisionGeometry::draw(cDraw* pdraw) {
}

void uScrollCollisionGeometry::kill() {
    if ((mBeFlag - 1u) <= 1u) {
        if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) == 0) {
            if (mpScrollRegisterInfo != nullptr) {
                if (mpScrollRegisterInfo->isEnable()) {
                    if ((sCollision::mpInstance) != nullptr) {
                        (sCollision::mpInstance)->sCollision::unregisterScrollCollisionNode(*mpScrollRegisterInfo);
                        mpScrollRegisterInfo = nullptr;
                    }
                }
            }
        }
        if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) == 0) {
            if ((mBeFlag - 1u) <= 1u) {
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
            }
        }
    }
}

void uScrollCollisionGeometry::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    if (mFlgEnableOwner) {
        return;
    }
    if (mpImportResource != nullptr && absolute_offset.x == MtVector3::Zero.x && absolute_offset.y == MtVector3::Zero.y && absolute_offset.z == MtVector3::Zero.z && absolute_offset.pad_ == MtVector3::Zero.pad_) {
        const u32 ImportResourceID = mpImportResource->getDTI().getID();
        if (ImportResourceID == rGeometry3::DTI.getID()) {
            applyWorldOffsetByAbsoluteWithGeometry3(absolute_offset);
        } else if (ImportResourceID == rGeometry2::DTI.getID()) {
            applyWorldOffsetByAbsoluteWithGeometry2(absolute_offset);
        } else if (ImportResourceID == rCollisionObj::DTI.getID()) {
            applyWorldOffsetByAbsoluteWithCollisionObj(absolute_offset);
        }
    } else {
        applyWorldOffsetByDifference(offset);
    }
}

void uScrollCollisionGeometry::applyWorldOffsetByAbsoluteWithGeometry3(const MtVector3& absolute_offset) {
    rGeometry3& src = *static_cast<rGeometry3*>(mpImportResource);
    const u32 ResourceGroupNum = src.getGeometryGroupNum();
    if (ResourceGroupNum <= mGeometry3UseGroupIndex) {
        return;
    }
    nCollision::cGeometryJointGroup* pResourceGroup = src.getGeometryGroupFromIndex(mGeometry3UseGroupIndex);
    if (pResourceGroup == nullptr) {
        return;
    }
    const u32 MyGeometryInfoNum = mColliderGeometryArray.length();
    const u32 ResourceGeometryInfoNum = pResourceGroup->mGeometryArray.length();
    const u32 LoopNum = (ResourceGeometryInfoNum < MyGeometryInfoNum) ? ResourceGeometryInfoNum : MyGeometryInfoNum;
    for (u32 i = 0; i < LoopNum; i++) {
        cGeometryInfo& NowGeometryInfo = *mColliderGeometryArray[i];
        MtGeomConvex* pMyConvex = NowGeometryInfo.mpGeomConvex;
        if (pMyConvex == nullptr) {
            continue;
        }
        const MtGeomConvex* pSrcConvex = pResourceGroup->getGeometryConst(i);
        if (pSrcConvex == nullptr) {
            continue;
        }
        if (pMyConvex->mType != pSrcConvex->mType) {
            continue;
        }
        pMyConvex->copy(*pSrcConvex);
        pMyConvex->addPos(absolute_offset);
    }
}

void uScrollCollisionGeometry::applyWorldOffsetByAbsoluteWithGeometry2(const MtVector3& absolute_offset) {
    rGeometry2& src = *static_cast<rGeometry2*>(mpImportResource);
    const u32 MyGeometryInfoNum = mColliderGeometryArray.size();
    const u32 ResourceGeometryInfoNum = src.getGeometryNum();
    const rGeometry2::cGeometryArray* pRGeometryArray = src.getGeometryArray();
    if (pRGeometryArray == nullptr) {
        return;
    }
    const u32 LoopNum = (ResourceGeometryInfoNum < MyGeometryInfoNum) ? ResourceGeometryInfoNum : MyGeometryInfoNum;
    for (u32 i = 0; i < LoopNum; i++) {
        cGeometryInfo& NowGeometryInfo = getGeometryInfoCore(i);
        MtGeomConvex* pMyConvex = NowGeometryInfo.getGeomConvex();
        if (pMyConvex == nullptr) {
            continue;
        }
        const MtGeomConvex* pSrcConvex = pRGeometryArray->getGeometryConst(i);
        if (pSrcConvex == nullptr) {
            continue;
        }
        if (pMyConvex->getType() != pSrcConvex->getType()) {
            continue;
        }
        pMyConvex->copy(*pSrcConvex);
        pMyConvex->addPos(absolute_offset);
    }
}

MtGeomConvex* uScrollCollisionGeometry::getGeometry(u32 GeometryIndex) {
    if (GeometryIndex >= mColliderGeometryArray.length()) {
        return nullptr;
    }
    mFlgUpdateOnce = true;
    return mColliderGeometryArray[GeometryIndex]->mpGeomConvex;
}

u32 uScrollCollisionGeometry::getGeometryInfoNum() const {
    return mColliderGeometryArray.mLength;
}

uScrollCollisionGeometry::cGeometryInfo& uScrollCollisionGeometry::getGeometryInfo(u32 GeometryIndex) {
    mFlgUpdateOnce = true;
    return *static_cast<uScrollCollisionGeometry::cGeometryInfo*>(mColliderGeometryArray[GeometryIndex]);
}

const MtGeomConvex* uScrollCollisionGeometry::getGeometryConst(u32 GeometryIndex) const {
    if (GeometryIndex < mColliderGeometryArray.mLength) {
        const cGeometryInfo& GeomInfo = static_cast<const cGeometryInfo&>(*mColliderGeometryArray.mpArray[GeometryIndex]);
        return GeomInfo.mpGeomConvex;
    } else {
        return nullptr;
    }
}

const MtAABB* uScrollCollisionGeometry::getGeometryBoundingAABBConst(u32 GeometryIndex) const {
    if (GeometryIndex < mColliderGeometryArray.length()) {
        const cGeometryInfo& GeomInfo = *mColliderGeometryArray[GeometryIndex];
        return reinterpret_cast<const MtAABB*>(reinterpret_cast<const char*>(&GeomInfo) + 0x20);
    }
    return nullptr;
}

const uScrollCollisionGeometry::cGeometryInfo& uScrollCollisionGeometry::getGeometryInfoConst(u32 GeometryIndex) const {
    return *static_cast<const uScrollCollisionGeometry::cGeometryInfo*>(mColliderGeometryArray[GeometryIndex]);
}

bool uScrollCollisionGeometry::isGeometryActive(u32 GeometryIndex) const {
    if (GeometryIndex < mColliderGeometryArray.mLength) {
        const cGeometryInfo& GeomInfo = static_cast<const cGeometryInfo&>(*mColliderGeometryArray.mpArray[GeometryIndex]);
        return GeomInfo.mFlgActive;
    } else {
        return false;
    }
}

void uScrollCollisionGeometry::setGeometryInfoNum(u32 NewGeometryNum) {
    mFlgUpdateOnce = true;
    const u32 NowGeometryNum = mColliderGeometryArray.length();
    if (NowGeometryNum > NewGeometryNum) {
        const u32 AvailLength = NowGeometryNum - NewGeometryNum;
        for (u32 i = 0; i < AvailLength; i++) {
            const u32 TargetIndex = NowGeometryNum - i - 1;
            mColliderGeometryArray.erase(TargetIndex);
        }
    } else if (NowGeometryNum < NewGeometryNum) {
        const u32 AvailLength = NewGeometryNum - NowGeometryNum;
        for (u32 i = 0; i < AvailLength; i++) {
            mColliderGeometryArray.add(new (16u) cGeometryInfo(this, mColliderGeometryArray.length()));
        }
    }
}

rCollision::MaterialInfo* uScrollCollisionGeometry::getGeometryMaterial(u32 GeometryIndex) {
    if (GeometryIndex < mColliderGeometryArray.mLength) {
        cGeometryInfo& GeomInfo = *static_cast<cGeometryInfo*>(mColliderGeometryArray.mpArray[static_cast<s32>(GeometryIndex)]);
        return &GeomInfo.getGeomConvexMaterial();
    }
    return nullptr;
}

bool uScrollCollisionGeometry::isMoveByScrMatrix() {
    return mScrMatrix.mFlgMoveEnable;
}

bool uScrollCollisionGeometry::isResetSetByScrMatrix() {
    return mScrMatrix.mFlgMatResetSet;
}

void uScrollCollisionGeometry::setEnableStopSetControl(bool FlgStopSetControl) {
    mFlgStopSetControl = FlgStopSetControl;
}

void uScrollCollisionGeometry::setScrMoveMatrix(const MtMatrix& MoveMatrix, bool FlgStopSet) {
    mFlgReserveMatrixSet = true;
    mFlgUpdateOnce = true;
    mReserveMatrix.m[0].x = MoveMatrix.m[0].x;
    mReserveMatrix.m[0].y = MoveMatrix.m[0].y;
    mReserveMatrix.m[0].z = MoveMatrix.m[0].z;
    mReserveMatrix.m[0].w = MoveMatrix.m[0].w;
    mReserveMatrix.m[1] = MoveMatrix.m[1];
    mReserveMatrix.m[2] = MoveMatrix.m[2];
    mReserveMatrix.m[3] = MoveMatrix.m[3];
    mFlgReserveResetSet = FlgStopSet;
}

void uScrollCollisionGeometry::setScrFilter(const nCollision::cScrCommonFilter& ScrFilter) {
    mScrFilter = ScrFilter;
}

u8 uScrollCollisionGeometry::getScrGroupIndex() {
    return mScrFilter.mScrGroupIndex;
}

bool uScrollCollisionGeometry::isScrTarget(u32 TargetType, u32 TargetGroup) {
    if ((TargetType & mScrFilter.mScrType) != 0) {
        return (TargetGroup & mScrFilter.mScrGroup) != 0;
    } else {
        return false;
    }
}

void uScrollCollisionGeometry::registOwner(MtObject* pOwner) {
    if (pOwner == nullptr) {
        mFlgOwnerUCoord = false;
        return;
    }
    mFlgEnableOwner = true;
    mpOwner = pOwner;
    mFlgOwnerUCoord = pOwner->isKindOf(uCoord::DTI);
    mFlgOwnerUnit = mpOwner->isKindOf(cUnit::DTI);
}

MtObject* uScrollCollisionGeometry::getOwner() {
    return mpOwner;
}

void uScrollCollisionGeometry::unregistOwner() {
    mpOwner = nullptr;
}

const MtAABB& uScrollCollisionGeometry::getBoundingAABB() {
    return mBoundingAABB;
}

void uScrollCollisionGeometry::setEnableAutoSyncMove(bool FlgEnableSet) {
    mFlgAutoSyncEnableMove = FlgEnableSet;
}

void uScrollCollisionGeometry::moveForSystem() {
    if ((mBeFlag - 1u) <= 1u) {
        if (mFlgEnableOwner) {
            cUnit* pOwnerUnit = static_cast<cUnit*>(mpOwner);
            if (pOwnerUnit != nullptr) {
                if (mFlgOwnerUnit) {
                    if ((pOwnerUnit->mBeFlag - 3u) <= 1u) {
                        kill();
                    } else {
                        syncOwner();
                        if (!mFlgUpdateOnce) {
                            if (mFlgAlwayUpdate) {
                                if (mFlgReserveMatrixSet) {
                                    const u32 MoveCode = mScrMatrix.setMatrixForGame(&mReserveMatrix, mFlgReserveResetSet, mFlgStopSetControl);
                                    mFlgStopSet = mFlgReserveResetSet;
                                    mFlgReserveMatrixSet = false;
                                    updateBoundingAABB();
                                    (sCollision::mpInstance)->sCollision::updateScrollCollisionNode(*mpScrollRegisterInfo, MoveCode);
                                } else {
                                    updateBoundingAABB();
                                    (sCollision::mpInstance)->sCollision::updateScrollCollisionNode(*mpScrollRegisterInfo, 0u);
                                }
                                mFlgUpdateOnce = false;
                            }
                        } else {
                            if (mFlgReserveMatrixSet) {
                                const u32 MoveCode = mScrMatrix.setMatrixForGame(&mReserveMatrix, mFlgReserveResetSet, mFlgStopSetControl);
                                mFlgStopSet = mFlgReserveResetSet;
                                mFlgReserveMatrixSet = false;
                                updateBoundingAABB();
                                (sCollision::mpInstance)->sCollision::updateScrollCollisionNode(*mpScrollRegisterInfo, MoveCode);
                            } else {
                                updateBoundingAABB();
                                (sCollision::mpInstance)->sCollision::updateScrollCollisionNode(*mpScrollRegisterInfo, 0u);
                            }
                            mFlgUpdateOnce = false;
                        }
                    }
                } else {
                    syncOwner();
                    if (!mFlgUpdateOnce) {
                        if (mFlgAlwayUpdate) {
                            if (mFlgReserveMatrixSet) {
                                const u32 MoveCode = mScrMatrix.setMatrixForGame(&mReserveMatrix, mFlgReserveResetSet, mFlgStopSetControl);
                                mFlgStopSet = mFlgReserveResetSet;
                                mFlgReserveMatrixSet = false;
                                updateBoundingAABB();
                                (sCollision::mpInstance)->sCollision::updateScrollCollisionNode(*mpScrollRegisterInfo, MoveCode);
                            } else {
                                updateBoundingAABB();
                                (sCollision::mpInstance)->sCollision::updateScrollCollisionNode(*mpScrollRegisterInfo, 0u);
                            }
                            mFlgUpdateOnce = false;
                        }
                    } else {
                        if (mFlgReserveMatrixSet) {
                            const u32 MoveCode = mScrMatrix.setMatrixForGame(&mReserveMatrix, mFlgReserveResetSet, mFlgStopSetControl);
                            mFlgStopSet = mFlgReserveResetSet;
                            mFlgReserveMatrixSet = false;
                            updateBoundingAABB();
                            (sCollision::mpInstance)->sCollision::updateScrollCollisionNode(*mpScrollRegisterInfo, MoveCode);
                        } else {
                            updateBoundingAABB();
                            (sCollision::mpInstance)->sCollision::updateScrollCollisionNode(*mpScrollRegisterInfo, 0u);
                        }
                        mFlgUpdateOnce = false;
                    }
                }
            } else {
                kill();
            }
        } else {
            syncOwner();
            if (!mFlgUpdateOnce) {
                if (mFlgAlwayUpdate) {
                    if (mFlgReserveMatrixSet) {
                        const u32 MoveCode = mScrMatrix.setMatrixForGame(&mReserveMatrix, mFlgReserveResetSet, mFlgStopSetControl);
                        mFlgStopSet = mFlgReserveResetSet;
                        mFlgReserveMatrixSet = false;
                        updateBoundingAABB();
                        (sCollision::mpInstance)->sCollision::updateScrollCollisionNode(*mpScrollRegisterInfo, MoveCode);
                    } else {
                        updateBoundingAABB();
                        (sCollision::mpInstance)->sCollision::updateScrollCollisionNode(*mpScrollRegisterInfo, 0u);
                    }
                    mFlgUpdateOnce = false;
                }
            } else {
                if (mFlgReserveMatrixSet) {
                    const u32 MoveCode = mScrMatrix.setMatrixForGame(&mReserveMatrix, mFlgReserveResetSet, mFlgStopSetControl);
                    mFlgStopSet = mFlgReserveResetSet;
                    mFlgReserveMatrixSet = false;
                    updateBoundingAABB();
                    (sCollision::mpInstance)->sCollision::updateScrollCollisionNode(*mpScrollRegisterInfo, MoveCode);
                } else {
                    updateBoundingAABB();
                    (sCollision::mpInstance)->sCollision::updateScrollCollisionNode(*mpScrollRegisterInfo, 0u);
                }
                mFlgUpdateOnce = false;
            }
        }
    }
}

__attribute__((weak)) void uScrollCollisionGeometry::syncOwner() {
    DDON_STUB("uScrollCollisionGeometry::syncOwner")
    /* stub */
}

const MtDTI& uScrollCollisionGeometry::cGeometryInfo::getDTI() const {
    return uScrollCollisionGeometry::cGeometryInfo::DTI;
}

const MtDTI& uScrollCollisionGeometry::getDTI() const {
    return uScrollCollisionGeometry::DTI;
}

inline uScrollCollisionGeometry::cGeometryInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uScrollCollisionGeometry::cGeometryInfo::MyDTI uScrollCollisionGeometry::cGeometryInfo::DTI("uScrollCollisionGeometry::cGeometryInfo", &::MtObject::DTI, 112ul, 0u, 0u);

inline uScrollCollisionGeometry::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uScrollCollisionGeometry::MyDTI uScrollCollisionGeometry::DTI("uScrollCollisionGeometry", &::uScrollCollision::DTI, 368ul, 0u, 0u);

inline void uScrollCollisionGeometry::applyWorldOffsetByAbsoluteWithCollisionObj(const MtVector3& absolute_offset) {
    // unproven
    rCollisionObj& src = *static_cast<rCollisionObj*>(mpImportResource);
    const u32 MyGeometryInfoNum = mColliderGeometryArray.size();
    const u32 ResourceGeometryInfoNum = src.getPartsConvexNum(0);
    const u32 LoopNum = (ResourceGeometryInfoNum < MyGeometryInfoNum) ? ResourceGeometryInfoNum : MyGeometryInfoNum;
    for (u32 i = 0; i < LoopNum; i++) {
        const MtGeomConvex& SrcConvex = src.getPartsConvex(0, i);
        cGeometryInfo& NowGeometryInfo = getGeometryInfoCore(i);
        MtGeomConvex* pMyConvex = NowGeometryInfo.getGeomConvex();
        if (pMyConvex == nullptr) {
            continue;
        }
        if (pMyConvex->getType() != SrcConvex.getType()) {
            continue;
        }
        pMyConvex->copy(SrcConvex);
        pMyConvex->addPos(absolute_offset);
    }
}

inline void uScrollCollisionGeometry::applyWorldOffsetByDifference(const MtVector3& offset) {
    // unproven
    const u32 MyGeometryInfoNum = mColliderGeometryArray.size();
    for (u32 i = 0; i < MyGeometryInfoNum; i++) {
        cGeometryInfo& NowGeometryInfo = getGeometryInfoCore(i);
        MtGeomConvex* pMyConvex = NowGeometryInfo.getGeomConvex();
        if (pMyConvex != nullptr) {
            pMyConvex->addPos(offset);
        }
    }
}

inline uScrollCollisionGeometry::cGeometryInfo& uScrollCollisionGeometry::getGeometryInfoCore(u32 GeometryIndex) {
    // unproven
    return *mColliderGeometryArray[GeometryIndex];
}

inline uScrollCollisionGeometry::cGeometryInfo::cGeometryInfo(uScrollCollisionGeometry* pOwner, u32 ElementID) {
    const MtSphere t0(MtVector3::Zero, 100.0f);
    mpGeomConvex = new (16u) MtGeomSphere(t0);
    mFlgActive = true;
    mGeomMaterialInfo.attribute = sCollision::getInstance() != nullptr ? sCollision::getInstance()->getDefaultMaterial() : 0x3FFFFFFFu;
    mGeomMaterialInfo.attr[0] = 0;
    mGeomMaterialInfo.attr[1] = 0;
    mGeomMaterialInfo.attr[2] = 0;
    mGeomMaterialInfo.attr[3] = 0;
    mElementIndex = ElementID;
    mpOwner = pOwner;
}

inline const MtAABB& uScrollCollisionGeometry::cGeometryInfo::getBoundingAABB() const {
    // unproven
    return mBoundingAABB;
}

inline void* uScrollCollisionGeometry::cGeometryInfo::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(DTI)->memAlloc(sz, align, DTI.getID());
}

inline void uScrollCollisionGeometry::cGeometryInfo::updateBoundingAABB() {
    // unproven
    if (mpGeomConvex != nullptr) {
        mpGeomConvex->getBoundingAABB(mBoundingAABB);
    }
}

template MtTypedArray<uScrollCollisionGeometry::cGeometryInfo>::~MtTypedArray();

