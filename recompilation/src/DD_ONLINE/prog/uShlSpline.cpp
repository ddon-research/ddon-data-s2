// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "uShlSpline.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cUnit.h"
#include "cpShlShotCtrl.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rCollisionHeightField.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "sEffectExt.h"
#include "../../XFramework/uCoord.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uShlSpline::MyDTI::newInstance() const {
    return new (16u) uShlSpline;
}

MtObject* cShlParamSpline::MyDTI::newInstance() const {
    return new (16u) cShlParamSpline;
}

MtObject* cShlParamSpline::cSplineShlNodeParam::MyDTI::newInstance() const {
    return new (16u) cShlParamSpline::cSplineShlNodeParam;
}

void* cShlParamSpline::cSplineShlNodeParam::operator new(size_t sz, u32 align) {
    return cShlParamSpline::cSplineShlNodeParam::getAllocator()->memAlloc(sz, align, cShlParamSpline::cSplineShlNodeParam::DTI.getID());
}

void cShlParamSpline::cSplineShlNodeParam::operator delete(void* p_addr) {
    cShlParamSpline::cSplineShlNodeParam::getAllocator()->memFree(p_addr);
}

uShlSpline::uShlSpline() {
    mSpeedZ = 0.0f;
    mSpeedAccel = 0.0f;
    mSpeedMax = 0.0f;
    mDistance = 0.0f;
    mIsGoal = false;
    mIsFirst = false;
    mEndTimer = 0.0f;
    mTopReduce = 0.0f;
    mOldMat = MtMatrix::Identity;
    mOldPos = MtVector3::Zero;
    mSpline.init();
}

uShlSpline::~uShlSpline() {
}

__attribute__((weak)) void uShlSpline::setup() {
    DDON_STUB("uShlSpline::setup")
    /* stub */
}

void uShlSpline::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uShlBase::applyWorldOffset(offset, absolute_offset);
    mOldPos.x = offset.x + mOldPos.x;
    mOldPos.y = offset.y + mOldPos.y;
    mOldPos.z = offset.z + mOldPos.z;
}

void uShlSpline::initSub() {
}

void uShlSpline::updateSub() {
    if (isDie()) {
        requestKill();
        return;
    }
    movePos();
    checkScr();
    if ((getShlParam()->shlOptionSpline & cShlParamSpline::SO_TURN_MOVE_VEC) != 0) {
        MtVector3 vec = mPos - mOldPos;
        u32 indexUp = getMatIndexUp(getShlParam()->getShlAxis());
        u32 indexSub = indexUp;
        setAngle(vec, MtVector3(mMoveMat.m[indexUp]), MtVector3(mMoveMat.m[indexSub]), getShlParam()->getShlAxis());
    }
    mShlMoveDir = getWorldMatrix(-1).m[2];
}

bool uShlSpline::isDie() {
    u32 flag = getShlParam()->dieFlag;
    if ((flag & 2) != 0 && (mHitResultFlag & HIT_RESULT_OBJ) != 0) {
        if ((getShlParam()->shlOptionSpline & cShlParamSpline::SO_HIT_SHL_OBJ_HIT) != 0) {
            if (getShlParam()->hitShlNo >= 0) {
                createNextShl(getShlParam()->hitShlNo, 0, false);
            }
        }
        return true;
    }
    if ((flag & 0x20) != 0 && (mHitResultFlag & HIT_RESULT_GUARD) != 0) {
        if (getShlParam()->hitShlNo >= 0) {
            createNextShl(getShlParam()->hitShlNo, 0, false);
        }
        return true;
    }
    if ((mHitResultFlag & HIT_RESULT_SCR) != 0) {
        setScrHitEfct(mPos, 1.0f);
        requestSE(getShlParam()->seNoScrHit, mPos);
        if ((getShlParam()->shlOptionSpline & cShlParamSpline::SO_HIT_SHL_FLOOR_HIT) != 0) {
            s32 shlNo = getShlParam()->hitShlNo;
            if (getShlParam()->floorHitShlNo >= 0) {
                shlNo = getShlParam()->floorHitShlNo;
            }
            if (shlNo >= 0) {
                createNextShl(shlNo, 0, false);
            }
        }
        return true;
    }
    if ((flag & 8) != 0 && mpEfcHandle == nullptr) {
        return true;
    }
    return false;
}

void uShlSpline::checkScr() {
    if (getShlParam()->dieFlag & 4) {
        MtVector3 vec = mPos - mOldPos;
        bool isCheck = true;
        if (isCheck && vec.lengthSq() > FLT_EPSILON) {
            sCollision::TriangleInfo info;
            if (isCollisionWall(info, mPos, mOldPos, nullptr)) {
                mHitResultFlag = HIT_RESULT_SCR;
                MtVector3 newPos = MtVector3(info.hit_plane.normal) + info.hit_pos;
                mOldPos += newPos - mPos;
                mPos = mHitPos = newPos;
                mHitNormal = info.hit_plane.normal;
                if (info.getAttribute() & sCollisionExt::SCR_FILTER_PAWNTHROUGH) {
                    if (mLandMaterialFlag & 2) {
                        mHitResultFlag |= HIT_RESULT_WATER;
                    }
                }
            }
        }
    }
}

