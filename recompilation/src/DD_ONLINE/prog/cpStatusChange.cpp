// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cpStatusChange.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "aStage.h"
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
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

inline cpStatusChange::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpStatusChange::MyDTI cpStatusChange::DTI("cpStatusChange", &::cpComponent::DTI, 5536ul, 0u, 0u);

MtObject* cpStatusChange::MyDTI::newInstance() const {
    return new (16u) cpStatusChange;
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

cpStatusChange::~cpStatusChange() {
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

void cpStatusChange::updatePtr() {
    this->cpComponent::updatePtr();
}

void cpStatusChange::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpEnemy = static_cast<uEnemy*>(pOwner);
    mEmWorkRateCtrl.setOwner(static_cast<uEnemy*>(pOwner));
}

void cpStatusChange::copyStatusOldBit() {
    uDDOModel* p_owner = static_cast<uDDOModel*>(getOwner());
    if (p_owner == nullptr) {
        return;
    }
    if (p_owner->mpPartsCtrl != nullptr) {
        if (p_owner->mpPartsCtrl->getBitCtrl() != nullptr) {
            p_owner->mpPartsCtrl->getBitCtrl()->mOldBitData = p_owner->mpPartsCtrl->getBitCtrl()->mCurrentBitData;
        }
    }
    mEmScaleBitCtrl.mOldBitData = mEmScaleBitCtrl.mCurrentBitData;
    mLocalBitCtrl.mOldBitData = mLocalBitCtrl.mCurrentBitData;
    mLocalBitCtrl2.mOldBitData = mLocalBitCtrl2.mCurrentBitData;
    mMontageBitCtrl.mOldBitData = mMontageBitCtrl.mCurrentBitData;
    mSyncBitCtrl.mOldBitData = mSyncBitCtrl.mCurrentBitData;
}

void cpStatusChange::checkStatusChangeBit(bool setUp) {
    uDDOModel* p_owner = static_cast<uDDOModel*>(mpOwner);
    if (p_owner != nullptr && p_owner->mIsEnemy) {
        uEnemy* pEnemy = static_cast<uEnemy*>(p_owner);
        if (pEnemy->mpPartsCtrl != nullptr && pEnemy->mpPartsCtrl->getBitCtrl() != nullptr) {
            const cBitCtrl* t0 = pEnemy->mpPartsCtrl->getBitCtrl();
            pEnemy->mpEnemyLocalEst->checkStatusBit(3, t0->mCurrentBitData, t0->mOldBitData, setUp);
        }
        pEnemy->mpEnemyLocalEst->checkStatusBit(8, mMontageBitCtrl.mCurrentBitData, mMontageBitCtrl.mOldBitData, setUp);
        pEnemy->mpEnemyLocalEst->checkStatusBit(5, mEmScaleBitCtrl.mCurrentBitData, mEmScaleBitCtrl.mOldBitData, setUp);
        pEnemy->mpEnemyLocalEst->checkStatusBit(6, mLocalBitCtrl.mCurrentBitData, mLocalBitCtrl.mOldBitData, setUp);
        pEnemy->mpEnemyLocalEst->checkStatusBit(7, mLocalBitCtrl2.mCurrentBitData, mLocalBitCtrl2.mOldBitData, setUp);
        pEnemy->mpEnemyLocalEst->checkStatusBit(9, mSyncBitCtrl.mCurrentBitData, mSyncBitCtrl.mOldBitData, setUp);
        pEnemy->mpEnemyLocalEst->checkStatusPartsNo(p_owner, setUp);
    }
}

__attribute__((weak)) void cpStatusChange::callbackChangeStatus(nStatusEnemy::CHECK_STATUS_TYPE inType, u32 param0, u32 param1, f32 param2, f32 param3) {
    DDON_STUB("cpStatusChange::callbackChangeStatus")
    /* stub */
}

__attribute__((weak)) bool cpStatusChange::callBackCheck(u32 index) {
    DDON_STUB("cpStatusChange::callBackCheck")
    return {};
}

void cpStatusChange::setChangeStatusBit(u32 changeStatus, u32 selectNo, u32 commandSet) {
    MtObject* t0 = getOwner();
    if (t0 != nullptr) {
        switch (changeStatus - 2u) {
            case 0:
            {
                uDDOModel* p_owner = static_cast<uDDOModel*>(t0);
                cpRegionStatusCtrl* t1 = p_owner->getRegionStatusCtrlPtr();
                if (t1 != nullptr) {
                    t1->changeRegionStatusNo(selectNo, nRegionStatus::REGION_C_CHANGE_TYPE_SCRIPT);
                    return;
                }
                break;
            }
            case 1:
            {
                uDDOModel* p_owner = static_cast<uDDOModel*>(t0);
                cpObjCollisionBase* t2 = p_owner->getObjCollisionPtr();
                if (t2 != nullptr) {
                    t2->doBitCommand(selectNo, commandSet);
                    MtObject* t4 = mpOwner;
                    cpObjCollisionBase* t5 = static_cast<uDDOModel*>(t4)->getObjCollisionPtr();
                    BitData t6 = mCollsionBitProgMask;
                    BitData t7 = t5->mBitCtrl.mCurrentBitData;
                    BitData t8 = mCollsionBitProg;
                    t5->mBitCtrl.mCurrentBitData = (t6 & t8) | (t7 & (~t6));
                    t5->setLayerBit((t6 & t8) | (t7 & (~t6)));
                    return;
                }
                break;
            }
            case 2:
            {
                sArea* t9 = sArea::getInstance();
                cArea* t10 = t9->mpArea[2];
                bool t11 = static_cast<aStage*>(t10)->mbFsmEventPlay;
                if (!t11) {
                    uDDOModel* p_owner = static_cast<uDDOModel*>(t0);
                    cpPartsCtrl* t12 = p_owner->mpPartsCtrl;
                    if (t12 != nullptr) {
                        t12->changePartsBit(selectNo, commandSet);
                        return;
                    }
                }
                break;
            }
            case 3:
            {
                mEmWorkRateCtrl.changeWorkRateNo(selectNo, nStatusEnemy::WORKRATE_CHANGE_TYPE_SCRIPT);
                return;
            }
            case 5:
            {
                if (static_cast<uDDOModel*>(t0)->isEnemy()) {
                    BitData bdat = mEmScaleBitCtrl.doBitCommand(selectNo, commandSet);
                    for (u32 idx = 0; idx != 64; idx = idx + 1u) {
                        if (((bdat >> (idx & 63u)) & 1ul) != 0) {
                            rEmScaleTable* t14 = mpEmScaleTableResource;
                            if (t14 != nullptr) {
                                cEmScaleTable* pResDataScale = t14->getData(idx);
                                if (pResDataScale != nullptr) {
                                    u32 t15 = pResDataScale->mBoneNo;
                                    if (t15 <= 254u) {
                                        f32 t16 = pResDataScale->mFrame;
                                        f32 t17 = pResDataScale->mScale.x;
                                        f32 t18 = pResDataScale->mScale.y;
                                        f32 t19 = pResDataScale->mScale.z;
                                        static_cast<uEnemy*>(t0)->setStatusChangeCnsBoneScale(0u, t15, t16, t17, t18, t19);
                                    }
                                }
                            }
                        }
                    }
                }
                break;
            }
            case 6:
            {
                mLocalBitCtrl.doBitCommand(selectNo, commandSet);
                return;
            }
            case 7:
            {
                mLocalBitCtrl2.doBitCommand(selectNo, commandSet);
                return;
            }
            case 8:
            {
                sArea* t20 = sArea::getInstance();
                cArea* t21 = t20->mpArea[2];
                bool t22 = static_cast<aStage*>(t21)->mbFsmEventPlay;
                if (!t22) {
                    mMontageBitCtrl.doBitCommand(selectNo, commandSet);
                    BitData t23 = mMontageBitProgMask;
                    BitData t24 = mMontageBitCtrl.mCurrentBitData;
                    BitData t25 = mMontageBitProg;
                    mMontageBitCtrl.mCurrentBitData = (t23 & t25) | (t24 & (~t23));
                    rDDOModelMontageEm* t26 = mpMontageEmResource;
                    if (t26 != nullptr) {
                        MtObject* t27 = getOwner();
                        if (t27 != nullptr) {
                            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t27) + 380) = 0;
                            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t27) + 372) = 0;
                            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t27) + 364) = 0;
                            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t27) + 356) = 0;
                            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t27) + 348) = 0;
                            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t27) + 340) = 0;
                            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t27) + 332) = 0;
                            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t27) + 324) = 0;
                            unsigned int i0_3 = 0;
                            for (BitData v0_10 = (t23 & t25) | (t24 & (~t23)); i0_3 != 64; i0_3 = i0_3 + 1u) {
                                if (((v0_10 >> (i0_3 & 63u)) & 1ul) != 0) {
                                    rDDOModelMontageEm* t28 = mpMontageEmResource;
                                    t28->applyMontage(static_cast<uModel*>(t27), i0_3, rDDOModelMontageEm::PARTS_ON, false);
                                }
                            }
                            bool t29 = mFlgEyelidsMontage;
                            if (t29) {
                                rDDOModelMontageEm* t30 = mpMontageEmResource;
                                t30->applyMontage(static_cast<uModel*>(t27), 70u, rDDOModelMontageEm::PARTS_ON, false);
                                return;
                            }
                        }
                    }
                }
                break;
            }
            case 9:
            {
                mSyncBitCtrl.doBitCommand(selectNo, commandSet);
                return;
            }
            default:
            {
                break;
            }
        }
    }
}

