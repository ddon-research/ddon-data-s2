// Reconstructed from the game's DWARF debug information.
#include <new>
#include "sCollision.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
#include "../MT/MtCollisionAllocator.h"
#include "../MT/MtCollisionMath.h"
#include "../MT/MtCollisionUtil.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeomAABB.h"
#include "../MT/MtGeomCapsule.h"
#include "../MT/MtGeomLineSegment.h"
#include "../MT/MtGeomOBB.h"
#include "../MT/MtGeomSphere.h"
#include "../MT/MtGeomTriangle.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtSynchronize.h"
#include "cDynamicBVHCollision.h"
#include "cSystem.h"
#include "nCollision.h"
#include "nCollisionNode.h"
#include "rCollision.h"
#include "rCollisionHeightField.h"
#include "rDynamicSbc.h"
#include "uDynamicSbc.h"
#include "uModel.h"
#include "uScrollCollisionGeometry.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sCollision::TriangleInfo::getDTI() const {
    return sCollision::TriangleInfo::DTI;
}

sCollision::TriangleInfo::TriangleInfo() {
    DDON_STUB("sCollision::TriangleInfo::TriangleInfo")
    /* stub */
}

sCollision::TriangleInfo::~TriangleInfo() {
    // Approximate from the ELF
}

sCollision::TriangleInfo& sCollision::TriangleInfo::operator=(const sCollision::SbcInfo& info) {
    SbcHandle = info.SbcHandle;
    SbcNo = info.SbcNo;
    PartsNo = info.PartsNo;
    HitLeafIndex = info.HitLeafIndex;
    RTriNo = info.RTriNo;
    pHitScrGeometry = info.pHitScrGeometry;
    HitHeightFieldHandle = info.HitHeightFieldHandle;
    HitHeightFieldU = info.HitHeightFieldU;
    HitHeightFieldV = info.HitHeightFieldV;
    HitHeightFieldTriID = info.HitHeightFieldTriID;
    pHitDSbc = info.pHitDSbc;
    DSbcBvhID = info.DSbcBvhID;
    FlgHitDynamicSbc = info.FlgHitDynamicSbc;
    pPartsInfo = info.pPartsInfo;
    pTriangle = info.pTriangle;
    pVertex = info.pVertex;
    pMaterialInfo = info.pMaterialInfo;
    HitNodeGeomID = info.HitNodeGeomID;
    FlgMove = info.FlgMove;
    FlgResetSet = info.FlgResetSet;
    pMoveMatrix = info.pMoveMatrix;
    pMoveMatrixInverse = info.pMoveMatrixInverse;
    pMoveMatrixO = info.pMoveMatrixO;
    pMoveMatrixOInverse = info.pMoveMatrixOInverse;
    return *this;
}

