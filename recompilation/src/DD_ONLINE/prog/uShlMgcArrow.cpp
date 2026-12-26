// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlMgcArrow.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cContextPlayerInfo.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "../../XFramework/cResource.h"
#include "cpObjCollision.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanBow.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "rObjCollision.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uShlBase.h"
#include "uShlFollowMove.h"
#include "uShlHoming.h"
#include "uShlSpeed.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cShlParamJob08CS13::getDTI() const {
    return cShlParamJob08CS13::DTI;
}

inline void cShlParamJob08CS13::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamJob08CS13::DTI)->memFree(p_addr);
}

MtDTI& cShlParamJob08CS13::getShlDTI() const {
    return uShlJob08CS13::DTI;
}

void cShlParamJob08CS13::createProperty(MtPropertyList& s) {
    this->cShlParamMgcArrow::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "checkColForLockOnTarget", &checkColForLockOnTarget, 0u, 0u);
}

void cShlParamJob08CS13::copy(const cShlParamBase* pParamBase) {
    this->cShlParamMgcArrow::copy(pParamBase);
    const cShlParamJob08CS13* pParam = static_cast<const cShlParamJob08CS13*>(pParamBase);
    checkColForLockOnTarget = pParam->checkColForLockOnTarget;
}

MtObject* cShlParamJob08CS13::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cShlParamJob08CS13::DTI)->memAlloc(sizeof(cShlParamJob08CS13), 16u, cShlParamJob08CS13::DTI.getID())) cShlParamJob08CS13;
}

const MtDTI& cShlParamMgcArrow::getDTI() const {
    return cShlParamMgcArrow::DTI;
}

inline void cShlParamMgcArrow::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamMgcArrow::DTI)->memFree(p_addr);
}

MtDTI& cShlParamMgcArrow::getShlDTI() const {
    return uShlMgcArrow::DTI;
}

void cShlParamMgcArrow::createProperty(MtPropertyList& s) {
    this->cShlParamHoming::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "isHitCheckNextShl", &isHitCheckNextShl, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isHitScrSameShl", &isHitScrSameShl, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hitcheckShl_charge0", &hitcheckShl_charge0, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hitcheckShl_charge1", &hitcheckShl_charge1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hitcheckShl_charge2", &hitcheckShl_charge2, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hitcheckShl_just", &hitcheckShl_just, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mgcArrowhitAttr", &mgcArrowhitAttr, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isHitScrNextShl", &isHitScrNextShl, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hitScrShl_charge0", &hitScrShl_charge0, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hitScrShl_charge1", &hitScrShl_charge1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hitScrShl_charge2", &hitScrShl_charge2, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hitScrShl_just", &hitScrShl_just, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isUndeadShl", &isUndeadShl, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "undeadShl_charge0", &undeadShl_charge0, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "undeadShl_charge1", &undeadShl_charge1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "undeadShl_charge2", &undeadShl_charge2, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "undeadShl_just", &undeadShl_just, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isCoreShl", &isCoreShl, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "coreShl_charge0", &coreShl_charge0, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "coreShl_charge1", &coreShl_charge1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "coreShl_charge2", &coreShl_charge2, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "coreShl_just", &coreShl_just, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isLevelScale", &isLevelScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "scale1", &scale1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "scale2", &scale2, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "scale3", &scale3, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "scale4", &scale4, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "scale5", &scale5, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "scale6", &scale6, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "scale7", &scale7, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "scale8", &scale8, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "scale9", &scale9, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "scale10", &scale10, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isCs11", &isCs11, 0u, 0u);
}

void cShlParamMgcArrow::createPropertyEffect(MtPropertyList& s) {
    this->cShlParamSpeed::createPropertyEffect(s);
    s << MtProperty(static_cast<MtObject*>(this), "epvNoCs11Miss", &epvNoCs11Miss, 0u, 0u);
}

