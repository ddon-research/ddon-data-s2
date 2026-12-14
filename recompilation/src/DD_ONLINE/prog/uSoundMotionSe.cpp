// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uSoundMotionSe.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/rCollisionHeightField.h"
#include "rSoundAttributeSe.h"
#include "rSoundMotionSe.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/rSoundStreamRequest.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uSoundMotionSe::getDTI() const {
    return uSoundMotionSe::DTI;
}

uSoundMotionSe::uSoundMotionSe() {
    // Approximate from the ELF
    mpMotionSe = nullptr;
    mpTarModel = nullptr;
    mpAttributeSe = nullptr;
    mpStreamRequest = nullptr;
    mMotType = 1;
    mpRequest[15] = nullptr;
    mpRequest[14] = nullptr;
    mpRequest[13] = nullptr;
    mpRequest[12] = nullptr;
    mpRequest[11] = nullptr;
    mpRequest[10] = nullptr;
    mpRequest[9] = nullptr;
    mpRequest[8] = nullptr;
    mpRequest[7] = nullptr;
    mpRequest[6] = nullptr;
    mpRequest[5] = nullptr;
    mpRequest[4] = nullptr;
    mpRequest[3] = nullptr;
    mpRequest[2] = nullptr;
    mpRequest[1] = nullptr;
    mpRequest[0] = nullptr;
    mMotSeqTri[6] = 0;
    mMotSeqTri[7] = 0;
    mMotSeqTri[4] = 0;
    mMotSeqTri[5] = 0;
    mMotSeqTri[2] = 0;
    mMotSeqTri[3] = 0;
    mMotSeqTri[0] = 0;
    mMotSeqTri[1] = 0;
    mMotSeqOld[6] = 0;
    mMotSeqOld[7] = 0;
    mMotSeqOld[4] = 0;
    mMotSeqOld[5] = 0;
    mMotSeqOld[2] = 0;
    mMotSeqOld[3] = 0;
    mMotSeqOld[0] = 0;
    mMotSeqOld[1] = 0;
    mMotSeq[6] = 0;
    mMotSeq[7] = 0;
    mMotSeq[4] = 0;
    mMotSeq[5] = 0;
    mMotSeq[2] = 0;
    mMotSeq[3] = 0;
    mMotSeq[0] = 0;
    mMotSeq[1] = 0;
    void* t0 = uSoundMotionSe::getAllocator()->memAlloc(208ul, 16u);
    mpAttributeRequest = static_cast<rSoundRequest* *>(t0);
    memset(t0, 0, 208ul);
    setMotSeSeqPageNo(static_cast<u8>(3));
    setMotSeSeqStartIndex(static_cast<u8>(0));
    setMotSeSeqNum(static_cast<u8>(32));
    mReqIdType = 0;
    mRequestAllow[8] = false;
    mRequestAllow[9] = false;
    mRequestAllow[10] = false;
    mRequestAllow[11] = false;
    mRequestAllow[12] = false;
    mRequestAllow[13] = false;
    mRequestAllow[14] = false;
    mRequestAllow[15] = false;
    mRequestAllow[0] = false;
    mRequestAllow[1] = false;
    mRequestAllow[2] = false;
    mRequestAllow[3] = false;
    mRequestAllow[4] = false;
    mRequestAllow[5] = false;
    mRequestAllow[6] = false;
    mRequestAllow[7] = false;
    mFilterSeq = 0;
}

__attribute__((noinline)) uSoundMotionSe::~uSoundMotionSe() {
    // Approximate from the ELF
    for (unsigned int i0_3 = 0; i0_3 != 16; i0_3 = i0_3 + 1u) {
        if (mpRequest[i0_3] != nullptr) {
            mpRequest[i0_3]->cResource::release();
            mpRequest[i0_3] = nullptr;
        }
    }
    if (mpStreamRequest != nullptr) {
        mpStreamRequest->release();
        mpStreamRequest = nullptr;
    }
    if (mpAttributeSe != nullptr) {
        mpAttributeSe->release();
        mpAttributeSe = nullptr;
    }
    for (unsigned int i3_3 = 0; i3_3 != 26; i3_3 = i3_3 + 1u) {
        if (mpAttributeRequest[i3_3] != nullptr) {
            mpAttributeRequest[i3_3]->cResource::release();
            mpAttributeRequest[i3_3] = nullptr;
        }
    }
    if (mpMotionSe != nullptr) {
        mpMotionSe->release();
        mpMotionSe = nullptr;
    }
    if (mpAttributeRequest != nullptr) {
        MtMemoryAllocator::getAllocator(uSoundMotionSe::DTI)->memFree(static_cast<void*>(mpAttributeRequest));
    }
}

