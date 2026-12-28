// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpEnemyReact.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtRandom.h"
#include "cHitInfoAfter.h"
#include "../../XFramework/cResource.h"
#include "cThinkMgr.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpComponent.h"
#include "cpEnemyThink.h"
#include "cpHpDamageCtrl.h"
#include "cpObjCollision.h"
#include "cpSequenceCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAttackParam.h"
#include "rEnemyReactResEx.h"
#include "uCharacter.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpEnemyReact::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpEnemyReact::MyDTI cpEnemyReact::DTI("cpEnemyReact", &::cpComponent::DTI, 720ul, 0u, 0u);

MtObject* cpEnemyReact::MyDTI::newInstance() const {
    return new (16u) cpEnemyReact;
}

void* cpEnemyReact::operator new(size_t sz, u32 align) {
    return cpEnemyReact::getAllocator()->memAlloc(sz, align, cpEnemyReact::DTI.getID());
}

cpEnemyReact::cpEnemyReact() {
    for (u32 i = 0; i < 8; i++) {
        mpEnemyReactRes[i] = nullptr;
        mEnemyReactManager[i].init();
    }
}

cpEnemyReact::~cpEnemyReact() {
    for (u32 i = 0; i < 8; i++) {
        if (mpEnemyReactRes[i] != nullptr) {
            mpEnemyReactRes[i]->release();
            mpEnemyReactRes[i] = nullptr;
        }
    }
}

cEnemyReactIndividual::~cEnemyReactIndividual() {
}

void cpEnemyReact::setup() {
    this->cpComponent::setup();
}

void cpEnemyReact::updatePtr() {
    this->cpComponent::updatePtr();
}

__attribute__((weak)) bool cpEnemyReact::checkReaction(u32 reactCheckType, uDDOModel* pDdoModel, cHitInfoAfter* pHitInfoAfter, cHitInfo* pHitInfo) {
    DDON_STUB("cpEnemyReact::checkReaction")
    return {};
}

