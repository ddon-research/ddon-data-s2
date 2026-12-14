// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "cpHpDamageCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProfiler.h"
#include "cBlowShrinkDmInfo.h"
#include "cBlowShrinkInfo.h"
#include "cCharParamEnemy.h"
#include "cChildRegionStatus.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cDamageMsg.h"
#include "cDelegate.h"
#include "cGUIUtility.h"
#include "cGuardInfo.h"
#include "cHitInfoAfter.h"
#include "cHitInfoAfterLocal.h"
#include "cOcdBase.h"
#include "cParentRegionStatus.h"
#include "../../XFramework/cResource.h"
#include "cStaminaCtrl.h"
#include "../../XFramework/cUnit.h"
#include "cUnitDieInfo.h"
#include "cpComponent.h"
#include "cpErosionEnemy.h"
#include "cpInvincibleCtrl.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpRootComponent.h"
#include "../../generated/shared/nDDOGame.h"
#include "nDDOUtility.h"
#include "nEnemyID.h"
#include "../../generated/shared/nErosionEnemy.h"
#include "nJobParam.h"
#include "nObjCollision.h"
#include "nOcdMsg.h"
#include "nRegionStatus.h"
#include "rAttackParam.h"
#include "rCalcDamage.h"
#include "rCollNode.h"
#include "rRegionBreakInfo.h"
#include "rRegionStatusParam.h"
#include "rSoundHitInfo.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sMain.h"
#include "sObjCollision.h"
#include "sQuestManagerExt.h"
#include "sSetManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sWorkRate.h"
#include "uCharacter.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uOmModel.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cDamageEffInfo::getDTI() const {
    return cDamageEffInfo::DTI;
}

inline cDamageEffInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDamageEffInfo::MyDTI cDamageEffInfo::DTI("cDamageEffInfo", &::MtObject::DTI, 112ul, 0u, 0u);

MtObject* cDamageEffInfo::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) cDamageEffInfo;
}

const MtDTI& cDamageSeInfo::getDTI() const {
    return cDamageSeInfo::DTI;
}

inline cDamageSeInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDamageSeInfo::MyDTI cDamageSeInfo::DTI("cDamageSeInfo", &::MtObject::DTI, 144ul, 0u, 0u);

MtObject* cDamageSeInfo::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) cDamageSeInfo;
}

const MtDTI& cpHpDamageCtrl::getDTI() const {
    return cpHpDamageCtrl::DTI;
}

void* cpHpDamageCtrl::operator new(size_t sz, u32 align) {
    return cpHpDamageCtrl::getAllocator()->memAlloc(sz, align, cpHpDamageCtrl::DTI.getID());
}

__attribute__((noinline)) cpHpDamageCtrl::~cpHpDamageCtrl() {
    DDON_STUB("cpHpDamageCtrl::~cpHpDamageCtrl")
    /* stub */
}

void cpHpDamageCtrl::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

__attribute__((weak)) void cpHpDamageCtrl::setup() {
    DDON_STUB("cpHpDamageCtrl::setup")
    /* stub */
}

__attribute__((weak)) void cpHpDamageCtrl::move() {
    DDON_STUB("cpHpDamageCtrl::move")
    /* stub */
}

__attribute__((weak)) void cpHpDamageCtrl::before() {
    DDON_STUB("cpHpDamageCtrl::before")
    /* stub */
}

void cpHpDamageCtrl::update() {
    // Approximate from the ELF
    u32 v0_0;
    unsigned int i0_3;
    f32 f0;
    if (mpModel != nullptr) {
        f32 t0 = mpModel->getDeltaTime();
        mShakeInfo.update(t0);
        mDownInfo.update(t0);
        mRageShrinkInfo.update(t0);
        if (mParentRegionStatusArray.mLength != 0) {
            f0 = t0;
            v0_0 = mParentRegionStatusArray.mLength;
            i0_3 = 0;
        } else {
            goto region_4825f3;
        }
    } else {
        mShakeInfo.update(1.0f);
        mDownInfo.update(1.0f);
        mRageShrinkInfo.update(1.0f);
        if (mParentRegionStatusArray.mLength != 0) {
            f0 = 1.0f;
            v0_0 = mParentRegionStatusArray.mLength;
            i0_3 = 0;
        } else {
            goto region_4825f3;
        }
    }
    u32 v1_0;
    for (;;) {
        if (mParentRegionStatusArray.mpArray[i0_3] == nullptr) {
            v1_0 = v0_0;
        } else {
            static_cast<cParentRegionStatus*>(mParentRegionStatusArray.mpArray[i0_3])->update(f0);
            v1_0 = mParentRegionStatusArray.mLength;
        }
        if ((i0_3 + 1u) < v1_0) {
            v0_0 = v1_0;
            i0_3 += 1u;
        } else {
            break;
        }
    }
    region_4825f3:;
    if (mChildRegionStatusArray.mLength != 0) {
        u32 v3_0 = mChildRegionStatusArray.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mChildRegionStatusArray.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                static_cast<cChildRegionStatus*>(mChildRegionStatusArray.mpArray[i3_3])->update();
                v4_0 = mChildRegionStatusArray.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void cpHpDamageCtrl::compSync() {
    checkHolyAbsorpReq();
    checkSoulAbsorpReq();
}

__attribute__((weak)) void cpHpDamageCtrl::compMoveAfter() {
    DDON_STUB("cpHpDamageCtrl::compMoveAfter")
    /* stub */
}

void cpHpDamageCtrl::checkCalcDamage() {
    executeCalcDamage();
    if (mpModel->isMaster()) {
        if (isRequestDie()) {
            requestCallBackDie(static_cast<cHitInfoAfter*>(nullptr));
        }
    }
    mpModel->clearDamageMsg();
}

void cpHpDamageCtrl::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel != nullptr) {
        if (!mpModel->isEnable()) {
            mpModel = nullptr;
        }
    }
    if (mParentRegionStatusArray.mLength == 0) {
        return;
    }
    u32 i = 0;
    do {
        if (mParentRegionStatusArray.mpArray[i] != nullptr) {
            static_cast<cParentRegionStatus*>(mParentRegionStatusArray.mpArray[i])->updatePtr();
        }
        i += 1u;
    } while (i < mParentRegionStatusArray.mLength);
}

bool cpHpDamageCtrl::isDead() {
    // Approximate from the ELF
    u32 v0_0 = mParentRegionStatusArray.mLength;
    bool v3_0;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mParentRegionStatusArray.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 0) {
                    v3_0 = static_cast<cParentRegionStatus*>(v0_1[i0_2])->isDead();
                    return v3_0;
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
        v3_0 = false;
    } else {
        v3_0 = false;
    }
    return v3_0;
}

