// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uDynamicSbc.h"
#include "../MT/MtCollisionDefine.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cBVHCollision.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "nCollision.h"
#include "rDynamicSbc.h"
#include "rModel.h"
#include "sCollision.h"
#include "sMain.h"
#include "sResource.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uDynamicSbc::getDTI() const {
    return uDynamicSbc::DTI;
}

uDynamicSbc::~uDynamicSbc() {
    clear();
}

MtUI* uDynamicSbc::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uDynamicSbc::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mSbcType", reinterpret_cast<MT_MFUNC>(&::uDynamicSbc::getSbcType), reinterpret_cast<MT_MFUNC>(&::uDynamicSbc::setSbcType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mSbcGroup", reinterpret_cast<MT_MFUNC>(&::uDynamicSbc::getSbcGroup), reinterpret_cast<MT_MFUNC>(&::uDynamicSbc::setSbcGroup), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpOwner", reinterpret_cast<MT_MFUNC>(&::uDynamicSbc::getOwnerUI), reinterpret_cast<MT_MFUNC>(&::uDynamicSbc::setOwnerUI), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpStaticData", "resource", reinterpret_cast<MT_MFUNC>(&::uDynamicSbc::getStaticData), reinterpret_cast<MT_MFUNC>(&::uDynamicSbc::setStaticData), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mFlgMultiThread", &mFlgMultiThread, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFlgPartsActive", &mFlgPartsActive[0], 32u, 256u);
    this->cUnit::createProperty(s);
}

void uDynamicSbc::setup() {
    this->cUnit::setup();
}

void uDynamicSbc::move() {
    if (mpOwner != nullptr) {
        u32 i = 0;
        uModel* v0_1 = mpOwner;
        uModel* v1_1;
        for (;;) {
            mFlgPartsActive[i] = (((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(reinterpret_cast<char*>(v0_1) + ((i >> 3) & 0x1FFFFFFCu)) + 324)) >> (i & 31u)) & 1u) != 0;
            v1_1 = mpOwner;
            if ((i + 1u) != 256) {
                i = i + 1u;
                v0_1 = v1_1;
            } else {
                break;
            }
        }
        if (v1_1 != nullptr) {
            if (v1_1->mBeFlag > 2u) {
                mpOwner = nullptr;
                clear();
                return;
            }
        }
    }
}

void uDynamicSbc::sync() {
}

void uDynamicSbc::moveAfter() {
}

void uDynamicSbc::draw(cDraw* pdraw) {
}

void uDynamicSbc::kill() {
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) == 0) {
        if ((mBeFlag - 1u) <= 1u) {
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
        }
    }
    clear();
}

void uDynamicSbc::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    updateCollision(true, true, true, true);
}

MT_CTSTR uDynamicSbc::getName() {
    return getDTI().mName;
}

void uDynamicSbc::setOwner(uModel* pmod, rDynamicSbc* pUseDynamicSbc) {
    mpOwner = pmod;
    if (pmod == nullptr) {
        return;
    }
    if (pUseDynamicSbc != nullptr) {
        if (mpStaticData != nullptr) {
            mpStaticData->release();
            mpStaticData = nullptr;
        }
        if (mpSkinningBuffer != nullptr) {
            ::operator delete[](static_cast<void*>(mpSkinningBuffer));
            mpSkinningBuffer = nullptr;
        }
        mpStaticData = pUseDynamicSbc;
        mpSkinningBuffer = static_cast<MtVector4*>(::operator new[](static_cast<size_t>(pUseDynamicSbc->mJointNum * 3u) * 16));
        pUseDynamicSbc->addRef();
        if (mpStaticData != nullptr) {
            makeDynamicCollisionWorkData();
        } else {
            mpOwner = nullptr;
        }
    } else {
        if (pmod->mpModel != nullptr) {
            makeDynamicCollisionData();
            if (mpStaticData != nullptr) {
                makeDynamicCollisionWorkData();
            } else {
                mpOwner = nullptr;
            }
        }
    }
}

uModel* uDynamicSbc::getOwner() {
    return mpOwner;
}

__attribute__((weak)) void uDynamicSbc::updateCollision(bool FlgRunPhase0, bool FlgRunPhase1, bool FlgRunPhase2, bool FlgRunExecute) {
    DDON_STUB("uDynamicSbc::updateCollision")
    /* stub */
}

MtVector3 uDynamicSbc::getTriangleNormal(u32 PartsIndex, u32 BvhIndex, u32 TriIndex) const {
    return getTriangle(PartsIndex, BvhIndex, TriIndex).getNormal();
}

bool uDynamicSbc::isUse() {
    bool ret = mpOwner != nullptr && mpOwner->mpModel != nullptr && mFlgSetup;
    if (ret) {
        if (mBeFlag == BEFLAG_MOVE && (mUnitAttr & UATTR_MOVE)) {
            ret = true;
        } else {
            ret = false;
        }
    }
    return ret;
}

rDynamicSbc* uDynamicSbc::getStaticData() {
    return mpStaticData;
}

void uDynamicSbc::setStaticData(rDynamicSbc* pRDSbc) {
    if (mpStaticData != nullptr) {
        mpStaticData->release();
        mpStaticData = nullptr;
    }
    if (mpSkinningBuffer != nullptr) {
        ::operator delete[](static_cast<void*>(mpSkinningBuffer));
        mpSkinningBuffer = nullptr;
    }
    mpStaticData = pRDSbc;
    if (pRDSbc == nullptr) {
        return;
    }
    mpSkinningBuffer = static_cast<MtVector4*>(::operator new[](static_cast<size_t>(pRDSbc->mJointNum * 3u) * 16));
    pRDSbc->addRef();
}

