// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nCollisionNode.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
#include "../MT/MtCollisionDefine.h"
#include "../MT/MtCollisionMath.h"
#include "../MT/MtCollisionUtil.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtGeomAABB.h"
#include "../MT/MtGeomCapsule.h"
#include "../MT/MtGeomCylinder.h"
#include "../MT/MtGeomLineSegment.h"
#include "../MT/MtGeomLineSweptSphere.h"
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
#include "../MT/MtSerializer.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "cDynamicBVHCollision.h"
#include "../generated/shared/nCollisionDefine.h"
#include "rConvexHull.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((noinline)) nCollision::cCollisionNodeObject::~cCollisionNodeObject() {
    DDON_STUB("nCollision::cCollisionNodeObject::~cCollisionNodeObject")
    /* stub */
}

__attribute__((noinline)) nCollision::cGeometryJointGroup::~cGeometryJointGroup() {
    DDON_STUB("nCollision::cGeometryJointGroup::~cGeometryJointGroup")
    /* stub */
}

const MtDTI& nCollision::cCollisionNode::getDTI() const {
    return nCollision::cCollisionNode::DTI;
}

nCollision::cCollisionNode::cCollisionNode(const MtDTI* pEditGeometryDTI) {
    DDON_STUB("nCollision::cCollisionNode::cCollisionNode")
    /* stub */
}

nCollision::cCollisionNode::~cCollisionNode() {
    // Approximate from the ELF
    if (mGeometryArray.mLength != 0) {
        u32 v0_0 = mGeometryArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mGeometryArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mGeometryArray.mpArray[i0_3];
                v1_0 = mGeometryArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mGeometryArray.mpArray != nullptr) {
        ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(mGeometryArray.mpArray));
    }
    mGeometryArray.mpArray = nullptr;
    mGeometryArray.mBufsiz = 0;
    mGeometryArray.mLength = 0;
}

__attribute__((weak)) void nCollision::cCollisionNode::createProperty(MtPropertyList& s) {
    DDON_STUB("nCollision::cCollisionNode::createProperty")
    /* stub */
}

__attribute__((weak)) bool nCollision::cCollisionNode::load(MtDataReader& r, MtStream& in) {
    DDON_STUB("nCollision::cCollisionNode::load")
    return {};
}

__attribute__((weak)) bool nCollision::cCollisionNode::save(MtDataWriter& w, MtStream& out) {
    DDON_STUB("nCollision::cCollisionNode::save")
    return {};
}

__attribute__((weak)) void nCollision::cCollisionNode::move() {
    DDON_STUB("nCollision::cCollisionNode::move")
    /* stub */
}

__attribute__((weak)) void nCollision::cCollisionNode::copy(const nCollision::cObjectBase& src) {
    DDON_STUB("nCollision::cCollisionNode::copy")
    /* stub */
}

__attribute__((weak)) void nCollision::cCollisionNode::copyEx(const nCollision::cCollisionNode& src, bool FlgSkipEditDTI, bool FlgGeometryInsideDataCopy) {
    DDON_STUB("nCollision::cCollisionNode::copyEx")
    /* stub */
}

void nCollision::cCollisionNode::initialize() {
    mFlgSetup = false;
}

__attribute__((weak)) void nCollision::cCollisionNode::setup() {
}

__attribute__((weak)) void nCollision::cCollisionNode::updateBoundingAABB() {
    DDON_STUB("nCollision::cCollisionNode::updateBoundingAABB")
    /* stub */
}

__attribute__((weak)) u32 nCollision::cCollisionNode::addGeometry(MtGeomConvex* pGeomConvex, bool FlgEnableDeepCopy) {
    // Approximate from the ELF
    unsigned int v2_3;
    if (mpEditDTI == nullptr) {
        v2_3 = 0xFFFFFFFF;
    } else {
        nCollision::cGeometry* pNewGeometry = static_cast<nCollision::cGeometry*>(mpEditDTI->newInstance());
        if (pNewGeometry == nullptr) {
            v2_3 = 0xFFFFFFFF;
        } else {
            pNewGeometry->registGeometry(pGeomConvex, FlgEnableDeepCopy);
            u32 v0_0 = mGeometryArray.mLength;
            unsigned int v1_3;
            if (v0_0 == 0) {
                v1_3 = 0;
            } else {
                MtObject* * p0_1 = mGeometryArray.mpArray;
                for (unsigned int i0_3 = 0;;) {
                    if ((*p0_1) != nullptr) {
                        if ((i0_3 + 1u) < v0_0) {
                            p0_1 += 1;
                            i0_3 += 1u;
                        } else {
                            v1_3 = i0_3 + 1u;
                            break;
                        }
                    } else {
                        *p0_1 = static_cast<MtObject*>(pNewGeometry);
                        v2_3 = i0_3;
                        return v2_3;
                    }
                }
            }
            u32 t0 = mGeometryArray.mBufsiz;
            if (v0_0 < t0) {
                mGeometryArray.mLength = v0_0 + 1u;
                mGeometryArray.mpArray[v0_0] = static_cast<MtObject*>(pNewGeometry);
            } else {
                void* t1 = ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memAlloc(static_cast<size_t>(t0 + 32u) * 8, 16u);
                ::memset(t1, 0, static_cast<size_t>(t0 + 32u) * 8);
                ::memcpy(t1, static_cast<const void*>(mGeometryArray.mpArray), static_cast<size_t>(mGeometryArray.mLength) * 8);
                ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(mGeometryArray.mpArray));
                mGeometryArray.mpArray = static_cast<MtObject* *>(t1);
                mGeometryArray.mBufsiz = t0 + 32u;
                u32 t2 = mGeometryArray.mLength;
                mGeometryArray.mLength = t2 + 1u;
                mGeometryArray.mpArray[t2] = static_cast<MtObject*>(pNewGeometry);
            }
            v2_3 = v1_3;
        }
    }
    return v2_3;
}

