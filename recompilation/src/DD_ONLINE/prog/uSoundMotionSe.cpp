// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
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

alignas(4) unsigned char uSoundMotionSe_mMotSpdTbl_bytes[120] __asm__("_ZN14uSoundMotionSe10mMotSpdTblE") = {0xcd, 0xcc, 0x4c, 0x3e, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0xcd, 0xcc, 0x4c, 0x3e, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0xcd, 0xcc, 0x4c, 0x3e, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0xcd, 0xcc, 0x4c, 0x3e, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0xcd, 0xcc, 0x4c, 0x3e, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0xcd, 0xcc, 0x4c, 0x3e, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0xcd, 0xcc, 0x4c, 0x3e, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0xcd, 0xcc, 0x4c, 0x3e, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0xcd, 0xcc, 0x4c, 0x3e, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0xcd, 0xcc, 0x4c, 0x3e, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0x3f};

inline uSoundMotionSe::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSoundMotionSe::MyDTI uSoundMotionSe::DTI("uSoundMotionSe", &::cUnit::DTI, 376ul, 0u, 0u);

MtObject* uSoundMotionSe::MyDTI::newInstance() const {
    return new (16u) uSoundMotionSe;
}

uSoundMotionSe::uSoundMotionSe() {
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

static auto ddon_emit_0x01b23360 __attribute__((used)) = &uSoundMotionSe::getAttributeRequestNum;

uSoundMotionSe::~uSoundMotionSe() {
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

static auto ddon_emit_0x01b23370 __attribute__((used)) = &uSoundMotionSe::getMotionSe;

static auto ddon_emit_0x01b23380 __attribute__((used)) = &uSoundMotionSe::getRequestNum;

void uSoundMotionSe::setRequestNum() {
}

static auto ddon_emit_0x01b233a0 __attribute__((used)) = &uSoundMotionSe::getAttributeSe;

static auto ddon_emit_0x01b233b0 __attribute__((used)) = &uSoundMotionSe::getAttributeRequest;

MtUI* uSoundMotionSe::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uSoundMotionSe::move() {
    updateMotSeq();
    moveMotionSe();
}

__attribute__((weak)) void uSoundMotionSe::updateMotSeq() {
    DDON_STUB("uSoundMotionSe::updateMotSeq")
    /* stub */
}

void uSoundMotionSe::moveMotionSe() {
    UpdatePtr(&mpTarModel);
    if (mpTarModel == nullptr || mpMotionSe == nullptr) {
        return;
    }
    u32 motSeSeqEndIndex = mMotSeSeqStartIndex + mMotSeSeqNum - 1;
    if (static_cast<s32>(motSeSeqEndIndex) > 31) {
        motSeSeqEndIndex = 31;
    }
    if (static_cast<s32>(motSeSeqEndIndex) > 0) {
        for (u8 ctr = 0; ctr < 8; ctr++) {
            if (mMotType & (1 << ctr)) {
                u32 tempSeq = mMotSeqTri[ctr] & ~mFilterSeq;
                for (u32 i = mMotSeSeqStartIndex; i <= motSeSeqEndIndex; i++) {
                    u32 seq = 1 << i;
                    if (tempSeq & seq) {
                        u16 work = mpTarModel->getSequenceWork(mMotSeSeqPageNo, i, static_cast<MOT_TYPE>(ctr));
                        u8 motType = ctr;
                        requestMotionSebyWork(work, motType);
                    }
                }
            }
        }
    }
}

void uSoundMotionSe::requestMotionSebyWork(u16 work, u8 motType) {
    if (mpMotionSe == nullptr) {
        return;
    }
    rSoundMotionSe::cSoundMotionSeData* pMotionSe = mpMotionSe->getMotionSeDataFromUniqueID(work);
    if (pMotionSe == nullptr) {
        return;
    }
    rSoundMotionSe::cSoundMotionSeData::MOTION_SE_DATA* pMotionSeData = pMotionSe->getData();
    s32 jointNo = pMotionSeData->mSeJointID;
    const s16 reqNo = getReqNo(pMotionSeData);
    uModel::Motion* pMotion = mpTarModel->getMotion(static_cast<MOT_TYPE>(motType));
    uModel::Joint* p_Joint = mpTarModel->getJointFromNo(static_cast<u8>(jointNo));
    if (p_Joint != nullptr && (pMotion->getAttr() & 0x100) != 0) {
        const u32 symmetryIndex = p_Joint->getSymmetryIndex();
        if (symmetryIndex != 255) {
            jointNo = mpTarModel->mJoint[symmetryIndex].getNo();
        }
    }
    if (pMotionSeData->mAttributeSeFlag) {
        requestAttributeSe(pMotionSeData, jointNo);
    } else {
        requestMotionSe(pMotionSeData, reqNo, jointNo);
    }
}

__attribute__((weak)) void uSoundMotionSe::requestAttributeSe(rSoundMotionSe::cSoundMotionSeData::MOTION_SE_DATA* pMotSeData, s32 jointID) {
    DDON_STUB("uSoundMotionSe::requestAttributeSe")
    /* stub */
}

__attribute__((weak)) void uSoundMotionSe::requestMotionSe(rSoundMotionSe::cSoundMotionSeData::MOTION_SE_DATA* pMotionSeData, u32 reqNo, s32 jointNo) {
    DDON_STUB("uSoundMotionSe::requestMotionSe")
    /* stub */
}

u32 uSoundMotionSe::getReqId(rSoundMotionSe::cSoundMotionSeData::MOTION_SE_DATA* p) {
    u32 reqId = 0;
    if (p == nullptr) {
        return reqId;
    }
    if (p->mFreeArea[0] == 0 && p->mFreeArea[1] == 0) {
        return p->mSeReqNo_1;
    }
    if (mpTarModel == nullptr) {
        return reqId;
    }
    if (p->mFreeArea[1] != 0) {
        if (mpTarModel->isKindOf(uHuman::DTI)) {
            if (static_cast<uHuman*>(mpTarModel)->isMyPlayer()) {
                reqId = p->mSeReqNo_1;
            } else {
                reqId = p->mSeReqNo_2;
            }
        } else {
            reqId = p->mSeReqNo_1;
        }
    } else {
        f32 motSpd = mpTarModel->getMotion(MOT_BASE)->getSpeed();
        u32 index = 0;
        if (p->mFreeArea[0] != 0) {
            index = p->mFreeArea[0] < 10 ? p->mFreeArea[0] : 0;
            if (motSpd < mMotSpdTbl[index].reqSpdMin) {
                reqId = 0;
            } else if (motSpd >= mMotSpdTbl[index].reqSpdMin && motSpd < mMotSpdTbl[index].reqSpdMiddle) {
                reqId = p->mSeReqNo_1;
            } else if (motSpd >= mMotSpdTbl[index].reqSpdMiddle && motSpd < mMotSpdTbl[index].reqSpdMax) {
                reqId = p->mSeReqNo_2;
            } else {
                reqId = p->mSeReqNo_3;
            }
        } else {
            reqId = p->mSeReqNo_1;
        }
    }
    return reqId;
}

u32 uSoundMotionSe::checkDeepWater(sCollision::TriangleInfo& info) {
    static const u32 jointTbl[2] = {14, 18};
    u32 attributeResIndex = static_cast<sSoundExt*>(sSound::getInstance())->getSoundAttSeIndex(&info);
    for (u32 i = 0; i < 2; i++) {
        sCollision::TriangleInfo Triangle;
        uModel::Joint* pJnt = mpTarModel->getJointFromNo(jointTbl[i]);
        if (pJnt) {
            MtVector3 waterJudgePos(pJnt->mWmat.m[3]);
            MtVector3 hitPos(info.hit_pos);
            if (hitPos.y > waterJudgePos.y) {
                switch (attributeResIndex) {
                case rSoundAttributeSe::ATTR_TYPE_BOG:
                    return rSoundAttributeSe::ATTR_TYPE_DEEPBOG;
                case rSoundAttributeSe::ATTR_TYPE_WATER:
                    return rSoundAttributeSe::ATTR_TYPE_DEEPWATER;
                case rSoundAttributeSe::ATTR_TYPE_MAGICSPA:
                    return rSoundAttributeSe::ATTR_TYPE_DEEPMAGICSPA;
                case rSoundAttributeSe::ATTR_TYPE_POISONBOG:
                    return rSoundAttributeSe::ATTR_TYPE_DEEPPOISONBOG;
                case rSoundAttributeSe::ATTR_TYPE_TAR:
                    return rSoundAttributeSe::ATTR_TYPE_DEEPTAR;
                }
            }
        }
    }
    return attributeResIndex;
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

void uSoundMotionSe::requestSe(cResource* pRequest, u32 reqNo, u32 thisId, MtVector3& pos, MtQuaternion& quaternion) {
    if (sSound::getInstance() != nullptr && pRequest != nullptr) {
        if (pRequest->isKindOf(rSoundRequest::DTI)) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSe(static_cast<rSoundRequest*>(pRequest), reqNo, thisId, pos, quaternion, 0, nullptr, nullptr);
        } else if (pRequest->isKindOf(rSoundStreamRequest::DTI)) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestStream(static_cast<rSoundStreamRequest*>(pRequest), reqNo, thisId, pos, quaternion, nullptr, nullptr);
        }
    }
}

void uSoundMotionSe::requestSe(cResource* pRequest, u32 reqNo, u32 thisId, uCoord* pCoord, s32 jointId) {
    if (sSound::getInstance() != nullptr && pRequest != nullptr) {
        if (pRequest->isKindOf(rSoundRequest::DTI)) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSe(static_cast<rSoundRequest*>(pRequest), reqNo, thisId, pCoord, jointId, 0, nullptr, nullptr);
        } else if (pRequest->isKindOf(rSoundStreamRequest::DTI)) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestStream(static_cast<rSoundStreamRequest*>(pRequest), reqNo, thisId, pCoord, jointId, nullptr, nullptr);
        }
    }
}

