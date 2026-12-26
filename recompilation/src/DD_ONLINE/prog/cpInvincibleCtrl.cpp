// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpInvincibleCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cDelegate.h"
#include "cHitInfoAfter.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpObjCollision.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nObjCollision.h"
#include "../../generated/shared/nSound.constants.h"
#include "sObjCollision.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpInvincibleCtrl::getDTI() const {
    return cpInvincibleCtrl::DTI;
}

void* cpInvincibleCtrl::operator new(size_t sz, u32 align) {
    return cpInvincibleCtrl::getAllocator()->memAlloc(sz, align, cpInvincibleCtrl::DTI.getID());
}

cpInvincibleCtrl::cpInvincibleCtrl() : mpModel(nullptr) {
    defineInvincible();
    defineInvincibleThrough();
    for (u32 i = 0; i < 28; i++) {
        mDamageAttrPriority[i] = 0;
        mDamageAttrPriorityOld[i] = 0;
    }
    setInvFlag(0);
    setInvFlagOld(0);
    setDamageAttr(0);
    setDamageAttrOld(0);
}

cpInvincibleCtrl::~cpInvincibleCtrl() {
}

void cpInvincibleCtrl::setup() {
    this->cpComponent::setup();
    if (mpOwner == nullptr) {
        return;
    }
    if (mpOwner->isKindOf(uDDOModel::DTI)) {
        uDDOModel* pModel = static_cast<uDDOModel*>(mpOwner);
        if (pModel != nullptr) {
            pModel->callbackMoveBegin.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpInvincibleCtrl::callbackMoveBegion, "");
            pModel->before.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpInvincibleCtrl::before, "");
            pModel->update.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpInvincibleCtrl::update, "");
        }
    }
}

void cpInvincibleCtrl::callbackMoveBegion() {
    checkCheatInvicible();
    clear();
}

void cpInvincibleCtrl::before() {
}

void cpInvincibleCtrl::update() {
}

void cpInvincibleCtrl::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

void cpInvincibleCtrl::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

void cpInvincibleCtrl::clear() {
    clearDamageAttr();
    clearInvFlag();
}

void cpInvincibleCtrl::setInvType(nObjCollision::UNIT_INV_TYPE type) {
    setInvFlag(1 << type);
}

void cpInvincibleCtrl::addInvType(nObjCollision::UNIT_INV_TYPE type) {
    u32 flag = 1 << type;
    setInvFlag(getInvFlag() | flag);
}

void cpInvincibleCtrl::removeInvType(nObjCollision::UNIT_INV_TYPE type) {
    u32 flag = 1 << type;
    setInvFlag(getInvFlag() & ~flag);
}

bool cpInvincibleCtrl::isInvTypeActive(nObjCollision::UNIT_INV_TYPE type) const {
    return ((getInvTypeFlagPrivate() >> (type & 31)) & 1u) != 0;
}

bool cpInvincibleCtrl::isDamageAttrActive(u32 attr) const {
    return (attr & mDamageAttr) != 0;
}

bool cpInvincibleCtrl::isDamageAttrOldActive(u32 attr) const {
    return (attr & mDamageAttrOld) != 0;
}

bool cpInvincibleCtrl::isDamageAttrActive_Through(nObjCollision::DAMAGE_ATTR_ENUM attrEnum, nObjCollision::UNIT_INV_THROUGH_TYPE type) const {
    u32 attr = 1 << attrEnum;
    if (type) {
        if (this->mDamageAttr & attr) {
            if (!(this->mInvThroughInfo[type].mAttr & attr) ||
                this->mInvThroughInfo[type].mPriority < this->mDamageAttrPriority[attrEnum]) {
                return true;
            }
        }
        return false;
    }
    return (this->mDamageAttr & attr) != 0;
}