void uSoundMotionSe::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpTarModel", reinterpret_cast<MtObject* *>(&mpTarModel), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "MotionSe", "resource", reinterpret_cast<MT_MFUNC>(&::uSoundMotionSe::getMotionSe), reinterpret_cast<MT_MFUNC>(&::uSoundMotionSe::setMotionSe), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "Req", "resource", reinterpret_cast<MT_MFUNC>(&::uSoundMotionSe::getRequest), reinterpret_cast<MT_MFUNC>(&::uSoundMotionSe::setRequest), 32u, reinterpret_cast<MT_MFUNC>(&::uSoundMotionSe::getRequestNum), static_cast<MT_MFUNC>(&::uSoundMotionSe::setRequestNum));
    s << MtProperty(static_cast<MtObject*>(this), "Stream", "resource", reinterpret_cast<MT_MFUNC>(&::uSoundMotionSe::getStreamRequest), reinterpret_cast<MT_MFUNC>(&::uSoundMotionSe::setStreamRequest), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "AttributeSe", "resource", reinterpret_cast<MT_MFUNC>(&::uSoundMotionSe::getAttributeSe), reinterpret_cast<MT_MFUNC>(&::uSoundMotionSe::setAttributeSe), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "AttributeReq", "resource", reinterpret_cast<MT_MFUNC>(&::uSoundMotionSe::getAttributeRequest), reinterpret_cast<MT_MFUNC>(&::uSoundMotionSe::setAttributeRequest), 32u, reinterpret_cast<MT_MFUNC>(&::uSoundMotionSe::getAttributeRequestNum), reinterpret_cast<MT_MFUNC>(&::uSoundMotionSe::setDummyU32));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U8, "MotSeSeqPageNo", reinterpret_cast<MT_MFUNC>(&::uSoundMotionSe::getMotSeSeqPageNo), reinterpret_cast<MT_MFUNC>(&::uSoundMotionSe::setMotSeSeqPageNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U8, "MotSeSeqStartIndex", reinterpret_cast<MT_MFUNC>(&::uSoundMotionSe::getMotSeSeqStartIndex), reinterpret_cast<MT_MFUNC>(&::uSoundMotionSe::setMotSeSeqStartIndex), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U8, "MotSeSeqNum", reinterpret_cast<MT_MFUNC>(&::uSoundMotionSe::getMotSeSeqNum), reinterpret_cast<MT_MFUNC>(&::uSoundMotionSe::setMotSeSeqNum), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MtUI* uSoundMotionSe::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uSoundMotionSe::move() {
    updateMotSeq();
    moveMotionSe();
}

static auto ddon_emit_0x01b23370 __attribute__((used)) = &uSoundMotionSe::getMotionSe;

void uSoundMotionSe::setMotionSe(rSoundMotionSe* pMotionSe) {
    if (mpMotionSe != nullptr) {
        mpMotionSe->release();
        mpMotionSe = nullptr;
    }
    if (pMotionSe == nullptr) {
        return;
    }
    mpMotionSe = pMotionSe;
    pMotionSe->addRef();
}

static auto ddon_emit_0x01b233a0 __attribute__((used)) = &uSoundMotionSe::getAttributeSe;

void uSoundMotionSe::setAttributeSe(rSoundAttributeSe* pAttributeSe) {
    if (pAttributeSe == mpAttributeSe) {
        return;
    }
    if (mpAttributeSe != nullptr) {
        mpAttributeSe->release();
        mpAttributeSe = nullptr;
    }
    if (pAttributeSe == nullptr) {
        return;
    }
    mpAttributeSe = pAttributeSe;
    pAttributeSe->addRef();
}

static auto ddon_emit_0x01b233b0 __attribute__((used)) = &uSoundMotionSe::getAttributeRequest;

void uSoundMotionSe::setAttributeRequest(rSoundRequest* pReq, u32 index, bool isClear) {
    if (index <= 25u) {
        if (pReq != mpAttributeRequest[index]) {
            if (mpAttributeRequest[index] != nullptr) {
                if (!!isClear) {
                    mpAttributeRequest[index]->cResource::release();
                    mpAttributeRequest[index] = nullptr;
                }
            }
            if (pReq != nullptr) {
                if (!isClear) {
                    if (mpAttributeRequest[index] != nullptr) {
                        mpAttributeRequest[index]->cResource::release();
                        mpAttributeRequest[index] = nullptr;
                    }
                }
                mpAttributeRequest[index] = pReq;
                mpAttributeRequest[index]->cResource::addRef();
            }
        }
    }
}

__attribute__((weak)) void uSoundMotionSe::setRequestNum() {
}

void uSoundMotionSe::setRequest(rSoundRequest* pReq, u32 type) {
    if (type <= 15u) {
        if (pReq != mpRequest[type]) {
            if (mpRequest[type] != nullptr) {
                mpRequest[type]->cResource::release();
                mpRequest[type] = nullptr;
            }
            mpRequest[type] = pReq;
            if (pReq != nullptr) {
                pReq->addRef();
            }
            mRequestAllow[type] = true;
        }
    }
}

rSoundRequest* uSoundMotionSe::getRequest(u32 type) {
    if (type <= 15u) {
        return mpRequest[type];
    } else {
        return nullptr;
    }
}

static auto ddon_emit_0x01b23380 __attribute__((used)) = &uSoundMotionSe::getRequestNum;

void uSoundMotionSe::setStreamRequest(rSoundStreamRequest* pReq) {
    if (pReq == mpStreamRequest) {
        return;
    }
    if (mpStreamRequest != nullptr) {
        mpStreamRequest->release();
        mpStreamRequest = nullptr;
    }
    if (pReq == nullptr) {
        return;
    }
    mpStreamRequest = pReq;
    pReq->addRef();
}

rSoundStreamRequest* uSoundMotionSe::getStreamRequest() {
    return mpStreamRequest;
}

void uSoundMotionSe::setMotionSeCallFlag(u32 index, bool flag) {
    if (index <= 15u) {
        mRequestAllow[index] = flag;
    }
}

__attribute__((weak)) void uSoundMotionSe::requestMotionSebyWork(u16 work, u8 motType) {
    DDON_STUB("uSoundMotionSe::requestMotionSebyWork")
    /* stub */
}

static auto ddon_emit_0x01b23360 __attribute__((used)) = &uSoundMotionSe::getAttributeRequestNum;

__attribute__((weak)) u32 uSoundMotionSe::checkDeepWater(sCollision::TriangleInfo& info) {
    DDON_STUB("uSoundMotionSe::checkDeepWater")
    return {};
}

void uSoundMotionSe::requestSe(rSoundRequest* pRequest, u32 reqNo, MtObject* thisId) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRequest, reqNo, thisId);
}

