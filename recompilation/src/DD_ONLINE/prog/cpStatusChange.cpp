// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cpStatusChange.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cArea.h"
#include "cBitCtrl.h"
#include "cContextInterface.h"
#include "cEmWorkRateCtrl.h"
#include "cMethodConstantManagerBase.h"
#include "../../XFramework/cResource.h"
#include "cpActionManager.h"
#include "cpComponent.h"
#include "cpEnemyLocalEst.h"
#include "cpErosionEnemyBase.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpPartsCtrl.h"
#include "cpRegionStatusCtrl.h"
#include "../../generated/shared/nStatusEnemy.h"
#include "rDDOModelMontageEm.h"
#include "rEmScaleTable.h"
#include "rEnemyStatusChange.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cStatusChange::~cStatusChange() {
}

const MtDTI& cpStatusChange::getDTI() const {
    return cpStatusChange::DTI;
}

void* cpStatusChange::operator new(size_t sz, u32 align) {
    return cpStatusChange::getAllocator()->memAlloc(sz, align, cpStatusChange::DTI.getID());
}

cpStatusChange::cpStatusChange() : mpEnemy(static_cast<uEnemy*>(nullptr)) {
    mpResource = nullptr;
    mpEmScaleTableResource = nullptr;
    mFlgEyelidsMontage = false;
    mMontageBitProgMask = 0;
    mMontageBitProg = 0;
    mpMontageEmResource = nullptr;
    mCollsionBitProgMask = 0;
    mCollsionBitProg = 0;
}

__attribute__((noinline)) cpStatusChange::~cpStatusChange() {
    // Approximate from the ELF
    if (mcStatusChange.mLength != 0) {
        u32 v0_0 = mcStatusChange.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mcStatusChange.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mcStatusChange.mpArray[i0_3];
                v1_0 = mcStatusChange.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mcStatusChange.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mcStatusChange.mpArray));
    }
    mcStatusChange.mpArray = nullptr;
    mcStatusChange.mBufsiz = 0;
    mcStatusChange.mLength = 0;
    if (mpResource != nullptr) {
        mpResource->release();
        mpResource = nullptr;
    }
    if (mpEmScaleTableResource != nullptr) {
        mpEmScaleTableResource->release();
        mpEmScaleTableResource = nullptr;
    }
    if (mpMontageEmResource != nullptr) {
        mpMontageEmResource->release();
        mpMontageEmResource = nullptr;
    }
}

void cpStatusChange::setup() {
    this->cpComponent::setup();
}

void cpStatusChange::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpEnemy = static_cast<uEnemy*>(pOwner);
    mEmWorkRateCtrl.setOwner(static_cast<uEnemy*>(pOwner));
}

void cpStatusChange::updatePtr() {
    this->cpComponent::updatePtr();
}

__attribute__((weak)) void cpStatusChange::setEnemyStatusChangeRes(rEnemyStatusChange* pRes) {
    DDON_STUB("cpStatusChange::setEnemyStatusChangeRes")
    /* stub */
}

__attribute__((weak)) void cpStatusChange::callbackChangeStatus(nStatusEnemy::CHECK_STATUS_TYPE inType, u32 param0, u32 param1, f32 param2, f32 param3) {
    DDON_STUB("cpStatusChange::callbackChangeStatus")
    /* stub */
}

__attribute__((weak)) void cpStatusChange::updateChangeStatus() {
    DDON_STUB("cpStatusChange::updateChangeStatus")
    /* stub */
}

__attribute__((weak)) void cpStatusChange::setEnemyStatusChange(u32 changeStatusType, BitData bit) {
    DDON_STUB("cpStatusChange::setEnemyStatusChange")
    /* stub */
}

__attribute__((weak)) void cpStatusChange::setGroup_SubGroup(u32 group, u32 subGroup) {
    DDON_STUB("cpStatusChange::setGroup_SubGroup")
    /* stub */
}

__attribute__((weak)) void cpStatusChange::setConText(u32 groupoNo, u32 groupSubNo) {
    DDON_STUB("cpStatusChange::setConText")
    /* stub */
}

void cpStatusChange::copyStatusOldBit() {
    // Approximate from the ELF
    if (getOwner() == nullptr) {
        return;
    }
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(getOwner()) + 8528)) != 0) {
        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(getOwner()) + 8528)) + 88)) != 0) {
            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(getOwner()) + 8528)) + 88)) + 16) = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(getOwner()) + 8528)) + 88)) + 8);
        }
    }
    mEmScaleBitCtrl.mOldBitData = mEmScaleBitCtrl.mCurrentBitData;
    mLocalBitCtrl.mOldBitData = mLocalBitCtrl.mCurrentBitData;
    mLocalBitCtrl2.mOldBitData = mLocalBitCtrl2.mCurrentBitData;
    mMontageBitCtrl.mOldBitData = mMontageBitCtrl.mCurrentBitData;
    mSyncBitCtrl.mOldBitData = mSyncBitCtrl.mCurrentBitData;
}

