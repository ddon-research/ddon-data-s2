// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlJob06CS12.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cEfcHandle.h"
#include "../../XFramework/cUnit.h"
#include "cpVibration.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cShlParamJob06CS12::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamJob06CS12::DTI)->memFree(p_addr);
}

MtObject* uShlJob06CS12::MyDTI::newInstance() const {
    return new (16u) uShlJob06CS12;
}

MtObject* cShlParamJob06CS12::MyDTI::newInstance() const {
    return new (16u) cShlParamJob06CS12;
}

uShlJob06CS12::~uShlJob06CS12() {
}

void uShlJob06CS12::setup() {
    const cShlParamBase* j0;
    this->uShlBase::setup();
    const cShlParamBase* t0 = getShlParamBase();
    if (static_cast<int>(*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(t0) + 360)) > -1) {
        mShotEfcHnd = requestShotEffect(mPos, static_cast<s32>(*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(t0) + 360)));
        j0 = getShlParamBase();
    } else {
        j0 = t0;
    }
    requestShotSound(static_cast<s32>(*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(j0) + 376)));
}

cEfcHandle* uShlJob06CS12::requestShotEffect(const MtVector3& pos, s32 no) {
    if (mprEpv == nullptr) {
        return nullptr;
    }
    if (mpOwner != nullptr && !mpOwner->mIsPlayer &&
        (getShlParamBase()->efOption & cShlParamBase::EO_PL_ONLY) != 0) {
        return nullptr;
    }
    
    sEffectExt::EfcParam param;
    if ((getShlParamBase()->efOption & cShlParamBase::EO_SHL_CONST) != 0) {
        param.setParent(getEfctParent(), -1);
    } else {
        param.setPos(pos);
    }
    uDDOModel* pOrigin = this;
    if ((getShlParamBase()->efOption & cShlParamBase::EO_ORIGIN_ONER) != 0) {
        pOrigin = mpOwner;
    }
    param.setMaterialFlag(mMaterialFlag);
    return static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(mprEpv, getEpvIndex(), no, param, pOrigin);
}

void uShlJob06CS12::requestShotSound(s32 no) {
    if (mprSE != nullptr && no >= 0) {
        if ((getShlParam()->seOption & cShlParamBase::SEO_SHOT_OWNER) != 0) {
            requestSE(no, mpOwner);
        } else {
            requestSE(no, this, getShlParam()->seLoopJoint);
        }
        if ((getShlParam()->seOption & cShlParamBase::SEO_ADD_ELEMENT_SHOT_LV1) != 0) {
            s32 elementSe = -1;
            switch (mElement) {
                case nDDOGame::ELEMENT_TYPE_FIRE:
                    elementSe = 101;
                    break;
                case nDDOGame::ELEMENT_TYPE_ICE:
                    elementSe = 102;
                    break;
                case nDDOGame::ELEMENT_TYPE_THUNDER:
                    elementSe = 103;
                    break;
                case nDDOGame::ELEMENT_TYPE_HOLY:
                    elementSe = 104;
                    break;
                case nDDOGame::ELEMENT_TYPE_DARK:
                    elementSe = 105;
                    break;
                default:
                    elementSe = 100;
                    break;
            }
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getEnchantResource(), elementSe, this, mPos);
        } else if ((getShlParam()->seOption & cShlParamBase::SEO_ADD_ELEMENT_SHOT_LV2) != 0) {
            s32 elementSe = -1;
            switch (mElement) {
                case nDDOGame::ELEMENT_TYPE_FIRE:
                    elementSe = 201;
                    break;
                case nDDOGame::ELEMENT_TYPE_ICE:
                    elementSe = 202;
                    break;
                case nDDOGame::ELEMENT_TYPE_THUNDER:
                    elementSe = 203;
                    break;
                case nDDOGame::ELEMENT_TYPE_HOLY:
                    elementSe = 204;
                    break;
                case nDDOGame::ELEMENT_TYPE_DARK:
                    elementSe = 205;
                    break;
                default:
                    elementSe = 200;
                    break;
            }
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getEnchantResource(), elementSe, this, mPos);
        }
    }
}