bool cpEnemyReact::resetCheck(u32 idx, u32 reactCheckType) {
    if (idx > 7u) {
        return false;
    } else {
        switch (reactCheckType) {
            case 0:
            {
                if (mEnemyReactManager[idx].mResetType == 2) {
                    if (mEnemyReactManager[idx].mResetTimer >= mEnemyReactManager[idx].mFResetParam) {
                        mEnemyReactManager[idx].mUCount = 0;
                        mEnemyReactManager[idx].mFCount = 0.0f;
                        mEnemyReactManager[idx].mResetTimer = 0.0f;
                        mEnemyReactManager[idx].mResetType = 1;
                        mEnemyReactManager[idx].mEnable = false;
                        mEnemyReactManager[idx].mResetTypeBlow = false;
                        mEnemyReactManager[idx].mResetTypeBlowCount = 0;
                        mEnemyReactManager[idx].mResetTypeShrink = false;
                        mEnemyReactManager[idx].mResetTypeShrinkCount = 0;
                        mEnemyReactManager[idx].mResetTypeDown = false;
                        mEnemyReactManager[idx].mShrinkCount = 0;
                        mEnemyReactManager[idx].mDownCount = 0;
                        mEnemyReactManager[idx].mUResetParam = 0;
                        mEnemyReactManager[idx].mBlowCount = 0;
                        mEnemyReactManager[idx].mResetTypeDownCount = 0;
                        mEnemyReactManager[idx].mFResetParam = 0.0f;
                        mEnemyReactManager[idx].mResetTiming = true;
                        return true;
                    } else {
                        return false;
                    }
                } else {
                    return false;
                }
                break;
            }
            case 1:
            {
                if (mEnemyReactManager[idx].mResetTypeShrink) {
                    if (mEnemyReactManager[idx].mShrinkCount < mEnemyReactManager[idx].mResetTypeShrinkCount) {
                        return false;
                    } else {
                        mEnemyReactManager[idx].mUCount = 0;
                        mEnemyReactManager[idx].mFCount = 0.0f;
                        mEnemyReactManager[idx].mResetTimer = 0.0f;
                        mEnemyReactManager[idx].mResetType = 1;
                        mEnemyReactManager[idx].mEnable = false;
                        mEnemyReactManager[idx].mResetTypeBlow = false;
                        mEnemyReactManager[idx].mResetTypeBlowCount = 0;
                        mEnemyReactManager[idx].mResetTypeShrink = false;
                        mEnemyReactManager[idx].mResetTypeShrinkCount = 0;
                        mEnemyReactManager[idx].mResetTypeDown = false;
                        mEnemyReactManager[idx].mShrinkCount = 0;
                        mEnemyReactManager[idx].mDownCount = 0;
                        mEnemyReactManager[idx].mUResetParam = 0;
                        mEnemyReactManager[idx].mBlowCount = 0;
                        mEnemyReactManager[idx].mResetTypeDownCount = 0;
                        mEnemyReactManager[idx].mFResetParam = 0.0f;
                        mEnemyReactManager[idx].mResetTiming = true;
                        return true;
                    }
                } else {
                    return false;
                }
                break;
            }
            case 2:
            {
                if (mEnemyReactManager[idx].mResetTypeBlow) {
                    if (mEnemyReactManager[idx].mBlowCount < mEnemyReactManager[idx].mResetTypeBlowCount) {
                        return false;
                    } else {
                        mEnemyReactManager[idx].mUCount = 0;
                        mEnemyReactManager[idx].mFCount = 0.0f;
                        mEnemyReactManager[idx].mResetTimer = 0.0f;
                        mEnemyReactManager[idx].mResetType = 1;
                        mEnemyReactManager[idx].mEnable = false;
                        mEnemyReactManager[idx].mResetTypeBlow = false;
                        mEnemyReactManager[idx].mResetTypeBlowCount = 0;
                        mEnemyReactManager[idx].mResetTypeShrink = false;
                        mEnemyReactManager[idx].mResetTypeShrinkCount = 0;
                        mEnemyReactManager[idx].mResetTypeDown = false;
                        mEnemyReactManager[idx].mShrinkCount = 0;
                        mEnemyReactManager[idx].mDownCount = 0;
                        mEnemyReactManager[idx].mUResetParam = 0;
                        mEnemyReactManager[idx].mBlowCount = 0;
                        mEnemyReactManager[idx].mResetTypeDownCount = 0;
                        mEnemyReactManager[idx].mFResetParam = 0.0f;
                        mEnemyReactManager[idx].mResetTiming = true;
                        return true;
                    }
                } else {
                    return false;
                }
                break;
            }
            case 3:
            {
                if (mEnemyReactManager[idx].mResetTypeShrink) {
                    if (mEnemyReactManager[idx].mDownCount < mEnemyReactManager[idx].mResetTypeDownCount) {
                        return false;
                    } else {
                        mEnemyReactManager[idx].mUCount = 0;
                        mEnemyReactManager[idx].mFCount = 0.0f;
                        mEnemyReactManager[idx].mResetTimer = 0.0f;
                        mEnemyReactManager[idx].mResetType = 1;
                        mEnemyReactManager[idx].mEnable = false;
                        mEnemyReactManager[idx].mResetTypeBlow = false;
                        mEnemyReactManager[idx].mResetTypeBlowCount = 0;
                        mEnemyReactManager[idx].mResetTypeShrink = false;
                        mEnemyReactManager[idx].mResetTypeShrinkCount = 0;
                        mEnemyReactManager[idx].mResetTypeDown = false;
                        mEnemyReactManager[idx].mShrinkCount = 0;
                        mEnemyReactManager[idx].mDownCount = 0;
                        mEnemyReactManager[idx].mUResetParam = 0;
                        mEnemyReactManager[idx].mBlowCount = 0;
                        mEnemyReactManager[idx].mResetTypeDownCount = 0;
                        mEnemyReactManager[idx].mFResetParam = 0.0f;
                        mEnemyReactManager[idx].mResetTiming = true;
                        return true;
                    }
                } else {
                    return false;
                }
                break;
            }
            case 4:
            {
                if (mEnemyReactManager[idx].mResetType == 3) {
                    if (mEnemyReactManager[idx].mFCount >= mEnemyReactManager[idx].mFResetParam) {
                        mEnemyReactManager[idx].mUCount = 0;
                        mEnemyReactManager[idx].mFCount = 0.0f;
                        mEnemyReactManager[idx].mResetTimer = 0.0f;
                        mEnemyReactManager[idx].mResetType = 1;
                        mEnemyReactManager[idx].mEnable = false;
                        mEnemyReactManager[idx].mResetTypeBlow = false;
                        mEnemyReactManager[idx].mResetTypeBlowCount = 0;
                        mEnemyReactManager[idx].mResetTypeShrink = false;
                        mEnemyReactManager[idx].mResetTypeShrinkCount = 0;
                        mEnemyReactManager[idx].mResetTypeDown = false;
                        mEnemyReactManager[idx].mShrinkCount = 0;
                        mEnemyReactManager[idx].mDownCount = 0;
                        mEnemyReactManager[idx].mUResetParam = 0;
                        mEnemyReactManager[idx].mBlowCount = 0;
                        mEnemyReactManager[idx].mResetTypeDownCount = 0;
                        mEnemyReactManager[idx].mFResetParam = 0.0f;
                        mEnemyReactManager[idx].mResetTiming = true;
                        return true;
                    } else {
                        return false;
                    }
                } else {
                    return false;
                }
                break;
            }
            default:
            {
                return false;
            }
        }
    }
}