void uShlSpline::setScrHitEfct(const MtVector3& pos, f32 scale) {
    if (mprEpv != nullptr && getShlParam()->epvNoScrHit >= 0) {
        sEffectExt::EfcParam param;
        param.setPos(pos);
        param.setScale(scale);
        switch (getShlParam()->scrHitEfType) {
            case cShlParamBase::HIT_MARK_TYPE_INV_MOVE:
                param.setDir(MtVector3::AxisY, 6u);
                break;
            case cShlParamBase::HIT_MARK_TYPE_AXIS_Y:
                param.setDir(MtVector3::AxisY, 6u);
                break;
            case cShlParamBase::HIT_MARK_TYPE_HIT_NORMAL:
                param.setDir(mHitNormal, 6u);
                break;
            case cShlParamBase::HIT_MARK_TYPE_LAND_NORMAL_MOVE: {
                MtMatrix mat;
                if (nDDOMath::calcRotateVectorYZ(mat, mHitNormal, mShlMoveDir, MtVector3::AxisZ, MtVector3::Zero)) {
                    MtVector3 vec = mat.eulerAngleZXY();
                    vec.x *= 57.2957763671875f;
                    vec.y *= 57.2957763671875f;
                    vec.z *= 57.2957763671875f;
                    param.setAngle(vec);
                }
                break;
            }
        }
        param.setMaterialFlag(mMaterialFlag);
        setEffect(getShlParam()->epvNoScrHit, param);
    }
}

void uShlSpline::movePos() {
    f32 deltatime = getDeltaTime();
    if ((getShlParam()->shlOptionSpline & cShlParamSpline::SO_SHL_END_STOP) != 0 && deltatime > 1.0f) {
        deltatime = 1.0f;
    }
    if (!mIsGoal) {
        f32 maxDistance = mSpline.getMaxDistance();
        if (maxDistance == 0.0f) {
            requestKill();
            return;
        }
        f32 rate = mDistance / maxDistance;
        if (rate >= 1.0f) {
            if ((getShlParam()->shlOptionSpline & cShlParamSpline::SO_SHL_SPLINE_LOOP) != 0) {
                mDistance -= maxDistance;
                mDistance = 0.0f > mDistance ? 0.0f : mDistance;
                rate = mDistance / maxDistance;
            } else {
                if ((getShlParam()->dieFlag & 0x10u) != 0) {
                    requestKill();
                } else {
                    mIsGoal = true;
                }
                rate = 1.0f;
            }
        }
        MtVector3 pos = mSpline.getPosition(rate);
        if ((getShlParam()->shlOptionSpline & cShlParamSpline::SO_SHL_FOLLOW_ME) != 0 && mpOwner != nullptr) {
            MtVector3 nowTargetPos = pos.transform(mpOwner->getWorldMatrix(-1));
            MtVector3 nowPos = getWorldPos();
            if (!mIsFirst) {
                f32 addrate = getShlParam()->mhokan;
                if (addrate != 0.0f) {
                    addrate = 1.0f / addrate;
                } else {
                    addrate = 1.0f;
                }
                MtVector3 temp = (nowTargetPos - nowPos) * addrate;
                if (temp.length() > 1.1920929e-07f) {
                    nowPos += temp;
                }
            } else {
                nowPos = nowTargetPos;
                mIsFirst = false;
            }
            setPos(nowPos);
        } else {
            setPos(pos);
        }
    } else {
        f32 endTime = getShlParam()->followTime;
        if (endTime > mEndTimer) {
            if (mMoveVelocity.length() > 0.001f && (getShlParam()->shlOptionSpline & cShlParamSpline::SO_SHL_END_STOP) == 0) {
                MtVector3 moveVec = mMoveVelocity.normalizeFast();
                MtVector3 pos = getPos();
                pos += moveVec * (mSpeedZ * deltatime);
                setPos(pos);
            }
        } else {
            requestKill();
        }
        mEndTimer += deltatime;
    }
    if ((getShlParam()->shlOptionSpline & cShlParamSpline::SO_SHL_TOP_SLOW) != 0 && mSpline.getMaxDistance() * 0.5f > mDistance) {
        mSpeedZ -= mTopReduce * deltatime;
        if (mSpeedZ < getShlParam()->topSpeed) {
            mSpeedZ = getShlParam()->topSpeed;
        }
        if (mSpeedZ <= 1.1920929e-07f) {
            mSpeedZ = 1.0f;
        }
    } else {
        mSpeedZ += mSpeedAccel * deltatime;
        if (mSpeedZ > mSpeedMax) {
            mSpeedZ = mSpeedMax;
        }
    }
    mDistance += mSpeedZ * deltatime;
}