bool cpHpDamageCtrl::isDead(u32 index) const {
    // Approximate from the ELF
    u32 v0_0 = mParentRegionStatusArray.mLength;
    bool v3_0;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mParentRegionStatusArray.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == index) {
                    v3_0 = static_cast<cParentRegionStatus*>(v0_1[i0_2])->isDead();
                    return v3_0;
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
        v3_0 = false;
    } else {
        v3_0 = false;
    }
    return v3_0;
}

__attribute__((weak)) bool cpHpDamageCtrl::isDeadDying() const {
    DDON_STUB("cpHpDamageCtrl::isDeadDying")
    return {};
}

HP_DATATYPE cpHpDamageCtrl::getHpRoot() const {
    // Approximate from the ELF
    u32 v0_0 = mParentRegionStatusArray.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mParentRegionStatusArray.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 0) {
                    return static_cast<cParentRegionStatus*>(v0_1[i0_2])->getHp();
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
    }
    return 0;
}

HP_DATATYPE cpHpDamageCtrl::getHpMaxRoot() const {
    // Approximate from the ELF
    u32 v0_0 = mParentRegionStatusArray.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mParentRegionStatusArray.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 0) {
                    return static_cast<cParentRegionStatus*>(v0_1[i0_2])->getHpMax();
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
    }
    return 0;
}

HP_DATATYPE cpHpDamageCtrl::getHp(const u32 index) const {
    // Approximate from the ELF
    u32 v0_0 = mParentRegionStatusArray.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mParentRegionStatusArray.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == index) {
                    return static_cast<cParentRegionStatus*>(v0_1[i0_2])->getHp();
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
    }
    return 0;
}

HP_DATATYPE cpHpDamageCtrl::getHpMax(const u32 index) const {
    // Approximate from the ELF
    u32 v0_0 = mParentRegionStatusArray.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mParentRegionStatusArray.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == index) {
                    return static_cast<cParentRegionStatus*>(v0_1[i0_2])->getHpMax();
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
    }
    return 0;
}

void cpHpDamageCtrl::healHp(const HP_DATATYPE hp, const u32 index, bool isForce) {
    // Approximate from the ELF
    u32 v0_2 = mParentRegionStatusArray.mLength;
    if (v0_2 != 0) {
        MtObject* * v0_3 = mParentRegionStatusArray.mpArray;
        for (unsigned int i0_0 = 0;;) {
            if (v0_3[i0_0] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3[i0_0]) + 8)) == index) {
                    static_cast<cParentRegionStatus*>(v0_3[i0_0])->healHp(hp, isForce);
                    return;
                }
            }
            if ((i0_0 + 1u) < v0_2) {
                i0_0 = i0_0 + 1u;
            } else {
                break;
            }
        }
    }
}

void cpHpDamageCtrl::addDamage(HP_DATATYPE damage, bool isNoDeath, u32 index) {
    // Approximate from the ELF
    u32 v0_3 = mParentRegionStatusArray.mLength;
    if (v0_3 != 0) {
        MtObject* * v0_1 = mParentRegionStatusArray.mpArray;
        for (unsigned int i0_0 = 0;;) {
            if (v0_1[i0_0] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_0]) + 8)) == index) {
                    static_cast<cParentRegionStatus*>(v0_1[i0_0])->addDamage(damage, isNoDeath, nObjCollision::INV_THROUGH_TYPE_NONE);
                    mLastDamageTime = 0.0f;
                    return;
                }
            }
            if ((i0_0 + 1u) < v0_3) {
                i0_0 = i0_0 + 1u;
            } else {
                break;
            }
        }
    }
}

f32 cpHpDamageCtrl::getHpRate(u32 index) const {
    // Approximate from the ELF
    u32 v0_0 = mParentRegionStatusArray.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mParentRegionStatusArray.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if (v0_1[i0_2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == index) {
                    return static_cast<cParentRegionStatus*>(v0_1[i0_2])->getHpRate();
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
    }
    return 0.0f;
}

void cpHpDamageCtrl::requestDie() {
    mIsRequestDie = true;
}

cParentRegionStatus* cpHpDamageCtrl::getParentRegion(u32 index) const {
    if (index < mParentRegionStatusArray.mLength) {
        return static_cast<cParentRegionStatus*>(mParentRegionStatusArray.mpArray[index]);
    } else {
        return nullptr;
    }
}

cChildRegionStatus* cpHpDamageCtrl::getChildRegion(u32 index) const {
    if (index < mChildRegionStatusArray.mLength) {
        return static_cast<cChildRegionStatus*>(mChildRegionStatusArray.mpArray[index]);
    } else {
        return nullptr;
    }
}

cParentRegionStatus* cpHpDamageCtrl::findParentRegionFromNo(u32 no) const {
    // Approximate from the ELF
    if (mParentRegionStatusArray.mLength != 0) {
        u32 i = 0;
        do {
            if (mParentRegionStatusArray.mpArray[i] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mParentRegionStatusArray.mpArray[i]) + 8)) == no) {
                    return static_cast<cParentRegionStatus*>(mParentRegionStatusArray.mpArray[i]);
                }
            }
            i += 1u;
        } while (i < mParentRegionStatusArray.mLength);
    }
    return nullptr;
}

cChildRegionStatus* cpHpDamageCtrl::findChildRegionFromNo(u32 no) const {
    // Approximate from the ELF
    if (mChildRegionStatusArray.mLength != 0) {
        u32 i = 0;
        do {
            if (mChildRegionStatusArray.mpArray[i] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mChildRegionStatusArray.mpArray[i]) + 8)) == no) {
                    return static_cast<cChildRegionStatus*>(mChildRegionStatusArray.mpArray[i]);
                }
            }
            i += 1u;
        } while (i < mChildRegionStatusArray.mLength);
    }
    return nullptr;
}

__attribute__((weak)) void cpHpDamageCtrl::addChildRegion(cChildRegionStatusParam* pRegionRes) {
    if (pRegionRes == nullptr) {
        return;
    }
    cChildRegionStatus* pRegion = new (16u) cChildRegionStatus();
    if (pRegion == nullptr) {
        return;
    }
    pRegion->setParamFromRes(pRegionRes);
    mChildRegionStatusArray.add(pRegion);
}

