// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cEffectCycleCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cEfcHandle.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cCyclePartReqInfo::MyDTI::newInstance() const {
    return new (16u) cCyclePartReqInfo;
}

MtObject* cCyclePartInfo::MyDTI::newInstance() const {
    return new (16u) cCyclePartInfo;
}

cCyclePartInfo::~cCyclePartInfo() {
    if (mpEfcHandle == nullptr) {
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandle, 1u);
    mpEfcHandle = nullptr;
}

void cCyclePartInfo::createProperty(MtPropertyList& s) {
}

void cCyclePartInfo::partInit() {
    mEffLoopTimer = mEffLoopTimerMax;
    if (mPartType == nEffectCycle::PART_TYPE_EFFCT_CALL) {
        if (mIsEffect) {
            sEffectExt::EfcParam param;
            param.setParent(mpModel, 0);
            mpEfcHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setCommonEffect(
                mEpvIndex, mEpvElement, param, nullptr, 0u);
        }
        if (mIsOutLine) {
            callOutLine();
        }
    }
    mPartPhase = nEffectCycle::PART_PAHSE_LOOP;
}

void cCyclePartInfo::partEnd() {
    if (mPartType == nEffectCycle::PART_TYPE_EFFCT_CALL) {
        if (mIsEndEffect) {
            sEffectExt::EfcParam param;
            param.setParent(mpModel, 0);
            static_cast<sEffectExt*>(sEffect::getInstance())->setCommonEffect(
                mEpvFinishIndex, mEpvFinishElement, param, nullptr, 0u);
        }
        if (mpEfcHandle != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandle, sEffectExt::EFC_END_TYPE_FINISH);
            mpEfcHandle = nullptr;
        }
    }
    mPartPhase = (mPartKillPhase & ~1u) == nEffectCycle::PART_KILL_PAHSE_RESERVE
        ? nEffectCycle::PART_PAHSE_KILL
        : nEffectCycle::PART_PAHSE_WAIT;
}

MtObject* cEffectCycleCtrl::MyDTI::newInstance() const {
    return new (16u) cEffectCycleCtrl;
}

cEffectCycleCtrl::cEffectCycleCtrl() {
    mCurrentPartIndex = -1;
    mpModel = nullptr;
    mEffectPartArray.mpArray = nullptr;
    mEffectPartArray.mBufsiz = 0;
    mEffectPartArray.mLength = 0;
    mEffectPartArray.mAutoDelete = true;
}

cEffectCycleCtrl::~cEffectCycleCtrl() {
}

void cEffectCycleCtrl::createProperty(MtPropertyList& s) {
}

void cEffectCycleCtrl::updatePtr() {
    nDDOUtility::updateUnitPtr(&mpModel);
    for (u32 i = 0; i < mEffectPartArray.size(); i++) {
        if (mEffectPartArray[i] == nullptr) {
            continue;
        }
        mEffectPartArray[i]->updatePtr();
    }
}