void cpStatusChange::setConText(u32 groupoNo, u32 groupSubNo) {
    uDDOModel* p_owner = static_cast<uDDOModel*>(getOwner());
    if (p_owner == nullptr) {
        return;
    }
    if (!p_owner->isMaster()) {
        return;
    }
    cContextInterface& pCon = p_owner->getContextInterface();
    bool newGroup = true;
    u32 num = pCon.getEnemyStatusGroupNum();
    for (u32 k = 0; k < num; k++) {
        if (pCon.getEnemyStatusGroup(k) == groupoNo) {
            if (pCon.getEnemyStatusSubGroup(k) != groupSubNo) {
                pCon.setEnemyStatusSubGroup(k, groupSubNo);
                pCon.setEnemyStatusChange(true);
            }
            newGroup = false;
        }
    }
    if (newGroup) {
        if (pCon.addEnemyStatusGroup(groupoNo, groupSubNo)) {
            pCon.setEnemyStatusChange(true);
        }
    }
    setToContextAllBit();
}

void cpStatusChange::checkNextGroup(u32 checkGroup, u32 checkSubGroup, u32 nextGroupSub, bool nextGroupSubOneGo) {
    bool changeStatus = true;
    bool notChange = true;
    if (!nextGroupSubOneGo) {
        for (u32 i = 0; i < mpResource->getDataNum(); i++) {
            cStatusChange* pStatusChange = nullptr;
            if (i < mcStatusChange.length()) {
                pStatusChange = mcStatusChange[i];
            }
            if (!pStatusChange) { continue; }
            if (!pStatusChange->getNextGroupSubNo()) { continue; }
            if (pStatusChange->mData.mGroupNo != checkGroup) { continue; }
            if (pStatusChange->mData.mGroupSubNo != checkSubGroup) { continue; }
            if (pStatusChange->getNextGroupSubNo() != nextGroupSub) { continue; }
            if (pStatusChange->getStatus() == cStatusChange::STATUS_SLEEP) { continue; }
            if (pStatusChange->getStatus() == cStatusChange::STATUS_ONE_END || pStatusChange->getStatus() == cStatusChange::STATUS_END) {
                notChange = false;
            } else {
                changeStatus = false;
            }
        }
    } else {
        notChange = false;
        for (u32 i = 0; i < mpResource->getDataNum(); i++) {
            cStatusChange* pStatusChange = nullptr;
            if (i < mcStatusChange.length()) { pStatusChange = mcStatusChange[i]; }
            if (!pStatusChange) { continue; }
            if (pStatusChange->mData.mGroupNo != checkGroup) { continue; }
            if (pStatusChange->mData.mGroupSubNo != checkSubGroup) { continue; }
            if (pStatusChange->getStatus() == cStatusChange::STATUS_SLEEP || pStatusChange->getStatus() == cStatusChange::STATUS_END) { continue; }
            pStatusChange->setStatus(cStatusChange::STATUS_SLEEP);
        }
    }
    if (!notChange && changeStatus) {
        for (u32 i = 0; i < mpResource->getDataNum(); i++) {
            cStatusChange* pStatusChange = nullptr;
            if (i < mcStatusChange.length()) { pStatusChange = mcStatusChange[i]; }
            if (!pStatusChange) { continue; }
            if (pStatusChange->mData.mGroupNo == checkGroup && pStatusChange->mData.mGroupSubNo == checkSubGroup) {
                cEnemyStatusChange* pResData = mpResource->getData(i);
                if (pResData) {
                    pStatusChange->restart();
                    pStatusChange->setStatus(cStatusChange::STATUS_END);
                }
            }
            if (pStatusChange->mData.mGroupNo == checkGroup && pStatusChange->mData.mGroupSubNo > nextGroupSub) {
                cEnemyStatusChange* pResData = mpResource->getData(i);
                if (pResData) {
                    switch (pResData->mRepeatSetting) {
                    case cEnemyStatusChange::SET_ONCE:
                        if (pStatusChange->getStatus() == cStatusChange::STATUS_SLEEP) { pStatusChange->restart(); pStatusChange->setStatus(cStatusChange::STATUS_SLEEP); }
                        break;
                    case cEnemyStatusChange::SET_EVERY_FREAM:
                        pStatusChange->restart(); pStatusChange->setStatus(cStatusChange::STATUS_SLEEP); break;
                    case cEnemyStatusChange::SET_ONCE_REP:
                        pStatusChange->restart(); pStatusChange->setStatus(cStatusChange::STATUS_SLEEP); break;
                    case cEnemyStatusChange::SET_EVERY_FREAM_END:
                        pStatusChange->restart(); pStatusChange->setStatus(cStatusChange::STATUS_SLEEP); break;
                    case cEnemyStatusChange::SET_ONCE_END:
                        if (pStatusChange->getStatus() == cStatusChange::STATUS_SLEEP) { pStatusChange->restart(); pStatusChange->setStatus(cStatusChange::STATUS_SLEEP); }
                        break;
                    case cEnemyStatusChange::SET_ONCE_END_REP:
                        pStatusChange->restart();
                        pStatusChange->setStatus(cStatusChange::STATUS_SLEEP);
                        break;
                    }
                }
            }
            if (pStatusChange->mData.mGroupNo == checkGroup && pStatusChange->mData.mGroupSubNo == nextGroupSub) {
                cEnemyStatusChange* pResData = mpResource->getData(i);
                if (pResData) {
                    switch (pResData->mRepeatSetting) {
                    case cEnemyStatusChange::SET_ONCE:
                        if (pStatusChange->getStatus() == cStatusChange::STATUS_SLEEP) { pStatusChange->restart(); pStatusChange->setStatus(cStatusChange::STATUS_PLAY); pStatusChange->setStandby(true); }
                        break;
                    case cEnemyStatusChange::SET_EVERY_FREAM:
                        pStatusChange->restart(); pStatusChange->setStatus(cStatusChange::STATUS_PLAY); pStatusChange->setStandby(true); break;
                    case cEnemyStatusChange::SET_ONCE_REP:
                        pStatusChange->restart(); pStatusChange->setStatus(cStatusChange::STATUS_PLAY); pStatusChange->setStandby(true); break;
                    case cEnemyStatusChange::SET_EVERY_FREAM_END:
                        pStatusChange->restart(); pStatusChange->setStatus(cStatusChange::STATUS_PLAY); pStatusChange->setStandby(true); break;
                    case cEnemyStatusChange::SET_ONCE_END:
                        if (pStatusChange->getStatus() == cStatusChange::STATUS_SLEEP) { pStatusChange->restart(); pStatusChange->setStatus(cStatusChange::STATUS_PLAY); pStatusChange->setStandby(true); }
                        break;
                    case cEnemyStatusChange::SET_ONCE_END_REP:
                        pStatusChange->restart();
                        pStatusChange->setStatus(cStatusChange::STATUS_PLAY);
                        pStatusChange->setStandby(true);
                        break;
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void cpStatusChange::updateChangeStatus() {
    DDON_STUB("cpStatusChange::updateChangeStatus")
    /* stub */
}

void cpStatusChange::updateMethodConstantMgr() {
    mMethodConstantMgr.update(static_cast<MtObject*>(this));
}

void cpStatusChange::afterMethodConstantMgr() {
    mMethodConstantMgr.after();
}

bool cpStatusChange::repeat_ExecFunc(u32 repeatCount, u32 index) {
    if (getOwner() == nullptr) {
        return false;
    }
    if (!static_cast<uDDOModel*>(getOwner())->isEnemy()) {
        return false;
    }
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(getOwner()) + 9824)) == 0) {
        return false;
    }
    cEnemyStatusChange* t0 = mpResource->getData(index);
    if (t0 == nullptr) {
        return false;
    }
    if (index >= mcStatusChange.mLength) {
        return false;
    }
    MtObject* v0_11 = mcStatusChange.getBuffer()[static_cast<int>(index)];
    if (v0_11 == nullptr) {
        return false;
    }
    cStatusChange* pStatusChange = static_cast<cStatusChange*>(v0_11);
    pStatusChange->mData.mRepeatOnce = true;
    pStatusChange->mData.mRepeatCount = pStatusChange->mData.mRepeatCount + 1u;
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
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_11) + 39) = 0;
    return false;
}

bool cpStatusChange::repeatCheck_UnUse(u32 param) {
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

void cpStatusChange::setToContextAllBit() {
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

void cpStatusChange::setEnemyStatusChange(u32 changeStatusType, BitData bit) {
    MtObject* v0_8 = getOwner();
    if (v0_8 != nullptr) {
        if (bit != 0) {
            switch (changeStatusType - 2u) {
                case 0:
                {
                    uDDOModel* p_owner = static_cast<uDDOModel*>(v0_8);
                    if (p_owner->getRegionStatusCtrlPtr() != nullptr) {
                        p_owner->getRegionStatusCtrlPtr()->changeRegionStatusNo(static_cast<unsigned int>(bit), nRegionStatus::REGION_C_CHANGE_TYPE_RECEIVE);
                        return;
                    }
                    break;
                }
                case 1:
                {
                    uDDOModel* p_owner = static_cast<uDDOModel*>(v0_8);
                    cpObjCollisionBase* t0 = p_owner->getObjCollisionPtr();
                    if (t0 != nullptr) {
                        t0->mBitCtrl.mCurrentBitData = bit;
                        t0->setLayerBit(bit);
                        mCollsionBitProg = bit & mCollsionBitProgMask;
                    }
                    break;
                }
                case 2:
                {
                    if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mbFsmEventPlay) {
                        uDDOModel* p_owner = static_cast<uDDOModel*>(v0_8);
                        cpPartsCtrl* t1 = p_owner->mpPartsCtrl;
                        if (t1 != nullptr) {
                            if (t1->getBitCtrl() != nullptr) {
                                t1->getBitCtrl()->mCurrentBitData = bit;
                            }
                            t1->setPartsBit(bit);
                            return;
                        }
                    }
                    break;
                }
                case 3:
                {
                    mEmWorkRateCtrl.changeWorkRateNo(static_cast<unsigned int>(bit + 0xFFFFFFFFul), nStatusEnemy::WORKRATE_CHANGE_TYPE_RECEIVE);
                    return;
                }
                case 5:
                {
                    if (static_cast<uDDOModel*>(v0_8)->isEnemy()) {
                        for (u32 idx = 0; idx != 64; idx = idx + 1u) {
                            if (((bit >> (idx & 63u)) & 1ul) != 0) {
                                if (mpEmScaleTableResource != nullptr) {
                                    cEmScaleTable* t2 = mpEmScaleTableResource->getData(idx);
                                    if (t2 != nullptr) {
                                        if (t2->mBoneNo <= 254u) {
                                            static_cast<uEnemy*>(v0_8)->setStatusChangeCnsBoneScale(0u, t2->mBoneNo, t2->mFrame, t2->mScale.x, t2->mScale.y, t2->mScale.z);
                                        }
                                    }
                                }
                            }
                        }
                    }
                    break;
                }
                case 8:
                {
                    if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mbFsmEventPlay) {
                        mMontageBitCtrl.mCurrentBitData = bit;
                        mMontageBitProg = bit & mMontageBitProgMask;
                        if (mpMontageEmResource != nullptr) {
                            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_8) + 380) = 0;
                            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_8) + 372) = 0;
                            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_8) + 364) = 0;
                            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_8) + 356) = 0;
                            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_8) + 348) = 0;
                            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_8) + 340) = 0;
                            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_8) + 332) = 0;
                            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_8) + 324) = 0;
                            for (unsigned int i0_3 = 0; i0_3 != 64; i0_3 = i0_3 + 1u) {
                                if (((bit >> (i0_3 & 63u)) & 1ul) != 0) {
                                    mpMontageEmResource->applyMontage(static_cast<uModel*>(v0_8), i0_3, rDDOModelMontageEm::PARTS_ON, false);
                                }
                            }
                            if (mFlgEyelidsMontage) {
                                mpMontageEmResource->applyMontage(static_cast<uModel*>(v0_8), 70u, rDDOModelMontageEm::PARTS_ON, false);
                                return;
                            }
                        }
                    }
                    break;
                }
                case 9:
                {
                    mSyncBitCtrl.mCurrentBitData = bit;
                    break;
                }
                default:
                {
                    break;
                }
            }
        }
    }
}

