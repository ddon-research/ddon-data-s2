// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cpReaction.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtRandom.h"
#include "cBlowShrinkDmInfo.h"
#include "cHitInfoAfter.h"
#include "cParentRegionStatus.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpComponent.h"
#include "cpErosionEnemyBase.h"
#include "cpHpDamageCtrl.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "../../generated/shared/nAction.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nErosionEnemy.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAttackParam.h"
#include "rReaction.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "../../XFramework/uModel.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpReaction::getDTI() const {
    return cpReaction::DTI;
}

void* cpReaction::operator new(size_t sz, u32 align) {
    return cpReaction::getAllocator()->memAlloc(sz, align, cpReaction::DTI.getID());
}

cpReaction::cpReaction() {
    mprReaction = nullptr;
    mpModel = nullptr;
    mChoiceActNo = 0xFFFFFFFF;
    mChoiceOptionFlg = 0;
    mTriggerFlag = 0;
    mTriggerFreeWorkArray.mAutoDelete = true;
}

cpReaction::~cpReaction() {
    if (mprReaction == nullptr) {
        return;
    }
    mprReaction->release();
    mprReaction = nullptr;
}

void cpReaction::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

void cpReaction::setResource(rReaction* pRes) {
    if (mprReaction != nullptr) {
        mprReaction->release();
        mprReaction = nullptr;
    }
    mTriggerFlag = 0;
    mChoiceActNo = 0xFFFFFFFF;
    mChoiceOptionFlg = 0;
    mprReaction = pRes;
    if (pRes == nullptr) {
        return;
    }
    pRes->addRef();
    setTriggerFlag();
}

void cpReaction::setup() {
    this->cpComponent::setup();
    mpModel = static_cast<uDDOModel*>(getOwner());
}

void cpReaction::move() {
    if (mprReaction != nullptr) {
        if (mprReaction->getDataNum() != 0) {
            for (unsigned int i0_3 = 0;;) {
                cReaction* t0 = mprReaction->getData(i0_3);
                if (t0 != nullptr) {
                    if (i0_3 < mTriggerFreeWorkArray.mLength) {
                        if ((t0->mReactTrigger.mTrigger & 0xFFFFFFFEu) == 34) {
                            MtObject* t1 = mTriggerFreeWorkArray.mpArray[i0_3];
                            if (t1 != nullptr) {
                                cTriggerFree* pFree = static_cast<cTriggerFree*>(t1);
                                f32 t2 = pFree->mF32Free;
                                if (t2 > 0.0f) {
                                    f32 t3 = mpModel->mDeltaTime;
                                    pFree->mF32Free = t2 - t3;
                                    if (0.0f >= (t2 - t3)) {
                                        pFree->mF32Free = 0.0f;
                                        pFree->mU32Free = 0;
                                    }
                                }
                            }
                        }
                    }
                }
                if ((i0_3 + 1u) < mprReaction->getDataNum()) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

void cpReaction::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

bool cpReaction::isChoiceActNo() {
    u32 t0 = mpModel->getActMgrPtr()->getActionNo();
    return mChoiceActNo == t0;
}

u32 cpReaction::callbackShrink(cHitInfoAfter* pHitInfo) {
    if (pHitInfo != nullptr) {
        if (mpModel->isMaster()) {
            if ((mTriggerFlag & 2ul) != 0) {
                u32 actNo = selectReaction(*pHitInfo, nAction::REACT_TRG_SHRINK);
                if (actNo != 0xFFFFFFFFu) {
                    if (mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_DMG_SHRINK, pHitInfo, false)) {
                        return actNo;
                    }
                }
                return 0xFFFFFFFF;
            }
        }
    }
    return 0xFFFFFFFF;
}

u32 cpReaction::callbackBlow(cHitInfoAfter* pHitInfo) {
    if (pHitInfo != nullptr) {
        if (mpModel->isMaster()) {
            if ((mTriggerFlag & 4ul) != 0) {
                u32 actNo = selectReaction(*pHitInfo, nAction::REACT_TRG_BLOW);
                if (actNo != 0xFFFFFFFFu) {
                    if (mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_DMG_BLOW, pHitInfo, false)) {
                        return actNo;
                    }
                }
                return 0xFFFFFFFF;
            }
        }
    }
    return 0xFFFFFFFF;
}

u32 cpReaction::callbackDown(cHitInfoAfter* pHitInfo) {
    if (pHitInfo != nullptr) {
        if (mpModel->isMaster()) {
            if ((mTriggerFlag & 8ul) != 0) {
                u32 actNo = selectReaction(*pHitInfo, nAction::REACT_TRG_DOWN);
                if (actNo != 0xFFFFFFFFu) {
                    if (mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_DMG_DOWN, pHitInfo, false)) {
                        return actNo;
                    }
                }
                return 0xFFFFFFFF;
            }
        }
    }
    return 0xFFFFFFFF;
}

u32 cpReaction::callbackShake(cHitInfoAfter* pHitInfo) {
    if (pHitInfo != nullptr) {
        if (mpModel->isMaster()) {
            if ((mTriggerFlag & 16ul) != 0) {
                u32 actNo = selectReaction(*pHitInfo, nAction::REACT_TRG_TIRED);
                if (actNo != 0xFFFFFFFFu) {
                    if (mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_DMG_SHAKE, pHitInfo, false)) {
                        return actNo;
                    }
                }
                return 0xFFFFFFFF;
            }
        }
    }
    return 0xFFFFFFFF;
}

