// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uShlAlchemy.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cContextPlayerInfo.h"
#include "cEfcHandle.h"
#include "cHitNode.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpDDMrlMgr.h"
#include "cpEffectProvider.h"
#include "cpJob09.h"
#include "cpObjCollision.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nShlStick.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAttackParam.h"
#include "rCollNode.h"
#include "rEffectProvider.h"
#include "rObjCollision.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uShlBase.h"
#include "uShlStick.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cShlParamAlchemy::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamAlchemy::DTI)->memFree(p_addr);
}

MtObject* uShlAlchemy::MyDTI::newInstance() const {
    return new (16u) uShlAlchemy;
}

MtObject* cShlParamAlchemy::MyDTI::newInstance() const {
    return new (16u) cShlParamAlchemy;
}

MtObject* uShlAlchemyCS03::MyDTI::newInstance() const {
    return new (16u) uShlAlchemyCS03;
}

MtObject* cShlParamAlchemyCS03::MyDTI::newInstance() const {
    return new (16u) cShlParamAlchemyCS03;
}

MtObject* cShlParamAlchemyCS03::cDamageAlchemyValueInfo::MyDTI::newInstance() const {
    return new (16u) cShlParamAlchemyCS03::cDamageAlchemyValueInfo;
}

const cShlParamAlchemy* uShlAlchemy::getShlParam() const {
    return static_cast<const cShlParamAlchemy*>(getShlParamBase());
}

uShlAlchemy::~uShlAlchemy() {
}