void cpHpDamageCtrl::regionRegenerateAll() {
    // Approximate from the ELF
    u32 v0_9 = mParentRegionStatusArray.mLength;
    if (v0_9 != 0) {
        for (u32 i = 0;;) {
            MtObject* t0 = mParentRegionStatusArray.mpArray[i];
            if (t0 != nullptr) {
                if (mpModel->isMaster()) {
                    if (static_cast<cParentRegionStatus*>(t0)->isEnableRegenerate(true)) {
                        static_cast<cParentRegionStatus*>(t0)->regenerateMaster(static_cast<cParentRegionStatus*>(t0)->getHpMax());
                        static_cast<cParentRegionStatus*>(t0)->regenerateMasterSlave();
                    }
                } else {
                    if (static_cast<cParentRegionStatus*>(t0)->isEnableRegenerate(false)) {
                        static_cast<cParentRegionStatus*>(t0)->regenerateMasterSlave();
                    }
                }
            }
            if (v0_9 != (i + 1u)) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) void cpHpDamageCtrl::regionRegenerate(nRegionStatus::P_REGION_TYPE regionNo) {
    // Approximate from the ELF
    u32 num = mParentRegionStatusArray.mLength;
    if (num != 0) {
        MtObject* * v0_1 = mParentRegionStatusArray.mpArray;
        for (u32 i = 0;;) {
            MtObject* t0 = v0_1[i];
            if (t0 != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 8)) == static_cast<unsigned int>(regionNo)) {
                    if (mpModel->isMaster()) {
                        if (static_cast<cParentRegionStatus*>(t0)->isEnableRegenerate(true)) {
                            static_cast<cParentRegionStatus*>(t0)->regenerateMaster(static_cast<cParentRegionStatus*>(t0)->getHpMax());
                            static_cast<cParentRegionStatus*>(t0)->regenerateMasterSlave();
                        }
                    } else {
                        if (static_cast<cParentRegionStatus*>(t0)->isEnableRegenerate(false)) {
                            static_cast<cParentRegionStatus*>(t0)->regenerateMasterSlave();
                        }
                    }
                    return;
                }
            }
            if ((i + 1u) < num) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
}

void cpHpDamageCtrl::regionErosionRegenerateCateAll() {
    // Approximate from the ELF
    u32 v0_9 = mParentRegionStatusArray.mLength;
    if (v0_9 != 0) {
        for (u32 i = 0;;) {
            MtObject* t0 = mParentRegionStatusArray.mpArray[i];
            if (t0 != nullptr) {
                if (nErosionEnemy::isErosionRegion(static_cast<cParentRegionStatus*>(t0)->getRegionCategory())) {
                    if (mpModel->isMaster()) {
                        if (static_cast<cParentRegionStatus*>(t0)->isEnableRegenerate(true)) {
                            static_cast<cParentRegionStatus*>(t0)->regenerateMaster(static_cast<cParentRegionStatus*>(t0)->getHpMax());
                            static_cast<cParentRegionStatus*>(t0)->regenerateMasterSlave();
                        }
                    } else {
                        if (static_cast<cParentRegionStatus*>(t0)->isEnableRegenerate(false)) {
                            static_cast<cParentRegionStatus*>(t0)->regenerateMasterSlave();
                        }
                    }
                }
            }
            if (v0_9 != (i + 1u)) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) void cpHpDamageCtrl::regionErosionRegenerateCateInit() {
    // Approximate from the ELF
    if ((mpModel->mUnitId & 2u) != 0) {
        cpErosionEnemy* pCpErosionEnemy = static_cast<uEnemy*>(mpModel)->getErosionEnemy();
        if (pCpErosionEnemy != nullptr) {
            if (pCpErosionEnemy->mErosionProgression == nErosionEnemy::EROSION_PROGRESSION_NONE) {
                nRegionStatus::P_REGION_TYPE t1 = pCpErosionEnemy->getInactiveRegionNo_PriorityHigh();
                if (t1 != nRegionStatus::P_REGION_INVALID) {
                    regionRegenerate(t1);
                    return;
                }
            } else {
                u32 v0_10 = mParentRegionStatusArray.mLength;
                if (v0_10 != 0) {
                    for (u32 i = 0;;) {
                        MtObject* t0 = mParentRegionStatusArray.mpArray[i];
                        if (t0 != nullptr) {
                            if (nErosionEnemy::isErosionRegion(static_cast<cParentRegionStatus*>(t0)->getRegionCategory())) {
                                if (pCpErosionEnemy->isErosionRegionActiveInit(static_cast<cParentRegionStatus*>(t0)->getRegionCategory())) {
                                    if (mpModel->isMaster()) {
                                        if (static_cast<cParentRegionStatus*>(t0)->isEnableRegenerate(true)) {
                                            static_cast<cParentRegionStatus*>(t0)->regenerateMaster(static_cast<cParentRegionStatus*>(t0)->getHpMax());
                                            static_cast<cParentRegionStatus*>(t0)->regenerateMasterSlave();
                                        }
                                    } else {
                                        if (static_cast<cParentRegionStatus*>(t0)->isEnableRegenerate(false)) {
                                            static_cast<cParentRegionStatus*>(t0)->regenerateMasterSlave();
                                        }
                                    }
                                }
                            }
                        }
                        if (v0_10 != (i + 1u)) {
                            i = i + 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
}

void cpHpDamageCtrl::regionErosionRegeneratePriority() {
    uEnemy* pEnemy = static_cast<uEnemy*>(mpModel);
    if ((pEnemy->uDDOModel::mUnitId & 2u) == 0) {
        return;
    }
    cpErosionEnemy* pCpErosionEnemy = pEnemy->getErosionEnemy();
    if (pCpErosionEnemy == nullptr) {
        return;
    }
    if (pCpErosionEnemy->isErosionRegionActiveNone()) {
        regionErosionRegenerateCateInit();
    } else {
        nRegionStatus::P_REGION_TYPE regionNo = pCpErosionEnemy->getInactiveRegionNo_PriorityHigh();
        if (regionNo != nRegionStatus::P_REGION_INVALID) {
            regionRegenerate(regionNo);
        }
    }
}

void cpHpDamageCtrl::setupRegionDie(nRegionStatus::P_REGION_CATEGORY category) {
    // Approximate from the ELF
    u32 v0_0 = mParentRegionStatusArray.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mParentRegionStatusArray.mpArray;
        for (unsigned int i0_2 = 0;;) {
            MtObject* t0 = v0_1[i0_2];
            if (t0 != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 12)) == static_cast<unsigned int>(category)) {
                    static_cast<cParentRegionStatus*>(t0)->setHp(0ul);
                    static_cast<cParentRegionStatus*>(t0)->setIsDead(true);
                    return;
                }
            }
            if ((i0_2 + 1u) < v0_0) {
                i0_2 = i0_2 + 1u;
            } else {
                break;
            }
        }
    }
}

cParentRegionStatus* cpHpDamageCtrl::findRegionFromCategory(nRegionStatus::P_REGION_CATEGORY category) const {
    // Approximate from the ELF
    if (mParentRegionStatusArray.mLength != 0) {
        u32 i = 0;
        do {
            if (mParentRegionStatusArray.mpArray[i] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mParentRegionStatusArray.mpArray[i]) + 12)) == static_cast<unsigned int>(category)) {
                    return static_cast<cParentRegionStatus*>(mParentRegionStatusArray.mpArray[i]);
                }
            }
            i += 1u;
        } while (i < mParentRegionStatusArray.mLength);
    }
    return nullptr;
}

nRegionStatus::REGION_REGENERATE_PRIORITY cpHpDamageCtrl::getRegenerateProprity(nRegionStatus::P_REGION_TYPE type) const {
    // Approximate from the ELF
    if (mParentRegionStatusArray.mLength != 0) {
        unsigned int i2 = 0;
        do {
            if (mParentRegionStatusArray.mpArray[i2] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mParentRegionStatusArray.mpArray[i2]) + 8)) == static_cast<unsigned int>(type)) {
                    return static_cast<cParentRegionStatus*>(mParentRegionStatusArray.mpArray[i2])->getRegenerateProprity();
                }
            }
            i2 += 1u;
        } while (i2 < mParentRegionStatusArray.mLength);
    }
    return nRegionStatus::REGION_REGENERATE_PRIORITY_LOW_LOW;
}