void cEffectCycleCtrl::updateEfcHandle() {
    if (mEffectPartArray.mLength != 0) {
        for (unsigned int i0_3 = 0;;) {
            MtObject* t0 = mEffectPartArray.getBuffer()[static_cast<int>(i0_3)];
            if (t0 != nullptr) {
                if (static_cast<cCyclePartInfo*>(t0)->mpEfcHandle != nullptr) {
                    if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(static_cast<cCyclePartInfo*>(t0)->mpEfcHandle)) {
                        static_cast<cCyclePartInfo*>(t0)->mpEfcHandle->mpOwner = nullptr;
                        static_cast<cCyclePartInfo*>(t0)->mpEfcHandle = nullptr;
                    }
                }
            }
            if ((i0_3 + 1u) < mEffectPartArray.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void cEffectCycleCtrl::update() {
    checkKillReqest();
    updateEffectCycle();
}

void cEffectCycleCtrl::updateEffectCycle() {
    s32 length = mEffectPartArray.length();
    if (length == 0) {
        return;
    }
    if (mCurrentPartIndex < 0 || mCurrentPartIndex >= length) {
        mCurrentPartIndex = 0;
    }
    cCyclePartInfo* pInfo = mEffectPartArray[mCurrentPartIndex];
    if (pInfo == nullptr) {
        return;
    }
    if (pInfo->mPartPhase == nEffectCycle::PART_PAHSE_END) {
        pInfo->partEnd();
        mCurrentPartIndex++;
        if (mCurrentPartIndex >= length) {
            mCurrentPartIndex = 0;
        }
        pInfo = mEffectPartArray[mCurrentPartIndex];
        if (pInfo == nullptr) {
            return;
        }
    }
    if (pInfo->mPartPhase == nEffectCycle::PART_PAHSE_WAIT) {
        pInfo->partInit();
    }
    if (pInfo->mPartPhase == nEffectCycle::PART_PAHSE_LOOP) {
        pInfo->partMove();
    }
}

void cEffectCycleCtrl::kill() {
    if (static_cast<int>(mEffectPartArray.mLength) > 0) {
        u32 v0_0 = mEffectPartArray.mLength;
        s32 i = 0;
        u32 v1_0;
        for (;;) {
            MtObject* t0 = mEffectPartArray.getBuffer()[i];
            if (t0 == nullptr) {
                v1_0 = v0_0;
            } else {
                if (static_cast<cCyclePartInfo*>(t0)->mpEfcHandle == nullptr) {
                    v1_0 = v0_0;
                } else {
                    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(static_cast<cCyclePartInfo*>(t0)->mpEfcHandle, 1u);
                    static_cast<cCyclePartInfo*>(t0)->mpEfcHandle = nullptr;
                    v1_0 = mEffectPartArray.mLength;
                }
            }
            if ((i + 1) < static_cast<int>(v1_0)) {
                v0_0 = v1_0;
                i = i + 1;
            } else {
                break;
            }
        }
    }
}

void cEffectCycleCtrl::setOwner(uDDOModel* pModel) {
    mpModel = pModel;
}

void cEffectCycleCtrl::requestInsertCyclePart(cCyclePartReqInfo& reqInfo, s32 Order) {
    if (Order < -10000 || Order > 10000) {
        return;
    }
    for (u32 i = 0; i < mEffectPartArray.length(); i--) {
        if (mEffectPartArray[i] != nullptr && mEffectPartArray[i]->mCycleOrder == Order) {
            return;
        }
    }
    cCyclePartInfo* pInfo = new (16) cCyclePartInfo;
    if (pInfo != nullptr) {
        pInfo->getInfoFromReq(reqInfo);
        pInfo->mIsActive = true;
        pInfo->mpEffectCycleCtrl = this;
        pInfo->mpModel = mpModel;
        pInfo->mCycleOrder = Order;
        pInfo->mPartPhase = nEffectCycle::PART_PAHSE_WAIT;
        registCyclePart(pInfo);
    }
}

void cEffectCycleCtrl::registCyclePart(cCyclePartInfo* pInfo) {
    bool isInsert = false;
    s32 index;
    for (s32 i = 0; i < static_cast<s32>(mEffectPartArray.length()); i++) {
        if (mEffectPartArray[i] != nullptr && mEffectPartArray[i]->mCycleOrder < pInfo->mCycleOrder) {
            mEffectPartArray.insert(pInfo, i);
            isInsert = true;
            break;
        }
    }
    if (isInsert) {
        index = 1;
    } else {
        mEffectPartArray.add(pInfo);
        index = mEffectPartArray.length() - 1;
    }
    s32 length = mEffectPartArray.length();
    if (mCurrentPartIndex < 0 || mCurrentPartIndex >= length) {
        mCurrentPartIndex = index;
    } else if (mCurrentPartIndex >= index) {
        mCurrentPartIndex++;
        if (mCurrentPartIndex >= length) {
            mCurrentPartIndex = 0;
        }
    }
}

void cEffectCycleCtrl::reqestKillCyclePart(s32 Order) {
    s32 index = findCyclePartIndex(Order);
    if (index >= 0) {
        cCyclePartInfo* pInfo = mEffectPartArray[index];
        if (pInfo != nullptr) {
            if (pInfo->mPartPhase == nEffectCycle::PART_PAHSE_LOOP) {
                pInfo->reqestKillReserve();
            } else {
                pInfo->reqestKill();
            }
        }
    }
}

void cEffectCycleCtrl::reqestForceKillCyclePart(s32 Order) {
    s32 index = findCyclePartIndex(Order);
    if (index >= 0) {
        cCyclePartInfo* pInfo = mEffectPartArray[index];
        if (pInfo != nullptr) {
            pInfo->reqestKill();
        }
    }
}

bool cEffectCycleCtrl::isOrderExist(s32 Order) const {
    u32 v0_1 = mEffectPartArray.mLength;
    if (v0_1 != 0) {
        MtObject* * v0_4 = mEffectPartArray.mpArray;
        for (u32 i = 0;;) {
            if (v0_4[i] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_4[i]) + 84)) == static_cast<unsigned int>(Order)) {
                    return true;
                }
            }
            if ((i + 1u) < v0_1) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
    return false;
}

bool cEffectCycleCtrl::erasetCyclePartFromIndex(s32 index) {
    if (index < 0) {
        return false;
    }
    if (mEffectPartArray[index] == nullptr) {
        return false;
    }
    mEffectPartArray[index]->kill();
    mEffectPartArray.erase(index);
    if (mCurrentPartIndex >= index) {
        mCurrentPartIndex--;
        if (mCurrentPartIndex < 0) {
            mCurrentPartIndex = 0;
        }
    }
    if (mCurrentPartIndex > static_cast<s32>(mEffectPartArray.length())) {
        mCurrentPartIndex = 0;
    }
    return true;
}

void cEffectCycleCtrl::setEffectFlag(bool flag) {
    for (u32 i = 0; i < mEffectPartArray.length(); i++) {
        if (mEffectPartArray[i] == nullptr) {
            continue;
        }
        mEffectPartArray[i]->mIsEffect = flag;
    }
}

void cEffectCycleCtrl::setEndEffectFlag(bool flag) {
    for (u32 i = 0; i < mEffectPartArray.length(); i++) {
        if (mEffectPartArray[i] == nullptr) {
            continue;
        }
        mEffectPartArray[i]->mIsEndEffect = flag;
    }
}

void cEffectCycleCtrl::setOutLineFlag(bool flag) {
    for (u32 i = 0; i < mEffectPartArray.length(); i++) {
        if (mEffectPartArray[i] == nullptr) {
            continue;
        }
        mEffectPartArray[i]->mIsOutLine = flag;
    }
}

const MtDTI& cCyclePartInfo::getDTI() const {
    return cCyclePartInfo::DTI;
}

const MtDTI& cEffectCycleCtrl::getDTI() const {
    return cEffectCycleCtrl::DTI;
}

const MtDTI& cCyclePartReqInfo::getDTI() const {
    return cCyclePartReqInfo::DTI;
}

inline cCyclePartReqInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCyclePartReqInfo::MyDTI cCyclePartReqInfo::DTI("cCyclePartReqInfo", &::MtObject::DTI, 48ul, 0u, 0u);

inline cCyclePartInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCyclePartInfo::MyDTI cCyclePartInfo::DTI("cCyclePartInfo", &::MtObject::DTI, 88ul, 0u, 0u);

inline cEffectCycleCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEffectCycleCtrl::MyDTI cEffectCycleCtrl::DTI("cEffectCycleCtrl", &::MtObject::DTI, 56ul, 0u, 0u);

template MtTypedArray<cCyclePartInfo>::~MtTypedArray();