void cpInvincibleCtrl::callbackDamageAfter_calcEnd(cHitInfoAfter* pHitInfo) {
    bool v0_0;
    u32 v0_1;
    u32 v2_2;
    u32 v3_2;
    if (pHitInfo == nullptr) {
        return;
    } else {
        v0_0 = pHitInfo->checkAttackParamGuard(nObjCollision::GUARD_ANGLE_NO_GUARD);
        v0_1 = getDamageAttrPrivate();
        if (v0_0) {
            if ((mDamageAttr & 4u) != 0) {
                if ((mInvThroughInfo[1].mAttr & 4u) != 0) {
                    if (mInvThroughInfo[1].getPriority() >= mDamageAttrPriority[2]) {
                        goto region_498c82;
                    }
                }
            } else {
                v2_2 = v0_1 & 32u;
                goto region_498c92;
            }
        } else {
            if ((mDamageAttr & 4u) == 0) {
                v3_2 = v0_1 & 32u;
                goto region_498cc0;
            }
        }
    }
    pHitInfo->mHpDamageInfo.mDamage = 0.0f;
    pHitInfo->mHpDamageInfo.mDamageGui = 0.0f;
    region_498c82:;
    if (!v0_0) {
        v3_2 = v0_1 & 32u;
        goto region_498cc0;
    } else {
        v2_2 = v0_1 & 32u;
    }
    region_498c92:;
    u32 v6_2;
    if (v2_2 != 0) {
        if ((mInvThroughInfo[v0_0].mAttr & 32u) != 0) {
            if (mInvThroughInfo[v0_0].getPriority() >= mDamageAttrPriority[5]) {
                goto region_498cce;
            }
        }
        goto region_498cc4;
    } else {
        v6_2 = v0_1 & 64u;
        goto region_498cea;
    }
    region_498cc0:;
    if (v3_2 == 0) {
        goto region_498cce;
    }
    region_498cc4:;
    pHitInfo->mBlowShrinkDmInfo.mBlowValue = 0.0f;
    region_498cce:;
    u32 v9_2;
    if (v0_0) {
        v6_2 = v0_1 & 64u;
    } else {
        if ((v0_1 & 64u) != 0) {
            goto region_498d11;
        } else {
            v9_2 = v0_1 & 128u;
            goto region_498d27;
        }
    }
    region_498cea:;
    u32 v10_2;
    if (v6_2 != 0) {
        if ((mInvThroughInfo[v0_0].mAttr & 64u) != 0) {
            if (mInvThroughInfo[v0_0].getPriority() >= mDamageAttrPriority[6]) {
                goto region_498d1b;
            }
        }
    } else {
        v10_2 = v0_1 & 128u;
        goto region_498d35;
    }
    region_498d11:;
    pHitInfo->mBlowShrinkDmInfo.mShrinkValue = 0.0f;
    region_498d1b:;
    if (v0_0) {
        v10_2 = v0_1 & 128u;
        goto region_498d35;
    } else {
        v9_2 = v0_1 & 128u;
    }
    region_498d27:;
    if (v9_2 != 0) {
        goto region_498d5c;
    } else {
        goto region_498d66;
    }
    region_498d35:;
    u32 v13_1;
    if (v10_2 != 0) {
        if ((mInvThroughInfo[v0_0].mAttr & 128u) != 0) {
            if (mInvThroughInfo[v0_0].getPriority() >= mDamageAttrPriority[7]) {
                goto region_498d66;
            }
        }
    } else {
        v13_1 = v0_1 & 256u;
        goto region_498d7c;
    }
    region_498d5c:;
    pHitInfo->mBlowShrinkDmInfo.mDownValue = 0.0f;
    region_498d66:;
    if (!v0_0) {
        if ((v0_1 & 256u) == 0) {
            return;
        } else {
            goto region_498da3;
        }
    } else {
        v13_1 = v0_1 & 256u;
    }
    region_498d7c:;
    if (v13_1 != 0) {
        if ((mInvThroughInfo[v0_0].mAttr & 256u) != 0) {
            if (mInvThroughInfo[v0_0].getPriority() >= mDamageAttrPriority[8]) {
                return;
            }
        }
    } else {
        return;
    }
    region_498da3:;
    pHitInfo->mBlowShrinkDmInfo.mShakeValue = 0.0f;
}