u32 cpReaction::callbackRegionBreak(cHitInfoAfter* pHitInfo) {
    // Approximate from the ELF
    if (pHitInfo != nullptr) {
        if (mpModel->isMaster()) {
            if ((mTriggerFlag & 0x20000ul) != 0) {
                u32 t0 = selectReaction(*pHitInfo, nAction::REACT_TRG_ALL_EROSION_BREAK);
                if (t0 == 0xFFFFFFFFu) {
                    if (((mTriggerFlag >> 8) & 2ul) != 0) {
                        u32 t1 = selectReaction(*pHitInfo, nAction::REACT_TRG_ALL_REGION_BREAK);
                        if (t1 == 0xFFFFFFFFu) {
                            if ((mTriggerFlag & 0x10000ul) != 0) {
                                u32 t2 = selectReaction(*pHitInfo, nAction::REACT_TRG_EROSION_BREAK);
                                if (t2 == 0xFFFFFFFFu) {
                                    if ((mTriggerFlag & 256ul) != 0) {
                                        u32 t3 = selectReaction(*pHitInfo, nAction::REACT_TRG_REGION_BREAK);
                                        if (t3 != 0xFFFFFFFFu) {
                                            if (mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_REGION_BREAK, pHitInfo, false)) {
                                                return t3;
                                            }
                                        }
                                        return 0xFFFFFFFF;
                                    }
                                } else {
                                    if (mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_REGION_BREAK, pHitInfo, false)) {
                                        return t2;
                                    }
                                }
                                return 0xFFFFFFFF;
                            } else {
                                if ((mTriggerFlag & 256ul) != 0) {
                                    u32 t3 = selectReaction(*pHitInfo, nAction::REACT_TRG_REGION_BREAK);
                                    if (t3 != 0xFFFFFFFFu) {
                                        if (mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_REGION_BREAK, pHitInfo, false)) {
                                            return t3;
                                        }
                                    }
                                    return 0xFFFFFFFF;
                                } else {
                                    return 0xFFFFFFFF;
                                }
                            }
                        } else {
                            if (mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_REGION_BREAK, pHitInfo, false)) {
                                return t1;
                            } else {
                                return 0xFFFFFFFF;
                            }
                        }
                    } else {
                        if ((mTriggerFlag & 0x10000ul) != 0) {
                            u32 t2 = selectReaction(*pHitInfo, nAction::REACT_TRG_EROSION_BREAK);
                            if (t2 == 0xFFFFFFFFu) {
                                if ((mTriggerFlag & 256ul) != 0) {
                                    u32 t3 = selectReaction(*pHitInfo, nAction::REACT_TRG_REGION_BREAK);
                                    if (t3 != 0xFFFFFFFFu) {
                                        if (mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_REGION_BREAK, pHitInfo, false)) {
                                            return t3;
                                        }
                                    }
                                    return 0xFFFFFFFF;
                                }
                            } else {
                                if (mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_REGION_BREAK, pHitInfo, false)) {
                                    return t2;
                                }
                            }
                            return 0xFFFFFFFF;
                        } else {
                            if ((mTriggerFlag & 256ul) != 0) {
                                u32 t3 = selectReaction(*pHitInfo, nAction::REACT_TRG_REGION_BREAK);
                                if (t3 != 0xFFFFFFFFu) {
                                    if (mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_REGION_BREAK, pHitInfo, false)) {
                                        return t3;
                                    }
                                }
                                return 0xFFFFFFFF;
                            } else {
                                return 0xFFFFFFFF;
                            }
                        }
                    }
                } else {
                    if (mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_REGION_BREAK, pHitInfo, false)) {
                        return t0;
                    } else {
                        return 0xFFFFFFFF;
                    }
                }
            } else {
                if (((mTriggerFlag >> 8) & 2ul) != 0) {
                    u32 t1 = selectReaction(*pHitInfo, nAction::REACT_TRG_ALL_REGION_BREAK);
                    if (t1 == 0xFFFFFFFFu) {
                        if ((mTriggerFlag & 0x10000ul) != 0) {
                            u32 t2 = selectReaction(*pHitInfo, nAction::REACT_TRG_EROSION_BREAK);
                            if (t2 == 0xFFFFFFFFu) {
                                if ((mTriggerFlag & 256ul) != 0) {
                                    u32 t3 = selectReaction(*pHitInfo, nAction::REACT_TRG_REGION_BREAK);
                                    if (t3 != 0xFFFFFFFFu) {
                                        if (mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_REGION_BREAK, pHitInfo, false)) {
                                            return t3;
                                        }
                                    }
                                    return 0xFFFFFFFF;
                                }
                            } else {
                                if (mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_REGION_BREAK, pHitInfo, false)) {
                                    return t2;
                                }
                            }
                            return 0xFFFFFFFF;
                        } else {
                            if ((mTriggerFlag & 256ul) != 0) {
                                u32 t3 = selectReaction(*pHitInfo, nAction::REACT_TRG_REGION_BREAK);
                                if (t3 != 0xFFFFFFFFu) {
                                    if (mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_REGION_BREAK, pHitInfo, false)) {
                                        return t3;
                                    }
                                }
                                return 0xFFFFFFFF;
                            } else {
                                return 0xFFFFFFFF;
                            }
                        }
                    } else {
                        if (mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_REGION_BREAK, pHitInfo, false)) {
                            return t1;
                        } else {
                            return 0xFFFFFFFF;
                        }
                    }
                } else {
                    if ((mTriggerFlag & 0x10000ul) != 0) {
                        u32 t2 = selectReaction(*pHitInfo, nAction::REACT_TRG_EROSION_BREAK);
                        if (t2 == 0xFFFFFFFFu) {
                            if ((mTriggerFlag & 256ul) != 0) {
                                u32 t3 = selectReaction(*pHitInfo, nAction::REACT_TRG_REGION_BREAK);
                                if (t3 != 0xFFFFFFFFu) {
                                    if (mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_REGION_BREAK, pHitInfo, false)) {
                                        return t3;
                                    }
                                }
                                return 0xFFFFFFFF;
                            }
                        } else {
                            if (mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_REGION_BREAK, pHitInfo, false)) {
                                return t2;
                            }
                        }
                        return 0xFFFFFFFF;
                    } else {
                        if ((mTriggerFlag & 256ul) != 0) {
                            u32 t3 = selectReaction(*pHitInfo, nAction::REACT_TRG_REGION_BREAK);
                            if (t3 != 0xFFFFFFFFu) {
                                if (mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_REGION_BREAK, pHitInfo, false)) {
                                    return t3;
                                }
                            }
                            return 0xFFFFFFFF;
                        } else {
                            return 0xFFFFFFFF;
                        }
                    }
                }
            }
        } else {
            return 0xFFFFFFFF;
        }
    } else {
        return 0xFFFFFFFF;
    }
}

