// Reconstructed from the game's DWARF debug information.
#include <new>
#include "sCollision.h"
#include "../MT/MtAllocator.h"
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
#include "cResource.h"
#include "cSystem.h"
#include "nCollision.h"
#include "nCollisionNode.h"
#include "rCollision.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sCollision::cSbcMoveReserveInfo::getDTI() const {
    return sCollision::cSbcMoveReserveInfo::DTI;
}

void* sCollision::cSbcMoveReserveInfo::operator new[](size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sCollision::cSbcMoveReserveInfo::DTI)->memAlloc(sz, align, sCollision::cSbcMoveReserveInfo::DTI.mID);
}

void sCollision::cSbcMoveReserveInfo::operator delete[](void* p_addr) {
    MtMemoryAllocator::getAllocator(sCollision::cSbcMoveReserveInfo::DTI)->memFree(p_addr);
}

sCollision::cSbcMoveReserveInfo::cSbcMoveReserveInfo() {
}

sCollision::cSbcMoveReserveInfo::~cSbcMoveReserveInfo() {
}

bool sCollision::cSbcMoveReserveInfo::registReserveInfo(sCollision::Sbc& TargetSbc, sCollision::Sbc::Parts& TargetParts, const MtMatrix& MoveMatrix, bool FlgResetSet) {
    if (TargetSbc.getResourceSbc() == nullptr) {
        return false;
    }
    if (!TargetSbc.isActive()) {
        return false;
    }
    if (!TargetParts.isActive()) {
        return false;
    }
    MtAABB PartsAABB;
    if (!TargetParts.getRPartsAABB(PartsAABB)) {
        return false;
    }
    mpTargetSbc = &TargetSbc;
    mpTargetParts = &TargetParts;
    mRegistMatrix = MoveMatrix;
    mFlgResetSet = FlgResetSet;
    return true;
}

const sCollision::cSbcMoveReserveInfo& sCollision::cSbcMoveReserveInfo::operator=(const sCollision::cSbcMoveReserveInfo& src) {
    mpTargetSbc = src.mpTargetSbc;
    mpTargetParts = src.mpTargetParts;
    mFlgResetSet = src.mFlgResetSet;
    mRegistMatrix.m[0].x = src.mRegistMatrix.m[0].x;
    mRegistMatrix.m[0].y = src.mRegistMatrix.m[0].y;
    mRegistMatrix.m[0].z = src.mRegistMatrix.m[0].z;
    mRegistMatrix.m[0].w = src.mRegistMatrix.m[0].w;
    mRegistMatrix.m[1] = src.mRegistMatrix.m[1];
    mRegistMatrix.m[2] = src.mRegistMatrix.m[2];
    mRegistMatrix.m[3] = src.mRegistMatrix.m[3];
    return *this;
}

MtObject* sCollision::cSbcMoveReserveInfo::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcMoveReserveInfo;
}

const MtDTI& sCollision::cSbcMoveResetReserveInfo::getDTI() const {
    return sCollision::cSbcMoveResetReserveInfo::DTI;
}

sCollision::cSbcMoveResetReserveInfo::cSbcMoveResetReserveInfo() {
}

sCollision::cSbcMoveResetReserveInfo::~cSbcMoveResetReserveInfo() {
}

bool sCollision::cSbcMoveResetReserveInfo::registReserveInfo(sCollision::Sbc& TargetSbc, sCollision::Sbc::Parts& TargetParts) {
    if (TargetParts.mMatrixInfo.mFlgMoveEnable) {
        mpTargetSbc = &TargetSbc;
        mpTargetParts = &TargetParts;
        return true;
    } else {
        return false;
    }
}

const sCollision::cSbcMoveResetReserveInfo& sCollision::cSbcMoveResetReserveInfo::operator=(const sCollision::cSbcMoveResetReserveInfo& src) {
    mpTargetSbc = src.mpTargetSbc;
    mpTargetParts = src.mpTargetParts;
    return *this;
}

MtObject* sCollision::cSbcMoveResetReserveInfo::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcMoveResetReserveInfo;
}

const MtDTI& sCollision::cSbcRegistReserveInfo::getDTI() const {
    return sCollision::cSbcRegistReserveInfo::DTI;
}

void* sCollision::cSbcRegistReserveInfo::operator new[](size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sCollision::cSbcRegistReserveInfo::DTI)->memAlloc(sz, align, sCollision::cSbcRegistReserveInfo::DTI.mID);
}

void sCollision::cSbcRegistReserveInfo::operator delete[](void* p_addr) {
    MtMemoryAllocator::getAllocator(sCollision::cSbcRegistReserveInfo::DTI)->memFree(p_addr);
}

sCollision::cSbcRegistReserveInfo::cSbcRegistReserveInfo() {
    mpOutputHandle = nullptr;
    mpRSbc = nullptr;
    mRegistType = 0xFFFFFFFF;
    mRegistGroup = 0;
}

sCollision::cSbcRegistReserveInfo::~cSbcRegistReserveInfo() {
    if (mpRSbc == nullptr) {
        return;
    }
    mpRSbc->release();
    mpRSbc = nullptr;
}

bool sCollision::cSbcRegistReserveInfo::registReserveInfo(rCollision* pRSbc, sCollision::SBC_HANDLE* pOutputHandle, u32 RegistType, u8 RegistGroup) {
    if (pRSbc != nullptr) {
        mpRSbc = pRSbc;
        mpOutputHandle = pOutputHandle;
        mRegistType = RegistType;
        mRegistGroup = RegistGroup;
        pRSbc->addRef();
        return true;
    } else {
        return false;
    }
}