void cpInvincibleCtrl::defineInvincible() {
    mInvInfo[1].mAttr = 0x801FE0;
    mInvInfo[1].mAttrCheatCheack = 0xFF7FE01F;
    mInvInfo[1].mPriority = 100;
    mInvInfo[1].mPriorityCheatCheack = 0xFFFFFF9B;
    mInvInfo[2].mAttr = 0xFE003;
    mInvInfo[2].mAttrCheatCheack = 0xFFF01FFC;
    mInvInfo[2].mPriority = 9999;
    mInvInfo[2].mPriorityCheatCheack = 0xFFFFD8F0;
    mInvInfo[3].mAttr = 0x807E00E;
    mInvInfo[3].mAttrCheatCheack = 0xF7F81FF1;
    mInvInfo[3].mPriority = 9999;
    mInvInfo[3].mPriorityCheatCheack = 0xFFFFD8F0;
    mInvInfo[4].mAttr = 0x170DFE0;
    mInvInfo[4].mAttrCheatCheack = 0xFE8F201F;
    mInvInfo[4].mPriority = 9999;
    mInvInfo[4].mPriorityCheatCheack = 0xFFFFD8F0;
    mInvInfo[5].mAttr = 0x1FE0;
    mInvInfo[5].mAttrCheatCheack = 0xFFFFE01F;
    mInvInfo[5].mPriority = 50;
    mInvInfo[5].mPriorityCheatCheack = 0xFFFFFFCD;
    mInvInfo[6].mAttr = 0x41FFFEE;
    mInvInfo[6].mAttrCheatCheack = 0xFBE00011;
    mInvInfo[6].mPriority = 9999;
    mInvInfo[6].mPriorityCheatCheack = 0xFFFFD8F0;
    mInvInfo[7].mAttr = 0x1F3E007;
    mInvInfo[7].mAttrCheatCheack = 0xFE0C1FF8;
    mInvInfo[7].mPriority = 9999;
    mInvInfo[7].mPriorityCheatCheack = 0xFFFFD8F0;
    mInvInfo[8].mAttr = 0x8E000;
    mInvInfo[8].mAttrCheatCheack = 0xFFF71FFF;
    mInvInfo[8].mPriority = 9999;
    mInvInfo[8].mPriorityCheatCheack = 0xFFFFD8F0;
    mInvInfo[9].mAttr = 0x130DFEE;
    mInvInfo[9].mAttrCheatCheack = 0xFECF2011;
    mInvInfo[9].mPriority = 9999;
    mInvInfo[9].mPriorityCheatCheack = 0xFFFFD8F0;
    mInvInfo[10].mAttr = 0x817E00E;
    mInvInfo[10].mAttrCheatCheack = 0xF7E81FF1;
    mInvInfo[10].mPriority = 9999;
    mInvInfo[10].mPriorityCheatCheack = 0xFFFFD8F0;
    mInvInfo[11].mAttr = 0x7E002;
    mInvInfo[11].mAttrCheatCheack = 0xFFF81FFD;
    mInvInfo[11].mPriority = 9999;
    mInvInfo[11].mPriorityCheatCheack = 0xFFFFD8F0;
    mInvInfo[12].mAttr = 0x171DFEC;
    mInvInfo[12].mAttrCheatCheack = 0xFE8E2013;
    mInvInfo[12].mPriority = 50;
    mInvInfo[12].mPriorityCheatCheack = 0xFFFFFFCD;
    mInvInfo[13].mAttr = 0x8C00E;
    mInvInfo[13].mAttrCheatCheack = 0xFFF73FF1;
    mInvInfo[13].mPriority = 9999;
    mInvInfo[13].mPriorityCheatCheack = 0xFFFFD8F0;
    mInvInfo[14].mAttr = 1024;
    mInvInfo[14].mAttrCheatCheack = 0xFFFFFBFF;
    mInvInfo[14].mPriority = 9999;
    mInvInfo[14].mPriorityCheatCheack = 0xFFFFD8F0;
    mInvInfo[15].mAttr = 0x2000200;
    mInvInfo[15].mAttrCheatCheack = 0xFDFFFDFF;
    mInvInfo[15].mPriority = 9999;
    mInvInfo[15].mPriorityCheatCheack = 0xFFFFD8F0;
    mInvInfo[16].mAttr = 0x1F3DFEF;
    mInvInfo[16].mAttrCheatCheack = 0xFE0C2010;
    mInvInfo[16].mPriority = 9999;
    mInvInfo[16].mPriorityCheatCheack = 0xFFFFD8F0;
    mInvInfo[17].mAttr = 1536;
    mInvInfo[17].mAttrCheatCheack = 0xFFFFF9FF;
    mInvInfo[17].mPriority = 9999;
    mInvInfo[17].mPriorityCheatCheack = 0xFFFFD8F0;
    mInvInfo[18].mAttr = 1632;
    mInvInfo[18].mAttrCheatCheack = 0xFFFFF99F;
    mInvInfo[18].mPriority = 9999;
    mInvInfo[18].mPriorityCheatCheack = 0xFFFFD8F0;
    mInvInfo[19].mAttr = 49152;
    mInvInfo[19].mAttrCheatCheack = 0xFFFF3FFF;
    mInvInfo[19].mPriority = 9999;
    mInvInfo[19].mPriorityCheatCheack = 0xFFFFD8F0;
    mInvInfo[20].mAttr = 0x40C006;
    mInvInfo[20].mAttrCheatCheack = 0xFFBF3FF9;
    mInvInfo[20].mPriority = 9999;
    mInvInfo[20].mPriorityCheatCheack = 0xFFFFD8F0;
    mInvInfo[21].mAttr = 0x151DFEC;
    mInvInfo[21].mAttrCheatCheack = 0xFEAE2013;
    mInvInfo[21].mPriority = 50;
    mInvInfo[21].mPriorityCheatCheack = 0xFFFFFFCD;
    mInvInfo[22].mAttr = 0x151DFEC;
    mInvInfo[22].mAttrCheatCheack = 0xFEAE2013;
    mInvInfo[22].mPriority = 50;
    mInvInfo[22].mPriorityCheatCheack = 0xFFFFFFCD;
    mInvInfo[23].mAttr = 0x150DFE0;
    mInvInfo[23].mAttrCheatCheack = 0xFEAF201F;
    mInvInfo[23].mPriority = 9999;
    mInvInfo[23].mPriorityCheatCheack = 0xFFFFD8F0;
}