void uShlAlchemy::setup() {
    this->uShlBase::setup();
    uDDOModel* t0 = mpOwner;
    if (t0 != nullptr) {
        if (t0->isMaster()) {
            if (!t0->mIsPlayer) {
                unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t1 & 0xFFFFF7FFu;
                if ((t1 & 18439u) == 18434) {
                    callbackChangeVisibleTrueToFalse();
                    const cShlParamAlchemy* pParam = static_cast<const cShlParamAlchemy*>(getShlParamBase());
                    if (pParam != nullptr) {
                        if (getObjCollisionPtr() != nullptr) {
                            s32 index = pParam->mCheckedCollsiionIndexForCS13;
                            if (index > -1) {
                                if (getObjCollisionPtr()->mpResource[0] != nullptr) {
                                    if (getObjCollisionPtr()->mpResource[0]->cResource::isUsage()) {
                                        getObjCollisionPtr()->createNodeFromIndex(0u, index, false, 0xFFFFFFFFu);
                                    }
                                }
                            }
                        }
                    }
                } else {
                    const cShlParamAlchemy* pParam = static_cast<const cShlParamAlchemy*>(getShlParamBase());
                    if (pParam != nullptr) {
                        if (getObjCollisionPtr() != nullptr) {
                            s32 index = pParam->mCheckedCollsiionIndexForCS13;
                            if (index > -1) {
                                if (getObjCollisionPtr()->mpResource[0] != nullptr) {
                                    if (getObjCollisionPtr()->mpResource[0]->cResource::isUsage()) {
                                        getObjCollisionPtr()->createNodeFromIndex(0u, index, false, 0xFFFFFFFFu);
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                const cShlParamAlchemy* pParam = static_cast<const cShlParamAlchemy*>(getShlParamBase());
                if (pParam != nullptr) {
                    if (getObjCollisionPtr() != nullptr) {
                        s32 index = pParam->mCheckedCollsiionIndexForCS13;
                        if (index > -1) {
                            if (getObjCollisionPtr()->mpResource[0] != nullptr) {
                                if (getObjCollisionPtr()->mpResource[0]->cResource::isUsage()) {
                                    getObjCollisionPtr()->createNodeFromIndex(0u, index, false, 0xFFFFFFFFu);
                                }
                            }
                        }
                    }
                }
            }
        } else {
            unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t1 & 0xFFFFF7FFu;
            if ((t1 & 18439u) == 18434) {
                callbackChangeVisibleTrueToFalse();
                const cShlParamAlchemy* pParam = static_cast<const cShlParamAlchemy*>(getShlParamBase());
                if (pParam != nullptr) {
                    if (getObjCollisionPtr() != nullptr) {
                        s32 index = pParam->mCheckedCollsiionIndexForCS13;
                        if (index > -1) {
                            if (getObjCollisionPtr()->mpResource[0] != nullptr) {
                                if (getObjCollisionPtr()->mpResource[0]->cResource::isUsage()) {
                                    getObjCollisionPtr()->createNodeFromIndex(0u, index, false, 0xFFFFFFFFu);
                                }
                            }
                        }
                    }
                }
            } else {
                const cShlParamAlchemy* pParam = static_cast<const cShlParamAlchemy*>(getShlParamBase());
                if (pParam != nullptr) {
                    if (getObjCollisionPtr() != nullptr) {
                        s32 index = pParam->mCheckedCollsiionIndexForCS13;
                        if (index > -1) {
                            if (getObjCollisionPtr()->mpResource[0] != nullptr) {
                                if (getObjCollisionPtr()->mpResource[0]->cResource::isUsage()) {
                                    getObjCollisionPtr()->createNodeFromIndex(0u, index, false, 0xFFFFFFFFu);
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        const cShlParamAlchemy* pParam = static_cast<const cShlParamAlchemy*>(getShlParamBase());
        if (pParam != nullptr) {
            if (getObjCollisionPtr() != nullptr) {
                s32 index = pParam->mCheckedCollsiionIndexForCS13;
                if (index > -1) {
                    if (getObjCollisionPtr()->mpResource[0] != nullptr) {
                        if (getObjCollisionPtr()->mpResource[0]->cResource::isUsage()) {
                            getObjCollisionPtr()->createNodeFromIndex(0u, index, false, 0xFFFFFFFFu);
                        }
                    }
                }
            }
        }
    }
}

void uShlAlchemy::initSub() {
    this->uShlStick::initSub();
    if (!mMaxLvGrow) {
        return;
    }
    if (((mBeFlag & 7u) == 2) && ((mUnitAttr & 18u) == 18)) {
        if (!mFlgMaxGrowLoopSeRequest) {
            const cShlParamBase* t0 = getShlParamBase();
            if (t0 != nullptr) {
                if (mprSE != nullptr) {
                    if (!mFlgDefaultMaxValue) {
                        uDDOModel* t1 = mpOwner;
                        if (t1->isMaster()) {
                            if (t1->mIsPlayer) {
                                requestSE(static_cast<s32>(*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(t0) + 396)), static_cast<uCoord*>(this));
                            }
                        }
                        requestSE(static_cast<s32>(*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(t0) + 400)), static_cast<uCoord*>(this));
                    } else {
                        requestSE(static_cast<s32>(*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(t0) + 400)), static_cast<uCoord*>(this));
                    }
                    mFlgMaxGrowLoopSeRequest = true;
                }
            }
        }
    }
}

void uShlAlchemy::updateSub() {
    uShlStick::updateSub();
    if (!mFlgSetInfo) {
        setupInfo();
        mFlgSetInfo = true;
    }
    updateAlchemyValue();
}

void uShlAlchemy::updateEfcHandle() {
    this->uShlBase::updateEfcHandle();
    if (mpAlchemyMaxEfcHandle == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpAlchemyMaxEfcHandle)) {
        return;
    }
    mpAlchemyMaxEfcHandle->mpOwner = nullptr;
    mpAlchemyMaxEfcHandle = nullptr;
}

void uShlAlchemy::kill() {
    if (mpAlchemyMaxEfcHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpAlchemyMaxEfcHandle, 4u);
        mpAlchemyMaxEfcHandle = nullptr;
    }
    if (mMaxLvGrow) {
        if (getShlParamBase() != nullptr) {
            requestSE(static_cast<s32>(*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(getShlParamBase()) + 404)), static_cast<uCoord*>(this));
            mFlgMaxGrowLoopSeRequest = false;
        }
    }
    this->uShlBase::kill();
}

void uShlAlchemy::resetReduceTime() {
    const cShlParamAlchemy* pShlParam = static_cast<const cShlParamAlchemy*>(getShlParamBase());
    if (pShlParam == nullptr) {
        return;
    }
    mAlchemyReduceTime = pShlParam->mReduceAlchemyValueTime;
}

void uShlAlchemy::updateAlchemyModel(bool flg_add_value) {
    s32 tmp_value = mAlchemyValue > 0.0f ? static_cast<s32>(mAlchemyValue) - 1 : 0;
    s32 color_lv = tmp_value / 500;
    s32 parts_lv = tmp_value % 500 / 100;
    if (mAlchemyValue <= 0.0f) {
        color_lv = -1;
        parts_lv = -1;
    }
    if (color_lv >= ALCHEMY_COLOR_LV_MAX) {
        color_lv = ALCHEMY_COLOR_LV_MAX;
        parts_lv = 5;
    }
    if (mOldColorLv == color_lv && mOldPartsLv == parts_lv) {
        return;
    }
    if (mOldPartsLv != parts_lv) {
        updateParts(parts_lv);
    }
    if (mOldColorLv != color_lv) {
        if (0 <= color_lv && color_lv <= ALCHEMY_COLOR_LV_MAX) {
            updateColor(color_lv);
        }
    }
    mOldColorLv = color_lv;
    mOldPartsLv = parts_lv;
    if (mpOwner != nullptr && mpOwner->isHuman()) {
        uHuman* pHuman = static_cast<uHuman*>(mpOwner);
        rEffectProvider* pEpv = pHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
        sEffectExt::EfcParam param;
        param.setParent(this, -1);
        if (flg_add_value) {
            static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 7, 5, param, pHuman);
        } else {
            static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 7, 7, param, pHuman);
        }
    }
    const cShlParamAlchemy* pParam = getShlParam();
    if (pParam != nullptr && !flg_add_value && isDraw()) {
        requestSE(pParam->mMaxPartsDownSe, this);
    }
    if (parts_lv == 5 && color_lv == ALCHEMY_COLOR_LV_MAX) {
        eventMaxLvGrow();
    }
}

void uShlAlchemy::eventMaxLvGrow() {
    mMaxLvGrow = true;
    if (mpOwner != nullptr && mpOwner->isHuman() && mpAlchemyMaxEfcHandle == nullptr) {
        uDDOModel* pHuman = mpOwner;
        rEffectProvider* pEpv = pHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
        sEffectExt::EfcParam param;
        param.setParent(this, -1);
        mpAlchemyMaxEfcHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 7, 6, param, pHuman);
    }
    if (mMaxLvGrow && mBeFlag == 2u && (mUnitAttr & 18u) == 18u && !mFlgMaxGrowLoopSeRequest) {
        const cShlParamAlchemy* pParam = static_cast<const cShlParamAlchemy*>(getShlParamBase());
        if (pParam != nullptr && mprSE != nullptr) {
            if (mpOwner->isMyPlayer()) {
                requestSE(pParam->mMaxValueRequestSe, this);
            }
            requestSE(pParam->mMaxValueLoopSe, this);
            mFlgMaxGrowLoopSeRequest = true;
        }
    }
}

void uShlAlchemy::addAlchemyValue(f32 value, bool flg_add_value) {
    f32 value_old = mAlchemyValue;
    if (flg_add_value) {
        checkAbility(value);
    }
    mAlchemyValue += value;
    if (mAlchemyValue > 1000.0f) {
        mAlchemyValue = 1001.0f;
    }
    updateAlchemyModel(flg_add_value);
    if (!flg_add_value) {
        if (mAlchemyValue <= 0.0f) {
            mAlchemyValue = 0.0f;
            if (value_old > 0.0f) {
                evAlchemyValueZero();
            }
        } else if (value_old >= 1001.0f) {
            requestStopLoopSe();
            if (mpAlchemyMaxEfcHandle != nullptr) {
                static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpAlchemyMaxEfcHandle, 4);
                mpAlchemyMaxEfcHandle = nullptr;
            }
            mMaxLvGrow = false;
        }
    } else {
        resetReduceTime();
    }
}

void uShlAlchemy::evAlchemyValueZero() {
    requestKill();
}

__attribute__((weak)) void uShlAlchemy::updateStickAngle() {
    DDON_STUB("uShlAlchemy::updateStickAngle")
    /* stub */
}

void uShlAlchemy::callbackChecked(cHitInfo* pHitInfo) {
    uDDOModel::callbackChecked(pHitInfo);
    if (pHitInfo == nullptr) {
        return;
    }
    if (mpOwner == nullptr) {
        return;
    }
    if (pHitInfo->mpAtkNode == nullptr) {
        return;
    }
    if (pHitInfo->mpAtkNode->getCollNode() == nullptr) {
        return;
    }
    u16 nodeID = pHitInfo->mpAtkNode->getCollNode()->mNodeID;
    if (nodeID != 16) {
        return;
    }
    if (pHitInfo->getAttackerUnitPtr() != mpOwner && mpOwner != nullptr) {
        return;
    }
    if (!mpOwner->isHuman()) {
        return;
    }
    if (pHitInfo->mpAtkNode->mGeomArray.mLength == 0) {
        return;
    }
    MtVector3 HitCenterPos;
    const MtCapsule* pCap = pHitInfo->mpAtkNode->getCapsule(0);
    if (pCap != nullptr) {
        MtVector3 n = (pCap->p1 - pCap->p0).normalizeFast();
        MtVector3 Dir = getWorldPos() - pCap->p0;
        f32 ip = n.innerProduct(Dir);
        if (ip >= 0.0f && ip < (pCap->p1 - pCap->p0).length()) {
            HitCenterPos = pCap->p0 + n * ip;
        } else if (ip < 0.0f) {
            HitCenterPos = pCap->p0;
        } else {
            HitCenterPos = pCap->p1;
        }
    } else {
        const MtSphere* pSphere = pHitInfo->mpAtkNode->getSphere(0);
        if (pSphere != nullptr) {
            HitCenterPos = pSphere->getPos();
        }
    }
    uHuman* pHuman = static_cast<uHuman*>(mpOwner);
    if (pHuman != nullptr && pHuman->getJob() == nHuman::JOB_ID_09 && pHuman->mpJob09 != nullptr) {
        pHuman->mpJob09->requestStateBurst(this, HitCenterPos);
    }
}

void cShlParamAlchemy::createProperty(MtPropertyList& s) {
    this->cShlParamStick::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mReduceAlchemyValueTime", &mReduceAlchemyValueTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSubAlchemyValueOnce", &mSubAlchemyValueOnce, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSubAlchemyValueTime", &mSubAlchemyValueTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAlchemyEvaRate", &mAlchemyEvaRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAlchemyType", &mAlchemyType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mChipScale", &mChipScale[0], 32u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "mCheckedCollsiionIndexForCS13", &mCheckedCollsiionIndexForCS13, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAlchemyEvaMin", &mAlchemyEvaMin, 0u, 0u);
}

void cShlParamAlchemy::createPropertySE(MtPropertyList& s) {
    this->cShlParamBase::createPropertySE(s);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxValueRequestSe", &mMaxValueRequestSe, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxValueLoopSe", &mMaxValueLoopSe, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxValueLoopStopSe", &mMaxValueLoopStopSe, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxPartsDownSe", &mMaxPartsDownSe, 0u, 0u);
}

void uShlAlchemyCS03::setup() {
    uShlAlchemy::setup();
    setDraw(true);
    if (mpOwner == nullptr || mpOwner->isMyPlayer()) {
        mCS3BaseTransparencyRate = 1.5f;
    } else {
        mCS3BaseTransparencyRate = 0.5f;
    }
    setTransparency(mCS3BaseTransparencyRate);
    mRno0 = 0;
    mRno1 = 0;
}

void uShlAlchemyCS03::updateSub() {
    uShlAlchemy::updateSub();
    const cShlParamAlchemyCS03* pParam = getShlParam();
    if (pParam == nullptr) {
        return;
    }
    if (mRno0 == 0) {
        if (!mFlgDamageAlchemy) {
            mRno++;
        } else if (!(mTimer <= pParam->mDamageAlchemyMaxTimer)) {
            requestDeleteDamageAlchemy();
            mRno0++;
        }
    }
    switch (mRno1) {
    case 0:
        if (!(mSlaveDispOffTimer <= 0.0f)) {
            if (mpOwner != nullptr && !mpOwner->isMyPlayer()) {
                mRno1 = 1;
            } else {
                mRno1 = 10;
            }
        } else {
            break;
        }
    case 1:
        if ((getShlParam()->shlOption & cShlParamBase::SO_BIT_PARENT_DELTA_TIME) && mpOwner != nullptr) {
            mSlaveDispOffTimer -= getDeltaTime() * mpOwner->getDeltaTime();
        } else {
            mSlaveDispOffTimer -= getDeltaTime();
        }
        if (mSlaveDispOffTimer > 0.0f) {
            break;
        }
        mRno1++;
        mCS3TransparencyRate = 1.0f;
    case 2:
        mCS3TransparencyRate -= 0.1;
        if (mCS3TransparencyRate > 0.0f) {
            setTransparency(mCS3TransparencyRate * mCS3BaseTransparencyRate);
        } else {
            setDraw(false);
            requestStopLoopSe();
            mRno1 = 10;
        }
        break;
    }
    if (!mFlgDamageAlchemy && getAlchemyValue() <= 0.0f) {
        requestKill();
    }
    if (mRequestDeleteDamageAlchemy) {
        deleteDamageAlchemy();
        mRequestDeleteDamageAlchemy = false;
    }
}

void uShlAlchemyCS03::callbackDamage(cHitInfo* pHitInfo) {
    this->uShlBase::callbackDamage(pHitInfo);
    checkDamageAlchemy(pHitInfo);
}

__attribute__((weak)) void uShlAlchemyCS03::checkDamageAlchemy(cHitInfo* pHitInfo) {
    DDON_STUB("uShlAlchemyCS03::checkDamageAlchemy")
    /* stub */
}

void uShlAlchemyCS03::evAlchemyValueZero() {
    mPartsDisp[14] = 0;
    mPartsDisp[15] = 0;
    mPartsDisp[12] = 0;
    mPartsDisp[13] = 0;
    mPartsDisp[10] = 0;
    mPartsDisp[11] = 0;
    mPartsDisp[8] = 0;
    mPartsDisp[9] = 0;
    mPartsDisp[6] = 0;
    mPartsDisp[7] = 0;
    mPartsDisp[4] = 0;
    mPartsDisp[5] = 0;
    mPartsDisp[2] = 0;
    mPartsDisp[3] = 0;
    mPartsDisp[0] = 0;
    mPartsDisp[1] = 0;
}

void uShlAlchemyCS03::initSub() {
    uShlAlchemy::initSub();
    uHuman* pHuman = static_cast<uHuman*>(mpOwner);
    if (pHuman != nullptr && pHuman->isHuman()) {
        if (pHuman->getJob() == nHuman::JOB_ID_09) {
            if (pHuman->mpJob09 != nullptr) {
                pHuman->mpJob09->callbackCreateShlCS03(this);
            }
        }
    }
}

void cShlParamAlchemyCS03::createProperty(MtPropertyList& s) {
    this->cShlParamAlchemy::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mDamageAlchemyMaxTimer", &mDamageAlchemyMaxTimer, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSlaveDispOffTimer", &mSlaveDispOffTimer, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mArrDamageAlchemyInfo", static_cast<MtObject*>(&mArrDamageAlchemyInfo), 0u, 0u);
}

const MtDTI& cShlParamAlchemy::getDTI() const {
    return cShlParamAlchemy::DTI;
}

MtDTI& cShlParamAlchemy::getShlDTI() const {
    return uShlAlchemy::DTI;
}

void cShlParamAlchemy::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    const cShlParamAlchemy* pParam = static_cast<const cShlParamAlchemy*>(pParamBase);
    stickOption = pParam->stickOption;
    mReduceAlchemyValueTime = pParam->mReduceAlchemyValueTime;
    mSubAlchemyValueOnce = pParam->mSubAlchemyValueOnce;
    mSubAlchemyValueTime = pParam->mSubAlchemyValueTime;
    mAlchemyEvaRate = pParam->mAlchemyEvaRate;
    mAlchemyType = pParam->mAlchemyType;
    mChipScale[0] = pParam->mChipScale[0];
    mChipScale[1] = pParam->mChipScale[1];
    mChipScale[2] = pParam->mChipScale[2];
    mChipScale[3] = pParam->mChipScale[3];
    mMaxValueRequestSe = pParam->mMaxValueRequestSe;
    mMaxValueLoopSe = pParam->mMaxValueLoopSe;
    mMaxValueLoopStopSe = pParam->mMaxValueLoopStopSe;
    mMaxPartsDownSe = pParam->mMaxPartsDownSe;
    mCheckedCollsiionIndexForCS13 = pParam->mCheckedCollsiionIndexForCS13;
    mAlchemyEvaMin = pParam->mAlchemyEvaMin;
}

cShlParamAlchemyCS03::~cShlParamAlchemyCS03() {
    for (u32 i = 0; i < mArrDamageAlchemyInfo.mLength; i++) {
        delete mArrDamageAlchemyInfo.mpArray[i];
    }
    if (mArrDamageAlchemyInfo.mpArray != nullptr) {
        ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(mArrDamageAlchemyInfo.mpArray));
    }
    mArrDamageAlchemyInfo.mpArray = nullptr;
    mArrDamageAlchemyInfo.mBufsiz = 0;
    mArrDamageAlchemyInfo.mLength = 0;
}