void cShlParamMgcArrow::createPropertySE(MtPropertyList& s) {
    this->cShlParamHoming::createPropertySE(s);
    s << MtProperty(static_cast<MtObject*>(this), "seNoCs11Success", &seNoCs11Success, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seNoCs11Miss", &seNoCs11Miss, 0u, 0u);
}

void cShlParamMgcArrow::copy(const cShlParamBase* pParamBase) {
    const cShlParamMgcArrow* pParam = static_cast<const cShlParamMgcArrow*>(pParamBase);
    cShlParamSpeed::copy(pParamBase);
    isSpecifyTargetPos = pParam->isSpecifyTargetPos;
    hmgRad = pParam->hmgRad;
    hmgRadFrame = pParam->hmgRadFrame;
    hmgBgnDist = pParam->hmgBgnDist;
    hmgEndTargetDist = pParam->hmgEndTargetDist;
    hmgEndRad = pParam->hmgEndRad;
    hmgEndFrame = pParam->hmgEndFrame;
    hmgEndWaitHmgRad = pParam->hmgEndWaitHmgRad;
    hmgEndWaitSpdMax = pParam->hmgEndWaitSpdMax;
    hmgEndWaitEndFrame = pParam->hmgEndWaitEndFrame;
    hmgEndHmgRad = pParam->hmgEndHmgRad;
    hmgEndSpdMax = pParam->hmgEndSpdMax;
    hmgType = pParam->hmgType;
    hmInitSpd = pParam->hmInitSpd;
    hmAccel = pParam->hmAccel;
    hmMaxSpped = pParam->hmMaxSpped;
    hmHmgRad = pParam->hmHmgRad;
    hmEndTargetDist = pParam->hmEndTargetDist;
    hmEndRad = pParam->hmEndRad;
    hmRotate = pParam->hmRotate;
    hmIsRotateRndFlip = pParam->hmIsRotateRndFlip;
    seNoHoming = pParam->seNoHoming;
    homingSeDeg = pParam->homingSeDeg;
    if (hmgEndFrame <= 0.0f) {
        hmgEndFrame = -1.0f;
    }
    isHitCheckNextShl = pParam->isHitCheckNextShl;
    isHitScrSameShl = pParam->isHitScrSameShl;
    hitcheckShl_charge0 = pParam->hitcheckShl_charge0;
    hitcheckShl_charge1 = pParam->hitcheckShl_charge1;
    hitcheckShl_charge2 = pParam->hitcheckShl_charge2;
    hitcheckShl_just = pParam->hitcheckShl_just;
    mgcArrowhitAttr = pParam->mgcArrowhitAttr;
    isHitScrNextShl = pParam->isHitScrNextShl;
    hitScrShl_charge0 = pParam->hitScrShl_charge0;
    hitScrShl_charge1 = pParam->hitScrShl_charge1;
    hitScrShl_charge2 = pParam->hitScrShl_charge2;
    hitScrShl_just = pParam->hitScrShl_just;
    isUndeadShl = pParam->isUndeadShl;
    undeadShl_charge0 = pParam->undeadShl_charge0;
    undeadShl_charge1 = pParam->undeadShl_charge1;
    undeadShl_charge2 = pParam->undeadShl_charge2;
    undeadShl_just = pParam->undeadShl_just;
    isCoreShl = pParam->isCoreShl;
    coreShl_charge0 = pParam->coreShl_charge0;
    coreShl_charge1 = pParam->coreShl_charge1;
    coreShl_charge2 = pParam->coreShl_charge2;
    coreShl_just = pParam->coreShl_just;
    isLevelScale = pParam->isLevelScale;
    scale1 = pParam->scale1;
    scale2 = pParam->scale2;
    scale3 = pParam->scale3;
    scale4 = pParam->scale4;
    scale5 = pParam->scale5;
    scale6 = pParam->scale6;
    scale7 = pParam->scale7;
    scale8 = pParam->scale8;
    scale9 = pParam->scale9;
    scale10 = pParam->scale10;
    isCs11 = pParam->isCs11;
    epvNoCs11Miss = pParam->epvNoCs11Miss;
    seNoCs11Success = pParam->seNoCs11Success;
    seNoCs11Miss = pParam->seNoCs11Miss;
}

MtObject* cShlParamMgcArrow::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cShlParamMgcArrow::DTI)->memAlloc(sizeof(cShlParamMgcArrow), 16u, cShlParamMgcArrow::DTI.getID())) cShlParamMgcArrow;
}