u32 cpReaction::callbackRegionHit(cHitInfoAfter* pHitInfo) {
    if (pHitInfo != nullptr) {
        if (mpModel->isMaster()) {
            if ((mTriggerFlag & 1024ul) != 0) {
                u32 actNo = selectReaction(*pHitInfo, nAction::REACT_TRG_REGION_HIT);
                if (actNo != 0xFFFFFFFFu) {
                    if (mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_DMG_LOWEST, pHitInfo, false)) {
                        return actNo;
                    }
                }
                return 0xFFFFFFFF;
            }
        }
    }
    return 0xFFFFFFFF;
}

u32 cpReaction::callbackDamageAfter(cHitInfoAfter* pHitInfo) {
    if (pHitInfo != nullptr) {
        if (mpModel->isMaster()) {
            if ((mTriggerFlag & 0x400000000ul) != 0) {
                u32 actNo = selectReaction(*pHitInfo, nAction::REACT_TRG_CONTINUE_DAMAGE);
                if (actNo != 0xFFFFFFFFu) {
                    if (mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_DMG_LOWEST, pHitInfo, false)) {
                        return actNo;
                    }
                }
                return 0xFFFFFFFF;
            }
        }
    }
    return 0xFFFFFFFF;
}

u32 cpReaction::callbackYoroyoro(cHitInfoAfter* pHitInfo) {
    if (pHitInfo != nullptr) {
        if (mpModel->isMaster()) {
            if ((mTriggerFlag & 0x200000000ul) != 0) {
                u32 actNo = selectReaction(*pHitInfo, nAction::REACT_TRG_YOROYORO);
                if (actNo != 0xFFFFFFFFu) {
                    if (mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_DMG_YOROYORO, pHitInfo, false)) {
                        return actNo;
                    }
                }
                return 0xFFFFFFFF;
            }
        }
    }
    return 0xFFFFFFFF;
}