__attribute__((weak)) void cpStatusChange::checkStatusChangeBit(bool setUp) {
    DDON_STUB("cpStatusChange::checkStatusChangeBit")
    /* stub */
}

__attribute__((weak)) void cpStatusChange::setChangeStatusBit(u32 changeStatus, u32 selectNo, u32 commandSet) {
    DDON_STUB("cpStatusChange::setChangeStatusBit")
    /* stub */
}

__attribute__((weak)) void cpStatusChange::checkNextGroup(u32 checkGroup, u32 checkSubGroup, u32 nextGroupSub, bool nextGroupSubOneGo) {
    DDON_STUB("cpStatusChange::checkNextGroup")
    /* stub */
}

void cpStatusChange::setToContextAllBit() {
    // Approximate from the ELF
    uDDOModel* pOwner = static_cast<uDDOModel*>(getOwner());
    if (pOwner != nullptr) {
        if (pOwner->isMaster()) {
            u64 t0 = cContextInterface::getEnemyBitCtrlCollision(pOwner->mContextInterface.mpContextInstance, pOwner->mContextInterface.mpContextCharacter);
            if (pOwner->getObjCollisionPtr() != nullptr) {
                if (pOwner->getObjCollisionPtr()->mBitCtrl.mCurrentBitData != t0) {
                    cContextInterface::setEnemyBitCtrlCollision(pOwner->mContextInterface.mpContextInstance, pOwner->mContextInterface.mpContextCharacter, pOwner->getObjCollisionPtr()->mBitCtrl.mCurrentBitData);
                    cContextInterface::setEnemyStatusChange(pOwner->mContextInterface.mpContextInstance, pOwner->mContextInterface.mpContextCharacter, true);
                }
            }
            u8 t1 = cContextInterface::getEnemyCtrRegionSelectNo(pOwner->mContextInterface.mpContextInstance, pOwner->mContextInterface.mpContextCharacter);
            if (pOwner->getRegionStatusCtrlPtr() != nullptr) {
                if (pOwner->getRegionStatusCtrlPtr()->getStatusNo() != t1) {
                    cContextInterface::setEnemyCtrRegionSelectNo(pOwner->mContextInterface.mpContextInstance, pOwner->mContextInterface.mpContextCharacter, static_cast<unsigned char>(pOwner->getRegionStatusCtrlPtr()->getStatusNo()));
                    cContextInterface::setEnemyStatusChange(pOwner->mContextInterface.mpContextInstance, pOwner->mContextInterface.mpContextCharacter, true);
                }
            }
            u64 t2 = cContextInterface::getEnemyBitCtrParts(pOwner->mContextInterface.mpContextInstance, pOwner->mContextInterface.mpContextCharacter);
            if (pOwner->mpPartsCtrl != nullptr) {
                if (pOwner->mpPartsCtrl->getBitCtrl() != nullptr) {
                    if (pOwner->mpPartsCtrl->getBitCtrl()->getBitData() != t2) {
                        cContextInterface::setEnemyBitCtrParts(pOwner->mContextInterface.mpContextInstance, pOwner->mContextInterface.mpContextCharacter, pOwner->mpPartsCtrl->getBitCtrl()->getBitData());
                        cContextInterface::setEnemyStatusChange(pOwner->mContextInterface.mpContextInstance, pOwner->mContextInterface.mpContextCharacter, true);
                    }
                }
            }
            u64 t3 = cContextInterface::getEnemyBitCtrlMontage(pOwner->mContextInterface.mpContextInstance, pOwner->mContextInterface.mpContextCharacter);
            if (mMontageBitCtrl.getBitData() != t3) {
                cContextInterface::setEnemyBitCtrlMontage(pOwner->mContextInterface.mpContextInstance, pOwner->mContextInterface.mpContextCharacter, mMontageBitCtrl.getBitData());
                cContextInterface::setEnemyStatusChange(pOwner->mContextInterface.mpContextInstance, pOwner->mContextInterface.mpContextCharacter, true);
            }
            u64 t4 = cContextInterface::getEnemyWorkRate(pOwner->mContextInterface.mpContextInstance, pOwner->mContextInterface.mpContextCharacter);
            if (t4 != (mEmWorkRateCtrl.getEmWorkRateStatusNo() + 1u)) {
                cContextInterface::setEnemyWorkRate(pOwner->mContextInterface.mpContextInstance, pOwner->mContextInterface.mpContextCharacter, mEmWorkRateCtrl.getEmWorkRateStatusNo() + 1u);
                cContextInterface::setEnemyStatusChange(pOwner->mContextInterface.mpContextInstance, pOwner->mContextInterface.mpContextCharacter, true);
            }
            u64 t5 = cContextInterface::getEnemyScale(pOwner->mContextInterface.mpContextInstance, pOwner->mContextInterface.mpContextCharacter);
            if (mEmScaleBitCtrl.getBitData() != t5) {
                cContextInterface::setEnemyScale(pOwner->mContextInterface.mpContextInstance, pOwner->mContextInterface.mpContextCharacter, mEmScaleBitCtrl.getBitData());
                cContextInterface::setEnemyStatusChange(pOwner->mContextInterface.mpContextInstance, pOwner->mContextInterface.mpContextCharacter, true);
            }
            u32 t6 = cContextInterface::getEnemyBitCtrlSyncBit(pOwner->mContextInterface.mpContextInstance, pOwner->mContextInterface.mpContextCharacter);
            if (mSyncBitCtrl.getBitData() != t6) {
                cContextInterface::setEnemyBitCtrlSyncBit(pOwner->mContextInterface.mpContextInstance, pOwner->mContextInterface.mpContextCharacter, static_cast<unsigned int>(mSyncBitCtrl.getBitData()));
                cContextInterface::setEnemyStatusChange(pOwner->mContextInterface.mpContextInstance, pOwner->mContextInterface.mpContextCharacter, true);
                return;
            }
        }
    }
}

