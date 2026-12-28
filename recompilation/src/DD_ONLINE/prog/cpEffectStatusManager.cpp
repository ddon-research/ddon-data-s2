// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cpEffectStatusManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cDelegate.h"
#include "cEfcHandle.h"
#include "cpComponent.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cEffectStatus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEffectStatus::MyDTI cEffectStatus::DTI("cEffectStatus", &::MtObject::DTI, 40ul, 0u, 0u);

inline cpEffectStatusManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpEffectStatusManager::MyDTI cpEffectStatusManager::DTI("cpEffectStatusManager", &::cpComponent::DTI, 128ul, 0u, 0u);

MtObject* cEffectStatus::MyDTI::newInstance() const {
    return new (16u) cEffectStatus;
}

MtObject* cpEffectStatusManager::MyDTI::newInstance() const {
    return new (16u) cpEffectStatusManager;
}

void* cpEffectStatusManager::operator new(size_t sz, u32 align) {
    return cpEffectStatusManager::getAllocator()->memAlloc(sz, align, cpEffectStatusManager::DTI.getID());
}

void cpEffectStatusManager::setup() {
    this->cpComponent::setup();
    if (mpOwner == nullptr) {
        return;
    }
    if (mpOwner->isKindOf(uDDOModel::DTI)) {
        uDDOModel* pModel = static_cast<uDDOModel*>(mpOwner);
        if (pModel != nullptr) {
            pModel->after.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpEffectStatusManager::after, "");
        }
    }
}

void cpEffectStatusManager::after() {
    for (u32 i = 0; i < mEffectArray.length();) {
        cEffectStatus* pEffectStatus = static_cast<cEffectStatus*>(mEffectArray[i]->cast(cEffectStatus::DTI));
        if (pEffectStatus != nullptr) {
            pEffectStatus->updateSyncFlag(mSyncFlag);
            if (pEffectStatus->getEfcHandle() == nullptr) {
                mEffectArray.erase(i);
                continue;
            }
        }
        i++;
    }
    copySyncFlagtoOld();
    clearSyncFlag();
}

void cpEffectStatusManager::kill() {
    allKill(sEffectExt::EFC_END_TYPE_KILL);
}

void cpEffectStatusManager::allKill(sEffectExt::EFC_END_TYPE type) {
    for (u32 i = 0; i < mEffectArray.length(); i++) {
        cEffectStatus* pEffectStatus = static_cast<cEffectStatus*>(mEffectArray[i]->cast(cEffectStatus::DTI));
        if (pEffectStatus != nullptr) {
            pEffectStatus->deleteHandle(type);
        }
    }
    mEffectArray.deleteAll(true);
}

void cpEffectStatusManager::updatePtr() {
    this->cpComponent::updatePtr();
}

bool cpEffectStatusManager::setSynchronizeEffect(u64 syncFlag, sEffectExt::EFC_END_TYPE endType, rEffectProvider* pEPV, s32 IndexNo, s32 ElementNo, const sEffectExt::EfcParam& param, uDDOModel* pOrigin) {
    cEfcHandle* t0 = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEPV, IndexNo, ElementNo, param, pOrigin);
    if (t0 != nullptr) {
        cEffectStatus* t1 = new (16u) cEffectStatus;
        if (t1 != nullptr) {
            t1->mIndexNo = IndexNo;
            t1->mElementNo = ElementNo;
            t1->mEndType = endType;
            t1->mSyncFlag = syncFlag;
            t1->mpEfcHandle = t0;
            u32 t2 = mEffectArray.mLength;
            u32 t3 = mEffectArray.mBufsiz;
            if (t2 < t3) {
                mEffectArray.mLength = t2 + 1u;
                mEffectArray.mpArray[t2] = static_cast<MtObject*>(t1);
                mSyncFlag = syncFlag | mSyncFlag;
                return true;
            } else {
                void* t4 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t3 + 32u) * 8, 16u);
                memset(t4, 0, static_cast<size_t>(t3 + 32u) * 8);
                memcpy(t4, static_cast<const void*>(mEffectArray.mpArray), static_cast<size_t>(mEffectArray.mLength) * 8);
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mEffectArray.mpArray));
                mEffectArray.mpArray = static_cast<MtObject* *>(t4);
                mEffectArray.mBufsiz = t3 + 32u;
                u32 t5 = mEffectArray.mLength;
                mEffectArray.mLength = t5 + 1u;
                mEffectArray.mpArray[t5] = static_cast<MtObject*>(t1);
                mSyncFlag = syncFlag | mSyncFlag;
                return true;
            }
        } else {
            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(t0, 2u);
            return false;
        }
    } else {
        return false;
    }
}

cEfcHandle* cpEffectStatusManager::getEfcHandle(u64 syncFlag) {
    cEfcHandle* v4_0;
    if (mEffectArray.mLength == 0) {
        v4_0 = nullptr;
    } else {
        unsigned int i0_2 = 0;
        const MtDTI* v1_0;
        for (;;) {
            MtObject* v1_9 = mEffectArray.mpArray[i0_2];
            const MtDTI& t0 = v1_9->getDTI();
            MT_CTSTR v1_1 = cEffectStatus::DTI.mName;
            v1_0 = &t0;
            for (;;) {
                if (v1_1 != v1_0->mName) {
                    if (v1_0->mpParent != nullptr) {
                        v1_0 = v1_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    if (v1_9 == nullptr) {
                        break;
                    } else {
                        cEffectStatus* pEffectStatus = static_cast<cEffectStatus*>(v1_9);
                        if ((syncFlag & pEffectStatus->mSyncFlag) == 0) {
                            break;
                        } else {
                            v4_0 = pEffectStatus->getEfcHandle();
                            return v4_0;
                        }
                    }
                }
            }
            if ((i0_2 + 1u) < mEffectArray.mLength) {
                i0_2 += 1u;
            } else {
                break;
            }
        }
        v4_0 = nullptr;
    }
    return v4_0;
}

const MtDTI& cpEffectStatusManager::getDTI() const {
    return cpEffectStatusManager::DTI;
}

void cpEffectStatusManager::updateEfcHandle() {
    u32 i = 0;
    while (i < mEffectArray.length()) {
        cEffectStatus* pEffectStatus = static_cast<cEffectStatus*>(mEffectArray[i]->cast(cEffectStatus::DTI));
        if (pEffectStatus != nullptr && pEffectStatus->updateHandle()) {
            mEffectArray.erase(i);
        } else {
            i++;
        }
    }
}

const MtDTI& cEffectStatus::getDTI() const {
    return cEffectStatus::DTI;
}

void cpEffectStatusManager::endEffect(s32 IndexNo, s32 ElementNo) {
    for (u32 i = 0; i < mEffectArray.length();) {
        cEffectStatus* pEffectStatus = static_cast<cEffectStatus*>(mEffectArray[i]->cast(cEffectStatus::DTI));
        if (pEffectStatus != nullptr && pEffectStatus->mIndexNo == IndexNo && pEffectStatus->mElementNo == ElementNo) {
            pEffectStatus->deleteHandle();
            mEffectArray.erase(i);
        } else {
            i++;
        }
    }
}