u32 cpReaction::callbackGuard(cHitInfo* pHitInfo) {
    u32 actNo = 0xFFFFFFFF;
    if (pHitInfo == nullptr) {
        return actNo;
    }
    if (!mpModel->isMaster()) {
        return actNo;
    }
    cHitInfoAfter dummy;
    dummy.mCommonInfo.mpAtkModel = pHitInfo->mpAtkModel;
    if (pHitInfo->mpAtkModel != nullptr && pHitInfo->mpAtkModel->isShlBase()) {
        uShlBase* pShlBase = static_cast<uShlBase*>(pHitInfo->mpAtkModel);
        dummy.mCommonInfo.mIsAttackerShl = true;
        dummy.mCommonInfo.mpShlOwnerModel = pShlBase->getOwner();
    }
    if (mTriggerFlag & (1ull << nAction::REACT_TRG_GUARD)) {
        actNo = selectReaction(dummy, nAction::REACT_TRG_GUARD);
        if (actNo != 0xFFFFFFFF) {
            if (!mpModel->getActMgrPtr()->checkPriority(nAction::PRIO_REACTION, &dummy, false)) {
                return 0xFFFFFFFF;
            }
        }
    }
    return actNo;
}

void cpReaction::setTriggerFlag() {
    if (mprReaction == nullptr) {
        return;
    }
    for (u32 i = 0; i < mprReaction->getDataNum(); i++) {
        cReaction* pReact = mprReaction->getData(i);
        if (pReact != nullptr && pReact->mReactTrigger.mTrigger != 0) {
            mTriggerFlag |= 1ull << pReact->mReactTrigger.mTrigger;
        }
    }
    for (u32 i = 0; i < mprReaction->getDataNum(); i++) {
        cTriggerFree* pTrg = new (16) cTriggerFree();
        if (pTrg != nullptr) {
            mTriggerFreeWorkArray.add(pTrg);
        }
    }
}