void cpInvincibleCtrl::checkCheatInvicible() {
    if (mpModel == nullptr || !mpModel->isMaster()) {
        return;
    }
    checkCheatInvTypeFlag(getInvFlag(), getInvFlagCheatCheck());
    checkCheatInvTypeFlag(getInvFlagOld(), getInvFlagOldCheatCheck());
    checkCheatDamageAttr(getDamageAttr(), getDamageAttrCheatCheck());
    checkCheatDamageAttr(getDamageAttrOld(), getDamageAttrOldCheatCheck());
    checkCheatDamageAttrDefine();
}

inline cpInvincibleCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpInvincibleCtrl::MyDTI cpInvincibleCtrl::DTI("cpInvincibleCtrl", &::cpComponent::DTI, 992ul, 0u, 0u);

MtObject* cpInvincibleCtrl::MyDTI::newInstance() const {
    return new (16u) cpInvincibleCtrl;
}

const MtDTI& cpInvincibleCtrl::cInvInfo::getDTI() const {
    return cpInvincibleCtrl::cInvInfo::DTI;
}

inline cpInvincibleCtrl::cInvInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpInvincibleCtrl::cInvInfo::MyDTI cpInvincibleCtrl::cInvInfo::DTI("cpInvincibleCtrl::cInvInfo", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* cpInvincibleCtrl::cInvInfo::MyDTI::newInstance() const {
    return new (16u) cpInvincibleCtrl::cInvInfo;
}