const sCollision::cSbcRegistReserveInfo& sCollision::cSbcRegistReserveInfo::operator=(const sCollision::cSbcRegistReserveInfo& src) {
    rCollision* t0 = src.mpRSbc;
    mpRSbc = t0;
    mpOutputHandle = src.mpOutputHandle;
    mRegistType = src.mRegistType;
    mRegistGroup = src.mRegistGroup;
    if (mpRSbc != nullptr) {
        t0->addRef();
    }
    return *this;
}

MtObject* sCollision::cSbcRegistReserveInfo::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcRegistReserveInfo;
}

const MtDTI& sCollision::cSbcMoveReserveInfoAll::getDTI() const {
    return sCollision::cSbcMoveReserveInfoAll::DTI;
}

void* sCollision::cSbcMoveReserveInfoAll::operator new[](size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sCollision::cSbcMoveReserveInfoAll::DTI)->memAlloc(sz, align, sCollision::cSbcMoveReserveInfoAll::DTI.mID);
}

void sCollision::cSbcMoveReserveInfoAll::operator delete[](void* p_addr) {
    MtMemoryAllocator::getAllocator(sCollision::cSbcMoveReserveInfoAll::DTI)->memFree(p_addr);
}

sCollision::cSbcMoveReserveInfoAll::cSbcMoveReserveInfoAll() {
}

sCollision::cSbcMoveReserveInfoAll::~cSbcMoveReserveInfoAll() {
}

bool sCollision::cSbcMoveReserveInfoAll::registReserveInfo(sCollision::Sbc& TargetSbc, const MtMatrix& MoveMatrix, bool FlgResetSet) {
    if (TargetSbc.mpRSbc != nullptr) {
        if (TargetSbc.mActive) {
            mpTargetSbc = &TargetSbc;
            mRegistMatrix.m[0].x = MoveMatrix.m[0].x;
            mRegistMatrix.m[0].y = MoveMatrix.m[0].y;
            mRegistMatrix.m[0].z = MoveMatrix.m[0].z;
            mRegistMatrix.m[0].w = MoveMatrix.m[0].w;
            mRegistMatrix.m[1] = MoveMatrix.m[1];
            mRegistMatrix.m[2] = MoveMatrix.m[2];
            mRegistMatrix.m[3] = MoveMatrix.m[3];
            mFlgResetSet = FlgResetSet;
            return true;
        }
    }
    return false;
}

const sCollision::cSbcMoveReserveInfoAll& sCollision::cSbcMoveReserveInfoAll::operator=(const sCollision::cSbcMoveReserveInfoAll& src) {
    mpTargetSbc = src.mpTargetSbc;
    mFlgResetSet = src.mFlgResetSet;
    mRegistMatrix.m[0].x = src.mRegistMatrix.m[0].x;
    mRegistMatrix.m[0].y = src.mRegistMatrix.m[0].y;
    mRegistMatrix.m[0].z = src.mRegistMatrix.m[0].z;
    mRegistMatrix.m[0].w = src.mRegistMatrix.m[0].w;
    mRegistMatrix.m[1] = src.mRegistMatrix.m[1];
    mRegistMatrix.m[2] = src.mRegistMatrix.m[2];
    mRegistMatrix.m[3] = src.mRegistMatrix.m[3];
    return *this;
}

MtObject* sCollision::cSbcMoveReserveInfoAll::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcMoveReserveInfoAll;
}

const MtDTI& sCollision::cSbcMoveResetReserveInfoAll::getDTI() const {
    return sCollision::cSbcMoveResetReserveInfoAll::DTI;
}

sCollision::cSbcMoveResetReserveInfoAll::cSbcMoveResetReserveInfoAll() {
}

sCollision::cSbcMoveResetReserveInfoAll::~cSbcMoveResetReserveInfoAll() {
}

bool sCollision::cSbcMoveResetReserveInfoAll::registReserveInfo(sCollision::Sbc& TargetSbc) {
    mpTargetSbc = &TargetSbc;
    return true;
}

const sCollision::cSbcMoveResetReserveInfoAll& sCollision::cSbcMoveResetReserveInfoAll::operator=(const sCollision::cSbcMoveResetReserveInfoAll& src) {
    mpTargetSbc = src.mpTargetSbc;
    return *this;
}

MtObject* sCollision::cSbcMoveResetReserveInfoAll::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcMoveResetReserveInfoAll;
}

inline sCollision::cSbcMoveReserveInfoAll::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcMoveReserveInfoAll::MyDTI sCollision::cSbcMoveReserveInfoAll::DTI("sCollision::cSbcMoveReserveInfoAll", &::MtObject::DTI, 96ul, 0u, 0u);

inline sCollision::cSbcMoveReserveInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcMoveReserveInfo::MyDTI sCollision::cSbcMoveReserveInfo::DTI("sCollision::cSbcMoveReserveInfo", &::MtObject::DTI, 96ul, 0u, 0u);

inline sCollision::cSbcMoveResetReserveInfoAll::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcMoveResetReserveInfoAll::MyDTI sCollision::cSbcMoveResetReserveInfoAll::DTI("sCollision::cSbcMoveResetReserveInfoAll", &::MtObject::DTI, 16ul, 0u, 0u);

inline sCollision::cSbcMoveResetReserveInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcMoveResetReserveInfo::MyDTI sCollision::cSbcMoveResetReserveInfo::DTI("sCollision::cSbcMoveResetReserveInfo", &::MtObject::DTI, 24ul, 0u, 0u);

inline sCollision::cSbcRegistReserveInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcRegistReserveInfo::MyDTI sCollision::cSbcRegistReserveInfo::DTI("sCollision::cSbcRegistReserveInfo", &::MtObject::DTI, 32ul, 0u, 0u);

inline bool sCollision::NodeList::isActive() {
    // unproven
    return mFlgActive;
}