void cShlParamSpline::createProperty(MtPropertyList& s) {
    this->cShlParamBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "spd", &spd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "spdMax", &spdMax, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "spdAccel", &spdAccel, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "topSpeed", &topSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "offset", &offset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "offsetRnd", &offsetRnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "dieFlag", &dieFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "followTime", &followTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hitShlNo", &hitShlNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "floorHitShlNo", &floorHitShlNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shlOptionSpline", &shlOptionSpline, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "parabolaHeight", &parabolaHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isValidLimit", &isValidLimit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "limitDist", &limitDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "limitAngle", &limitAngle, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isUpValidLimit", &isUpValidLimit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "limitUpAngle", &limitUpAngle, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mhokan", &mhokan, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParabolaXAng", &mParabolaXAng, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "nodeList", static_cast<MtObject*>(&nodeList), 0u, 0u);
}

void cShlParamSpline::createPropertyEffect(MtPropertyList& s) {
    this->cShlParamBase::createPropertyEffect(s);
    s << MtProperty(static_cast<MtObject*>(this), "epvNoScrHit", &epvNoScrHit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "scrHitEfType", reinterpret_cast<s32*>(&scrHitEfType), 0u, 0u);
}

void cShlParamSpline::createPropertySE(MtPropertyList& s) {
    this->cShlParamBase::createPropertySE(s);
    s << MtProperty(static_cast<MtObject*>(this), "seNoScrHit", &seNoScrHit, 0u, 0u);
}

cShlParamSpline::~cShlParamSpline() {
    for (u32 i = 0; i < nodeList.mLength; i++) {
        delete nodeList.mpArray[i];
    }
    if (nodeList.mpArray != nullptr) {
        ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(nodeList.mpArray));
    }
    nodeList.mpArray = nullptr;
    nodeList.mBufsiz = 0;
    nodeList.mLength = 0;
}

const MtDTI& cShlParamSpline::getDTI() const {
    return cShlParamSpline::DTI;
}

MtDTI& cShlParamSpline::getShlDTI() const {
    return uShlSpline::DTI;
}

void cShlParamSpline::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    const cShlParamSpline* pParam = static_cast<const cShlParamSpline*>(pParamBase);
    spd = pParam->spd;
    spdMax = pParam->spdMax;
    spdAccel = pParam->spdAccel;
    topSpeed = pParam->topSpeed;
    isValidLimit = pParam->isValidLimit;
    limitDist = pParam->limitDist;
    limitAngle = pParam->limitAngle;
    isUpValidLimit = pParam->isUpValidLimit;
    limitUpAngle = pParam->limitUpAngle;
    followTime = pParam->followTime;
    parabolaHeight = pParam->parabolaHeight;
    dieFlag = pParam->dieFlag;
    hitShlNo = pParam->hitShlNo;
    floorHitShlNo = pParam->floorHitShlNo;
    shlOptionSpline = pParam->shlOptionSpline;
    epvNoScrHit = pParam->epvNoScrHit;
    scrHitEfType = pParam->scrHitEfType;
    seNoScrHit = pParam->seNoScrHit;
    mhokan = pParam->mhokan;
    offset.x = pParam->offset.x;
    offset.y = pParam->offset.y;
    offset.z = pParam->offset.z;
    offset.pad_ = 0.0f;
    offsetRnd.x = pParam->offsetRnd.x;
    offsetRnd.y = pParam->offsetRnd.y;
    offsetRnd.z = pParam->offsetRnd.z;
    offsetRnd.pad_ = 0.0f;
    mParabolaXAng = pParam->mParabolaXAng;
    if (nodeList.mLength != 0) {
        u32 v0_0 = nodeList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (nodeList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete nodeList.mpArray[i0_3];
                v1_0 = nodeList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (nodeList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(nodeList.mpArray));
    }
    nodeList.mpArray = nullptr;
    nodeList.mBufsiz = 0;
    nodeList.mLength = 0;
    addnodeList(pParam);
}

__attribute__((weak)) void cShlParamSpline::addnodeList(const cShlParamSpline* pParam) {
    DDON_STUB("cShlParamSpline::addnodeList")
    /* stub */
}

const MtDTI& uShlSpline::getDTI() const {
    return uShlSpline::DTI;
}

void cShlParamSpline::cSplineShlNodeParam::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mOffset", &mOffset, 0u, 0u);
}

const MtDTI& cShlParamSpline::cSplineShlNodeParam::getDTI() const {
    return cShlParamSpline::cSplineShlNodeParam::DTI;
}

inline uShlSpline::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlSpline::MyDTI uShlSpline::DTI("uShlSpline", &::uShlBase::DTI, 11456ul, 0u, 0u);

inline cShlParamSpline::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamSpline::MyDTI cShlParamSpline::DTI("cShlParamSpline", &::cShlParamBase::DTI, 512ul, 0u, 0u);

inline cShlParamSpline::cSplineShlNodeParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamSpline::cSplineShlNodeParam::MyDTI cShlParamSpline::cSplineShlNodeParam::DTI("cShlParamSpline::cSplineShlNodeParam", &::MtObject::DTI, 32ul, 0u, 0u);