void cpStatusChange::applyMontagePartsDisp() {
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
                if (((bit >> (idx & 63u)) & 1ul) != 0) {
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

void cpStatusChange::setGroup_SubGroup(u32 group, u32 subGroup) {
    if (mpResource == nullptr) {
        return;
    }
    uDDOModel* p_owner = static_cast<uDDOModel*>(mpOwner);
    if (p_owner == nullptr) {
        return;
    }
    for (u32 i = 0; i < mpResource->getDataNum(); i++) {
        cStatusChange* pStatusChange = nullptr;
        if (i < mcStatusChange.length()) {
            pStatusChange = mcStatusChange[i];
        }
        if (pStatusChange != nullptr) {
            cEnemyStatusChange* pResData = mpResource->getData(i);
            if (pResData != nullptr) {
                if (pResData->mGroupNo == group && pResData->mGroupSubNo > subGroup) {
                    pStatusChange->setStatus(cStatusChange::STATUS_SLEEP);
                }
                if (pResData->mGroupNo == group && pResData->mGroupSubNo < subGroup && pStatusChange->mData.mStatus != cStatusChange::STATUS_END) {
                    pStatusChange->setStatus(cStatusChange::STATUS_SLEEP);
                }
                if (pResData->mGroupNo == group && pResData->mGroupSubNo == subGroup) {
                    pStatusChange->setStatus(cStatusChange::STATUS_PLAY);
                    pStatusChange->restart();
                    pStatusChange->setRepeatOnce(false);
                    pStatusChange->setRepeatCount(0);
                }
            }
        }
    }
}

void cpStatusChange::applyMontageFirstSet(u32 montage) {
    if (getOwner() == nullptr) {
        return;
    }
    if (mpMontageEmResource == nullptr) {
        return;
    }
    mpMontageEmResource->applyMontageFirstSet(static_cast<uModel*>(getOwner()), montage);
    mMontageBitCtrl.changeBitDataMaskOr(static_cast<BitData>(1ul << static_cast<unsigned long>(static_cast<unsigned char>(montage) & 63)));
}

void cpStatusChange::setEnemyStatusChangeRes(rEnemyStatusChange* pRes) {
    if (pRes) {
        if (mpResource) {
            mpResource->release();
            mpResource = nullptr;
        }
        mcStatusChange.deleteAll(true);
        mpResource = pRes;
        pRes->addRef();
        for (u32 i = 0; i < mpResource->getDataNum(); i++) {
            cStatusChange* pStatusChange = new cStatusChange();
            if (pStatusChange) {
                cEnemyStatusChange* pResData = mpResource->getData(i);
                if (pResData) {
                    pStatusChange->setGroupNo(pResData->mGroupNo);
                    pStatusChange->setGroupSubNo(pResData->mGroupSubNo);
                    pStatusChange->setNextGroupSubNo(pResData->mNextGroupSubNo);
                    pStatusChange->setNextGroupSubOneGo(pResData->mNextGroupSubOneGo);
                    if (pResData->mGroupSubNo == 0) {
                        pStatusChange->setStatus(cStatusChange::STATUS_PLAY);
                    }
                    pStatusChange->setLocal(false);
                    if (!pResData->IsTypeCheckMaster(pResData->mType, pResData->mChangeStatus)) {
                        pStatusChange->setLocal(true);
                    }
                }
            }
            mcStatusChange.add(pStatusChange);
        }
    }
}

void cpStatusChange::setWorkRateTable(rEmWorkRateTable* pRes) {
    mEmWorkRateCtrl.setEmWorkRateRes(pRes);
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

void cpStatusChange::setScaleBit(rBitTable* pRes) {
    mEmScaleBitCtrl.setResource(pRes);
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

void cpStatusChange::changeCollisionBitProg(u32 no, bool flag, bool isToContext) {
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

void cpStatusChange::changeMontageBitProg(u32 no, bool flag, bool isToContext) {
    if (no > 63) {
        return;
    }
    if (flag) {
        mMontageBitProg |= static_cast<BitData>(1) << no;
    } else {
        mMontageBitProg &= ~(static_cast<BitData>(1) << no);
    }
    updateMontageBit();
    if (isToContext) {
        setToContextAllBit();
    }
}

void cpStatusChange::setMontageBitProgMask(BitData mask) {
    mMontageBitProgMask = mask;
}

const MtDTI& cpStatusChange::getDTI() const {
    return cpStatusChange::DTI;
}

cStatusChange::~cStatusChange() {
}

template MtTypedArray<cStatusChange>::~MtTypedArray();