const MtDTI& cShlParamAlchemyCS03::getDTI() const {
    return cShlParamAlchemyCS03::DTI;
}

MtDTI& cShlParamAlchemyCS03::getShlDTI() const {
    return uShlAlchemyCS03::DTI;
}

void cShlParamAlchemyCS03::copy(const cShlParamBase* pParamBase) {
    cShlParamAlchemy::copy(pParamBase);
    const cShlParamAlchemyCS03* pParam = static_cast<const cShlParamAlchemyCS03*>(pParamBase);
    mDamageAlchemyMaxTimer = pParam->mDamageAlchemyMaxTimer;
    mSlaveDispOffTimer = pParam->mSlaveDispOffTimer;
    mArrDamageAlchemyInfo.deleteAll(true);
    for (u32 i = 0; i < pParam->mArrDamageAlchemyInfo.length(); i++) {
        cDamageAlchemyValueInfo* pOrg = pParam->mArrDamageAlchemyInfo.at(i);
        if (pOrg != nullptr) {
            cDamageAlchemyValueInfo* pDest = new (16) cDamageAlchemyValueInfo;
            if (pDest != nullptr) {
                pDest->copy(pOrg);
                mArrDamageAlchemyInfo.add(pDest);
            }
        }
    }
}

const MtDTI& uShlAlchemy::getDTI() const {
    return uShlAlchemy::DTI;
}

