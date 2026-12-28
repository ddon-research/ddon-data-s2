// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlMeteo.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtEaseCurve.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cEfcHandle.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "../../XFramework/cUnit.h"
#include "cpShlShotCtrl.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rCollisionHeightField.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sShlManager.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uShlBase.h"
#include "uShlGenerator.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cShlParamMeteo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamMeteo::DTI)->memFree(p_addr);
}

MtObject* uShlMeteoCtrl::MyDTI::newInstance() const {
    return new (16u) uShlMeteoCtrl;
}

MtObject* cShlParamMeteoCtrl::MyDTI::newInstance() const {
    return new (16u) cShlParamMeteoCtrl;
}

MtObject* uShlMeteo::MyDTI::newInstance() const {
    return new (16u) uShlMeteo;
}

MtObject* cShlParamMeteo::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cShlParamMeteo::DTI)->memAlloc(sizeof(cShlParamMeteo), 16u, cShlParamMeteo::DTI.getID())) cShlParamMeteo;
}

uShlMeteoCtrl::~uShlMeteoCtrl() {
}

void uShlMeteoCtrl::setup() {
    this->uShlGenerator::setup();
}

void uShlMeteoCtrl::updatePtr() {
    this->uShlBase::updatePtr();
}

void uShlMeteoCtrl::updateEfcHandle() {
    this->uShlBase::updateEfcHandle();
}

void uShlMeteoCtrl::updateSub() {
    this->uShlGenerator::updateSub();
}

void uShlMeteoCtrl::kill() {
    this->uShlBase::kill();
}

void uShlMeteoCtrl::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uShlBase::applyWorldOffset(offset, absolute_offset);
    mMeteoCenter.x = offset.x + mMeteoCenter.x;
    mMeteoCenter.y = offset.y + mMeteoCenter.y;
    mMeteoCenter.z = offset.z + mMeteoCenter.z;
}

__attribute__((weak)) void uShlMeteoCtrl::setShl(u32 shlNo, const MtVector3& offset, f32 degX, f32 degY) {
    DDON_STUB("uShlMeteoCtrl::setShl")
    /* stub */
}

void cShlParamMeteoCtrl::createProperty(MtPropertyList& s) {
    this->cShlParamGenerator::createProperty(s);
}

void cShlParamMeteoCtrl::createPropertyEffect(MtPropertyList& s) {
    this->cShlParamGenerator::createPropertyEffect(s);
}

void cShlParamMeteoCtrl::createPropertySE(MtPropertyList& s) {
    this->cShlParamBase::createPropertySE(s);
}

uShlMeteo::~uShlMeteo() {
}

void uShlMeteo::setup() {
    uShlBase::setup();
    MtVector3 vec(mShlMoveDir);
    vec.setLength(getShlParam()->distance);
    mGroundPos = mTargetPos;
    mInitPos = mPos + vec;
    mPos = mInitPos;
    mpTargetEfcHandle = setEffect(getShlParam()->epvNoKira, mPos);
}

void uShlMeteo::initSub() {
    MtLineSegment ls(
        MtVector3(mGroundPos.x, mGroundPos.y + getShlParam()->groundCkHeight, mGroundPos.z),
        MtVector3(mGroundPos.x, mGroundPos.y - 3000.0f, mGroundPos.z));
    sCollision::Param param(2147483647u, 1073741823u, nullptr, 0u, 10u, nullptr, true, 1u, 0u, true);
    sCollision::TriangleInfo info;
    param.setCollisionTarget(2u, 536871169u, 1u, true);
    if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(ls, false, &info, param) != 0u) {
        mGroundPos.y = info.hit_pos.y + getShlParam()->groundOfs;
    }
    
    sEffectExt::EfcParam param2;
    param2.setPos(mGroundPos);
    param2.setDir(MtVector3::AxisY, 6u);
    mpTargetEfcHandle = setEffect(getShlParam()->epvNoTarget, param2);
    requestSE(getShlParam()->seNoFall, this);
    mShlMoveDir = (mGroundPos - mInitPos).normalize();
    setAngle(mShlMoveDir, MtVector3(mMoveMat.m[2]), MtVector3(mMoveMat.m[2]), getShlParam()->getShlAxis());
    createNoticeShl(getShlParam()->noticeShlNo);
}