__attribute__((weak)) void cpHpDamageCtrl::setShP(f32 shrink, u32 regionNo) {
    DDON_STUB("cpHpDamageCtrl::setShP")
    /* stub */
}

__attribute__((weak)) void cpHpDamageCtrl::setShPMax(f32 shrinkMax, u32 regionNo) {
    DDON_STUB("cpHpDamageCtrl::setShPMax")
    /* stub */
}

__attribute__((weak)) f32 cpHpDamageCtrl::getShP(u32 regionNo) const {
    DDON_STUB("cpHpDamageCtrl::getShP")
    return {};
}

__attribute__((weak)) void cpHpDamageCtrl::setBlP(f32 blow, u32 regionNo) {
    DDON_STUB("cpHpDamageCtrl::setBlP")
    /* stub */
}

__attribute__((weak)) void cpHpDamageCtrl::setBlPMax(f32 blowMax, u32 regionNo) {
    DDON_STUB("cpHpDamageCtrl::setBlPMax")
    /* stub */
}

__attribute__((weak)) f32 cpHpDamageCtrl::getBlP(u32 regionNo) const {
    DDON_STUB("cpHpDamageCtrl::getBlP")
    return {};
}

__attribute__((weak)) f32 cpHpDamageCtrl::getBlPMax(u32 regionNo) const {
    DDON_STUB("cpHpDamageCtrl::getBlPMax")
    return {};
}

__attribute__((weak)) void cpHpDamageCtrl::initParentRegion(rParentRegionStatusParam* pParentParamRes, bool initSet) {
    DDON_STUB("cpHpDamageCtrl::initParentRegion")
    /* stub */
}