void uSoundMotionSe::requestSe(rSoundRequest* pRequest, u32 reqNo, MtObject* thisId, MtVector3& pos) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRequest, reqNo, thisId, pos);
}

void uSoundMotionSe::requestSe(rSoundRequest* pRequest, u32 reqNo, MtObject* thisId, MtVector3& pos, MtQuaternion& quaternion) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRequest, reqNo, thisId, pos, quaternion);
}

void uSoundMotionSe::requestSe(rSoundRequest* pRequest, u32 reqNo, MtObject* thisId, uCoord* pCoord, s32 jointId) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRequest, reqNo, thisId, pCoord, jointId);
}

void uSoundMotionSe::requestStream(rSoundStreamRequest* pRequest, u32 reqNo, u32 thisId) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestStream(pRequest, reqNo, thisId, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
}

void uSoundMotionSe::requestStream(rSoundStreamRequest* pRequest, u32 reqNo, u32 thisId, MtVector3& pos) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestStream(pRequest, reqNo, thisId, pos, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
}

void uSoundMotionSe::requestStream(rSoundStreamRequest* pRequest, u32 reqNo, u32 thisId, MtVector3& pos, MtQuaternion& quaternion) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestStream(pRequest, reqNo, thisId, pos, quaternion, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
}

void uSoundMotionSe::requestStream(rSoundStreamRequest* pRequest, u32 reqNo, u32 thisId, uCoord* pCoord, s32 jointId) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestStream(pRequest, reqNo, thisId, pCoord, jointId, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
}