void uShlJob06CS12::updateSub() {
    uShlBase::updateSub();
    mEffectTimer += getDeltaTime();
    if (!mIsAttacked && mEffectTimer > getShlParam()->attackTimingFrame) {
        mIsAttacked = true;
        mAttackEfcHnd = requestShotEffect(mPos, getShlParam()->attackEffectElementNo);
        requestLoopSound(getShlParam()->attackSoundElementNo);
        requestLoopSound(getShlParam()->attack2SoundElementNo);
        mGroundPos = mPos;
        MtLineSegment ls(MtVector3(mPos.x, mPos.y + 300.0f, mPos.z), MtVector3(mPos.x, mPos.y - 3000.0f, mPos.z));
        sCollision::Param param(0x7fffffffu, 0x3fffffffu, nullptr, 0, 10, nullptr, true, 1, 0, true);
        sCollision::TriangleInfo info;
        param.setCollisionTarget(1, 0x20070000u, 1, true);
        if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(ls, false, &info, param)) {
            mGroundPos.y = info.hit_pos.y;
            mScrEfcHnd = requestLandEffect(mGroundPos, getShlParam()->scrEffectElementNo);
        }
    }
    if (!mIsEnded && mIsAttacked) {
        s32 reqNo = 2;
        if (mpOwner != nullptr && mpOwner->isHuman() && mpOwner->isMaster()) {
            uHuman* pHu = static_cast<uHuman*>(mpOwner);
            if (pHu->mpVibration != nullptr) {
                pHu->mpVibration->reqVibrationPos(0, reqNo, getWorldPos(), 255);
            }
        }
    }
    if (!mIsEnded && mEffectTimer > getShlParam()->finishTimingFrame) {
        mIsEnded = true;
        if (getShlParam()->endSoundElementNo >= 0) {
            requestSE(getShlParam()->endSoundElementNo, mpOwner);
        }
        if (mAttackEfcHnd != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mAttackEfcHnd, 1);
            mAttackEfcHnd = nullptr;
        }
        if (mScrEfcHnd != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mScrEfcHnd, 1);
            mScrEfcHnd = nullptr;
        }
        mEndEfcHnd = requestShotEffect(mPos, getShlParam()->endEffectElementNo);
    }
    if (getShlParam()->effectSize >= 0) {
        if (mShotEfcHnd != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->epvSetTimer(mShotEfcHnd, getShlParam()->effectSize);
        }
        if (mAttackEfcHnd != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->epvSetTimer(mAttackEfcHnd, getShlParam()->effectSize);
        }
        if (mEndEfcHnd != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->epvSetTimer(mEndEfcHnd, getShlParam()->effectSize);
        }
        if (mScrEfcHnd != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->epvSetTimer(mScrEfcHnd, getShlParam()->effectSize);
        }
    }
}

void uShlJob06CS12::requestLoopSound(s32 no) {
    if (mprSE != nullptr && no >= 0) {
        requestSE(no, this, getShlParam()->seLoopJoint);
        if ((getShlParam()->seOption & cShlParamBase::SEO_ADD_ELEMENT_LOOP_LV1) != 0) {
            s32 elementSe = -1;
            switch (mElement) {
                case nDDOGame::ELEMENT_TYPE_FIRE:
                    elementSe = 111;
                    break;
                case nDDOGame::ELEMENT_TYPE_ICE:
                    elementSe = 121;
                    break;
                case nDDOGame::ELEMENT_TYPE_THUNDER:
                    elementSe = 131;
                    break;
                case nDDOGame::ELEMENT_TYPE_HOLY:
                    elementSe = 141;
                    break;
                case nDDOGame::ELEMENT_TYPE_DARK:
                    elementSe = 151;
                    break;
                default:
                    elementSe = 101;
                    break;
            }
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), elementSe, this, this, -1);
        }
        if ((getShlParam()->seOption & cShlParamBase::SEO_ADD_ELEMENT_LOOP_LV2) != 0) {
            s32 elementSe = -1;
            switch (mElement) {
                case nDDOGame::ELEMENT_TYPE_FIRE:
                    elementSe = 211;
                    break;
                case nDDOGame::ELEMENT_TYPE_ICE:
                    elementSe = 221;
                    break;
                case nDDOGame::ELEMENT_TYPE_THUNDER:
                    elementSe = 231;
                    break;
                case nDDOGame::ELEMENT_TYPE_HOLY:
                    elementSe = 241;
                    break;
                case nDDOGame::ELEMENT_TYPE_DARK:
                    elementSe = 251;
                    break;
                default:
                    elementSe = 201;
                    break;
            }
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), elementSe, this, this, -1);
        }
    }
}

cEfcHandle* uShlJob06CS12::requestLandEffect(const MtVector3& pos, s32 no) {
    rEffectProvider* pEpv = mprEpv;
    if (pEpv == nullptr) {
        return nullptr;
    }
    uDDOModel* pOrigin = mpOwner;
    if (pOrigin != nullptr && !pOrigin->mIsPlayer &&
        (getShlParamBase()->efOption & cShlParamBase::EO_PL_ONLY) != 0) {
        return nullptr;
    }
    
    sEffectExt::EfcParam param;
    param.setPos(pos);
    if ((getShlParamBase()->efOption & cShlParamBase::EO_ORIGIN_ONER) == 0) {
        pOrigin = this;
    }
    param.setMaterialFlag(mMaterialFlag);
    return static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, getEpvIndex(), no, param, pOrigin);
}