const MtDTI& uShlJob08CS13::getDTI() const {
    return uShlJob08CS13::DTI;
}

void uShlJob08CS13::setup() {
    this->uShlHoming::setup();
    if (mLockOnTarget.get() == nullptr) {
        return;
    }
    uDDOModel* t0 = mLockOnTarget.get()->getDDOModelOwner();
    if (t0 == nullptr) {
        return;
    }
    if (getShlParamBase() == nullptr) {
        return;
    }
    if (static_cast<int>(*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(getShlParamBase()) + 728)) > -1) {
        if (getObjCollisionPtr() != nullptr) {
            if (getObjCollisionPtr()->mpResource[0] != nullptr) {
                if (getObjCollisionPtr()->mpResource[0]->cResource::isUsage()) {
                    getObjCollisionPtr()->createNodeFromIndex(0u, static_cast<s32>(*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(getShlParamBase()) + 728)), false, 0xFFFFFFFFu);
                    getObjCollisionPtr()->mGripAttackOnly.add(t0);
                    mExtendDieTime = mExtendDieTime + 100000.0f;
                }
            }
        }
    }
}

MtObject* uShlJob08CS13::MyDTI::newInstance() const {
    return new (16u) uShlJob08CS13;
}

const MtDTI& uShlMgcArrow::getDTI() const {
    return uShlMgcArrow::DTI;
}

uShlMgcArrow::~uShlMgcArrow() {
}

void uShlMgcArrow::updateSub() {
    uShlSpeed::updateSub();
    if (getShlParam()->isHitScrSameShl || getShlParam()->isHitScrNextShl) {
        if ((mHitResultFlag & HIT_RESULT_SCR) && !mIsNextCreate) {
            mIsNextCreate = true;
            if (getShlParam()->isHitScrSameShl) {
                s32 shotIndex = getCheckHitShlIndex();
                if (shotIndex >= 0) {
                    uShlBase* pShl = createNextShl(shotIndex, 0, true);
                    if (pShl != nullptr) {
                        if (getShlParam()->isLevelScale) {
                            const f32 scale = getCustomSkillLevelScale();
                            pShl->setScale(MtVector3(scale, scale, scale));
                        }
                        if (mpOwner != nullptr && mpOwner->isHuman()) {
                            if (mShlId == nShlBase::SHL_ID_JOB08_CS09) {
                                f32 extendTime = 0.0f;
                                uHuman* pHm = static_cast<uHuman*>(mpOwner);
                                u32 lv = pHm->getCustomSkillLvJob(nHuman::JOB_ID_08, nHuman::CUSTOM_SKILL_ID_09);
                                if (nHuman::HM_SKILL_LV_NONE < lv && lv <= nHuman::HM_SKILL_LV_MAX) {
                                    u32 index = lv + 14;
                                    extendTime = pHm->getJobAdjustParam(index);
                                }
                                pShl->addExtendDieTime(extendTime);
                            }
                        }
                        if (getShlParam()->isUndeadShl) {
                            s32 undeadShlNo = getCheckHitUndeadShlIndex();
                            if (undeadShlNo >= 0) {
                                uShlBase* pUndeadShl = createNextShl(undeadShlNo, 0, true);
                                if (pUndeadShl != nullptr && getShlParam()->isLevelScale) {
                                    const f32 scale = getCustomSkillLevelScale();
                                    pUndeadShl->setScale(MtVector3(scale, scale, scale));
                                }
                            }
                        }
                    }
                }
            } else if (getShlParam()->isHitScrNextShl) {
                s32 shotIndex = getScrHitShlIndex();
                if (shotIndex >= 0) {
                    uShlBase* pShl = createNextShl(shotIndex, 0, true);
                    if (pShl != nullptr) {
                        if (getShlParam()->isLevelScale) {
                            const f32 scale = getCustomSkillLevelScale();
                            pShl->setScale(MtVector3(scale, scale, scale));
                        }
                        if (mpOwner != nullptr && mpOwner->isHuman()) {
                            if (mShlId == nShlBase::SHL_ID_JOB08_CS09) {
                                f32 extendTime = 0.0f;
                                uHuman* pHm = static_cast<uHuman*>(mpOwner);
                                u32 lv = pHm->getCustomSkillLvJob(nHuman::JOB_ID_08, nHuman::CUSTOM_SKILL_ID_09);
                                if (nHuman::HM_SKILL_LV_NONE < lv && lv <= nHuman::HM_SKILL_LV_MAX) {
                                    u32 index = lv + 14;
                                    extendTime = pHm->getJobAdjustParam(index);
                                }
                                pShl->addExtendDieTime(extendTime);
                            }
                        }
                    }
                }
            }
            requestKill();
        }
    }
}