void uShlMeteo::createNoticeShl(u32 index) {
    cpShlShotCtrl::cShlShotReqInfo info;
    info.copyParam(mShotReqInfo);
    info.subShotSts(cpShlShotCtrl::SHL_NET_STS_CONTROLER);
    info.mIsInherit = true;
    info.mShotGroup = getShlParamGroup();
    info.mShotIndex = index;
    info.mPos = mGroundPos;
    info.mDirection = getMatMainDir();
    if ((getShlParam()->shlOption & cShlParamBase::SO_NO_CREATE_SLAVE) != 0) {
        if (mpOwner != nullptr && !mpOwner->isMaster()) {
            return;
        }
    }
    if (info.isShotSts(cpShlShotCtrl::SHL_NET_STS_CONTROLER)) {
        info.mIsInherit = false;
        info.mShlUId = sShlManager::getInstance()->getShlUniqueId();
        info.addShotSts(cpShlShotCtrl::SHL_NET_STS_NO_ACTION);
        if (mpOwner != nullptr && mpOwner->isEnable()) {
            mpOwner->getShlShotCtrlPtr()->requestShotShell(info, true);
        }
    } else {
        getShlShotCtrlPtr()->requestShotShell(info, true);
    }
}

void uShlMeteo::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uShlBase::applyWorldOffset(offset, absolute_offset);
    mGroundPos.x = offset.x + mGroundPos.x;
    mGroundPos.y = offset.y + mGroundPos.y;
    mGroundPos.z = offset.z + mGroundPos.z;
}

void uShlMeteo::updatePtr() {
    this->uShlBase::updatePtr();
}

void uShlMeteo::updateEfcHandle() {
    this->uShlBase::updateEfcHandle();
    if (mpTargetEfcHandle == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpTargetEfcHandle)) {
        return;
    }
    mpTargetEfcHandle->mpOwner = nullptr;
    mpTargetEfcHandle = nullptr;
}

void uShlMeteo::updateSub() {
    switch (mRoutine) {
    case 0:
        if (fallTimer >= getShlParam()->fallFrame) {
            if (mpTargetEfcHandle != nullptr) {
                static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpTargetEfcHandle, 4u);
                mpTargetEfcHandle = nullptr;
            }
            MtVector3 nowVec = getMatMainDir();
            setDir(MtVector3(nowVec.x, 0.0f, nowVec.z));
            uShlBase* pShl = createHitScrShl(getShlParam()->shlNoHitExp, 0u, false);
            if (pShl != nullptr) {
                MtMatrix mat;
                if (nDDOMath::calcRotateVectorYZ(mat, MtVector3::AxisY, mShlMoveDir, MtVector3::AxisZ, MtVector3::Zero)) {
                    pShl->setShotCoord(mPos, MtVector3(mWmat.m[2]), mat);
                } else {
                    pShl->setShotCoord(mPos, MtVector3(mWmat.m[2]), mWmat);
                }
            }
            mRoutine = 1;
            fallTimer = 0.0f;
            return;
        } else {
            fallTimer += getDeltaTime();
            f32 rate = fallTimer / getShlParam()->fallFrame;
            rate = (rate < 1.0f) ? rate : 1.0f;
            rate = getShlParam()->moveCurve.getValue(rate);
            mPos = MtVector3::lerp(mInitPos, mGroundPos, rate);
        }
        break;
    case 1:
        {
            f32 rate = fallTimer / getShlParam()->vanishTime;
            f32 alpha = 1.0f - rate;
            static_cast<sEffectExt*>(sEffect::getInstance())->epvSetTransparency(mpEfcHandle, (rate < 1.0f) ? alpha : 0.0f);
            fallTimer += getDeltaTime();
            if (fallTimer > getShlParam()->vanishTime) {
                kill();
                return;
            }
        }
        break;
    }
    checkScr();
}

uShlBase* uShlMeteo::createHitScrShl(u32 index, u32 shotSts, bool isNow) {
    cpShlShotCtrl::cShlShotReqInfo info;
    info.copyParam(mShotReqInfo);
    info.subShotSts(cpShlShotCtrl::SHL_NET_STS_CONTROLER);
    info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(shotSts));
    info.mIsInherit = true;
    info.mShotGroup = getShlParamGroup();
    info.mShotIndex = index;
    info.mPos = mPos;
    MtVector3 dir = getMatMainDir();
    dir.y = 0.0f;
    info.mDirection = dir;
    if (getShlParam()->shlOption & cShlParamBase::SO_NO_CREATE_SLAVE) {
        if (mpOwner != nullptr && !mpOwner->isMaster()) {
            return nullptr;
        }
    }
    if (info.isShotSts(cpShlShotCtrl::SHL_NET_STS_CONTROLER)) {
        info.mIsInherit = false;
        info.mShlUId = sShlManager::getInstance()->getShlUniqueId();
        info.addShotSts(cpShlShotCtrl::SHL_NET_STS_NO_ACTION);
        if (mpOwner != nullptr && mpOwner->isEnable()) {
            return mpOwner->getShlShotCtrlPtr()->requestShotShell(info, isNow);
        }
        return nullptr;
    }
    return getShlShotCtrlPtr()->requestShotShell(info, isNow);
}