void uShlJob06CS12::kill() {
    if (mShotEfcHnd != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mShotEfcHnd, 1u);
        mShotEfcHnd = nullptr;
    }
    if (mAttackEfcHnd != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mAttackEfcHnd, 1u);
        mAttackEfcHnd = nullptr;
    }
    if (mEndEfcHnd != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mEndEfcHnd, 1u);
        mEndEfcHnd = nullptr;
    }
    if (mScrEfcHnd != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mScrEfcHnd, 1u);
        mScrEfcHnd = nullptr;
    }
    this->uShlBase::kill();
}

void uShlJob06CS12::updatePtr() {
    this->uShlBase::updatePtr();
}

void uShlJob06CS12::updateEfcHandle() {
    this->uShlBase::updateEfcHandle();
    if (mShotEfcHnd == nullptr) {
        if (mAttackEfcHnd == nullptr) {
            if (mEndEfcHnd != nullptr) {
                if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mEndEfcHnd)) {
                    mEndEfcHnd->mpOwner = nullptr;
                    mEndEfcHnd = nullptr;
                }
            }
        } else {
            if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mAttackEfcHnd)) {
                if (mEndEfcHnd != nullptr) {
                    if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mEndEfcHnd)) {
                        mEndEfcHnd->mpOwner = nullptr;
                        mEndEfcHnd = nullptr;
                    }
                }
            } else {
                mAttackEfcHnd->mpOwner = nullptr;
                mAttackEfcHnd = nullptr;
                if (mEndEfcHnd != nullptr) {
                    if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mEndEfcHnd)) {
                        mEndEfcHnd->mpOwner = nullptr;
                        mEndEfcHnd = nullptr;
                    }
                }
            }
        }
    } else {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mShotEfcHnd)) {
            mShotEfcHnd->mpOwner = nullptr;
            mShotEfcHnd = nullptr;
        }
        if (mAttackEfcHnd != nullptr) {
            if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mAttackEfcHnd)) {
                mAttackEfcHnd->mpOwner = nullptr;
                mAttackEfcHnd = nullptr;
            }
        }
        if (mEndEfcHnd != nullptr) {
            if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mEndEfcHnd)) {
                mEndEfcHnd->mpOwner = nullptr;
                mEndEfcHnd = nullptr;
            }
        }
    }
    if (mScrEfcHnd != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mScrEfcHnd)) {
            mScrEfcHnd->mpOwner = nullptr;
            mScrEfcHnd = nullptr;
        }
    }
}

void cShlParamJob06CS12::createProperty(MtPropertyList& s) {
    this->cShlParamBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "effectSize", &effectSize, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "attackTimingFrame", &attackTimingFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "finishTimingFrame", &finishTimingFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shotEffectElementNo", &shotEffectElementNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "attackEffectElementNo", &attackEffectElementNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "endEffectElementNo", &endEffectElementNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "scrEffectElementNo", &scrEffectElementNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shotSoundElementNo", &shotSoundElementNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "attackSoundElementNo", &attackSoundElementNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "attack2SoundElementNo", &attack2SoundElementNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "endSoundElementNo", &endSoundElementNo, 0u, 0u);
}

const MtDTI& cShlParamJob06CS12::getDTI() const {
    return cShlParamJob06CS12::DTI;
}

MtDTI& cShlParamJob06CS12::getShlDTI() const {
    return uShlJob06CS12::DTI;
}

void cShlParamJob06CS12::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    const cShlParamJob06CS12* pParam = static_cast<const cShlParamJob06CS12*>(pParamBase);
    finishTimingFrame = pParam->finishTimingFrame;
    attackTimingFrame = pParam->attackTimingFrame;
    shotEffectElementNo = pParam->shotEffectElementNo;
    attackEffectElementNo = pParam->attackEffectElementNo;
    endEffectElementNo = pParam->endEffectElementNo;
    scrEffectElementNo = pParam->scrEffectElementNo;
    shotSoundElementNo = pParam->shotSoundElementNo;
    attackSoundElementNo = pParam->attackSoundElementNo;
    attack2SoundElementNo = pParam->attack2SoundElementNo;
    endSoundElementNo = pParam->endSoundElementNo;
    effectSize = pParam->effectSize;
}

const MtDTI& uShlJob06CS12::getDTI() const {
    return uShlJob06CS12::DTI;
}

inline uShlJob06CS12::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlJob06CS12::MyDTI uShlJob06CS12::DTI("uShlJob06CS12", &::uShlBase::DTI, 10992ul, 0u, 0u);

inline cShlParamJob06CS12::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamJob06CS12::MyDTI cShlParamJob06CS12::DTI("cShlParamJob06CS12", &::cShlParamBase::DTI, 400ul, 0u, 0u);