void uShlMgcArrow::callbackCheck(cHitInfo* pHitInfo) {
    this->uShlBase::callbackCheck(pHitInfo);
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->mpDfdModel == nullptr) {
        return;
    }
    if ((pHitInfo->mpDfdModel->mUnitId & 200u) == 0) {
        return;
    }
    hitShlCreate(pHitInfo);
    setHitMark(mPos, 1.0f);
}

void uShlMgcArrow::callbackAttack(cHitInfo* pHitInfo) {
    this->uShlSpeed::callbackAttack(pHitInfo);
    if ((getShlParamBase()->shlOption & 256u) != 0) {
        if (pHitInfo->mpDfdModel != nullptr) {
            if ((pHitInfo->mpDfdModel->mUnitId & 288u) != 0) {
                return;
            }
        }
    }
    hitShlCreate(pHitInfo);
    if ((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(getShlParamBase()) + 712)) != 0) {
        if (pHitInfo != nullptr) {
            if (mpOwner != nullptr) {
                if (mpOwner->mIsHuman) {
                    if (mIsKillReq) {
                        return;
                    } else {
                        if (static_cast<uHuman*>(mpOwner)->isCorepoint(pHitInfo, nRegionStatus::CORE_POINT_TYPE_ALL)) {
                            createNextShl(*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(getShlParamBase()) + 588), 0u, false);
                            requestSE(static_cast<s32>(*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(getShlParamBase()) + 720)), mPos);
                            setHitMark(mHitPos, 1.0f);
                        } else {
                            setEffect(static_cast<s32>(*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(getShlParamBase()) + 716)));
                            requestSE(static_cast<s32>(*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(getShlParamBase()) + 724)), mPos);
                        }
                        requestKill();
                        return;
                    }
                } else {
                    return;
                }
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}

