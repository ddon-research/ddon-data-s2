// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlArrow.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cContextPlayerInfo.h"
#include "cEfcHandle.h"
#include "cHitNode.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpShlShotCtrl.h"
#include "../../XFramework/nCollision.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../generated/shared/nWeapon.h"
#include "rAttackParam.h"
#include "../../XFramework/rCollision.h"
#include "../../XFramework/rCollisionHeightField.h"
#include "rEffectProvider.h"
#include "rObjCollision.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sArea.h"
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
#include "uShlSpeed.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cShlParamArrow::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamArrow::DTI)->memFree(p_addr);
}

MtObject* uShlArrow::MyDTI::newInstance() const {
    return new (16u) uShlArrow;
}

MtObject* cShlParamArrow::MyDTI::newInstance() const {
    return new (16u) cShlParamArrow;
}

const cShlParamArrow* uShlArrow::getShlParam() const {
    return static_cast<const cShlParamArrow*>(getShlParamBase());
}

uShlArrow::~uShlArrow() {
}

void uShlArrow::setup() {
    uShlSpeed::setup();
    if (getShlParam()->canExplode) {
        if (mpOwner != nullptr && mpOwner->isEnable() && mpOwner->isHuman()) {
            uHuman* pHm = static_cast<uHuman*>(mpOwner);
            if (pHm->getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_HUMAN_EXPLOSIVE_ARROW)) {
                nHuman::HM_SKILL_LV skillLv = pHm->getCustomSkillLv(nHuman::CUSTOM_SKILL_ID_07);
                mExplosionLv = skillLv < nHuman::HM_SKILL_LV_06 ? 1 : 2;
                mExplosionType = getShlParam()->explodeShlType;
            }
        }
    }
}

void uShlArrow::updateEfcHandle() {
    this->uShlSpeed::updateEfcHandle();
    if (mpEfcExplosionHandle == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcExplosionHandle)) {
        return;
    }
    mpEfcExplosionHandle->mpOwner = nullptr;
    mpEfcExplosionHandle = nullptr;
}

__attribute__((weak)) void uShlArrow::updateSub() {
    DDON_STUB("uShlArrow::updateSub")
    /* stub */
}

void uShlArrow::setSPShl() {
    if (mExplosionLv == 0) {
        return;
    }
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mShotGroup = SHL_PARAM_GRP_EXPLOSIVE;
    info.mShotIndex = (mExplosionLv == 1) ? SHL_PARAM_IDX_EXPLOSIVE_S : SHL_PARAM_IDX_EXPLOSIVE_L;
    info.mShotIndex += mExplosionType;
    info.mPos = mPos;
    info.mDirection = getMatMainDir();
    mpOwner->getShlShotCtrlPtr()->requestShotShell(info, false);
    mExplosionLv = 0;
    if (mpEfcExplosionHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcExplosionHandle, 4);
        mpEfcExplosionHandle = nullptr;
    }
}

void uShlArrow::setWaterHitEfct(const MtVector3& pos) {
    if (mprEpv != nullptr && getShlParam()->epvNoScrHit >= 0) {
        sEffectExt::EfcParam param;
        param.setPos(pos);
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
        u32 material = mMaterialFlag | rEffectProvider::EFC_MATERIAL_GROUP_WATER;
        param.setMaterialFlag(material);
        setEffect(getShlParam()->epvNoScrHit, param);
    }
}