u32 nCollision::cCollisionNode::setGeometry(MtGeomConvex* pGeomConvex, u32 RegistArrayIndex, bool FlgEnableDeepCopy) {
    if (mpEditDTI != nullptr) {
        if (RegistArrayIndex < mGeometryArray.mLength) {
            if (mGeometryArray.mpArray[RegistArrayIndex] != nullptr) {
                static_cast<nCollision::cGeometry*>(mGeometryArray.mpArray[RegistArrayIndex])->registGeometry(pGeomConvex, FlgEnableDeepCopy);
            } else {
                addGeometry(pGeomConvex, FlgEnableDeepCopy);
            }
        } else {
            addGeometry(pGeomConvex, FlgEnableDeepCopy);
        }
        return RegistArrayIndex;
    } else {
        return 0xFFFFFFFF;
    }
}

u32 nCollision::cCollisionNode::insertGeometry(MtGeomConvex* pGeomConvex, u32 RegistArrayIndex, bool FlgEnableDeepCopy) {
    if (mpEditDTI != nullptr) {
        if (RegistArrayIndex < mGeometryArray.mLength) {
            nCollision::cGeometry* pTargetIndexGeometry = static_cast<nCollision::cGeometry*>(mpEditDTI->newInstance());
            if (pTargetIndexGeometry != nullptr) {
                pTargetIndexGeometry->registGeometry(pGeomConvex, FlgEnableDeepCopy);
                mGeometryArray.insert(static_cast<MtObject*>(pTargetIndexGeometry), RegistArrayIndex);
                return RegistArrayIndex;
            } else {
                return 0xFFFFFFFF;
            }
        } else {
            return setGeometry(pGeomConvex, RegistArrayIndex, FlgEnableDeepCopy);
        }
    } else {
        return 0xFFFFFFFF;
    }
}

__attribute__((weak)) MtGeomConvex* nCollision::cCollisionNode::getGeometry(u32 TargetGeometryIndex) {
    DDON_STUB("nCollision::cCollisionNode::getGeometry")
    return nullptr;
}

__attribute__((weak)) MtGeomConvex* nCollision::cCollisionNode::getGeometryConst(u32 TargetGeometryIndex) const {
    DDON_STUB("nCollision::cCollisionNode::getGeometryConst")
    return nullptr;
}

__attribute__((weak)) bool nCollision::cCollisionNode::eraseGeometry(u32 TargetGeometryIndex, bool FlgResize) {
    DDON_STUB("nCollision::cCollisionNode::eraseGeometry")
    return {};
}

void nCollision::cCollisionNode::eraseGeometryAll() {
    // Approximate from the ELF
    if (mGeometryArray.mLength != 0) {
        u32 v0_0 = mGeometryArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mGeometryArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mGeometryArray.mpArray[i0_3];
                v1_0 = mGeometryArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mGeometryArray.mpArray != nullptr) {
        ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(mGeometryArray.mpArray));
    }
    mGeometryArray.mpArray = nullptr;
    mGeometryArray.mBufsiz = 0;
    mGeometryArray.mLength = 0;
}

const MtAABB& nCollision::cCollisionNode::getBoundingAABB() const {
    return mBoundingAABB;
}

MT_CTSTR nCollision::cCollisionNode::getEditDTIName() const {
    if (mpEditDTI != nullptr) {
        return mpEditDTI->mName;
    } else {
        return "NoRegist";
    }
}

nCollision::cGeometry* nCollision::cCollisionNode::getGeometryClass(u32 TargetIndex) {
    if (TargetIndex < mGeometryArray.mLength) {
        return static_cast<nCollision::cGeometry*>(mGeometryArray.mpArray[TargetIndex]);
    } else {
        return nullptr;
    }
}

const nCollision::cGeometry* nCollision::cCollisionNode::getGeometryClassConst(u32 TargetIndex) const {
    if (TargetIndex < mGeometryArray.mLength) {
        return static_cast<const nCollision::cGeometry*>(mGeometryArray.mpArray[TargetIndex]);
    } else {
        return nullptr;
    }
}

__attribute__((weak)) void nCollision::cCollisionNode::callbackGeometryListMove(MtObject* pTool, u32 ElementIndex) {
}

__attribute__((weak)) void nCollision::cCollisionNode::callbackGeometryAdd(u32 ElementIndex) {
}

__attribute__((weak)) void nCollision::cCollisionNode::callbackGeometryDelete(u32 ElementIndex) {
}

bool nCollision::cCollisionNode::isSetupMove(bool FlgSetupUpdate) {
    if (!mFlgSetup) {
        if (!!FlgSetupUpdate) {
            mFlgSetup = true;
            return true;
        }
    }
    return !mFlgSetup;
}

inline nCollision::cCollisionNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cCollisionNode::MyDTI nCollision::cCollisionNode::DTI("nCollision::cCollisionNode", &::nCollision::cObjectBase::DTI, 128ul, 0u, 0u);

__attribute__((weak)) MtObject* nCollision::cCollisionNode::MyDTI::newInstance() const {
    DDON_STUB("nCollision::cCollisionNode::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nCollision::cCollisionNodeGroup::getDTI() const {
    return nCollision::cCollisionNodeGroup::DTI;
}

void* nCollision::cCollisionNodeGroup::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCollision::cCollisionNodeGroup::DTI)->memAlloc(sz, align, ::nCollision::cCollisionNodeGroup::DTI.mID);
}

nCollision::cCollisionNodeGroup::cCollisionNodeGroup() {
    DDON_STUB("nCollision::cCollisionNodeGroup::cCollisionNodeGroup")
    /* stub */
}

nCollision::cCollisionNodeGroup::~cCollisionNodeGroup() {
    if (mGroupNodeArray.mpArray != nullptr) {
        ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(mGroupNodeArray.mpArray));
    }
    mGroupNodeArray.mpArray = nullptr;
    mGroupNodeArray.mLength = 0;
    mGroupNodeArray.mBufsiz = 0;
}

void nCollision::cCollisionNodeGroup::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mAreaAABB", &mAreaAABB, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mGroupNodeArray", static_cast<MtObject*>(&mGroupNodeArray), 0u, 0u);
}