__attribute__((weak)) MtObject* sCollision::TriangleInfo::MyDTI::newInstance() const {
    DDON_STUB("sCollision::TriangleInfo::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sCollision::SbcInfo::getDTI() const {
    return sCollision::SbcInfo::DTI;
}

sCollision::SbcInfo::SbcInfo() {
    SbcHandle = 0xFFFFFFFF;
    HitHeightFieldHandle = 0xFFFFFFFF;
    pHitScrGeometry = nullptr;
    FlgHitDynamicSbc = false;
    pPartsInfo = nullptr;
    pMaterialInfo = nullptr;
    FlgMove = false;
    FlgResetSet = true;
    pMoveMatrix = &MtMatrix::Identity;
    pMoveMatrixInverse = &MtMatrix::Identity;
    pMoveMatrixO = &MtMatrix::Identity;
    pMoveMatrixOInverse = &MtMatrix::Identity;
}

sCollision::SbcInfo::~SbcInfo() {
    DDON_STUB("sCollision::SbcInfo::~SbcInfo")
    /* stub */
}

__attribute__((weak)) void sCollision::SbcInfo::clearHitInfo() {
    DDON_STUB("sCollision::SbcInfo::clearHitInfo")
    /* stub */
}

__attribute__((weak)) void sCollision::SbcInfo::setHitScrInfoSbc(u32 HitSbcNo, u32 HitPartsID, u32 GetMatrixIDNow, u32 GetmatrixIDOld) {
    DDON_STUB("sCollision::SbcInfo::setHitScrInfoSbc")
    /* stub */
}

void sCollision::SbcInfo::setHitScrInfoSbcForAllMove(u32 HitSbcNo, u32 GetMatrixIDNow, u32 GetmatrixIDOld) {
    clearHitInfo();
    Sbc* pSbc = sCollision::getInstance()->getSbcFast(HitSbcNo);
    SbcHandle = HitSbcNo;
    SbcNo = HitSbcNo;
    FlgMove = pSbc->isSbcMove();
    FlgResetSet = pSbc->isSbcMatResetSet();
    pMoveMatrix = &pSbc->getSbcMatrixFromID(GetMatrixIDNow);
    pMoveMatrixInverse = &pSbc->getSbcMatrixInverseFromID(GetMatrixIDNow);
    pMoveMatrixO = &pSbc->getSbcMatrixFromID(GetmatrixIDOld);
    pMoveMatrixOInverse = &pSbc->getSbcMatrixInverseFromID(GetmatrixIDOld);
}

void sCollision::SbcInfo::setHitScrInfoSbcPartsIndexForAllMove(u32 HitPartsIndex) {
    Sbc* pSbc = sCollision::getInstance()->getSbcFast(SbcNo);
    rCollision* pRSbc = pSbc->getResourceSbc();
    rCollision::PartsInfo* _pRPartsInfo = pRSbc->getPartsInfoPtr(HitPartsIndex);
    PartsNo = HitPartsIndex;
    pPartsInfo = _pRPartsInfo;
    pTriangle = nullptr;
    pVertex = &pRSbc->mpVertex[_pRPartsInfo->VertexIndex];
    pMaterialInfo = nullptr;
}

void sCollision::SbcInfo::setHitScrInfoObject(uScrollCollisionGeometry* _pHitScrGeometry, u32 MatIDNow, u32 MatIDOld) {
    clearHitInfo();
    pHitScrGeometry = _pHitScrGeometry;
    FlgMove = _pHitScrGeometry->isMoveByScrMatrix();
    FlgResetSet = _pHitScrGeometry->isResetSetByScrMatrix();
    pMoveMatrix = _pHitScrGeometry->mScrMatrix.mpaMatrix[MatIDNow];
    pMoveMatrixO = _pHitScrGeometry->mScrMatrix.mpaMatrix[MatIDOld];
    pMoveMatrixInverse = _pHitScrGeometry->mScrMatrix.mpaMatrixInverse[MatIDNow];
    pMoveMatrixOInverse = _pHitScrGeometry->mScrMatrix.mpaMatrixInverse[MatIDOld];
}

void sCollision::SbcInfo::setHitScrInfoObjectGeomID(u32 HitGeometryID) {
    HitNodeGeomID = HitGeometryID;
}

void sCollision::SbcInfo::setHitScrInfoHeightField(u32 HitHeightFieldNo, u32 HitTriangleID, u32 u, u32 v) {
    clearHitInfo();
    FlgMove = false;
    FlgResetSet = true;
    HitHeightFieldHandle = HitHeightFieldNo;
    HitHeightFieldTriID = HitTriangleID;
    HitHeightFieldU = static_cast<s32>(u);
    HitHeightFieldV = static_cast<s32>(v);
}

void sCollision::SbcInfo::setHitScrInfoDyamicSbc(uDynamicSbc& HitDynamicSbc, u32 PartsID, u32 BvhID, u32 TriID) {
    clearHitInfo();
    FlgMove = true;
    FlgResetSet = false;
    pHitDSbc = &HitDynamicSbc;
    PartsNo = PartsID;
    RTriNo = TriID;
    DSbcBvhID = static_cast<unsigned short>(BvhID);
    FlgHitDynamicSbc = true;
}

bool sCollision::SbcInfo::isHitDynamicSbc() const {
    if (FlgHitDynamicSbc) {
        if (pHitDSbc != nullptr) {
            return pHitDSbc->mBeFlag <= 2u;
        }
    }
    return false;
}

__attribute__((weak)) void sCollision::SbcInfo::getTriangle(MtVector3& p0, MtVector3& p1, MtVector3& p2) const {
    DDON_STUB("sCollision::SbcInfo::getTriangle")
    /* stub */
}

__attribute__((weak)) void sCollision::SbcInfo::getTriangleW(MtTriangle& tri) const {
    DDON_STUB("sCollision::SbcInfo::getTriangleW")
    /* stub */
}

void sCollision::SbcInfo::getDynamicSbcTriangle(MtTriangle& tri) const {
    MtTriangle SbcTri = pHitDSbc->getTriangle(PartsNo, DSbcBvhID, RTriNo);
    tri = SbcTri;
}

void sCollision::SbcInfo::getDynamicSbcTriangle(MtVector3& p0, MtVector3& p1, MtVector3& p2) const {
    MtTriangle SbcTri = pHitDSbc->getTriangle(PartsNo, DSbcBvhID, RTriNo);
    p0 = SbcTri.p0;
    p1 = SbcTri.p1;
    p2 = SbcTri.p2;
}

MtVector3 sCollision::SbcInfo::getDynamicSbcNormal() const {
    return pHitDSbc->getTriangleNormal(PartsNo, DSbcBvhID, RTriNo);
}

__attribute__((weak)) u32 sCollision::SbcInfo::getDynamicSbcAttribute() const {
    DDON_STUB("sCollision::SbcInfo::getDynamicSbcAttribute")
    return {};
}

u32 sCollision::SbcInfo::getDynamicSbcUserAttribute(u32 AttributeID) const {
    rDynamicSbc* pRDSbcS = pHitDSbc->getStaticData();
    nCollision::ScrMaterialInfo& MaterialInfo = pRDSbcS->getMaterialInfo(RTriNo);
    return MaterialInfo.attr[AttributeID];
}

const MtGeomConvex* sCollision::SbcInfo::getBasicCollisionHitConvex() const {
    return pHitScrGeometry->getGeometry(HitNodeGeomID);
}

u32 sCollision::SbcInfo::getBasicCollisionAttribute() const {
    return pHitScrGeometry->getGeometryMaterial(HitNodeGeomID)->attribute;
}

u32 sCollision::SbcInfo::getBasicCollisionUserAttribute(u32 AttributeID) const {
    return pHitScrGeometry->getGeometryMaterial(HitNodeGeomID)->attr[AttributeID];
}

MtObject* sCollision::SbcInfo::getHitTargetOwner() {
    if (pPartsInfo != nullptr) {
        sCollision* t0 = sCollision::mpInstance;
        u32 t1 = SbcNo;
        if (t1 < t0->getSbcSize()) {
            Sbc* pSbc = static_cast<Sbc*>(t0->mSbcArray.mpArray[t1]);
            if (pSbc != nullptr) {
                return pSbc->mpOwner;
            } else {
                return nullptr;
            }
        } else {
            return nullptr;
        }
    } else {
        if (pHitScrGeometry != nullptr) {
            const MtDTI& t2 = pHitScrGeometry->getDTI();
            if (t2.mID == uScrollCollisionGeometry::DTI.mID) {
                return pHitScrGeometry->getOwner();
            } else {
                return nullptr;
            }
        } else {
            if (FlgHitDynamicSbc) {
                if (pHitDSbc != nullptr) {
                    if (pHitDSbc->mBeFlag <= 2u) {
                        return pHitDSbc->getOwner();
                    }
                }
            }
            return nullptr;
        }
    }
}

MtObject* sCollision::SbcInfo::MyDTI::newInstance() const {
    return new (16u) sCollision::SbcInfo;
}

const MtDTI& sCollision::SbcInfoBase::getDTI() const {
    return sCollision::SbcInfoBase::DTI;
}

sCollision::SbcInfoBase::~SbcInfoBase() {
}

void sCollision::SbcInfoBase::clearHitInfo() {
    SbcHandle = 0xFFFFFFFF;
    HitHeightFieldHandle = 0xFFFFFFFF;
    pHitScrGeometry = nullptr;
    FlgHitDynamicSbc = false;
}

sCollision::SbcInfoBase& sCollision::SbcInfoBase::operator=(const sCollision::SbcInfo& info) {
    SbcHandle = info.SbcHandle;
    SbcNo = info.SbcNo;
    PartsNo = info.PartsNo;
    HitLeafIndex = info.HitLeafIndex;
    RTriNo = info.RTriNo;
    pHitScrGeometry = info.pHitScrGeometry;
    HitHeightFieldHandle = info.HitHeightFieldHandle;
    HitHeightFieldU = info.HitHeightFieldU;
    HitHeightFieldV = info.HitHeightFieldV;
    HitHeightFieldTriID = info.HitHeightFieldTriID;
    return *this;
}

void sCollision::SbcInfoBase::copy(const sCollision::SbcInfoBase& src) {
    SbcHandle = src.SbcHandle;
    SbcNo = src.SbcNo;
    PartsNo = src.PartsNo;
    HitLeafIndex = src.HitLeafIndex;
    RTriNo = src.RTriNo;
    pHitScrGeometry = src.pHitScrGeometry;
    HitHeightFieldHandle = src.HitHeightFieldHandle;
    HitHeightFieldU = src.HitHeightFieldU;
    HitHeightFieldV = src.HitHeightFieldV;
    HitHeightFieldTriID = src.HitHeightFieldTriID;
    pHitDSbc = src.pHitDSbc;
    DSbcBvhID = src.DSbcBvhID;
    FlgHitDynamicSbc = src.FlgHitDynamicSbc;
}

void sCollision::SbcInfoBase::convertSbcInfo(sCollision::SbcInfo& info) {
    info.pHitScrGeometry = pHitScrGeometry;
    Sbc* pSbc = sCollision::getInstance()->getSbcFromHandle(SbcHandle);
    if (pSbc == nullptr) {
        return;
    }
    Sbc::Parts* pParts = pSbc->getParts(PartsNo);
    rCollision* pRSbc = pSbc->getResourceSbc();
    info.SbcHandle = SbcHandle;
    info.SbcNo = SbcNo;
    info.PartsNo = PartsNo;
    info.HitLeafIndex = HitLeafIndex;
    info.RTriNo = RTriNo;
    info.HitHeightFieldHandle = HitHeightFieldHandle;
    if (pRSbc != nullptr) {
        info.pPartsInfo = pRSbc->getPartsInfoPtr(PartsNo);
        info.pTriangle = &(&pRSbc->mpTriangle[info.pPartsInfo->TriangleIndex])[RTriNo];
        info.pVertex = pRSbc->getVertexPtr() + info.pPartsInfo->VertexIndex;
        info.pMaterialInfo = pRSbc->getMaterialInfoPtr(info.pTriangle->material_index);
        if (pParts->isMove()) {
            info.FlgMove = pParts->isMove();
            info.FlgResetSet = pParts->isMatResetSet();
            info.pMoveMatrix = &pParts->getMatrixFromID(0);
            info.pMoveMatrixInverse = &pParts->getMatrixInverseFromID(0);
            info.pMoveMatrixO = &pParts->getMatrixFromID(2);
            info.pMoveMatrixOInverse = &pParts->getMatrixInverseFromID(2);
        } else if (pSbc->isSbcMove()) {
            info.FlgMove = pSbc->isSbcMove();
            info.FlgResetSet = pSbc->isSbcMatResetSet();
            info.pMoveMatrix = &pSbc->getSbcMatrixFromID(0);
            info.pMoveMatrixInverse = &pSbc->getSbcMatrixInverseFromID(0);
            info.pMoveMatrixO = &pSbc->getSbcMatrixFromID(2);
            info.pMoveMatrixOInverse = &pSbc->getSbcMatrixInverseFromID(2);
        } else {
            info.FlgMove = false;
            info.FlgResetSet = true;
            info.pMoveMatrix = &MtMatrix::Identity;
            info.pMoveMatrixInverse = &MtMatrix::Identity;
            info.pMoveMatrixO = &MtMatrix::Identity;
            info.pMoveMatrixOInverse = &MtMatrix::Identity;
        }
    }
    info.HitHeightFieldHandle = HitHeightFieldHandle;
    info.HitHeightFieldU = HitHeightFieldU;
    info.HitHeightFieldV = HitHeightFieldV;
    info.HitHeightFieldTriID = HitHeightFieldTriID;
}

MtObject* sCollision::SbcInfoBase::MyDTI::newInstance() const {
    return new (16u) sCollision::SbcInfoBase;
}

const MtDTI& sCollision::SbcLockInfo::getDTI() const {
    return sCollision::SbcLockInfo::DTI;
}

sCollision::SbcLockInfo::~SbcLockInfo() {
    // Approximate from the ELF
}

__attribute__((weak)) MtObject* sCollision::SbcLockInfo::MyDTI::newInstance() const {
    DDON_STUB("sCollision::SbcLockInfo::MyDTI::newInstance")
    return nullptr;
}

inline sCollision::SbcInfoBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::SbcInfoBase::MyDTI sCollision::SbcInfoBase::DTI("sCollision::SbcInfoBase", &::MtObject::DTI, 72ul, 0u, 0u);

inline sCollision::SbcInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::SbcInfo::MyDTI sCollision::SbcInfo::DTI("sCollision::SbcInfo", &::sCollision::SbcInfoBase::DTI, 144ul, 0u, 0u);

inline sCollision::TriangleInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::TriangleInfo::MyDTI sCollision::TriangleInfo::DTI("sCollision::TriangleInfo", &::sCollision::SbcInfo::DTI, 208ul, 0u, 0u);

inline sCollision::SbcLockInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::SbcLockInfo::MyDTI sCollision::SbcLockInfo::DTI("sCollision::SbcLockInfo", &::sCollision::SbcInfo::DTI, 272ul, 0u, 0u);