bool cpEnemyReact::checkPlayType(u32 reactCheckType, rEnemyReactResEx* pRes, uDDOModel* pDdoModel, cHitInfoAfter* pHitInfoAfter, cHitInfo* pHitInfo) {
    bool result = false;
    if (pRes == nullptr || pDdoModel == nullptr) {
        return false;
    }
    if (!checkNonTesNo(pRes->mPlayTypeGuard, reactCheckType == 5)) {
        return false;
    }
    if (pDdoModel->isCharacter()) {
        if (!checkNonTesNo(pRes->mPlayTypeNamed, static_cast<uCharacter*>(pDdoModel)->isNamed())) {
            return false;
        }
        if (!checkNonTesNo(pRes->mPlayTypeNanteki, static_cast<uCharacter*>(pDdoModel)->isBloodEnemy())) {
            return false;
        }
    }
    if (pDdoModel->isEnemy()) {
        uEnemy* pEnemy = static_cast<uEnemy*>(pDdoModel);
        if (!checkNonTesNo(pRes->mPlayTypeAnger, pEnemy->isStatusRage())) {
            return false;
        }
        if (pRes->mPlayTypeUseSeq != 1) {
            if (pDdoModel->getSequenceCtrlPtr() != nullptr) {
                u32 seqTrg = pDdoModel->getSequenceCtrlPtr()->getSequenceTrg(1, MOT_BASE);
                u32 shift = pRes->mPlayTypeSeqNo;
                if (shift > 30) {
                    return false;
                }
                if (!checkNonTesNo(pRes->mPlayTypeUseSeq, (seqTrg & (1u << shift)) != 0)) {
                    return false;
                }
                u32 seqWorkNo = pDdoModel->mMotion[MOT_BASE].getSequenceWork(1, pRes->mPlayTypeSeqNo);
                if (!checkNonTesNo(pRes->mPlayTypeUseSeqWorkNo, seqWorkNo == pRes->mPlayTypeSeqWorkNo)) {
                    return false;
                }
            }
        }
    }
    const cAttackParam* pAttack = nullptr;
    if (pHitInfoAfter != nullptr) {
        pAttack = pHitInfoAfter->mCommonInfo.mpAttackParam;
    }
    if (pHitInfo != nullptr) {
        pAttack = pHitInfo->getAttackParam();
    }
    if (pAttack != nullptr) {
        if (!checkNonTesNo(pRes->mPlayTypeYojinoboriAttack, (pAttack->mClimbAttackFlag2 & 1) != 0)) {
            return false;
        }
    }
    if (pRes->mPlayTypeHP) {
        bool reverse = pRes->mPlayTypeHPParamReverse;
        result = !reverse;
        f32 hprate = pDdoModel->getHpRate(0) * 100.0f;
        if (pRes->mPlayTypeHPParam[1] > pRes->mPlayTypeHPParam[0]) {
            if (!(hprate >= pRes->mPlayTypeHPParam[0])) {
                result = reverse;
            } else if (!(pRes->mPlayTypeHPParam[1] > hprate)) {
                result = reverse;
            }
        } else {
            if (!(hprate >= pRes->mPlayTypeHPParam[1])) {
                result = reverse;
            } else if (!(pRes->mPlayTypeHPParam[0] > hprate)) {
                result = reverse;
            }
        }
    }
    return !result;
}