void nCollision::cCollisionNodeGroup::clearGroup() {
    mAreaAABB.minpos.x = ::MtVector3::Max.x;
    mAreaAABB.minpos.y = ::MtVector3::Max.y;
    mAreaAABB.minpos.z = ::MtVector3::Max.z;
    mAreaAABB.minpos.pad_ = 0.0f;
    mAreaAABB.maxpos.x = ::MtVector3::Min.x;
    mAreaAABB.maxpos.y = ::MtVector3::Min.y;
    mAreaAABB.maxpos.z = ::MtVector3::Min.z;
    mAreaAABB.maxpos.pad_ = 0.0f;
    mGroupNodeArray.mLength = 0;
}

bool nCollision::cCollisionNodeGroup::registNode(nCollision::cCollisionNode& node) {
    // Approximate from the ELF
    u32 t0 = mGroupNodeArray.mLength;
    if (t0 != 0) {
        if (node.mBoundingAABB.minpos.x > mAreaAABB.maxpos.x) {
            return false;
        } else {
            f32 t2 = node.mBoundingAABB.maxpos.x;
            if (mAreaAABB.minpos.x > t2) {
                return false;
            } else {
                f32 t3 = node.mBoundingAABB.minpos.z;
                if (t3 > mAreaAABB.maxpos.z) {
                    return false;
                } else {
                    f32 t4 = node.mBoundingAABB.maxpos.z;
                    if (mAreaAABB.minpos.z > t4) {
                        return false;
                    } else {
                        f32 t5 = node.mBoundingAABB.minpos.y;
                        if (t5 > mAreaAABB.maxpos.y) {
                            return false;
                        } else {
                            f32 t6 = node.mBoundingAABB.maxpos.y;
                            if (mAreaAABB.minpos.y > t6) {
                                return false;
                            } else {
                                mAreaAABB.minpos.x = !(node.mBoundingAABB.minpos.x > mAreaAABB.minpos.x) ? node.mBoundingAABB.minpos.x : mAreaAABB.minpos.x;
                                mAreaAABB.minpos.y = !(t5 > mAreaAABB.minpos.y) ? t5 : mAreaAABB.minpos.y;
                                mAreaAABB.minpos.z = !(t3 > mAreaAABB.minpos.z) ? t3 : mAreaAABB.minpos.z;
                                mAreaAABB.minpos.pad_ = 0.0f;
                                mAreaAABB.maxpos.x = !(mAreaAABB.maxpos.x > t2) ? t2 : mAreaAABB.maxpos.x;
                                mAreaAABB.maxpos.y = !(mAreaAABB.maxpos.y > t6) ? t6 : mAreaAABB.maxpos.y;
                                mAreaAABB.maxpos.z = !(mAreaAABB.maxpos.z > t4) ? t4 : mAreaAABB.maxpos.z;
                                mAreaAABB.maxpos.pad_ = 0.0f;
                                u32 t7 = mGroupNodeArray.mBufsiz;
                                if (t0 < t7) {
                                    mGroupNodeArray.mLength = t0 + 1u;
                                    mGroupNodeArray.mpArray[t0] = static_cast<MtObject*>(&node);
                                    return true;
                                } else {
                                    void* t8 = ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memAlloc(static_cast<size_t>(t7 + 32u) * 8, 16u);
                                    ::memset(t8, 0, static_cast<size_t>(t7 + 32u) * 8);
                                    ::memcpy(t8, static_cast<const void*>(mGroupNodeArray.mpArray), static_cast<size_t>(mGroupNodeArray.mLength) * 8);
                                    ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(mGroupNodeArray.mpArray));
                                    mGroupNodeArray.mpArray = static_cast<MtObject* *>(t8);
                                    mGroupNodeArray.mBufsiz = t7 + 32u;
                                    u32 t9 = mGroupNodeArray.mLength;
                                    mGroupNodeArray.mLength = t9 + 1u;
                                    mGroupNodeArray.mpArray[t9] = static_cast<MtObject*>(&node);
                                    return true;
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        mAreaAABB.minpos.x = node.mBoundingAABB.minpos.x;
        mAreaAABB.minpos.y = node.mBoundingAABB.minpos.y;
        mAreaAABB.minpos.z = node.mBoundingAABB.minpos.z;
        mAreaAABB.minpos.pad_ = 0.0f;
        mAreaAABB.maxpos.x = node.mBoundingAABB.maxpos.x;
        mAreaAABB.maxpos.y = node.mBoundingAABB.maxpos.y;
        mAreaAABB.maxpos.z = node.mBoundingAABB.maxpos.z;
        mAreaAABB.maxpos.pad_ = 0.0f;
        u32 t1 = mGroupNodeArray.mBufsiz;
        if (t1 != 0) {
            mGroupNodeArray.mLength = 1;
            *mGroupNodeArray.mpArray = static_cast<MtObject*>(&node);
            return true;
        } else {
            void* t8 = ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
            ::memset(t8, 0, static_cast<size_t>(t1 + 32u) * 8);
            ::memcpy(t8, static_cast<const void*>(mGroupNodeArray.mpArray), static_cast<size_t>(mGroupNodeArray.mLength) * 8);
            ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(mGroupNodeArray.mpArray));
            mGroupNodeArray.mpArray = static_cast<MtObject* *>(t8);
            mGroupNodeArray.mBufsiz = t1 + 32u;
            u32 t9 = mGroupNodeArray.mLength;
            mGroupNodeArray.mLength = t9 + 1u;
            mGroupNodeArray.mpArray[t9] = static_cast<MtObject*>(&node);
            return true;
        }
    }
}

const MtAABB& nCollision::cCollisionNodeGroup::getBoundingAABB() const {
    return mAreaAABB;
}

__attribute__((weak)) nCollision::cCollisionNode& nCollision::cCollisionNodeGroup::getNode(u32 NodeIndex) const {
    DDON_STUB("nCollision::cCollisionNodeGroup::getNode")
    __builtin_unreachable();
}

u32 nCollision::cCollisionNodeGroup::getNodeNum() const {
    return mGroupNodeArray.mLength;
}

void nCollision::cCollisionNodeGroup::registDynamicBVHNode(cDynamicBVHCollision::Node* pDynamicBVHNode) {
    mpDynamicBVHNode = pDynamicBVHNode;
}

inline nCollision::cCollisionNodeGroup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cCollisionNodeGroup::MyDTI nCollision::cCollisionNodeGroup::DTI("nCollision::cCollisionNodeGroup", &::MtObject::DTI, 96ul, 0u, 0u);

__attribute__((weak)) MtObject* nCollision::cCollisionNodeGroup::MyDTI::newInstance() const {
    DDON_STUB("nCollision::cCollisionNodeGroup::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nCollision::cCollisionNodeObject::getDTI() const {
    return nCollision::cCollisionNodeObject::DTI;
}

__attribute__((weak)) void nCollision::cCollisionNodeObject::createProperty(MtPropertyList& s) {
    DDON_STUB("nCollision::cCollisionNodeObject::createProperty")
    /* stub */
}

__attribute__((weak)) bool nCollision::cCollisionNodeObject::load(MtDataReader& r, MtStream& in) {
    if (!nCollision::cCollisionNode::load(r, in)) {
        return false;
    }
    if (mFlgAutoDeleteUserDataPtr) {
        if (mpUserDataPtr != nullptr) {
            delete mpUserDataPtr;
            mpUserDataPtr = nullptr;
        }
    }
    mpUserDataPtr = nullptr;
    mAttribute = r.readU32();
    mUserDataU32 = r.readU32();
    mFlgAutoDeleteUserDataPtr = (r.readU8() != 0);
    const u8 FlagSaveUsrPtr = r.readU8();
    if (FlagSaveUsrPtr != 0) {
        const MtDTI* pUserPtrDti = MtCollisionUtil::loadDTI(r);
        if (pUserPtrDti == nullptr) {
            return false;
        }
        mpUserDataPtr = pUserPtrDti->newInstance();
        r.flush();
        MtSerializer sz(0x10000);
        return sz.deserializeBinary(in, VERSION, mpUserDataPtr, MtSerializer::MODE_STATE) != nullptr;
    }
    return true;
}

__attribute__((weak)) bool nCollision::cCollisionNodeObject::save(MtDataWriter& w, MtStream& out) {
    cCollisionNode::save(w, out);
    w.writeU32(mAttribute);
    w.writeU32(mUserDataU32);
    w.writeU8(static_cast<u8>(mFlgAutoDeleteUserDataPtr));
    if (mpUserDataPtr != nullptr) {
        MtCollisionUtil::saveDTI(w, &mpUserDataPtr->getDTI());
        w.flush();
        MtSerializer sz(0x10000);
        return sz.serializeBinary(out, VERSION, mpUserDataPtr, MtSerializer::MODE_STATE, nullptr);
    } else {
        MtCollisionUtil::saveDTI(w, nullptr);
        return true;
    }
}

void nCollision::cCollisionNodeObject::move() {
    this->::nCollision::cCollisionNode::move();
}

__attribute__((weak)) void nCollision::cCollisionNodeObject::copy(const nCollision::cObjectBase& src) {
    DDON_STUB("nCollision::cCollisionNodeObject::copy")
    /* stub */
}

u32 nCollision::cCollisionNodeObject::addGeometry(MtGeomConvex* pGeomConvex, bool FlgEnableDeepCopy) {
    return this->::nCollision::cCollisionNode::addGeometry(pGeomConvex, FlgEnableDeepCopy);
}

u32 nCollision::cCollisionNodeObject::setGeometry(MtGeomConvex* pGeomConvex, u32 RegistArrayIndex, bool FlgEnableDeepCopy) {
    if (mpEditDTI != nullptr) {
        if (RegistArrayIndex < mGeometryArray.mLength) {
            if (mGeometryArray.mpArray[RegistArrayIndex] != nullptr) {
                static_cast<nCollision::cGeometry*>(mGeometryArray.mpArray[RegistArrayIndex])->registGeometry(pGeomConvex, FlgEnableDeepCopy);
            } else {
                addGeometry(pGeomConvex, FlgEnableDeepCopy);
            }
        } else {
            addGeometry(pGeomConvex, FlgEnableDeepCopy);
        }
        return RegistArrayIndex;
    } else {
        return 0xFFFFFFFF;
    }
}

void nCollision::cCollisionNodeObject::initialize() {
    mFlgSetup = false;
}

__attribute__((weak)) void nCollision::cCollisionNodeObject::setup() {
    DDON_STUB("nCollision::cCollisionNodeObject::setup")
    /* stub */
}

__attribute__((weak)) void nCollision::cCollisionNodeObject::addPropertyCallbackGroup(MtPropertyList& s) {
}

__attribute__((weak)) nCollision::cCollisionNodeObject::HitCheckResult nCollision::cCollisionNodeObject::hitCheck(nCollision::cCollisionNodeObject& PassiveNode, nCollision::COLLISION_TYPE CollisionType, MtObject* pCallbackOwnerObj, nCollision::OBJ_HIT_FUNC pCallbackFunc, nCollision::OBJ_HIT_FUNC_FILTERING_NODE pCallbackFuncFilteringNode, nCollision::OBJ_HIT_FUNC_FILTERING_GEOMETRY pCallbackFuncFilteringGeometry, void* pUserSendParam) {
    DDON_STUB("nCollision::cCollisionNodeObject::hitCheck")
    __builtin_unreachable();
}

__attribute__((weak)) u32 nCollision::cCollisionNodeObject::addGeometry(MtGeomConvex* pGeomConvex, u32 GeometryAttribute, u32 GeometryUserID, MtObject* pGeometryUserPtr, bool FlgGeometryLocalAlloc, bool FlgAutoDeleteUserPtr) {
    DDON_STUB("nCollision::cCollisionNodeObject::addGeometry")
    return {};
}

__attribute__((weak)) u32 nCollision::cCollisionNodeObject::setGeometry(MtGeomConvex* pGeomConvex, u32 RegistGeometryArrayIndex, u32 GeometryAttribute, u32 GeometryUserID, MtObject* pGeometryUserPtr, bool FlgGeometryLocalAlloc, bool FlgAutoDeleteUserPtr) {
    DDON_STUB("nCollision::cCollisionNodeObject::setGeometry")
    return {};
}

__attribute__((weak)) MtObject* nCollision::cCollisionNodeObject::getGeometryUserPtr(u32 TargetGeometryIndex) const {
    DDON_STUB("nCollision::cCollisionNodeObject::getGeometryUserPtr")
    return nullptr;
}

static auto ddon_emit_0x01b85730 __attribute__((used)) = &nCollision::cCollisionNodeObject::isRegistCallbackSetup;

static auto ddon_emit_0x01b85750 __attribute__((used)) = &nCollision::cCollisionNodeObject::getUserDataPtr;

void nCollision::cCollisionNodeObject::setUserDataPtr(MtObject* ptr) {
    if (mFlgAutoDeleteUserDataPtr) {
        if (mpUserDataPtr != nullptr) {
            delete mpUserDataPtr;
            mpUserDataPtr = nullptr;
        }
    } else {
        mpUserDataPtr = nullptr;
    }
    mpUserDataPtr = ptr;
}

inline nCollision::cCollisionNodeObject::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cCollisionNodeObject::MyDTI nCollision::cCollisionNodeObject::DTI("nCollision::cCollisionNodeObject", &::nCollision::cCollisionNode::DTI, 208ul, 0u, 0u);

MtObject* nCollision::cCollisionNodeObject::MyDTI::newInstance() const {
    return new (16u) ::nCollision::cCollisionNodeObject;
}

nCollision::cGeometryExpansion::~cGeometryExpansion() {
    DDON_STUB("nCollision::cGeometryExpansion::~cGeometryExpansion")
    /* stub */
}

nCollision::cGeometryJoint::~cGeometryJoint() {
    DDON_STUB("nCollision::cGeometryJoint::~cGeometryJoint")
    /* stub */
}

const MtDTI& nCollision::cGeometry::getDTI() const {
    return nCollision::cGeometry::DTI;
}

nCollision::cGeometry::cGeometry() {
    DDON_STUB("nCollision::cGeometry::cGeometry")
    /* stub */
}

nCollision::cGeometry::~cGeometry() {
    if (mFlgAllocateGeometry) {
        if (mpGeometry != nullptr) {
            delete mpGeometry;
            mpGeometry = nullptr;
        }
    } else {
        mpGeometry = nullptr;
    }
    mFlgAllocateGeometry = false;
}

void nCollision::cGeometry::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U32, "Type", reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometry::getGeometryType), reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometry::registGeometryByType), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), "Active", &mFlgActive, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "LocalAllocate", &mFlgAllocateGeometry, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "GeometryAABB", &mGeometryBoundingAABB, 8192u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_CLASSREF, "Geometry", reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometry::getRegistGeometry), reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometry::registGeometryForUI), 132u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

__attribute__((weak)) bool nCollision::cGeometry::load(MtDataReader& r, MtStream& in) {
    DDON_STUB("nCollision::cGeometry::load")
    return {};
}

__attribute__((weak)) bool nCollision::cGeometry::save(MtDataWriter& w, MtStream& out) {
    DDON_STUB("nCollision::cGeometry::save")
    return {};
}

void nCollision::cGeometry::move() {
    if (!mFlgActive) {
        return;
    }
    updateBoundingAABB();
}

__attribute__((weak)) void nCollision::cGeometry::copy(const nCollision::cObjectBase& src) {
    DDON_STUB("nCollision::cGeometry::copy")
    /* stub */
}

__attribute__((weak)) void nCollision::cGeometry::updateBoundingAABB() {
    DDON_STUB("nCollision::cGeometry::updateBoundingAABB")
    /* stub */
}

__attribute__((weak)) void nCollision::cGeometry::evGeometryTypeChange() {
}

__attribute__((weak)) void nCollision::cGeometry::registGeometryByType(u32 GeometryType) {
    DDON_STUB("nCollision::cGeometry::registGeometryByType")
    /* stub */
}

__attribute__((weak)) void nCollision::cGeometry::registGeometry(MtGeomConvex* pRegistGeomConvex, bool FlgAllocateLocal) {
    DDON_STUB("nCollision::cGeometry::registGeometry")
    /* stub */
}

void nCollision::cGeometry::unregistGeometry() {
    if (mFlgAllocateGeometry) {
        if (mpGeometry != nullptr) {
            delete mpGeometry;
            mpGeometry = nullptr;
        }
    } else {
        mpGeometry = nullptr;
    }
    mFlgAllocateGeometry = false;
}

u32 nCollision::cGeometry::getGeometryType() const {
    if (mpGeometry != nullptr) {
        return mpGeometry->mType;
    } else {
        return 0;
    }
}

MtGeomConvex* nCollision::cGeometry::getRegistGeometry() {
    return mpGeometry;
}

MtGeomConvex* nCollision::cGeometry::getRegistGeometryConst() const {
    return mpGeometry;
}

void nCollision::cGeometry::registGeometryForUI(MtGeomConvex* pRegistGeomConvex) {
    if (mFlgAllocateGeometry) {
        if (pRegistGeomConvex != nullptr) {
            mpGeometry = pRegistGeomConvex;
            mFlgAllocateGeometry = true;
        }
    }
}

void nCollision::cGeometry::registGeometryByTypeInterface(u32 GeometryType) {
    registGeometryByType(GeometryType);
}

inline nCollision::cGeometry::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cGeometry::MyDTI nCollision::cGeometry::DTI("nCollision::cGeometry", &::nCollision::cObjectBase::DTI, 64ul, 0u, 0u);

__attribute__((weak)) MtObject* nCollision::cGeometry::MyDTI::newInstance() const {
    DDON_STUB("nCollision::cGeometry::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nCollision::cGeometryExpansion::getDTI() const {
    return nCollision::cGeometryExpansion::DTI;
}

__attribute__((weak)) void nCollision::cGeometryExpansion::createProperty(MtPropertyList& s) {
    DDON_STUB("nCollision::cGeometryExpansion::createProperty")
    /* stub */
}

__attribute__((weak)) bool nCollision::cGeometryExpansion::load(MtDataReader& r, MtStream& in) {
    DDON_STUB("nCollision::cGeometryExpansion::load")
    return {};
}

__attribute__((weak)) bool nCollision::cGeometryExpansion::save(MtDataWriter& w, MtStream& out) {
    DDON_STUB("nCollision::cGeometryExpansion::save")
    return {};
}

void nCollision::cGeometryExpansion::move() {
    if (!mFlgActive) {
        return;
    }
    updateBoundingAABB();
}

__attribute__((weak)) void nCollision::cGeometryExpansion::copy(const nCollision::cObjectBase& src) {
    DDON_STUB("nCollision::cGeometryExpansion::copy")
    /* stub */
}

void nCollision::cGeometryExpansion::setUserPtr(MtObject* pNewUserPtr) {
    if (pNewUserPtr == mpUserPtr) {
        return;
    }
    if (mFlgAutoDeleteUserPtr) {
        if (mpUserPtr != nullptr) {
            delete mpUserPtr;
            mpUserPtr = nullptr;
        }
    } else {
        mpUserPtr = nullptr;
    }
    mpUserPtr = pNewUserPtr;
}

bool nCollision::cGeometryExpansion::loadUserPtr(MtDataReader& r, MtStream& in) {
    const u32 UserPtrDtiID = r.readU32();
    if (UserPtrDtiID != 0) {
        const MtDTI* pUserPtrDti = ::MtDTI::from(UserPtrDtiID);
        if (pUserPtrDti != nullptr) {
            if ((mpUserPtr = pUserPtrDti->newInstance()) != nullptr) {
                r.flush();
                MtSerializer sz(65536);
                MtObject* t0 = sz.deserializeBinary(in, static_cast<u16>(1), mpUserPtr, ::MtSerializer::MODE_STATE);
                return t0 != nullptr;
            }
        }
        return false;
    } else {
        return true;
    }
}

__attribute__((weak)) uintptr nCollision::cGeometryExpansion::getUserPtrAddr() {
    DDON_STUB("nCollision::cGeometryExpansion::getUserPtrAddr")
    return {};
}

inline nCollision::cGeometryExpansion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cGeometryExpansion::MyDTI nCollision::cGeometryExpansion::DTI("nCollision::cGeometryExpansion", &::nCollision::cGeometry::DTI, 96ul, 0u, 0u);

__attribute__((weak)) MtObject* nCollision::cGeometryExpansion::MyDTI::newInstance() const {
    DDON_STUB("nCollision::cGeometryExpansion::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nCollision::cGeometryJoint::getDTI() const {
    return nCollision::cGeometryJoint::DTI;
}

__attribute__((weak)) void nCollision::cGeometryJoint::createProperty(MtPropertyList& s) {
    DDON_STUB("nCollision::cGeometryJoint::createProperty")
    /* stub */
}

void nCollision::cGeometryJoint::move() {
    // Approximate from the ELF
    if (!(!mFlgActive || (mpGeometry == nullptr))) {
        updateAttachGeometry();
        updateBoundingAABB();
    }
}

bool nCollision::cGeometryJoint::isActive() const {
    return mFlgActive;
}

void nCollision::cGeometryJoint::setActive(bool FlgSetActive) {
    if (!isActive()) {
        if (!!FlgSetActive) {
            updateAttachGeometry();
        }
    }
    mFlgActive = FlgSetActive;
}

__attribute__((weak)) void nCollision::cGeometryJoint::updateBoundingAABB() {
    DDON_STUB("nCollision::cGeometryJoint::updateBoundingAABB")
    /* stub */
}

__attribute__((weak)) void nCollision::cGeometryJoint::evGeometryTypeChange() {
    DDON_STUB("nCollision::cGeometryJoint::evGeometryTypeChange")
    /* stub */
}

__attribute__((weak)) void nCollision::cGeometryJoint::copy(const nCollision::cObjectBase& src) {
    DDON_STUB("nCollision::cGeometryJoint::copy")
    /* stub */
}

void nCollision::cGeometryJoint::registGeometryByType(u32 GeometryType) {
    // Approximate from the ELF
    if (mFlgAllocateGeometry) {
        if (mpGeometry->mType == GeometryType) {
            mFlgAllocateGeometry = true;
        } else {
            if (mpGeometry != nullptr) {
                delete mpGeometry;
                mpGeometry = nullptr;
            }
            mFlgAllocateGeometry = false;
            mpGeometry = static_cast<MtGeomConvex*>(::MtCollisionUtil::allocateGeometryFromGeometryType(GeometryType));
            mFlgAllocateGeometry = true;
            evGeometryTypeChange();
        }
    } else {
        mpGeometry = nullptr;
        mFlgAllocateGeometry = false;
        mpGeometry = static_cast<MtGeomConvex*>(::MtCollisionUtil::allocateGeometryFromGeometryType(GeometryType));
        mFlgAllocateGeometry = true;
        evGeometryTypeChange();
    }
}

__attribute__((weak)) void nCollision::cGeometryJoint::copyEx(const nCollision::cGeometryJoint& src, bool FlgCopyFreeFlag, bool FlgCopyFreeSpace) {
    DDON_STUB("nCollision::cGeometryJoint::copyEx")
    /* stub */
}

__attribute__((weak)) void nCollision::cGeometryJoint::updateAttachGeometry() {
    DDON_STUB("nCollision::cGeometryJoint::updateAttachGeometry")
    /* stub */
}

u8 nCollision::cGeometryJoint::getAttachMode() const {
    return mAttachMode;
}

void nCollision::cGeometryJoint::setAttachMode(u8 NewAttachMode) {
    mAttachMode = NewAttachMode;
}

__attribute__((weak)) MtSphere nCollision::cGeometryJoint::getAttachGeometryBySphere() {
    DDON_STUB("nCollision::cGeometryJoint::getAttachGeometryBySphere")
    __builtin_unreachable();
}

__attribute__((weak)) void nCollision::cGeometryJoint::setAttachGeometryBySphere(const MtSphere& sphere) {
    DDON_STUB("nCollision::cGeometryJoint::setAttachGeometryBySphere")
    /* stub */
}

__attribute__((weak)) MtCapsule nCollision::cGeometryJoint::getAttachGeometryByCapsule() {
    DDON_STUB("nCollision::cGeometryJoint::getAttachGeometryByCapsule")
    __builtin_unreachable();
}

__attribute__((weak)) void nCollision::cGeometryJoint::setAttachGeometryByCapsule(const MtCapsule& capsule) {
    DDON_STUB("nCollision::cGeometryJoint::setAttachGeometryByCapsule")
    /* stub */
}

__attribute__((weak)) MtOBB nCollision::cGeometryJoint::getAttachGeometryByOBB() {
    DDON_STUB("nCollision::cGeometryJoint::getAttachGeometryByOBB")
    __builtin_unreachable();
}

__attribute__((weak)) void nCollision::cGeometryJoint::setAttachGeometryByOBB(const MtOBB& obb) {
    DDON_STUB("nCollision::cGeometryJoint::setAttachGeometryByOBB")
    /* stub */
}

__attribute__((weak)) MtCylinder nCollision::cGeometryJoint::getAttachGeometryByCylinder() {
    DDON_STUB("nCollision::cGeometryJoint::getAttachGeometryByCylinder")
    __builtin_unreachable();
}

__attribute__((weak)) void nCollision::cGeometryJoint::setAttachGeometryByCylinder(const MtCylinder& cylinder) {
    DDON_STUB("nCollision::cGeometryJoint::setAttachGeometryByCylinder")
    /* stub */
}

__attribute__((weak)) MtCapsule nCollision::cGeometryJoint::getAttachGeometryByLineSweptSphere() {
    DDON_STUB("nCollision::cGeometryJoint::getAttachGeometryByLineSweptSphere")
    __builtin_unreachable();
}

__attribute__((weak)) void nCollision::cGeometryJoint::setAttachGeometryByLineSweptSphere(const MtCapsule& capsule) {
    DDON_STUB("nCollision::cGeometryJoint::setAttachGeometryByLineSweptSphere")
    /* stub */
}

__attribute__((weak)) MtSphere nCollision::cGeometryJoint::getAttachGeometryByLineSweptSpherePos1Sphere() {
    DDON_STUB("nCollision::cGeometryJoint::getAttachGeometryByLineSweptSpherePos1Sphere")
    __builtin_unreachable();
}

__attribute__((weak)) void nCollision::cGeometryJoint::setAttachGeometryByLineSweptSpherePos1Sphere(const MtSphere& sphere) {
    DDON_STUB("nCollision::cGeometryJoint::setAttachGeometryByLineSweptSpherePos1Sphere")
    /* stub */
}

__attribute__((weak)) MtVector3 nCollision::cGeometryJoint::getWorldCenter() const {
    DDON_STUB("nCollision::cGeometryJoint::getWorldCenter")
    __builtin_unreachable();
}

__attribute__((weak)) void nCollision::cGeometryJoint::setWorldCenter(const MtVector3& pos) {
    DDON_STUB("nCollision::cGeometryJoint::setWorldCenter")
    /* stub */
}

__attribute__((weak)) MtMatrix nCollision::cGeometryJoint::getAttachMatrix(s32 JointIndex) const {
    DDON_STUB("nCollision::cGeometryJoint::getAttachMatrix")
    __builtin_unreachable();
}

inline nCollision::cGeometryJoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cGeometryJoint::MyDTI nCollision::cGeometryJoint::DTI("nCollision::cGeometryJoint", &::nCollision::cGeometry::DTI, 144ul, 0u, 0u);

__attribute__((weak)) MtObject* nCollision::cGeometryJoint::MyDTI::newInstance() const {
    DDON_STUB("nCollision::cGeometryJoint::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nCollision::cGeometryJointGroup::getDTI() const {
    return nCollision::cGeometryJointGroup::DTI;
}

__attribute__((weak)) void nCollision::cGeometryJointGroup::createProperty(MtPropertyList& s) {
    DDON_STUB("nCollision::cGeometryJointGroup::createProperty")
    /* stub */
}

__attribute__((weak)) void nCollision::cGeometryJointGroup::copy(const nCollision::cObjectBase& src) {
    DDON_STUB("nCollision::cGeometryJointGroup::copy")
    /* stub */
}

__attribute__((weak)) void nCollision::cGeometryJointGroup::move() {
    DDON_STUB("nCollision::cGeometryJointGroup::move")
    /* stub */
}

bool nCollision::cGeometryJointGroup::isActive() const {
    return mFlgActive;
}

__attribute__((weak)) void nCollision::cGeometryJointGroup::setActive(bool FlgSetActive) {
    DDON_STUB("nCollision::cGeometryJointGroup::setActive")
    /* stub */
}

__attribute__((weak)) void nCollision::cGeometryJointGroup::copyEx(const nCollision::cCollisionNode& src, bool FlgSkipEditDTI, bool FlgGeometryInsideDataCopy) {
    DDON_STUB("nCollision::cGeometryJointGroup::copyEx")
    /* stub */
}

__attribute__((weak)) void nCollision::cGeometryJointGroup::callbackGeometryAdd(u32 ElementIndex) {
    DDON_STUB("nCollision::cGeometryJointGroup::callbackGeometryAdd")
    /* stub */
}

__attribute__((weak)) void nCollision::cGeometryJointGroup::copyEx(const nCollision::cGeometryJointGroup& src, bool FlgGeometryInsideDataCopy, bool FlgCopyFreeFlag, bool FlgCopyFreeSpace) {
    DDON_STUB("nCollision::cGeometryJointGroup::copyEx")
    /* stub */
}

MtObject* nCollision::cGeometryJointGroup::getFreeObject() const {
    return mpFreeObject;
}

__attribute__((weak)) MtObject* nCollision::cGeometryJointGroup::getGeometryFreeObject(u32 GeometryIndex) {
    DDON_STUB("nCollision::cGeometryJointGroup::getGeometryFreeObject")
    return nullptr;
}

__attribute__((weak)) MtGeomConvex* nCollision::cGeometryJointGroup::getAttachGeometryFromIndex(u32 TargetGeometryIndex) const {
    DDON_STUB("nCollision::cGeometryJointGroup::getAttachGeometryFromIndex")
    return nullptr;
}

__attribute__((weak)) void nCollision::cGeometryJointGroup::setAttachModel(uModel* pAttachModel) {
    DDON_STUB("nCollision::cGeometryJointGroup::setAttachModel")
    /* stub */
}

uModel* nCollision::cGeometryJointGroup::getAttachModel() const {
    return mpAttachModel;
}

void nCollision::cGeometryJointGroup::setUniqueIDTableNumForInside(u32 num) {
    if (mUniqueIDTableNum == num) {
        return;
    }
    u32* t0 = mpUniqueIDTable;
    if (t0 != nullptr) {
        ::MtMemoryAllocator::getAllocator(::nCollision::cGeometryJointGroup::DTI)->memFree(static_cast<void*>(t0));
        mpUniqueIDTable = nullptr;
    }
    mpUniqueIDTable = static_cast<u32*>(::MtMemoryAllocator::getAllocator(::nCollision::cGeometryJointGroup::DTI)->memAlloc(static_cast<size_t>(num) * 4, 16u));
    mUniqueIDTableNum = num;
}

u32 nCollision::cGeometryJointGroup::getUniqueIDTableNumForInside() {
    return mUniqueIDTableNum;
}

void nCollision::cGeometryJointGroup::setUniqueIDTableForInside(u32 UniqueID, u32 TargetIndex) {
    if (TargetIndex < mUniqueIDTableNum) {
        mpUniqueIDTable[TargetIndex] = UniqueID;
    }
}

u32 nCollision::cGeometryJointGroup::getUniqueIDTableForInside(u32 TargetIndex) {
    return mpUniqueIDTable[TargetIndex];
}

inline nCollision::cGeometryJointGroup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cGeometryJointGroup::MyDTI nCollision::cGeometryJointGroup::DTI("nCollision::cGeometryJointGroup", &::nCollision::cCollisionNode::DTI, 192ul, 0u, 0u);

__attribute__((weak)) MtObject* nCollision::cGeometryJointGroup::MyDTI::newInstance() const {
    DDON_STUB("nCollision::cGeometryJointGroup::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nCollision::cMotionSequenceSupport::getDTI() const {
    return nCollision::cMotionSequenceSupport::DTI;
}

nCollision::cMotionSequenceSupport::~cMotionSequenceSupport() {
}

void nCollision::cMotionSequenceSupport::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mFlgActive", &mFlgActive, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Rule", &mBitCheckRule, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "MotionListNo", &mTargetMotionListIndex, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "SequencePageNo", &mTargetMotionSequencePageNo, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mTargetSequenceBit[Hex]", &mTargetSequenceBit, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mTargetSequenceBit[Bit]", &mTargetSequenceBit, 2u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mNowSequenceBit", &mNowSequenceBit, 2u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mTargetBeforeMotionNo", &mTargetBeforeMotionNo, 2u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mTargetBeforeMotionFrame", &mTargetBeforeMotionFrame, 2u, 0u);
}

inline nCollision::cMotionSequenceSupport::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cMotionSequenceSupport::MyDTI nCollision::cMotionSequenceSupport::DTI("nCollision::cMotionSequenceSupport", &::MtObject::DTI, 40ul, 0u, 0u);

MtObject* nCollision::cMotionSequenceSupport::MyDTI::newInstance() const {
    return new (16u) ::nCollision::cMotionSequenceSupport;
}

const MtDTI& nCollision::cObjectBase::getDTI() const {
    return nCollision::cObjectBase::DTI;
}

nCollision::cObjectBase::~cObjectBase() {
}

void nCollision::cObjectBase::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "Active", &mFlgActive, 0u, 0u);
}

bool nCollision::cObjectBase::load(MtDataReader& r, MtStream& in) {
    // Approximate from the ELF
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mFlgActive = t5 != 0;
            return true;
        } else {
            mFlgActive = false;
            return true;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mFlgActive = t5 != 0;
        return true;
    }
}

bool nCollision::cObjectBase::save(MtDataWriter& w, MtStream& out) {
    // Approximate from the ELF
    bool t0 = mFlgActive;
    if (w.mSeekPt >= w.mBufsiz) {
        w.flush();
    }
    w.mBuffer[w.mSeekPt] = static_cast<u8>(t0);
    w.mSeekPt = w.mSeekPt + 1u;
    return true;
}

__attribute__((weak)) void nCollision::cObjectBase::move() {
}

void nCollision::cObjectBase::copy(const nCollision::cObjectBase& src) {
    mFlgActive = src.mFlgActive;
}

bool nCollision::cObjectBase::isActive() const {
    return mFlgActive;
}

void nCollision::cObjectBase::setActive(bool FlgSetActive) {
    mFlgActive = FlgSetActive;
}

bool nCollision::cObjectBase::isDisp() const {
    return false;
}

__attribute__((weak)) void nCollision::cObjectBase::setDisp(bool FlgDisp) {
}

__attribute__((weak)) void nCollision::cObjectBase::setDummyU32(u32 num) {
}

__attribute__((weak)) void nCollision::cObjectBase::setDummyBool(bool flg) {
}

__attribute__((weak)) void nCollision::cObjectBase::setDummyString(const MtString& str) {
}

inline nCollision::cObjectBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cObjectBase::MyDTI nCollision::cObjectBase::DTI("nCollision::cObjectBase", &::MtObject::DTI, 16ul, 0u, 0u);

__attribute__((weak)) MtObject* nCollision::cObjectBase::MyDTI::newInstance() const {
    DDON_STUB("nCollision::cObjectBase::MyDTI::newInstance")
    return nullptr;
}