__attribute__((weak)) void cpHpDamageCtrl::initChildRegion(rChildRegionStatusParam* pChildParamRes) {
    // Approximate from the ELF
    if (pChildParamRes != nullptr) {
        if (mChildRegionStatusArray.mLength != 0) {
            u32 v0_0 = mChildRegionStatusArray.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mChildRegionStatusArray.mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    delete mChildRegionStatusArray.mpArray[i0_3];
                    v1_0 = mChildRegionStatusArray.mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mChildRegionStatusArray.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mChildRegionStatusArray.mpArray));
        }
        mChildRegionStatusArray.mpArray = nullptr;
        mChildRegionStatusArray.mBufsiz = 0;
        mChildRegionStatusArray.mLength = 0;
        u32 dataNum = pChildParamRes->getDataNum();
        if (dataNum != 0) {
            for (unsigned int i3_3 = 0;;) {
                if (pChildParamRes->getData(i3_3) != nullptr) {
                    addChildRegion(pChildParamRes->getData(i3_3));
                }
                if (dataNum != (i3_3 + 1u)) {
                    i3_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

void cpHpDamageCtrl::setResParentRegion(rParentRegionStatusParam* pRes, bool initSet) {
    if (pRes == nullptr) {
        return;
    }
    if (mpParentRegionRes != nullptr) {
        mpParentRegionRes->release();
        mpParentRegionRes = nullptr;
    }
    mpParentRegionRes = pRes;
    pRes->addRef();
    initParentRegion(mpParentRegionRes, initSet);
}

void cpHpDamageCtrl::setResChildRegion(rChildRegionStatusParam* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mpChildRegionRes != nullptr) {
        mpChildRegionRes->release();
        mpChildRegionRes = nullptr;
    }
    mpChildRegionRes = pRes;
    pRes->addRef();
    initChildRegion(mpChildRegionRes);
}

__attribute__((weak)) const cRegionBreakInfo* cpHpDamageCtrl::getRegionBreakInfo(nRegionStatus::P_REGION_TYPE regionNo) const {
    DDON_STUB("cpHpDamageCtrl::getRegionBreakInfo")
    return nullptr;
}

void cpHpDamageCtrl::callbackHealedAfter_make(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    uDDOModel* pAttacker = pHitInfo->mCommonInfo.getAttckerPtr();
    if (pAttacker == nullptr) {
        return;
    }
    uDDOModel* pDefender = pHitInfo->mCommonInfo.mpDfdModel;
    if (pDefender == nullptr) {
        return;
    }
    pHitInfo->mHealedInfo.mMagicBase = cContextInterface::getAttackBaseMagic(pAttacker->mContextInterface.mpContextInstance, pAttacker->mContextInterface.mpContextCharacter);
    pHitInfo->mHealedInfo.mMagicWep = cContextInterface::getAttackWepMagic(pAttacker->mContextInterface.mpContextInstance, pAttacker->mContextInterface.mpContextCharacter);
    pAttacker->makeHealedAttackInfo(pHitInfo);
    pDefender->makeHealedDefenceInfo(pHitInfo);
    if (pHitInfo->mCommonInfo.mIsAttackerShl) {
        pAttacker->makeBlowShrinkAttackInfoShl(&pHitInfo->mBlowShrinkDmInfo, pAttacker, pDefender, pHitInfo->mCommonInfo.mAtkAdjustUniqueId);
    } else {
        pAttacker->makeBlowShrinkAttackInfo(&pHitInfo->mBlowShrinkDmInfo, pAttacker, pDefender, pHitInfo->mCommonInfo.mAtkAdjustUniqueId);
    }
    makePawnHealAdj(pHitInfo);
}

__attribute__((weak)) void cpHpDamageCtrl::callbackHealedAfter_calc(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::callbackHealedAfter_calc")
    /* stub */
}

void cpHpDamageCtrl::checkReplaceInfo(cHitInfoAfter& HitInfo) {
    // Approximate from the ELF
    if (HitInfo.mCommonInfo.mpAttackParam != nullptr) {
        if (HitInfo.mCommonInfo.mpAttackParam->mAttackID == 19) {
            u32 v0_0 = mParentRegionStatusArray.mLength;
            if (v0_0 != 0) {
                MtObject* * v0_1 = mParentRegionStatusArray.mpArray;
                for (unsigned int i0_2 = 0;;) {
                    if (v0_1[i0_2] != nullptr) {
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 0) {
                            HitInfo.mCommonInfo.mpParentRegion[1] = static_cast<cParentRegionStatus*>(v0_1[i0_2]);
                            return;
                        }
                    }
                    if ((i0_2 + 1u) < v0_0) {
                        i0_2 = i0_2 + 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void cpHpDamageCtrl::callbackDamageAfter_make(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::callbackDamageAfter_make")
    /* stub */
}

void cpHpDamageCtrl::callbackDamageAfter_calc(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->isCalcHpDamage()) {
        calcDamage(pHitInfo);
    }
    if (pHitInfo->mCommonInfo.mpAtkModel != nullptr) {
        if ((pHitInfo->mCommonInfo.mpAtkModel->mUnitId & 128u) != 0) {
            if (pHitInfo->mCommonInfo.mpAtkModel->getCtrl() != nullptr) {
                if (static_cast<uControlNpc*>(pHitInfo->mCommonInfo.mpAtkModel->getCtrl())->mJobLv == 0) {
                    pHitInfo->mHpDamageInfo.mDamage = 0.0f;
                    pHitInfo->mHpDamageInfo.mDamageGui = 0.0f;
                }
            }
        }
    }
    if (pHitInfo->isCalcShrinkBlow()) {
        calcBlowShrink(pHitInfo);
    }
    if (!pHitInfo->isCalcShake()) {
        return;
    }
    calcShakeDamage(pHitInfo);
}

void cpHpDamageCtrl::callbackDamageAfter_apply(cHitInfoAfter* pHitInfo) {
    if (pHitInfo->isCalcHpDamage()) {
        applyDamageToHp(pHitInfo);
    }
    checkShrinkBlow(pHitInfo);
    if (!isRequestDie()) {
        return;
    }
    requestCallBackDie(pHitInfo);
}

void cpHpDamageCtrl::callbackGuard_make(cHitInfo* pHitInfo) {
    makePawnGuardAdj(pHitInfo);
}

__attribute__((weak)) void cpHpDamageCtrl::requestCallBackDie(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::requestCallBackDie")
    /* stub */
}

__attribute__((weak)) void cpHpDamageCtrl::playDamageSe(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::playDamageSe")
    /* stub */
}

__attribute__((weak)) void cpHpDamageCtrl::makeDamageEffectInfo(cHitInfoAfter* pHitInfo, cDamageEffInfo* pEffInfo) {
    DDON_STUB("cpHpDamageCtrl::makeDamageEffectInfo")
    /* stub */
}

__attribute__((weak)) void cpHpDamageCtrl::playDamageEff(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::playDamageEff")
    /* stub */
}

__attribute__((weak)) void cpHpDamageCtrl::dispDamageGUI(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::dispDamageGUI")
    /* stub */
}

__attribute__((weak)) void cpHpDamageCtrl::callDamageSe(const cDamageSeInfo* pSeInfo) const {
    DDON_STUB("cpHpDamageCtrl::callDamageSe")
    /* stub */
}

void cpHpDamageCtrl::resetEndurance_ActShake() {
    // Approximate from the ELF
    mShakeInfo.reset();
    u32 i = 0;
    if (mParentRegionStatusArray.mLength != 0) {
        do {
            if (mParentRegionStatusArray.getBuffer()[static_cast<int>(i)] != nullptr) {
                static_cast<cParentRegionStatus*>(mParentRegionStatusArray.getBuffer()[static_cast<int>(i)])->mBlowInfo.reset();
                static_cast<cParentRegionStatus*>(mParentRegionStatusArray.getBuffer()[static_cast<int>(i)])->mShrinkInfo.reset();
            }
            i += 1u;
        } while (i < mParentRegionStatusArray.mLength);
    }
}

void cpHpDamageCtrl::resetEndurance_RageStart() {
    if (mpModel != nullptr) {
        if ((mpModel->mUnitId & 2u) != 0) {
            if (static_cast<uEnemy*>(mpModel)->isSwitchShakeToDown()) {
                mDownInfo.reset();
            }
        }
    }
    mShakeInfo.reset();
    mRageShrinkInfo.reset();
}

void cpHpDamageCtrl::makeDamageAdj(cHitInfoAfter* pHitInfo) {
    // Approximate from the ELF
    uDDOModel* pAttacker = pHitInfo->mCommonInfo.getAttckerPtr();
    if (pAttacker == nullptr) {
        return;
    }
    uDDOModel* pDefender = pHitInfo->mCommonInfo.mpDfdModel;
    if (pDefender == nullptr) {
        return;
    }
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    if (pAttackParam == nullptr) {
        return;
    }
    const cChildRegionStatus* pRegion = pHitInfo->mCommonInfo.mpChildRegion;
    if (pRegion == nullptr) {
        return;
    }
    if ((pAttackParam->mClimbAttackFlag2 & 1) != 0) {
        if (pRegion->mIsClimbBonus) {
            pHitInfo->mHpDamageInfo.addDamageAttackAdj(nObjCollision::HP_DAMAGE_ATTACK_ADJ_STATUS, pAttackParam->mClimbBonusRate);
            pHitInfo->mBlowShrinkDmInfo.mShrinkAttackAdj[3] = pAttackParam->mClimbBonusRateShrink + pHitInfo->mBlowShrinkDmInfo.mShrinkAttackAdj[3];
            pHitInfo->mBlowShrinkDmInfo.mBlowAttackAdj[3] = pAttackParam->mClimbBonusRateBlow + pHitInfo->mBlowShrinkDmInfo.mBlowAttackAdj[3];
            pHitInfo->mBlowShrinkDmInfo.mShakeAttackAdj[3] = pAttackParam->mClimbBonusRateShake + pHitInfo->mBlowShrinkDmInfo.mShakeAttackAdj[3];
            pHitInfo->mBlowShrinkDmInfo.mDownAttackAdj[3] = pAttackParam->mClimbBonusRateDown + pHitInfo->mBlowShrinkDmInfo.mDownAttackAdj[3];
        }
    }
    if ((pAttackParam->mCatchFlag2 & 1) == 0) {
        return;
    }
    if (pDefender->getCatchType() == nCatch::CATCH_TYPE_NOTHING) {
        return;
    }
    sObjCollision* t0 = sObjCollision::getInstance();
    f32 dmRate = t0->getCaughtDamageRate(pDefender->getCatchType());
    pHitInfo->mHpDamageInfo.addDamageAttackAdj(nObjCollision::HP_DAMAGE_ATTACK_ADJ_STATUS, dmRate);
}

__attribute__((weak)) void cpHpDamageCtrl::calcDamage(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::calcDamage")
    /* stub */
}

__attribute__((weak)) void cpHpDamageCtrl::calcDamagePrepare(cHitInfoAfter* pHitInfo) {
    uDDOModel* t1 = pHitInfo->mCommonInfo.getAttckerPtr();
    if (t1 && t1->isHuman()) {
        sObjCollision* t4 = sObjCollision::getInstance();
        const cContextPlayerInfo* t2 = static_cast<uHuman*>(t1)->getContextPlayerInfo();
        pHitInfo->mCommonInfo.mpAtkDmJobAdjParam = t4->getDmJobAdjParam(
            static_cast<nHuman::JOB_ENUM>(t2 ? t2->getJob() : 0xff));
    }
    
    pHitInfo->mHpDamageInfo.mLvAdj = pHitInfo->mCommonInfo.getLvAdj(nObjCollision::LV_ADJ_DAMAGE);
    pHitInfo->mHpDamageInfo.mAtDmAdjRatePhys = calcAtdmRate(pHitInfo, true);
    pHitInfo->mHpDamageInfo.mAtDmAdjRateMagic = calcAtdmRate(pHitInfo, false);
    
    const cDmJobAdjParam* pJobAdjData = pHitInfo->mCommonInfo.mpAtkDmJobAdjParam;
    if (pJobAdjData) {
        // workaround
        const char* t3 = reinterpret_cast<const char*>(pJobAdjData);
        pHitInfo->mHpDamageInfo.mJobAdjEnchantDamage = *reinterpret_cast<const f32*>(t3 + 0x18);
        pHitInfo->mHpDamageInfo.mJobActionRateAdj = *reinterpret_cast<const f32*>(t3 + 0xc);
        if (pHitInfo->mHpDamageInfo.mAtDmAdjRatePhys > *reinterpret_cast<const f32*>(t3 + 0x2c)) {
            pHitInfo->mHpDamageInfo.mAtDmAdjRatePhys = *reinterpret_cast<const f32*>(t3 + 0x2c);
        }
        if (pHitInfo->mHpDamageInfo.mAtDmAdjRateMagic > *reinterpret_cast<const f32*>(t3 + 0x30)) {
            pHitInfo->mHpDamageInfo.mAtDmAdjRateMagic = *reinterpret_cast<const f32*>(t3 + 0x30);
        }
    }
}

__attribute__((weak)) f32 cpHpDamageCtrl::calcFinalAttack(cHitInfoAfter* pHitInfo, bool isEnchant) const {
    DDON_STUB("cpHpDamageCtrl::calcFinalAttack")
    return {};
}

__attribute__((weak)) f32 cpHpDamageCtrl::calcAtdmRate(cHitInfoAfter* pHitInfo, bool isPhys) {
    DDON_STUB("cpHpDamageCtrl::calcAtdmRate")
    return {};
}

__attribute__((weak)) void cpHpDamageCtrl::calcBlowShrink(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::calcBlowShrink")
    /* stub */
}

__attribute__((weak)) void cpHpDamageCtrl::calcShakeDamage(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::calcShakeDamage")
    /* stub */
}

__attribute__((weak)) f32 cpHpDamageCtrl::calcShakeDamageCore(cHitInfoAfter* pHitInfo, bool isEnchant) const {
    DDON_STUB("cpHpDamageCtrl::calcShakeDamageCore")
    return {};
}

__attribute__((weak)) void cpHpDamageCtrl::applyDamageToHp(cHitInfoAfter* pHitInfo) {
    // Approximate from the ELF
    if (pHitInfo != nullptr) {
        uDDOModel* t0 = pHitInfo->mCommonInfo.getAttckerPtr();
        if (sObjCollision::getInstance()->isDamageApply(t0, pHitInfo->mCommonInfo.mpDfdModel, pHitInfo)) {
            cParentRegionStatus* t2 = pHitInfo->mCommonInfo.mpParentRegion[0];
            if (t2 != nullptr) {
                t2->callbackDamageAfter(pHitInfo);
                if (!t2->isMainRegion()) {
                    if (t2->isDamageToMain()) {
                        u32 v0_0 = mParentRegionStatusArray.mLength;
                        if (v0_0 != 0) {
                            MtObject* * v0_1 = mParentRegionStatusArray.mpArray;
                            for (unsigned int i0_2 = 0;;) {
                                if (v0_1[i0_2] != nullptr) {
                                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i0_2]) + 8)) == 0) {
                                        static_cast<cParentRegionStatus*>(v0_1[i0_2])->callbackDamageAfter(pHitInfo);
                                        return;
                                    }
                                }
                                if ((i0_2 + 1u) < v0_0) {
                                    i0_2 = i0_2 + 1u;
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                }
            } else {
                if (pHitInfo->mCommonInfo.mpDfdModel != nullptr) {
                    if ((pHitInfo->mCommonInfo.mpDfdModel->mUnitId & 2u) != 0) {
                        MT_CHAR str[512];
                        sprintf(str, "敵のダメージ部位が登録されていないため、ダメージを反映できません。\n「ddoDoc/02_セクション/プログラマ/プログラマ向け資料/敵パラメータ不具合確認方法」の「ダメージ部位の設定確認」を参考に\nem%xの部位関連のリソースを確認して下さい。", nEnemy::emBaseInfoTbl[*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pHitInfo->mCommonInfo.mpDfdModel) + 10008)].id);
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void cpHpDamageCtrl::checkShrinkBlow(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::checkShrinkBlow")
    /* stub */
}

__attribute__((weak)) void cpHpDamageCtrl::applyShrinkBlowDamage(cHitInfoAfter* pHitInfo, cParentRegionStatus* pRegionP, uDDOModel* pDefender) {
    DDON_STUB("cpHpDamageCtrl::applyShrinkBlowDamage")
    /* stub */
}

__attribute__((weak)) void cpHpDamageCtrl::applyShrinkBlowDamage_Shake(cHitInfoAfter* pHitInfo, cParentRegionStatus* pRegionP, uDDOModel* pDefender, bool isCalc) {
    DDON_STUB("cpHpDamageCtrl::applyShrinkBlowDamage_Shake")
    /* stub */
}

void cpHpDamageCtrl::applyShrinkBlowDamage_Down(cHitInfoAfter* pHitInfo, cParentRegionStatus* pRegionP, uDDOModel* pDefender, bool isCalc) {
    // Approximate from the ELF
    bool t0 = pHitInfo->checkAttackParamGuard(nObjCollision::GUARD_ANGLE_NO_GUARD);
    if (pHitInfo->mBlowShrinkDmInfo.getForceDownType() != nObjCollision::FORCE_REACTION_ATTACK_PARAM) {
        if (pHitInfo->mBlowShrinkDmInfo.getForceDownType() == nObjCollision::FORCE_REACTION_COMPONENT) {
            mDownInfo.updateEnduranceForceActive();
            if (pDefender->isDamageAttrActive_Through(nObjCollision::DAMAGE_NO_DOWN_REACT, nObjCollision::INV_THROUGH_TYPE_REACT_COMP)) {
                mDownInfo.holdOneEndurance();
            }
        } else {
            if (isCalc) {
                mDownInfo.updateEndurance(pHitInfo->mBlowShrinkDmInfo.mDownValue);
                if (pHitInfo->mHitInfoType == nObjCollision::HIT_INFO_TYPE_SHRINK_BOUNUS) {
                    if (pHitInfo->mCommonInfo.mpDfdModel != nullptr) {
                        if ((pHitInfo->mCommonInfo.mpDfdModel->mUnitId & 2u) != 0) {
                            if (static_cast<uEnemy*>(pHitInfo->mCommonInfo.mpDfdModel)->isSwitchShakeToDown()) {
                                mRageShrinkInfo.reset();
                            }
                        }
                    }
                }
                if (1.1920929e-7f >= pHitInfo->mBlowShrinkDmInfo.mDownCutRate) {
                    mDownInfo.holdOneEndurance();
                }
            } else {
                pHitInfo->mBlowShrinkDmInfo.mDownValue = 0.0f;
            }
            if (pDefender->isDamageAttrActive_Through(nObjCollision::DAMAGE_NO_DOWN_REACT, static_cast<nObjCollision::UNIT_INV_THROUGH_TYPE>(t0))) {
                mDownInfo.holdOneEndurance();
            }
        }
    } else {
        mDownInfo.updateEnduranceForceActive();
        if (pDefender->isDamageAttrActive_Through(nObjCollision::DAMAGE_NO_DOWN_REACT, static_cast<nObjCollision::UNIT_INV_THROUGH_TYPE>(t0))) {
            mDownInfo.holdOneEndurance();
        }
    }
}

__attribute__((weak)) void cpHpDamageCtrl::executeCalcDamage() {
    DDON_STUB("cpHpDamageCtrl::executeCalcDamage")
    /* stub */
}

__attribute__((weak)) void cpHpDamageCtrl::executeCalcDamageCore(cHitInfoAfter& hitInfo) {
    DDON_STUB("cpHpDamageCtrl::executeCalcDamageCore")
    /* stub */
}

__attribute__((weak)) void cpHpDamageCtrl::makePawnDamageAdj(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::makePawnDamageAdj")
    /* stub */
}

__attribute__((weak)) void cpHpDamageCtrl::makePawnShrinkBlowAdj(cBlowShrinkDmInfo& blowShrinkInfo, const uDDOModel& attacker, const uDDOModel& defender) {
    DDON_STUB("cpHpDamageCtrl::makePawnShrinkBlowAdj")
    /* stub */
}

__attribute__((weak)) void cpHpDamageCtrl::makePawnHealAdj(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::makePawnHealAdj")
    /* stub */
}

__attribute__((weak)) void cpHpDamageCtrl::makePawnGuardAdj(cHitInfo* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::makePawnGuardAdj")
    /* stub */
}

__attribute__((weak)) f32 cpHpDamageCtrl::calcShrinkAttackAdj(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::calcShrinkAttackAdj")
    return {};
}

__attribute__((weak)) f32 cpHpDamageCtrl::calcShrinkDefenceAdj(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::calcShrinkDefenceAdj")
    return {};
}

__attribute__((weak)) f32 cpHpDamageCtrl::calcBlowAttackAdj(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::calcBlowAttackAdj")
    return {};
}

__attribute__((weak)) f32 cpHpDamageCtrl::calcBlowDefenceAdj(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::calcBlowDefenceAdj")
    return {};
}

__attribute__((weak)) f32 cpHpDamageCtrl::calcDownAttackAdj(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::calcDownAttackAdj")
    return {};
}

__attribute__((weak)) f32 cpHpDamageCtrl::calcDownDefenceAdj(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::calcDownDefenceAdj")
    return {};
}

__attribute__((weak)) f32 cpHpDamageCtrl::calcShakeAttackAdj(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::calcShakeAttackAdj")
    return {};
}

__attribute__((weak)) f32 cpHpDamageCtrl::calcShakeDefenceAdj(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::calcShakeDefenceAdj")
    return {};
}

__attribute__((weak)) f32 cpHpDamageCtrl::calcHpHealAttackAdj(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::calcHpHealAttackAdj")
    return {};
}

__attribute__((weak)) f32 cpHpDamageCtrl::calcHpHealDefenceAdj(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::calcHpHealDefenceAdj")
    return {};
}

__attribute__((weak)) f32 cpHpDamageCtrl::calcStaminaHealAttackAdj(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::calcStaminaHealAttackAdj")
    return {};
}

__attribute__((weak)) f32 cpHpDamageCtrl::calcStaminaHealDefenceAdj(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpHpDamageCtrl::calcStaminaHealDefenceAdj")
    return {};
}

__attribute__((weak)) void cpHpDamageCtrl::setRespawn(bool isRescue, u32 option) {
    DDON_STUB("cpHpDamageCtrl::setRespawn")
    /* stub */
}

__attribute__((weak)) void cpHpDamageCtrl::setDeadRecover(HP_DATATYPE hp) {
    DDON_STUB("cpHpDamageCtrl::setDeadRecover")
    /* stub */
}

void cpHpDamageCtrl::registAbsorpReqMsg(const nObjCondition::stHolyAbsorpReqMsg& srcMsg) {
    // Approximate from the ELF
    bool* v0_0 = &mAbsorpReqArray.elems[0].mIsSeted;
    for (unsigned int i0_1 = 0; i0_1 <= 7u; v0_0 += 16, i0_1 = i0_1 + 1u) {
        if (!(*v0_0)) {
            mAbsorpReqArray.elems[i0_1].mReqMsg.mAtkUID = srcMsg.mAtkUID;
            mAbsorpReqArray.elems[i0_1].mReqMsg.mDfdUID = srcMsg.mDfdUID;
            mAbsorpReqArray.elems[i0_1].mReqMsg.mHealVal = srcMsg.mHealVal;
            *v0_0 = true;
            return;
        }
    }
}

void cpHpDamageCtrl::receiveAbsorpReqNetMsg(const nObjCondition::stHolyAbsorpReqMsg& srcMsg) {
    // Approximate from the ELF
    bool* v0_0 = &mAbsorpReqArray.elems[0].mIsSeted;
    for (unsigned int i0_1 = 0; i0_1 <= 7u; v0_0 += 16, i0_1 = i0_1 + 1u) {
        if (!(*v0_0)) {
            mAbsorpReqArray.elems[i0_1].mReqMsg.mAtkUID = srcMsg.mAtkUID;
            mAbsorpReqArray.elems[i0_1].mReqMsg.mDfdUID = srcMsg.mDfdUID;
            mAbsorpReqArray.elems[i0_1].mReqMsg.mHealVal = srcMsg.mHealVal;
            *v0_0 = true;
            return;
        }
    }
}

__attribute__((weak)) void cpHpDamageCtrl::checkHolyAbsorpReq() {
    DDON_STUB("cpHpDamageCtrl::checkHolyAbsorpReq")
    /* stub */
}

void cpHpDamageCtrl::registSoulAbsorpReqMsg(const nObjCondition::stHolyAbsorpReqMsg& srcMsg) {
    // Approximate from the ELF
    bool* v0_0 = &mSoulAbsorpReqArray.elems[0].mIsSeted;
    for (unsigned int i0_1 = 0; i0_1 <= 7u; v0_0 += 16, i0_1 = i0_1 + 1u) {
        if (!(*v0_0)) {
            mSoulAbsorpReqArray.elems[i0_1].mReqMsg.mAtkUID = srcMsg.mAtkUID;
            mSoulAbsorpReqArray.elems[i0_1].mReqMsg.mDfdUID = srcMsg.mDfdUID;
            mSoulAbsorpReqArray.elems[i0_1].mReqMsg.mHealVal = srcMsg.mHealVal;
            *v0_0 = true;
            return;
        }
    }
}

void cpHpDamageCtrl::receiveSoulAbsorpReqNetMsg(const nObjCondition::stHolyAbsorpReqMsg& srcMsg) {
    // Approximate from the ELF
    bool* v0_0 = &mSoulAbsorpReqArray.elems[0].mIsSeted;
    for (unsigned int i0_1 = 0; i0_1 <= 7u; v0_0 += 16, i0_1 = i0_1 + 1u) {
        if (!(*v0_0)) {
            mSoulAbsorpReqArray.elems[i0_1].mReqMsg.mAtkUID = srcMsg.mAtkUID;
            mSoulAbsorpReqArray.elems[i0_1].mReqMsg.mDfdUID = srcMsg.mDfdUID;
            mSoulAbsorpReqArray.elems[i0_1].mReqMsg.mHealVal = srcMsg.mHealVal;
            *v0_0 = true;
            return;
        }
    }
}

__attribute__((weak)) void cpHpDamageCtrl::checkSoulAbsorpReq() {
    DDON_STUB("cpHpDamageCtrl::checkSoulAbsorpReq")
    /* stub */
}

void cpHpDamageCtrl::startReactionRestraint(cpHpDamageCtrl::RESTRAINT_TYPE type, f32 frame) {
    mReactionRestraint[type].mIsReactionRestraint = true;
    mReactionRestraint[type].mReactionRestraintFrame = frame;
    mReactionRestraint[type].mReactionRestraintFrameMax = mReactionRestraint[type].mReactionRestraintFrame;
}

__attribute__((weak)) void cpHpDamageCtrl::addDamageCheatCheck(HP_DATATYPE damage) {
    DDON_STUB("cpHpDamageCtrl::addDamageCheatCheck")
    /* stub */
}

void cpHpDamageCtrl::setShrinkBounusInfo(cHitInfoAfter* pHitInfo) {
    mResultBounusPriority = nObjCollision::RESULT_BONOUS_PRIORITY_SHRINK;
    pHitInfo->setResultBounusType(nObjCollision::RESULT_BONOUS_RAGE_SHRINK_BOUNUS);
}

void cpHpDamageCtrl::cancelShrinkBounusInfo(cHitInfoAfter* pHitInfo, nObjCollision::RESULT_BONOUS_PRIORITY priority) {
    mResultBounusPriority = priority;
    pHitInfo->setResultBounusType(nObjCollision::RESULT_BONOUS_NONE);
}

__attribute__((weak)) void cpHpDamageCtrl::cheatCheckHpDeadFlag() {
    DDON_STUB("cpHpDamageCtrl::cheatCheckHpDeadFlag")
    /* stub */
}

inline cpHpDamageCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpHpDamageCtrl::MyDTI cpHpDamageCtrl::DTI("cpHpDamageCtrl", &::cpComponent::DTI, 728ul, 0u, 0u);

MtObject* cpHpDamageCtrl::MyDTI::newInstance() const {
    return new (16u) cpHpDamageCtrl;
}

template MtTypedArray<cChildRegionStatus>::~MtTypedArray();

template MtTypedArray<cParentRegionStatus>::~MtTypedArray();