void uSoundMotionSe::setMotSeSeqPageNo(u8 pageNo) {
    if (pageNo <= 31) {
        mMotSeSeqPageNo = pageNo;
    } else {
        mMotSeSeqPageNo = 31;
    }
}

void uSoundMotionSe::setMotSeSeqStartIndex(u8 startIndex) {
    if (startIndex <= 32) {
        mMotSeSeqStartIndex = startIndex;
    } else {
        mMotSeSeqStartIndex = 32;
    }
}

void uSoundMotionSe::setMotSeSeqNum(u8 seqNum) {
    if (seqNum <= 32) {
        mMotSeSeqNum = seqNum;
    } else {
        mMotSeSeqNum = 32;
    }
}

void uSoundMotionSe::setMotionSeCallFlag(u32 index, bool flag) {
    if (index <= 15u) {
        mRequestAllow[index] = flag;
    }
}

s16 uSoundMotionSe::getReqNo(rSoundMotionSe::cSoundMotionSeData::MOTION_SE_DATA* pMotionSeData) {
    if (pMotionSeData != nullptr) {
        return static_cast<s16>(static_cast<unsigned short>(getReqId(pMotionSeData)));
    } else {
        return -1;
    }
}

u32 uSoundMotionSe::findIntersection(MtLineSegment& lineSegment) {
    sCollision::TriangleInfo triangle;
    sCollision::Param hitParam(0x7FFFFFFF, 0x3FFFFFFF, nullptr, 0, 10, nullptr, true, 1, 0, true);
    hitParam.type = 0x7FFFFFFF;
    hitParam.filter = 0xFFFFFFFF;
    return sCollision::getInstance()->findIntersection(lineSegment, false, &triangle, hitParam);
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

const MtDTI& uSoundMotionSe::getDTI() const {
    return uSoundMotionSe::DTI;
}

u8 uSoundMotionSe::getMotSeSeqPageNo() {
    return mMotSeSeqPageNo;
}

u8 uSoundMotionSe::getMotSeSeqStartIndex() {
    return mMotSeSeqStartIndex;
}

u8 uSoundMotionSe::getMotSeSeqNum() {
    return mMotSeSeqNum;
}