void uShlArrow::requestSpLandHitSE(sCollision::TriangleInfo* info) {
    const unsigned int t0 = *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(getShlParamBase()) + 500);
    if (static_cast<int>(t0) > -1) {
        cArea* t1 = sArea::getInstance()->mpArea[2];
        if (t1 != nullptr) {
            if (mpOwner != nullptr) {
                if (mpOwner->mIsHuman) {
                    if (info->HitHeightFieldHandle != 0xFFFFFFFFu) {
                        u32 reqNo = static_cast<aStage*>(t1)->getSoundAttributeRequestSeNo(t0, sCollision::getInstance()->getSbcHeightFieldByHandle(info->HitHeightFieldHandle)->getHeightFieldResource()->getGridMaterial(static_cast<u32>(info->HitHeightFieldU), static_cast<u32>(info->HitHeightFieldV), info->HitHeightFieldTriID).attr[0]);
                        cArea* t2 = sArea::getInstance()->mpArea[2];
                        if (info->HitHeightFieldHandle != 0xFFFFFFFFu) {
                            rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(sCollision::getInstance()->getSbcHeightFieldByHandle(info->HitHeightFieldHandle)->getHeightFieldResource()->getGridMaterial(static_cast<u32>(info->HitHeightFieldU), static_cast<u32>(info->HitHeightFieldV), info->HitHeightFieldTriID).attr[0], info->hit_pos);
                            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                        } else {
                            if (info->pPartsInfo != nullptr) {
                                rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(info->pMaterialInfo->attr[0], info->hit_pos);
                                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                            } else {
                                if (info->pHitScrGeometry != nullptr) {
                                    rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(info->getBasicCollisionUserAttribute(0u), info->hit_pos);
                                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                                } else {
                                    if (info->isHitDynamicSbc()) {
                                        rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(info->getDynamicSbcUserAttribute(0u), info->hit_pos);
                                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                                    } else {
                                        rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(0x3FFFFFFFu, info->hit_pos);
                                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                                    }
                                }
                            }
                        }
                    } else {
                        if (info->pPartsInfo != nullptr) {
                            u32 reqNo = static_cast<aStage*>(t1)->getSoundAttributeRequestSeNo(t0, info->pMaterialInfo->attr[0]);
                            cArea* t2 = sArea::getInstance()->mpArea[2];
                            if (info->HitHeightFieldHandle != 0xFFFFFFFFu) {
                                rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(sCollision::getInstance()->getSbcHeightFieldByHandle(info->HitHeightFieldHandle)->getHeightFieldResource()->getGridMaterial(static_cast<u32>(info->HitHeightFieldU), static_cast<u32>(info->HitHeightFieldV), info->HitHeightFieldTriID).attr[0], info->hit_pos);
                                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                            } else {
                                if (info->pPartsInfo != nullptr) {
                                    rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(info->pMaterialInfo->attr[0], info->hit_pos);
                                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                                } else {
                                    if (info->pHitScrGeometry != nullptr) {
                                        rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(info->getBasicCollisionUserAttribute(0u), info->hit_pos);
                                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                                    } else {
                                        if (info->isHitDynamicSbc()) {
                                            rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(info->getDynamicSbcUserAttribute(0u), info->hit_pos);
                                            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                                        } else {
                                            rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(0x3FFFFFFFu, info->hit_pos);
                                            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                                        }
                                    }
                                }
                            }
                        } else {
                            if (info->pHitScrGeometry != nullptr) {
                                u32 reqNo = static_cast<aStage*>(t1)->getSoundAttributeRequestSeNo(t0, info->getBasicCollisionUserAttribute(0u));
                                cArea* t2 = sArea::getInstance()->mpArea[2];
                                if (info->HitHeightFieldHandle != 0xFFFFFFFFu) {
                                    rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(sCollision::getInstance()->getSbcHeightFieldByHandle(info->HitHeightFieldHandle)->getHeightFieldResource()->getGridMaterial(static_cast<u32>(info->HitHeightFieldU), static_cast<u32>(info->HitHeightFieldV), info->HitHeightFieldTriID).attr[0], info->hit_pos);
                                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                                } else {
                                    if (info->pPartsInfo != nullptr) {
                                        rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(info->pMaterialInfo->attr[0], info->hit_pos);
                                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                                    } else {
                                        if (info->pHitScrGeometry != nullptr) {
                                            rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(info->getBasicCollisionUserAttribute(0u), info->hit_pos);
                                            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                                        } else {
                                            if (info->isHitDynamicSbc()) {
                                                rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(info->getDynamicSbcUserAttribute(0u), info->hit_pos);
                                                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                                            } else {
                                                rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(0x3FFFFFFFu, info->hit_pos);
                                                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (info->isHitDynamicSbc()) {
                                    u32 reqNo = static_cast<aStage*>(t1)->getSoundAttributeRequestSeNo(t0, info->getDynamicSbcUserAttribute(0u));
                                    cArea* t2 = sArea::getInstance()->mpArea[2];
                                    if (info->HitHeightFieldHandle != 0xFFFFFFFFu) {
                                        rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(sCollision::getInstance()->getSbcHeightFieldByHandle(info->HitHeightFieldHandle)->getHeightFieldResource()->getGridMaterial(static_cast<u32>(info->HitHeightFieldU), static_cast<u32>(info->HitHeightFieldV), info->HitHeightFieldTriID).attr[0], info->hit_pos);
                                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                                    } else {
                                        if (info->pPartsInfo != nullptr) {
                                            rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(info->pMaterialInfo->attr[0], info->hit_pos);
                                            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                                        } else {
                                            if (info->pHitScrGeometry != nullptr) {
                                                rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(info->getBasicCollisionUserAttribute(0u), info->hit_pos);
                                                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                                            } else {
                                                if (info->isHitDynamicSbc()) {
                                                    rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(info->getDynamicSbcUserAttribute(0u), info->hit_pos);
                                                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                                                } else {
                                                    rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(0x3FFFFFFFu, info->hit_pos);
                                                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    u32 reqNo = static_cast<aStage*>(t1)->getSoundAttributeRequestSeNo(t0, 0x3FFFFFFFu);
                                    cArea* t2 = sArea::getInstance()->mpArea[2];
                                    if (info->HitHeightFieldHandle != 0xFFFFFFFFu) {
                                        rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(sCollision::getInstance()->getSbcHeightFieldByHandle(info->HitHeightFieldHandle)->getHeightFieldResource()->getGridMaterial(static_cast<u32>(info->HitHeightFieldU), static_cast<u32>(info->HitHeightFieldV), info->HitHeightFieldTriID).attr[0], info->hit_pos);
                                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                                    } else {
                                        if (info->pPartsInfo != nullptr) {
                                            rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(info->pMaterialInfo->attr[0], info->hit_pos);
                                            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                                        } else {
                                            if (info->pHitScrGeometry != nullptr) {
                                                rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(info->getBasicCollisionUserAttribute(0u), info->hit_pos);
                                                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                                            } else {
                                                if (info->isHitDynamicSbc()) {
                                                    rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(info->getDynamicSbcUserAttribute(0u), info->hit_pos);
                                                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                                                } else {
                                                    rSoundRequest* t3 = static_cast<aStage*>(t2)->getSoundAttributeRequest(0x3FFFFFFFu, info->hit_pos);
                                                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, reqNo, static_cast<MtObject*>(this), info->hit_pos);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void uShlArrow::setShlEfct() {
    if (mprEpv == nullptr || getShlParamBase()->epvNoShl < 0) {
        return;
    }
    if (mpOwner != nullptr && !mpOwner->mIsPlayer &&
        (getShlParamBase()->efOption & cShlParamBase::EO_PL_ONLY) != 0) {
        return;
    }
    
    uShlBase::setShlEfct();
    if (mExplosionLv != 0u) {
        sEffectExt::EfcParam param;
        if ((getShlParamBase()->efOption & cShlParamBase::EO_SHL_CONST) != 0) {
            param.setParent(getEfctParent(), -1);
        } else {
            param.setPos(mPos);
        }
        uDDOModel* pOrigin = this;
        if ((getShlParamBase()->efOption & cShlParamBase::EO_ORIGIN_ONER) != 0) {
            pOrigin = mpOwner;
        }
        mpEfcExplosionHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(mprEpv, 4, 19, param, pOrigin);
    }
}

void uShlArrow::requestShotSE() {
    this->uShlBase::requestShotSE();
    if (mIsSkipShotEffect) {
        return;
    }
    u32 t0 = mExplosionLv;
    if (t0 == 0) {
        return;
    }
    uDDOModel* t1 = mpOwner;
    if (t1 == nullptr) {
        return;
    }
    if (t1->isEnable()) {
        if (t1->mIsHuman) {
            if (t1->mpMotionSe != nullptr) {
                sSound* t2 = sSound::getInstance();
                static_cast<sSoundExt*>(t2)->requestSeEx(t1->mpMotionSe->getRequest(3u), (t0 == 1) ? 121u : 221u, static_cast<MtObject*>(t1), static_cast<const uCoord*>(this), -1);
            }
        }
    }
}

void uShlArrow::floorHit(const MtVector3& hitPos) {
    setSPShl();
}

void uShlArrow::after() {
    uShlBase::after();
    if (mpAtkNode != nullptr && getShlParam()->isRepelled) {
        f32 repelledDist = getShlParam()->repelledDist;
        if (getShlParam()->criticalBit & 4) {
            repelledDist += mExtendCriDist;
        } else if (getShlParam()->criticalBit & 2) {
            if (mExtendCriDist + getShlParam()->colTimer_1 > repelledDist) {
                repelledDist += mExtendCriDist;
            }
        } else if (getShlParam()->criticalBit & 1) {
            if (mExtendCriDist + getShlParam()->colTimer_0 > repelledDist) {
                repelledDist += mExtendCriDist;
            }
        }
        if (mDistance >= repelledDist) {
            rObjCollision* prCol = getObjCollisionPtr()->getResource(1);
            if (prCol != nullptr && prCol->mpAttackParam != nullptr) {
                cAttackParam* pAtk = prCol->mpAttackParam->getData(2);
                mpAtkNode->setAttackParam(pAtk);
                mpAtkNode->setAttackParamRes(prCol->mpAttackParam);
            }
        }
    }
}

void uShlArrow::kill() {
    if (mprSECmn != nullptr) {
        mprSECmn->release();
        mprSECmn = nullptr;
    }
    if (mpEfcExplosionHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcExplosionHandle, 4u);
        mpEfcExplosionHandle = nullptr;
    }
    this->uShlSpeed::kill();
}

void cShlParamArrow::createProperty(MtPropertyList& s) {
    this->cShlParamSpeed::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "isRepelled", &isRepelled, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "repelledDist", &repelledDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "canExplode", &canExplode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "explodeShlType", &explodeShlType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "useModel", &useModel, 0u, 0u);
}

void cShlParamArrow::createPropertySE(MtPropertyList& s) {
    this->cShlParamSpeed::createPropertySE(s);
    s << MtProperty(static_cast<MtObject*>(this), "seNoMatHitSE", &seNoMatHitSE, 0u, 0u);
}

MtObject* uShlArrowInc::MyDTI::newInstance() const {
    return new (16u) uShlArrowInc;
}

MtObject* cShlParamArrowInc::MyDTI::newInstance() const {
    return new (16u) cShlParamArrowInc;
}

uShlArrowInc::~uShlArrowInc() {
}

void uShlArrowInc::setup() {
    this->uShlBase::setup();
}

void uShlArrowInc::updateSub() {
    this->uShlBase::updateSub();
    if (getParent() != nullptr) {
        mPos.x = getParent()->mPos.x;
        mPos.y = getParent()->mPos.y;
        mPos.z = getParent()->mPos.z;
        mPos.pad_ = 0.0f;
    } else {
        requestKill();
    }
}

void uShlArrowInc::kill() {
    this->uShlBase::kill();
}

void cShlParamArrowInc::createProperty(MtPropertyList& s) {
    this->cShlParamBase::createProperty(s);
}

const MtDTI& cShlParamArrow::getDTI() const {
    return cShlParamArrow::DTI;
}

MtDTI& cShlParamArrow::getShlDTI() const {
    return uShlArrow::DTI;
}

void cShlParamArrow::copy(const cShlParamBase* pParamBase) {
    this->cShlParamSpeed::copy(pParamBase);
    const cShlParamArrow* pParam = static_cast<const cShlParamArrow*>(pParamBase);
    canExplode = pParam->canExplode;
    isRepelled = pParam->isRepelled;
    repelledDist = pParam->repelledDist;
    seNoMatHitSE = pParam->seNoMatHitSE;
    explodeShlType = pParam->explodeShlType;
    useModel = pParam->useModel;
}

const MtDTI& cShlParamArrowInc::getDTI() const {
    return cShlParamArrowInc::DTI;
}

MtDTI& cShlParamArrowInc::getShlDTI() const {
    return uShlArrowInc::DTI;
}

void cShlParamArrowInc::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
}

const MtDTI& uShlArrow::getDTI() const {
    return uShlArrow::DTI;
}

const MtDTI& uShlArrowInc::getDTI() const {
    return uShlArrowInc::DTI;
}

inline uShlArrow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlArrow::MyDTI uShlArrow::DTI("uShlArrow", &::uShlSpeed::DTI, 11200ul, 0u, 0u);

inline cShlParamArrow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamArrow::MyDTI cShlParamArrow::DTI("cShlParamArrow", &::cShlParamSpeed::DTI, 512ul, 0u, 0u);

inline uShlArrowInc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlArrowInc::MyDTI uShlArrowInc::DTI("uShlArrowInc", &::uShlBase::DTI, 10928ul, 0u, 0u);

inline cShlParamArrowInc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamArrowInc::MyDTI cShlParamArrowInc::DTI("cShlParamArrowInc", &::cShlParamBase::DTI, 352ul, 0u, 0u);