__attribute__((weak)) u32 cpReaction::selectReaction(cHitInfoAfter& hitInfo, nAction::REACT_TRG trg) {
    DDON_STUB("cpReaction::selectReaction")
    return {};
}

bool cpReaction::isTriggerCheck(cHitInfoAfter& hitInfo, cReaction* pReact, nAction::REACT_TRG trg, u32 index) {
    bool result = false;
    cpHpDamageCtrl* pHpDmgCtrl = mpModel->getHpDamageCtrlPtr();
    if (pHpDmgCtrl != nullptr) {
        if (pHpDmgCtrl->isRequestDie() || mpModel->isDead()) {
            if (!(pReact->mOptionFlg & FLG_DEAD_REACTION)) {
                return false;
            }
        }
    }
    if (pReact->mReactTrigger.mTrigger == trg) {
            switch (trg) {
        case nAction::REACT_TRG_SHRINK:
        case nAction::REACT_TRG_BLOW:
        case nAction::REACT_TRG_DOWN:
        case nAction::REACT_TRG_TIRED:
        case nAction::REACT_TRG_YOROYORO:
            result = true;
            break;
        case nAction::REACT_TRG_REGION_BREAK:
        case nAction::REACT_TRG_REGION_HIT: {
            const cParentRegionStatus* pRegion = hitInfo.mCommonInfo.mpParentRegion[0];
            if (pRegion != nullptr) {
                if (pRegion->getHpMax() != 0) {
                    result = pRegion->getNo() == pReact->mReactTrigger.mParam;
                }
            }
            break;
        }
        case nAction::REACT_TRG_ALL_REGION_BREAK: {
            u32 useRegionNoBit = 0;
            u32 breakRegionNoBit = 0;
            for (u32 i = 1; i < 10; i++) {
                if (mpModel->isUsedPRegion(i)) {
                    useRegionNoBit |= 1 << i;
                    if (mpModel->isDead(i)) {
                        breakRegionNoBit |= 1 << i;
                    }
                }
            }
            result = useRegionNoBit == breakRegionNoBit;
            break;
        }
        case nAction::REACT_TRG_EROSION_BREAK:
        case nAction::REACT_TRG_ALL_EROSION_BREAK:
            if (mpModel->isEnemy()) {
                uEnemy* pEnemy = static_cast<uEnemy*>(mpModel);
                if (pEnemy->isErosionEnemy()) {
                    cpErosionEnemyBase* pErosionEnemy = pEnemy->getErosionEnemyBase();
                                    if (trg == nAction::REACT_TRG_ALL_EROSION_BREAK) {
                    if (pErosionEnemy->getErosionRealLevel() != nErosionEnemyBase::EROSION_LEVEL_NONE) {
                        break;
                    }
                    const cParentRegionStatus* pRegion = hitInfo.mCommonInfo.mpParentRegion[0];
                    result = nErosionEnemy::isErosionRegion(pRegion->getRegionCategory());
                }
                    if (trg == nAction::REACT_TRG_EROSION_BREAK) {
                        result = pErosionEnemy->isErosionRegionActive(static_cast<nRegionStatus::P_REGION_CATEGORY>(pReact->mReactTrigger.mParam));
                    }
                }
            }
            break;
        case nAction::REACT_TRG_CONTINUE_DAMAGE: {
            bool hitResult = false;
            cAttackParam* pAp = hitInfo.mCommonInfo.mpAttackParam;
            cHpDamageInfo* pDmg = &hitInfo.mHpDamageInfo;
            if (pAp != nullptr && pDmg != nullptr) {
                switch (pReact->mReactTrigger.mParam) {
                case 1:
                    if (pAp->mPhysAttackRate > 0.0f) {
                        hitResult = true;
                    }
                    break;
                case 2:
                    if (pAp->mMgcAttackRate > 0.0f) {
                        hitResult = true;
                    }
                    break;
                default:
                    hitResult = true;
                    break;
                }
            }
            if (hitResult) {
                cTriggerFree* pFree = mTriggerFreeWorkArray.at(index);
                if (pFree != nullptr) {
                    if (pFree->mF32Free > 0.0f) {
                        pFree->mF32Free = pReact->mReactTrigger.mParam1;
                        if (pFree->mU32Free != 0xffffffff) {
                            pFree->mU32Free++;
                        }
                        result = pFree->mU32Free >= pReact->mReactTrigger.mCount;
                    } else {
                        pFree->mF32Free = pReact->mReactTrigger.mParam1;
                        pFree->mU32Free = 0;
                        result = pReact->mReactTrigger.mCount == 0;
                    }
                }
            }
            break;
        }
        case nAction::REACT_TRG_GUARD: {
            cTriggerFree* pFree = mTriggerFreeWorkArray.at(index);
            if (pFree != nullptr) {
                if (pFree->mF32Free > 0.0f) {
                    pFree->mF32Free = pReact->mReactTrigger.mParam1;
                    if (pFree->mU32Free != 0xffffffff) {
                        pFree->mU32Free++;
                    }
                    if (pFree->mU32Free >= pReact->mReactTrigger.mCount) {
                        result = MtRandom::getInstance().randomU32() % 100 < pReact->mReactTrigger.mParam;
                    }
                } else {
                    pFree->mF32Free = pReact->mReactTrigger.mParam1;
                    pFree->mU32Free = 0;
                    result = pReact->mReactTrigger.mCount == 0;
                }
            }
            break;
        }
        }
    }
    return result;
}