void cpStatusChange::updateMethodConstantMgr() {
    mMethodConstantMgr.update(static_cast<MtObject*>(this));
}

void cpStatusChange::afterMethodConstantMgr() {
    mMethodConstantMgr.after();
}

__attribute__((weak)) bool cpStatusChange::callBackCheck(u32 index) {
    DDON_STUB("cpStatusChange::callBackCheck")
    return {};
}

bool cpStatusChange::repeatCheck_UnUse(u32 param) {
    // Approximate from the ELF
    if (param < mcStatusChange.mLength) {
        if (mcStatusChange.getBuffer()[static_cast<int>(param)] != nullptr) {
            if (static_cast<cStatusChange*>(mcStatusChange.getBuffer()[static_cast<int>(param)])->mData.mStatus == 2) {
                static_cast<cStatusChange*>(mcStatusChange.getBuffer()[static_cast<int>(param)])->mData.mIsRepeatFuncUse = true;
                return true;
            }
            static_cast<cStatusChange*>(mcStatusChange.getBuffer()[static_cast<int>(param)])->mData.mIsRepeatFuncUse = false;
        }
    }
    return false;
}

bool cpStatusChange::repeat_ExecFunc(u32 repeatCount, u32 index) {
    // Approximate from the ELF
    if (getOwner() != nullptr) {
        if (static_cast<uDDOModel*>(getOwner())->isEnemy()) {
            if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(getOwner()) + 9824)) != 0) {
                cEnemyStatusChange* t0 = mpResource->getData(index);
                if (t0 != nullptr) {
                    if (index < mcStatusChange.mLength) {
                        MtObject* v0_11 = mcStatusChange.getBuffer()[static_cast<int>(index)];
                        if (v0_11 != nullptr) {
                            static_cast<cStatusChange*>(v0_11)->mData.mRepeatOnce = true;
                            static_cast<cStatusChange*>(v0_11)->mData.mRepeatCount = static_cast<cStatusChange*>(v0_11)->mData.mRepeatCount + 1u;
                            static_cast<cStatusChange*>(v0_11)->mData.mStatus = static_cast<u32>(((t0->mRepeatSetting - 5u) <= 1u) ? 4 : 3);
                            setChangeStatusBit(t0->mChangeStatus, t0->mSelectNo, t0->mBitContrlCommand);
                            setConText(t0->mGroupNo, t0->mGroupSubNo);
                            checkNextGroup(t0->mGroupNo, t0->mGroupSubNo, t0->mNextGroupSubNo, t0->mNextGroupSubOneGo);
                            if (mpResource->getDataNum() != 0) {
                                for (unsigned int i0_3 = 0;;) {
                                    if (i0_3 < mcStatusChange.mLength) {
                                        if (mcStatusChange.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                                            static_cast<cStatusChange*>(mcStatusChange.getBuffer()[static_cast<int>(i0_3)])->mData.mIsStandby = false;
                                        }
                                    }
                                    if ((i0_3 + 1u) < mpResource->getDataNum()) {
                                        i0_3 += 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                            cStatusChange* pStatusChange = static_cast<cStatusChange*>(v0_11);
                            pStatusChange->mData.mIsRepeatFuncUse = false;
                        }
                    }
                }
            }
        }
    }
    return false;
}