const MtDTI& uShlAlchemyCS03::getDTI() const {
    return uShlAlchemyCS03::DTI;
}

void cShlParamAlchemyCS03::cDamageAlchemyValueInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mMinRate", &mMinRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxRate", &mMaxRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAlchemyValue", &mAlchemyValue, 0u, 0u);
}

const MtDTI& cShlParamAlchemyCS03::cDamageAlchemyValueInfo::getDTI() const {
    return cShlParamAlchemyCS03::cDamageAlchemyValueInfo::DTI;
}

inline uShlAlchemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlAlchemy::MyDTI uShlAlchemy::DTI("uShlAlchemy", &::uShlStick::DTI, 10960ul, 0u, 0u);

inline cShlParamAlchemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamAlchemy::MyDTI cShlParamAlchemy::DTI("cShlParamAlchemy", &::cShlParamStick::DTI, 416ul, 0u, 0u);

inline uShlAlchemyCS03::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlAlchemyCS03::MyDTI uShlAlchemyCS03::DTI("uShlAlchemyCS03", &::uShlAlchemy::DTI, 10976ul, 0u, 0u);

inline cShlParamAlchemyCS03::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamAlchemyCS03::MyDTI cShlParamAlchemyCS03::DTI("cShlParamAlchemyCS03", &::cShlParamAlchemy::DTI, 464ul, 0u, 0u);

inline cShlParamAlchemyCS03::cDamageAlchemyValueInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamAlchemyCS03::cDamageAlchemyValueInfo::MyDTI cShlParamAlchemyCS03::cDamageAlchemyValueInfo::DTI("cShlParamAlchemyCS03::cDamageAlchemyValueInfo", &::MtObject::DTI, 24ul, 0u, 0u);

template MtTypedArray<cShlParamAlchemyCS03::cDamageAlchemyValueInfo>::~MtTypedArray();