bool cpEnemyReact::checkCountConditions(u32 reactCheckType, rEnemyReactResEx* pRes, uDDOModel* pDdoModel, cHitInfoAfter* pHitInfoAfter, cHitInfo* pHitInfo) {
    bool b14_0;
    if (pDdoModel != nullptr) {
        if (pRes != nullptr) {
            if (reactCheckType == 1) {
                return pRes->mCountType[1];
            }
        } else {
            b14_0 = false;
            return b14_0;
        }
    } else {
        b14_0 = false;
        return b14_0;
    }
    if (reactCheckType == 2) {
        return pRes->mCountType[0];
    }
    if ((reactCheckType & 0xFFFFFFFEu) == 4) {
        if (pRes->mCountType[2]) {
            if ((pDdoModel->mObjStatus & 512ul) != 0) {
                b14_0 = true;
                return b14_0;
            }
        }
        cAttackParam* v3_1;
        if (pHitInfoAfter == nullptr) {
            v3_1 = nullptr;
        } else {
            v3_1 = pHitInfoAfter->mCommonInfo.mpAttackParam;
        }
        cAttackParam* v4_1;
        if (pHitInfo == nullptr) {
            v4_1 = v3_1;
        } else {
            v4_1 = pHitInfo->getAttackParam();
        }
        if (v4_1 != nullptr) {
            if (pRes->mCountType[3]) {
                if (v4_1->mAttackType2 == 0) {
                    b14_0 = true;
                    return b14_0;
                }
            }
            if (pRes->mCountType[4]) {
                if (v4_1->mAttackType2 == 1) {
                    b14_0 = true;
                    return b14_0;
                }
            }
            if (pRes->mCountType[5]) {
                if (v4_1->mAttackType2 == 2) {
                    b14_0 = true;
                    return b14_0;
                }
            }
            if (pRes->mCountType[11]) {
                if (v4_1->mElementType2 == 1) {
                    b14_0 = true;
                    return b14_0;
                }
            }
            if (pRes->mCountType[6]) {
                if (v4_1->mElementType2 == 2) {
                    b14_0 = true;
                    return b14_0;
                }
            }
            if (pRes->mCountType[7]) {
                if (v4_1->mElementType2 == 3) {
                    b14_0 = true;
                    return b14_0;
                }
            }
            if (pRes->mCountType[8]) {
                if (v4_1->mElementType2 == 4) {
                    b14_0 = true;
                    return b14_0;
                }
            }
            if (pRes->mCountType[9]) {
                if (v4_1->mElementType2 == 5) {
                    b14_0 = true;
                    return b14_0;
                }
            }
            if (pRes->mCountType[10]) {
                if (v4_1->mElementType2 == 6) {
                    b14_0 = true;
                    return b14_0;
                }
            }
        }
    }
    b14_0 = false;
    return b14_0;
}

void cpEnemyReact::move() {
    if (!mActive) {
        return;
    }
    if (getOwner() == nullptr) {
        return;
    }
    addTimer(static_cast<cUnit*>(getOwner())->getDeltaTime());
    mEnemyReactManager[0].mResetTiming = false;
    mEnemyReactManager[1].mResetTiming = false;
    mEnemyReactManager[2].mResetTiming = false;
    mEnemyReactManager[3].mResetTiming = false;
    mEnemyReactManager[4].mResetTiming = false;
    mEnemyReactManager[5].mResetTiming = false;
    mEnemyReactManager[6].mResetTiming = false;
    mEnemyReactManager[7].mResetTiming = false;
}

void cpEnemyReact::addTimer(f32 ftimer) {
    for (u32 i = 0; i < ENEMY_RECT_RES_NUM; ++i) {
        if (mEnemyReactManager[i].mEnable) {
            mEnemyReactManager[i].mResetTimer += ftimer;
        } else {
            mEnemyReactManager[i].mResetTimer = 0.0f;
        }
    }
    resetCheck(0);
}

void cpEnemyReact::setResource(u32 index, rEnemyReactResEx* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (index <= 7u) {
        if (mpEnemyReactRes[index] != nullptr) {
            mpEnemyReactRes[index]->cResource::release();
            mpEnemyReactRes[index] = nullptr;
        }
        mpEnemyReactRes[index] = pRes;
        pRes->addRef();
        mEnemyReactManager[index].mUCount = 0;
        mEnemyReactManager[index].mFCount = 0.0f;
        mEnemyReactManager[index].mResetTimer = 0.0f;
        mEnemyReactManager[index].mResetType = 1;
        mEnemyReactManager[index].mEnable = false;
        mEnemyReactManager[index].mResetTypeBlow = false;
        mEnemyReactManager[index].mResetTypeBlowCount = 0;
        mEnemyReactManager[index].mResetTypeShrink = false;
        mEnemyReactManager[index].mResetTypeShrinkCount = 0;
        mEnemyReactManager[index].mResetTypeDown = false;
        mEnemyReactManager[index].mShrinkCount = 0;
        mEnemyReactManager[index].mDownCount = 0;
        mEnemyReactManager[index].mUResetParam = 0;
        mEnemyReactManager[index].mBlowCount = 0;
        mEnemyReactManager[index].mResetTypeDownCount = 0;
        mEnemyReactManager[index].mFResetParam = 0.0f;
    }
}

const MtDTI& cpEnemyReact::getDTI() const {
    return cpEnemyReact::DTI;
}