static auto ddon_emit_0x01bbd3d0 __attribute__((used)) = &uDynamicSbc::getSbcType;

static auto ddon_emit_0x01bbd3e0 __attribute__((used)) = &uDynamicSbc::setSbcType;

static auto ddon_emit_0x01bbd3f0 __attribute__((used)) = &uDynamicSbc::getSbcGroup;

static auto ddon_emit_0x01bbd400 __attribute__((used)) = &uDynamicSbc::setSbcGroup;

void uDynamicSbc::setOwnerUI(uModel* pmod) {
    setOwner(pmod, static_cast<rDynamicSbc*>(nullptr));
}

uModel* uDynamicSbc::getOwnerUI() {
    return mpOwner;
}

__attribute__((weak)) void uDynamicSbc::updateCollisionJob(u32 JobInfo) {
    DDON_STUB("uDynamicSbc::updateCollisionJob")
    /* stub */
}

void uDynamicSbc::updateVertexBefore() {
    for (u32 i = 0; i < 256; i++) {
        MtMatrix tmat;
        const u32 OwnerJointIndex = mpOwner->mJointTable[i];
        const u32 MyJointIndex = mpStaticData->mJointTable[i];
        if (OwnerJointIndex == 255 || MyJointIndex == 255) {
            continue;
        }
        const uModel::Joint& JointNow = mpOwner->mJoint[OwnerJointIndex];
        const rDynamicSbc::JointInfo& JointInfo = mpStaticData->mpJointInfo[MyJointIndex];
        const MtMatrix& JointInvMat = JointInfo.BasePoseInverseMatrix;
        tmat = JointInvMat * JointNow.mWmat;
        tmat = tmat.transpose();
        mpSkinningBuffer[MyJointIndex * 3 + 0] = tmat.m[0];
        mpSkinningBuffer[MyJointIndex * 3 + 1] = tmat.m[1];
        mpSkinningBuffer[MyJointIndex * 3 + 2] = tmat.m[2];
    }
}

__attribute__((weak)) void uDynamicSbc::updateVertexJob(u32 JobID) {
    DDON_STUB("uDynamicSbc::updateVertexJob")
    /* stub */
}

void uDynamicSbc::clear() {
    if (mpRegisterInfo != nullptr && sCollision::getInstance() != nullptr) {
        sCollision::getInstance()->unregistResource(*mpRegisterInfo);
        mpRegisterInfo = nullptr;
    }
    if (mpStaticData != nullptr) {
        mpStaticData->release();
        mpStaticData = nullptr;
    }
    if (mpSkinX != nullptr) {
        delete[] mpSkinX;
        mpSkinX = nullptr;
    }
    if (mpPartsInfo != nullptr) {
        delete[] mpPartsInfo;
        mpPartsInfo = nullptr;
    }
    if (mpSkinningBuffer != nullptr) {
        delete[] mpSkinningBuffer;
        mpSkinningBuffer = nullptr;
    }
}

void uDynamicSbc::makeDynamicCollisionData() {
    if (mpOwner == nullptr) {
        return;
    }
    rModel* pRModel = mpOwner->mpModel;
    if (pRModel == nullptr) {
        return;
    }
    cResource* t0 = (sResource::mpInstance)->create(rDynamicSbc::DTI, &pRModel->mPath[0], 1u);
    if (t0 == nullptr) {
        return;
    }
    if (mpStaticData != nullptr) {
        mpStaticData->release();
        mpStaticData = nullptr;
    }
    if (mpSkinningBuffer != nullptr) {
        ::operator delete[](static_cast<void*>(mpSkinningBuffer));
        mpSkinningBuffer = nullptr;
    }
    mpStaticData = static_cast<rDynamicSbc*>(t0);
    rDynamicSbc* pDynamicSbc = static_cast<rDynamicSbc*>(t0);
    mpSkinningBuffer = static_cast<MtVector4*>(::operator new[](static_cast<size_t>(pDynamicSbc->mJointNum * 3u) * 16));
    t0->addRef();
    t0->release();
}

__attribute__((weak)) void uDynamicSbc::makeDynamicCollisionWorkData() {
    DDON_STUB("uDynamicSbc::makeDynamicCollisionWorkData")
    /* stub */
}

inline uDynamicSbc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uDynamicSbc::MyDTI uDynamicSbc::DTI("uDynamicSbc", &::cUnit::DTI, 480ul, 0u, 0u);

__attribute__((weak)) MtObject* uDynamicSbc::MyDTI::newInstance() const {
    DDON_STUB("uDynamicSbc::MyDTI::newInstance")
    return nullptr;
}

inline uDynamicSbc::cBvhJobInfo::~cBvhJobInfo() {
    // unproven
    if (mpBvh != nullptr) {
        delete mpBvh;
        mpBvh = nullptr;
    }
    if (mpTriangleAABB != nullptr) {
        memFree(mpTriangleAABB);
        mpTriangleAABB = nullptr;
    }
}

inline uDynamicSbc::cPartsInfo::~cPartsInfo() {
    // unproven
}

