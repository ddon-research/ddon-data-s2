// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlBreath.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cEfcHandle.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "cHitGeom.h"
#include "cHitNode.h"
#include "cpObjCollision.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rCollisionHeightField.h"
#include "rEffectProvider.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "../../XFramework/uEffect.h"
#include "uEffectExt.h"
#include "../../XFramework/uModel.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cShlParamBreath::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamBreath::DTI)->memFree(p_addr);
}

MtObject* uShlBreath::MyDTI::newInstance() const {
    return new (16u) uShlBreath;
}

MtObject* cShlParamBreath::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cShlParamBreath::DTI)->memAlloc(sizeof(cShlParamBreath), 16u, cShlParamBreath::DTI.getID())) cShlParamBreath;
}

uShlBreath::~uShlBreath() {
    if (mpEpvHitHandle == nullptr) {
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEpvHitHandle, 2u);
    mpEpvHitHandle = nullptr;
}

__attribute__((weak)) void uShlBreath::setup() {
    DDON_STUB("uShlBreath::setup")
    /* stub */
}

__attribute__((weak)) void uShlBreath::updateCollision() {
    DDON_STUB("uShlBreath::updateCollision")
    /* stub */
}

void uShlBreath::initSub() {
    this->uShlBase::initSub();
}

void uShlBreath::updateEfcHandle() {
    this->uShlBase::updateEfcHandle();
    if (mpEpvHitHandle == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEpvHitHandle)) {
        return;
    }
    mpEpvHitHandle->mpOwner = nullptr;
    mpEpvHitHandle = nullptr;
}

void uShlBreath::updateSub() {
    if (isDie()) {
        kill();
        return;
    }
    mShlMoveDir = getWorldMatrix(-1).m[2];
    updateCollision();
    checkScr();
    mLookPos = mPos;
}

void uShlBreath::checkScr() {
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

u32 uShlBreath::getCollisionIndex() const {
    return 0;
}

void uShlBreath::kill() {
    getObjCollisionPtr()->killNodeAll();
    if (mpEpvHitHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEpvHitHandle, 4u);
        mpEpvHitHandle = nullptr;
    }
    this->uShlBase::kill();
}

void uShlBreath::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uShlBase::applyWorldOffset(offset, absolute_offset);
}

void cShlParamBreath::createProperty(MtPropertyList& s) {
    this->cShlParamBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "発射位置と向き", &FireMatrix, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNoneLockOnShopType", &mNoneLockOnShopType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "limitAngle", &limitAngle, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "dieDist", &dieDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "dieFlag", &dieFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hitShlNo", &hitShlNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "floorHitShlNo", &floorHitShlNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "dirAdjustDist", &dirAdjustDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isEnchantShotSE", &isEnchantShotSE, 0u, 0u);
}

void cShlParamBreath::createPropertyCollision(MtPropertyList& s) {
    this->cShlParamBase::createPropertyCollision(s);
    s << MtProperty(static_cast<MtObject*>(this), "EPV Hit Index", &mHitEpvIndex, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "EPV Hit No", &mHitEpvNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "発射時サイズ(～倍)", &mHitStartSize, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "最大時サイズ(～倍)", &mHitLimitSize, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "サイズ変化開始距離", &mHitSizeChangeStartDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "変化距離ステップ(～cm毎)", &mHitStepDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ステップ毎の変化サイズ", &mHitStepSize, 0u, 0u);
}

void cShlParamBreath::createPropertyEffect(MtPropertyList& s) {
    this->cShlParamBase::createPropertyEffect(s);
    s << MtProperty(static_cast<MtObject*>(this), "epvNoScrHit", &epvNoScrHit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "scrHitEfType", reinterpret_cast<s32*>(&scrHitEfType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "epvNoHitSlow", &epvNoHitSlow, 0u, 0u);
}

void cShlParamBreath::createPropertySE(MtPropertyList& s) {
    this->cShlParamBase::createPropertySE(s);
    s << MtProperty(static_cast<MtObject*>(this), "seNoScrHit", &seNoScrHit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seNoHitSlow", &seNoHitSlow, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seNoHitSlowStop", &seNoHitSlowStop, 0u, 0u);
}

const MtDTI& cShlParamBreath::getDTI() const {
    return cShlParamBreath::DTI;
}

MtDTI& cShlParamBreath::getShlDTI() const {
    return uShlBreath::DTI;
}

void cShlParamBreath::copy(const cShlParamBase* pParamBase) {
    cShlParamBase::copy(pParamBase);
    const cShlParamBreath* pParam = static_cast<const cShlParamBreath*>(pParamBase);
    FireMatrix = pParam->FireMatrix;
    mHitEpvIndex = pParam->mHitEpvIndex;
    mHitEpvNo = pParam->mHitEpvNo;
    mHitStartSize = pParam->mHitStartSize;
    mHitLimitSize = pParam->mHitLimitSize;
    mHitSizeChangeStartDist = pParam->mHitSizeChangeStartDist;
    mHitStepDist = pParam->mHitStepDist;
    mHitStepSize = pParam->mHitStepSize;
    dieDist = pParam->dieDist;
    dieFlag = pParam->dieFlag;
    dirAdjustDist = pParam->dirAdjustDist;
    hitShlNo = pParam->hitShlNo;
    floorHitShlNo = pParam->floorHitShlNo;
    isEnchantShotSE = pParam->isEnchantShotSE;
    epvNoScrHit = pParam->epvNoScrHit;
    scrHitEfType = pParam->scrHitEfType;
    epvNoHitSlow = pParam->epvNoHitSlow;
    seNoScrHit = pParam->seNoScrHit;
    seNoHitSlow = pParam->seNoHitSlow;
    seNoHitSlowStop = pParam->seNoHitSlowStop;
    limitAngle = pParam->limitAngle;
    mNoneLockOnShopType = pParam->mNoneLockOnShopType;
}

const MtDTI& uShlBreath::getDTI() const {
    return uShlBreath::DTI;
}

inline uShlBreath::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlBreath::MyDTI uShlBreath::DTI("uShlBreath", &::uShlBase::DTI, 11136ul, 0u, 0u);

inline cShlParamBreath::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamBreath::MyDTI cShlParamBreath::DTI("cShlParamBreath", &::cShlParamBase::DTI, 512ul, 0u, 0u);