bool cpReaction::checkCondition(cReaction* pReact, cHitInfoAfter& hitInfo) {
    bool result = false;
    bool first_calc = true;
    if (pReact != nullptr) {
        if (pReact->mAllCondition) {
            return true;
        }
        for (u32 i = 0; i < 4; i++) {
            cReaction::cCondition& cond = pReact->mReactCondition[i];
            bool isAnd = cond.mCkAndOR == 1;
            bool tmp = false;
            switch (cond.mCondition) {
            case 1:
                tmp = checkCondAction(cond);
                break;
            case 2:
                tmp = checkCondObjStatus(cond);
                break;
            case 3:
                tmp = checkCondMotSequence(cond);
                break;
            case 4:
                tmp = checkCondLife(cond);
                break;
            case 5:
                tmp = checkCondCondition(cond);
                break;
            case 6:
                tmp = checkCondDamageAng(cond, hitInfo);
                break;
            case 7:
                tmp = checkCondRegionBreak(cond);
                break;
            case 8:
                tmp = checkCondObjStatusExt(cond);
                break;
            case 9:
                tmp = checkCondRage(cond);
                break;
            case 10:
                tmp = checkCondDistAttacker(cond, hitInfo);
                break;
            default:
                continue;
            }
                    if (cond.mReverse) {
            tmp = !tmp;
        }
            if (first_calc) {
                result = tmp;
                first_calc = false;
            } else if (isAnd) {
                            result &= tmp;
            } else {
                            result |= tmp;
            }
        }
    }
    return result;
}

__attribute__((weak)) bool cpReaction::checkCondDamageAng(cReaction::cCondition& cond, cHitInfoAfter& hitInfo) {
    DDON_STUB("cpReaction::checkCondDamageAng")
    return {};
}

MtObject* cpReaction::MyDTI::newInstance() const {
    return new (16u) cpReaction;
}

const MtDTI& cpReaction::cTriggerFree::getDTI() const {
    return cpReaction::cTriggerFree::DTI;
}

MtObject* cpReaction::cTriggerFree::MyDTI::newInstance() const {
    return new (16u) cpReaction::cTriggerFree;
}

inline cpReaction::cTriggerFree::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpReaction::cTriggerFree::MyDTI cpReaction::cTriggerFree::DTI("cpReaction::cTriggerFree", &::MtObject::DTI, 16ul, 0u, 0u);

inline cpReaction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpReaction::MyDTI cpReaction::DTI("cpReaction", &::cpComponent::DTI, 152ul, 0u, 0u);

template MtTypedArray<cpReaction::cTriggerFree>::~MtTypedArray();