void uShlMgcArrow::hitShlCreate(cHitInfo* pHitInfo) {
    if (getShlParam()->isHitCheckNextShl && !mIsNextCreate) {
        mIsNextCreate = true;
        s32 shotIndex = getCheckHitShlIndex();
        if (shotIndex >= 0) {
            uShlBase* pShl = createNextShl(shotIndex, 0, true);
            if (pShl != nullptr) {
                if (getShlParam()->isLevelScale) {
                    pShl->setScale(MtVector3(getCustomSkillLevelScale()));
                }
                if (mpOwner != nullptr && mpOwner->isHuman()) {
                    if (mShlId == nShlBase::SHL_ID_JOB08_CS09) {
                        f32 extendTime = 0.0f;
                        uHuman* pHm = static_cast<uHuman*>(mpOwner);
                        u32 lv = pHm->getCustomSkillLvJob(nHuman::JOB_ID_08, nHuman::CUSTOM_SKILL_ID_09);
                        if (lv >= nHuman::HM_SKILL_LV_01 && lv <= nHuman::HM_SKILL_LV_10) {
                            u32 index = lv + 14;
                            extendTime = pHm->getJobAdjustParam(index);
                        }
                        pShl->addExtendDieTime(extendTime);
                    }
                }
                uShlFollowMove* pFollow = static_cast<uShlFollowMove*>(pShl->cast(uShlFollowMove::DTI));
                if (pFollow != nullptr) {
                    pFollow->setConstOwner(pHitInfo->mpDfdModel);
                }
                if (getShlParam()->isUndeadShl) {
                    s32 undeadShlNo = getCheckHitUndeadShlIndex();
                    if (undeadShlNo >= 0) {
                        uShlBase* pUndeadShl = createNextShl(undeadShlNo, 0, true);
                        if (pUndeadShl != nullptr) {
                            uShlFollowMove* pUndeadFollow = static_cast<uShlFollowMove*>(pUndeadShl->cast(uShlFollowMove::DTI));
                            if (pUndeadFollow != nullptr) {
                                pUndeadFollow->setConstOwner(pHitInfo->mpDfdModel);
                                if (getShlParam()->isLevelScale) {
                                    pUndeadFollow->setScale(MtVector3(getCustomSkillLevelScale()));
                                }
                                if (mpOwner != nullptr && mpOwner->isHuman()) {
                                    if (mShlId == nShlBase::SHL_ID_JOB08_CS09) {
                                        f32 extendTime = 0.0f;
                                        uHuman* pHm = static_cast<uHuman*>(mpOwner);
                                        u32 lv = pHm->getCustomSkillLvJob(nHuman::JOB_ID_08, nHuman::CUSTOM_SKILL_ID_09);
                                        if (lv >= nHuman::HM_SKILL_LV_01 && lv <= nHuman::HM_SKILL_LV_10) {
                                            u32 index = lv + 14;
                                            extendTime = pHm->getJobAdjustParam(index);
                                        }
                                        pUndeadFollow->addExtendDieTime(extendTime);
                                    }
                                }
                            }
                        }
                    }
                }
                if (getShlParam()->isCoreShl) {
                    s32 coreShlNo = getCheckHitCoreShlIndex();
                    if (coreShlNo >= 0) {
                        uShlBase* pCoreShl = createNextShl(coreShlNo, 0, true);
                        if (pCoreShl != nullptr) {
                            uShlFollowMove* pCoreFollow = static_cast<uShlFollowMove*>(pCoreShl->cast(uShlFollowMove::DTI));
                            if (pCoreFollow != nullptr) {
                                pCoreFollow->setConstOwner(pHitInfo->mpDfdModel);
                                if (getShlParam()->isLevelScale) {
                                    pCoreFollow->setScale(MtVector3(getCustomSkillLevelScale()));
                                }
                            }
                        }
                    }
                }
            }
        }
        requestKill();
    }
}

f32 uShlMgcArrow::getCustomSkillLevelScale() {
    f32 scale = 1.0f;
    if (mpOwner != nullptr && mpOwner->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpOwner);
        if (pHm->getContextPlayerInfo() != nullptr) {
            nHuman::HM_SKILL_LV lv = pHm->getContextPlayerInfo()->getCustomSkillLv(static_cast<nHuman::CUSTOM_SKILL_ENUM>(getShlParam()->colCustomId));
            switch (lv) {
            case 1:
                scale = getShlParam()->scale1;
                break;
            case 2:
                scale = getShlParam()->scale2;
                break;
            case 3:
                scale = getShlParam()->scale3;
                break;
            case 4:
                scale = getShlParam()->scale4;
                break;
            case 5:
                scale = getShlParam()->scale5;
                break;
            case 6:
                scale = getShlParam()->scale6;
                break;
            case 7:
                scale = getShlParam()->scale7;
                break;
            case 8:
                scale = getShlParam()->scale8;
                break;
            case 9:
                scale = getShlParam()->scale9;
                break;
            case 10:
                scale = getShlParam()->scale10;
                break;
            default:
                break;
            }
        }
    }
    return scale;
}

MtObject* uShlMgcArrow::MyDTI::newInstance() const {
    return new (16u) uShlMgcArrow;
}

inline uShlMgcArrow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlMgcArrow::MyDTI uShlMgcArrow::DTI("uShlMgcArrow", &::uShlHoming::DTI, 11248ul, 0u, 0u);

inline cShlParamMgcArrow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamMgcArrow::MyDTI cShlParamMgcArrow::DTI("cShlParamMgcArrow", &::cShlParamHoming::DTI, 736ul, 0u, 0u);

inline uShlJob08CS13::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlJob08CS13::MyDTI uShlJob08CS13::DTI("uShlJob08CS13", &::uShlMgcArrow::DTI, 11248ul, 0u, 0u);

inline cShlParamJob08CS13::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamJob08CS13::MyDTI cShlParamJob08CS13::DTI("cShlParamJob08CS13", &::cShlParamMgcArrow::DTI, 736ul, 0u, 0u);