void cpStatusChange::setWorkRateTable(rEmWorkRateTable* pRes) {
    mEmWorkRateCtrl.setEmWorkRateRes(pRes);
}

void cpStatusChange::setScaleBit(rBitTable* pRes) {
    mEmScaleBitCtrl.setResource(pRes);
}

void cpStatusChange::setScaleTable(rEmScaleTable* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mpEmScaleTableResource != nullptr) {
        mpEmScaleTableResource->release();
        mpEmScaleTableResource = nullptr;
    }
    mpEmScaleTableResource = pRes;
    pRes->addRef();
}

void cpStatusChange::setLocalBit(rBitTable* pRes) {
    mLocalBitCtrl.setResource(pRes);
}

void cpStatusChange::setLocalBit2(rBitTable* pRes) {
    mLocalBitCtrl2.setResource(pRes);
}

void cpStatusChange::setSyncBit(rBitTable* pRes) {
    mSyncBitCtrl.setResource(pRes);
}

__attribute__((weak)) void cpStatusChange::changeCollisionBitProg(u32 no, bool flag, bool isToContext) {
    if (no < 64) {
        BitData t0 = 1ull << no;
        if (flag) {
            this->mCollsionBitProg |= t0;
        } else {
            this->mCollsionBitProg &= ~t0;
        }
        uDDOModel* t1 = static_cast<uDDOModel*>(this->mpOwner);
        cpObjCollisionBase* t2 = t1->getObjCollisionPtr();
        t2->mBitCtrl.mCurrentBitData = (t2->mBitCtrl.mCurrentBitData & ~this->mCollsionBitProgMask) | (this->mCollsionBitProg & this->mCollsionBitProgMask);
        t2->setLayerBit(t2->mBitCtrl.mCurrentBitData);
        if (isToContext) {
            this->setToContextAllBit();
        }
    }
}

void cpStatusChange::setCollisionBitProgMask(BitData mask) {
    mCollsionBitProgMask = mask;
}

void cpStatusChange::setEmMotageResource(rDDOModelMontageEm* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mpMontageEmResource != nullptr) {
        mpMontageEmResource->release();
        mpMontageEmResource = nullptr;
    }
    mpMontageEmResource = pRes;
    pRes->addRef();
}

void cpStatusChange::setEmMotageBit(rBitTable* pRes) {
    mMontageBitCtrl.setResource(pRes);
}

void cpStatusChange::applyMontageFirstSet(u32 montage) {
    // Approximate from the ELF
    if (getOwner() == nullptr) {
        return;
    }
    if (mpMontageEmResource == nullptr) {
        return;
    }
    mpMontageEmResource->applyMontageFirstSet(static_cast<uModel*>(getOwner()), montage);
    mMontageBitCtrl.changeBitDataMaskOr(static_cast<BitData>(1ul << static_cast<unsigned long>(static_cast<unsigned char>(montage) & 63)));
}

void cpStatusChange::applyMontagePartsDisp() {
    // Approximate from the ELF
    if (mpMontageEmResource != nullptr) {
        MtObject* v0_9 = getOwner();
        if (v0_9 != nullptr) {
            BitData bit = mMontageBitCtrl.getBitData();
            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_9) + 380) = 0;
            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_9) + 372) = 0;
            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_9) + 364) = 0;
            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_9) + 356) = 0;
            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_9) + 348) = 0;
            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_9) + 340) = 0;
            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_9) + 332) = 0;
            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_9) + 324) = 0;
            for (u32 idx = 0; idx != 64; idx = idx + 1u) {
                if (((static_cast<unsigned long>(bit) >> static_cast<unsigned long>(idx & 63u)) & 1ul) != 0) {
                    mpMontageEmResource->applyMontage(static_cast<uModel*>(v0_9), idx, rDDOModelMontageEm::PARTS_ON, false);
                }
            }
            if (mFlgEyelidsMontage) {
                mpMontageEmResource->applyMontage(static_cast<uModel*>(v0_9), 70u, rDDOModelMontageEm::PARTS_ON, false);
                return;
            }
        }
    }
}

__attribute__((weak)) void cpStatusChange::changeMontageBitProg(u32 no, bool flag, bool isToContext) {
    DDON_STUB("cpStatusChange::changeMontageBitProg")
    /* stub */
}

void cpStatusChange::setMontageBitProgMask(BitData mask) {
    mMontageBitProgMask = mask;
}

inline cpStatusChange::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpStatusChange::MyDTI cpStatusChange::DTI("cpStatusChange", &::cpComponent::DTI, 5536ul, 0u, 0u);

MtObject* cpStatusChange::MyDTI::newInstance() const {
    return new (16u) cpStatusChange;
}

template MtTypedArray<cStatusChange>::~MtTypedArray();

