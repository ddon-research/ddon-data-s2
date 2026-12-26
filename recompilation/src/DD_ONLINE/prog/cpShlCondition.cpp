// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpShlCondition.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cpComponent.h"
#include "cpShlBase.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uShlBase.h"
#include "uShlComponentCtrl.h"
#include "uShlCondition.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cShlParamCompCondition::getDTI() const {
    return cShlParamCompCondition::DTI;
}

const MtDTI& cShlParamCompCondition::getComponentDTI() const {
    return cpShlCondition::DTI;
}

void cShlParamCompCondition::createProperty(MtPropertyList& proplist) {
    proplist << MtProperty(static_cast<MtObject*>(this), "isCondition", &isCondition, 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "isAdd", &isAdd, 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "goodStatus", &goodStatus, 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "badStatus", &badStatus, 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "HumanOriginalStatus", &HumanOriginalStatus, 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mInfo.mIsSetActiveTime", &mInfo.mIsSetActiveTime, 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mInfo.mActiveTime", &mInfo.mActiveTime, 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mInfo.mBoostLv", reinterpret_cast<s32*>(&mInfo.mBoostLv), 0u, 0u);
}

void cShlParamCompCondition::copy(const cShlParamComponent* pParamBase) {
    this->cShlParamComponent::copy(pParamBase);
    const cShlParamCompCondition* pParam = static_cast<const cShlParamCompCondition*>(pParamBase);
    isCondition = pParam->isCondition;
    isAdd = pParam->isAdd;
    goodStatus = pParam->goodStatus;
    badStatus = pParam->badStatus;
    HumanOriginalStatus = pParam->HumanOriginalStatus;
    mInfo.mIsSetActiveTime = pParam->mInfo.mIsSetActiveTime;
    mInfo.mActiveTime = pParam->mInfo.mActiveTime;
    mInfo.mBoostLv = pParam->mInfo.mBoostLv;
}

MtObject* cShlParamCompCondition::MyDTI::newInstance() const {
    return new (16u) cShlParamCompCondition;
}

const MtDTI& cShlParamCompCustomCondition::getDTI() const {
    return cShlParamCompCustomCondition::DTI;
}

const MtDTI& cShlParamCompCustomCondition::getComponentDTI() const {
    return cpShlCustomCondition::DTI;
}

void cShlParamCompCustomCondition::createProperty(MtPropertyList& proplist) {
    this->cShlParamCompCondition::createProperty(proplist);
    proplist << MtProperty(static_cast<MtObject*>(this), "mMyCustomSkillId", &mMyCustomSkillId, 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[0]", &mHosei[0], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[1]", &mHosei[1], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[2]", &mHosei[2], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[3]", &mHosei[3], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[4]", &mHosei[4], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[5]", &mHosei[5], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[6]", &mHosei[6], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[7]", &mHosei[7], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[8]", &mHosei[8], 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mHosei[9]", &mHosei[9], 0u, 0u);
}

void cShlParamCompCustomCondition::copy(const cShlParamComponent* pParamBase) {
    this->cShlParamComponent::copy(pParamBase);
    const cShlParamCompCustomCondition* pParam = static_cast<const cShlParamCompCustomCondition*>(pParamBase);
    isCondition = pParam->isCondition;
    isAdd = pParam->isAdd;
    goodStatus = pParam->goodStatus;
    badStatus = pParam->badStatus;
    HumanOriginalStatus = pParam->HumanOriginalStatus;
    mInfo.mIsSetActiveTime = pParam->mInfo.mIsSetActiveTime;
    mInfo.mActiveTime = pParam->mInfo.mActiveTime;
    mInfo.mBoostLv = pParam->mInfo.mBoostLv;
    mHosei[0] = pParam->mHosei[0];
    mHosei[1] = pParam->mHosei[1];
    mHosei[2] = pParam->mHosei[2];
    mHosei[3] = pParam->mHosei[3];
    mHosei[4] = pParam->mHosei[4];
    mHosei[5] = pParam->mHosei[5];
    mHosei[6] = pParam->mHosei[6];
    mHosei[7] = pParam->mHosei[7];
    mHosei[8] = pParam->mHosei[8];
    mHosei[9] = pParam->mHosei[9];
    mMyCustomSkillId = pParam->mMyCustomSkillId;
}

MtObject* cShlParamCompCustomCondition::MyDTI::newInstance() const {
    return new (16u) cShlParamCompCustomCondition;
}

const MtDTI& cpShlCondition::getDTI() const {
    return cpShlCondition::DTI;
}

MtObject* cpShlCondition::MyDTI::newInstance() const {
    return new (16u) cpShlCondition;
}

const MtDTI& cpShlCustomCondition::getDTI() const {
    return cpShlCustomCondition::DTI;
}

cpShlCustomCondition::cpShlCustomCondition() : mOwnerSkillLv(1) {
}

void cpShlCustomCondition::initSub() {
    // Approximate from the ELF
    this->cpShlBase::initSub();
    MtObject* v0_3 = mpOwner;
    const MtDTI& t0 = v0_3->getDTI();
    MT_CTSTR v0_1 = uShlComponentCtrl::DTI.mName;
    const MtDTI* v0_0 = &t0;
    const MtDTI* v2_0;
    MT_CTSTR v2_1;
    uDDOModel* v2_3;
    for (;;) {
        if (v0_1 == v0_0->mName) {
            if (v0_3 == nullptr) {
                return;
            } else {
                v2_3 = static_cast<uShlBase*>(v0_3)->getOwner();
                const MtDTI& t2 = v2_3->getDTI();
                v2_1 = uHuman::DTI.mName;
                v2_0 = &t2;
                break;
            }
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                return;
            }
        }
    }
    const MtDTI* v4_0;
    MT_CTSTR v4_1;
    const cShlParamComponent* v4_10;
    for (;;) {
        if (v2_1 == v2_0->mName) {
            if (v2_3 == nullptr) {
                return;
            } else {
                mOwnerSkillLv = 1;
                v4_10 = getParam();
                const MtDTI& t3 = v4_10->getDTI();
                v4_1 = cShlParamCompCustomCondition::DTI.mName;
                v4_0 = &t3;
                break;
            }
        } else {
            if (v2_0->mpParent != nullptr) {
                v2_0 = v2_0->mpParent;
            } else {
                return;
            }
        }
    }
    for (;;) {
        if (v4_1 == v4_0->mName) {
            break;
        } else {
            v4_0 = v4_0->mpParent;
        }
    }
    unsigned long t4 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v2_3) + 13376);
    if (t4 != 0) {
        const unsigned int t5 = *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(v4_10) + 96);
        if (static_cast<int>(t5) <= 20) {
            if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t4) + 40)) + 255) <= 9) {
                u32 t6 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t4) + 40)));
                u32 t7 = nHuman::getCustomSkillIdArrayIndex(static_cast<nHuman::CUSTOM_SKILL_ENUM>(t5));
                mOwnerSkillLv = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t4 + (static_cast<unsigned long>(t6) * 80)) + (static_cast<unsigned long>(t7) * 4)) + 2376)) == 0) ? 1u : (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t4 + (static_cast<unsigned long>(t6) * 80)) + (static_cast<unsigned long>(t7) * 4)) + 2376));
            } else {
                mOwnerSkillLv = 1;
            }
        } else {
            mOwnerSkillLv = 1;
        }
    } else {
        mOwnerSkillLv = 1;
    }
}

MtObject* cpShlCustomCondition::MyDTI::newInstance() const {
    return new (16u) cpShlCustomCondition;
}

inline cpShlCondition::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpShlCondition::MyDTI cpShlCondition::DTI("cpShlCondition", &::cpShlBase::DTI, 120ul, 0u, 0u);

inline cpShlCustomCondition::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpShlCustomCondition::MyDTI cpShlCustomCondition::DTI("cpShlCustomCondition", &::cpShlCondition::DTI, 128ul, 0u, 0u);

inline cShlParamCompCondition::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamCompCondition::MyDTI cShlParamCompCondition::DTI("cShlParamCompCondition", &::cShlParamComponent::DTI, 56ul, 0u, 0u);

inline cShlParamCompCustomCondition::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamCompCustomCondition::MyDTI cShlParamCompCustomCondition::DTI("cShlParamCompCustomCondition", &::cShlParamCompCondition::DTI, 104ul, 0u, 0u);