void uShlMeteo::checkScr() {
    MtVector3 targetDist = mTargetPos - mPos;
    if (targetDist.lengthSq() < getShlParam()->distWallCheck * getShlParam()->distWallCheck) {
        MtVector3 vec = mPos - mOldPos;
        if (vec.lengthSq() > FLT_EPSILON) {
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

void uShlMeteo::kill() {
    if (mpTargetEfcHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpTargetEfcHandle, 4u);
        mpTargetEfcHandle = nullptr;
    }
    this->uShlBase::kill();
}

void cShlParamMeteo::createProperty(MtPropertyList& s) {
    this->cShlParamBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "distWallCheck", &distWallCheck, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "fallFrame", &fallFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "vanishTime", &vanishTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "moveCurve", &moveCurve, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shlNoHitExp", &shlNoHitExp, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "noticeShlNo", &noticeShlNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seNoFall", &seNoFall, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "distance", &distance, 0u, 0u);
}

void cShlParamMeteo::createPropertyEffect(MtPropertyList& s) {
    this->cShlParamBase::createPropertyEffect(s);
    s << MtProperty(static_cast<MtObject*>(this), "epvNoKira", &epvNoKira, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "epvNoTarget", &epvNoTarget, 0u, 0u);
}

void cShlParamMeteo::createPropertySE(MtPropertyList& s) {
    this->cShlParamBase::createPropertySE(s);
    s << MtProperty(static_cast<MtObject*>(this), "seNoFall", &seNoFall, 0u, 0u);
}

const MtDTI& cShlParamMeteoCtrl::getDTI() const {
    return cShlParamMeteoCtrl::DTI;
}

MtDTI& cShlParamMeteoCtrl::getShlDTI() const {
    return uShlMeteoCtrl::DTI;
}

void cShlParamMeteoCtrl::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    isOwnerScaleOffset = *reinterpret_cast<const bool*>(reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(pParamBase) + 352));
    generatorOption = *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(pParamBase) + 392);
    if (shlList.mLength != 0) {
        u32 v0_0 = shlList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (shlList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete shlList.mpArray[i0_3];
                v1_0 = shlList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (shlList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(shlList.mpArray));
    }
    shlList.mpArray = nullptr;
    shlList.mBufsiz = 0;
    shlList.mLength = 0;
    addShlList(static_cast<const cShlParamGenerator*>(pParamBase));
}

const MtDTI& cShlParamMeteo::getDTI() const {
    return cShlParamMeteo::DTI;
}

MtDTI& cShlParamMeteo::getShlDTI() const {
    return uShlMeteo::DTI;
}

void cShlParamMeteo::copy(const cShlParamBase* pParamBase) {
    const cShlParamMeteo* pParam = static_cast<const cShlParamMeteo*>(pParamBase);
    cShlParamBase::copy(pParamBase);
    distWallCheck = pParam->distWallCheck;
    fallFrame = pParam->fallFrame;
    vanishTime = pParam->vanishTime;
    moveCurve = pParam->moveCurve;
    shlNoHitExp = pParam->shlNoHitExp;
    noticeShlNo = pParam->noticeShlNo;
    epvNoKira = pParam->epvNoKira;
    epvNoTarget = pParam->epvNoTarget;
    seNoFall = pParam->seNoFall;
    distance = pParam->distance;
}

const MtDTI& uShlMeteoCtrl::getDTI() const {
    return uShlMeteoCtrl::DTI;
}

const MtDTI& uShlMeteo::getDTI() const {
    return uShlMeteo::DTI;
}

inline uShlMeteoCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlMeteoCtrl::MyDTI uShlMeteoCtrl::DTI("uShlMeteoCtrl", &::uShlGenerator::DTI, 11040ul, 0u, 0u);

inline cShlParamMeteoCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamMeteoCtrl::MyDTI cShlParamMeteoCtrl::DTI("cShlParamMeteoCtrl", &::cShlParamGenerator::DTI, 400ul, 0u, 0u);

inline uShlMeteo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlMeteo::MyDTI uShlMeteo::DTI("uShlMeteo", &::uShlBase::DTI, 10976ul, 0u, 0u);

inline cShlParamMeteo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamMeteo::MyDTI cShlParamMeteo::DTI("cShlParamMeteo", &::cShlParamBase::DTI, 464ul, 0u, 0u);