void uSoundMotionSe::requestSe(cResource* pRequest, u32 reqNo, u32 thisId) {
    // Approximate from the ELF
    if ((sSound::mpInstance) != nullptr) {
        if (pRequest != nullptr) {
            const MtDTI& t0 = pRequest->getDTI();
            MT_CTSTR v0_1 = rSoundRequest::DTI.mName;
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_1 != v0_0->mName) {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(static_cast<rSoundRequest*>(pRequest), reqNo, thisId, 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                    return;
                }
            }
            const MtDTI& t1 = pRequest->getDTI();
            MT_CTSTR v2_1 = rSoundStreamRequest::DTI.mName;
            for (const MtDTI* v2_0 = &t1;;) {
                if (v2_1 == v2_0->mName) {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestStream(static_cast<rSoundStreamRequest*>(pRequest), reqNo, thisId, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                    return;
                } else {
                    if (v2_0->mpParent != nullptr) {
                        v2_0 = v2_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

void uSoundMotionSe::requestSe(cResource* pRequest, u32 reqNo, u32 thisId, MtVector3& pos) {
    // Approximate from the ELF
    if ((sSound::mpInstance) != nullptr) {
        if (pRequest != nullptr) {
            const MtDTI& t0 = pRequest->getDTI();
            MT_CTSTR v0_1 = rSoundRequest::DTI.mName;
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_1 != v0_0->mName) {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(static_cast<rSoundRequest*>(pRequest), reqNo, thisId, pos, 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                    return;
                }
            }
            const MtDTI& t1 = pRequest->getDTI();
            MT_CTSTR v2_1 = rSoundStreamRequest::DTI.mName;
            for (const MtDTI* v2_0 = &t1;;) {
                if (v2_1 != v2_0->mName) {
                    if (v2_0->mpParent != nullptr) {
                        v2_0 = v2_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestStream(static_cast<rSoundStreamRequest*>(pRequest), reqNo, thisId, pos, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                    return;
                }
            }
        }
    }
}

__attribute__((weak)) void uSoundMotionSe::requestSe(cResource* pRequest, u32 reqNo, u32 thisId, MtVector3& pos, MtQuaternion& quaternion) {
    DDON_STUB("uSoundMotionSe::requestSe")
    /* stub */
}

__attribute__((weak)) void uSoundMotionSe::requestSe(cResource* pRequest, u32 reqNo, u32 thisId, uCoord* pCoord, s32 jointId) {
    DDON_STUB("uSoundMotionSe::requestSe")
    /* stub */
}

void uSoundMotionSe::setMotSeSeqPageNo(u8 pageNo) {
    if (pageNo <= 31) {
        mMotSeSeqPageNo = pageNo;
    } else {
        mMotSeSeqPageNo = 31;
    }
}

u8 uSoundMotionSe::getMotSeSeqPageNo() {
    return mMotSeSeqPageNo;
}

void uSoundMotionSe::setMotSeSeqStartIndex(u8 startIndex) {
    if (startIndex <= 32) {
        mMotSeSeqStartIndex = startIndex;
    } else {
        mMotSeSeqStartIndex = 32;
    }
}

u8 uSoundMotionSe::getMotSeSeqStartIndex() {
    return mMotSeSeqStartIndex;
}

void uSoundMotionSe::setMotSeSeqNum(u8 seqNum) {
    if (seqNum <= 32) {
        mMotSeSeqNum = seqNum;
    } else {
        mMotSeSeqNum = 32;
    }
}

u8 uSoundMotionSe::getMotSeSeqNum() {
    return mMotSeSeqNum;
}

s16 uSoundMotionSe::getReqNo(rSoundMotionSe::cSoundMotionSeData::MOTION_SE_DATA* pMotionSeData) {
    // Approximate from the ELF
    if (pMotionSeData != nullptr) {
        return static_cast<s16>(static_cast<unsigned short>(getReqId(pMotionSeData)));
    } else {
        return -1;
    }
}

__attribute__((weak)) u32 uSoundMotionSe::findIntersection(MtLineSegment& lineSegment) {
    DDON_STUB("uSoundMotionSe::findIntersection")
    return {};
}

u32 uSoundMotionSe::getAttributeID() {
    return 0;
}

u32 uSoundMotionSe::getAttributeIDNoUseFindIntersect() {
    return 0;
}

u32 uSoundMotionSe::getAttributeResourceIndex(u32 attributeID) {
    return 0;
}

void uSoundMotionSe::setSePositionOffset(rSoundRequest* pRequest, const u32 reqNo, const u32 thisId, const MtVector3& offset, bool isLink) {
    sSound::getInstance()->setSePositionOffset(pRequest, reqNo, thisId, offset, isLink);
}

void uSoundMotionSe::setStreamPositionOffset(rSoundStreamRequest* pRequest, const u32 reqNo, const u32 thisId, const MtVector3& offset, bool isLink) {
    sSound::getInstance()->setStreamPositionOffset(pRequest, reqNo, thisId, offset, isLink);
}

__attribute__((weak)) void uSoundMotionSe::moveMotionSe() {
    DDON_STUB("uSoundMotionSe::moveMotionSe")
    /* stub */
}

__attribute__((weak)) void uSoundMotionSe::updateMotSeq() {
    DDON_STUB("uSoundMotionSe::updateMotSeq")
    /* stub */
}

__attribute__((weak)) void uSoundMotionSe::requestMotionSe(rSoundMotionSe::cSoundMotionSeData::MOTION_SE_DATA* pMotionSeData, u32 reqNo, s32 jointNo) {
    DDON_STUB("uSoundMotionSe::requestMotionSe")
    /* stub */
}

__attribute__((weak)) void uSoundMotionSe::requestAttributeSe(rSoundMotionSe::cSoundMotionSeData::MOTION_SE_DATA* pMotSeData, s32 jointID) {
    DDON_STUB("uSoundMotionSe::requestAttributeSe")
    /* stub */
}

__attribute__((weak)) u32 uSoundMotionSe::getReqId(rSoundMotionSe::cSoundMotionSeData::MOTION_SE_DATA* p) {
    DDON_STUB("uSoundMotionSe::getReqId")
    return {};
}

alignas(4) unsigned char uSoundMotionSe_mMotSpdTbl_bytes[120] __asm__("_ZN14uSoundMotionSe10mMotSpdTblE") = {0xcd, 0xcc, 0x4c, 0x3e, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0xcd, 0xcc, 0x4c, 0x3e, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0xcd, 0xcc, 0x4c, 0x3e, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0xcd, 0xcc, 0x4c, 0x3e, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0xcd, 0xcc, 0x4c, 0x3e, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0xcd, 0xcc, 0x4c, 0x3e, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0xcd, 0xcc, 0x4c, 0x3e, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0xcd, 0xcc, 0x4c, 0x3e, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0xcd, 0xcc, 0x4c, 0x3e, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0xcd, 0xcc, 0x4c, 0x3e, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0x3f};

inline uSoundMotionSe::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSoundMotionSe::MyDTI uSoundMotionSe::DTI("uSoundMotionSe", &::cUnit::DTI, 376ul, 0u, 0u);

__attribute__((weak)) MtObject* uSoundMotionSe::MyDTI::newInstance() const {
    DDON_STUB("uSoundMotionSe::MyDTI::newInstance")
    return nullptr;
}

