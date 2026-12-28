// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpEquip.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cBakeModel.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cDDMaterialCtrl.h"
#include "cDelegate.h"
#include "cEquipData.h"
#include "cItemParam.h"
#include "cPlayerLoadManager.h"
#include "cResPath.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpCharacterEdit.h"
#include "cpComponent.h"
#include "cpDDMrlMgr.h"
#include "cpRootComponent.h"
#include "cpSoftBody.h"
#include "cpTinyChain.h"
#include "nCharacterData.h"
#include "../../XFramework/nDrawMaterial.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../generated/shared/nWeapon.h"
#include "rArchiveListArray.h"
#include "rCharacterEdit.h"
#include "rDDOModelMontage.h"
#include "rEquipPartsInfo.h"
#include "rEquipPreset.h"
#include "rItemList.h"
#include "../../XFramework/rModel.h"
#include "rPlPartsInfo.h"
#include "rWeaponResTable.h"
#include "sArchiveManager.h"
#include "sBakingJointOrder.h"
#include "sGame.h"
#include "sItemManager.h"
#include "uArmor.h"
#include "../../XFramework/uBaseModel.h"
#include "uControl.h"
#include "uDDOActorModel.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "../../XFramework/uSimSoftBody.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpEquip::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpEquip::MyDTI cpEquip::DTI("cpEquip", &::cpComponent::DTI, 2536ul, 0u, 0u);

inline cpEquip::cEquipInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpEquip::cEquipInfo::MyDTI cpEquip::cEquipInfo::DTI("cpEquip::cEquipInfo", &::MtObject::DTI, 96ul, 0u, 0u);

MtObject* cpEquip::MyDTI::newInstance() const {
    return new (16u) cpEquip;
}

void* cpEquip::operator new(size_t sz, u32 align) {
    return cpEquip::getAllocator()->memAlloc(sz, align, cpEquip::DTI.getID());
}

MtObject* cpEquip::cEquipInfo::MyDTI::newInstance() const {
    return new (16u) cpEquip::cEquipInfo;
}

u32 cpEquip::cEquipInfo::getMaterialNum() {
    u32 Num = 0;
    switch (mBakeType) {
    case 2: {
        cBakeModel& BakeModel = sBakingJointOrder::getInstance()->mBakeModelQueue[mBakeHandle].mSoftModels[mBakeIndex];
        if ((BakeModel.getState() & cBakeModel::S_BAKED) != 0) {
            return BakeModel.getMaterialNum();
        }
        break;
    }
    case 1: {
        cBakeModel& BakeModel = sBakingJointOrder::getInstance()->mBakeModelQueue[mBakeHandle].mSolidModels[mBakeIndex];
        if ((BakeModel.getState() & cBakeModel::S_BAKED) != 0) {
            return BakeModel.getMaterialNum();
        }
        break;
    }
    case 0:
        break;
    default:
        return Num;
    }
    if (mpModel != nullptr) {
        Num = mpModel->mMaterialNum;
    }
    return Num;
}

nDraw::Material* cpEquip::cEquipInfo::getMaterial(u32 index) {
    nDraw::Material* pMaterial = nullptr;
    switch (mBakeType) {
    case BAKE_TYPE_NONE:
        if (mpModel != nullptr) {
            pMaterial = mpModel->getMaterial(index);
        }
        break;
    case BAKE_TYPE_SOLID: {
        cBakeModel& BakeModel = sBakingJointOrder::getInstance()->mBakeModelQueue[mBakeHandle].mSolidModels[mBakeIndex];
        if ((BakeModel.getState() & 2) != 0) {
            pMaterial = BakeModel.getMaterial(index);
        } else if (mpModel != nullptr) {
            pMaterial = mpModel->getMaterial(index);
        }
        break;
    }
    case BAKE_TYPE_SOFT: {
        cBakeModel& BakeModel = sBakingJointOrder::getInstance()->mBakeModelQueue[mBakeHandle].mSoftModels[mBakeIndex];
        if ((BakeModel.getState() & 2) != 0) {
            pMaterial = BakeModel.getMaterial(index);
        } else if (mpModel != nullptr) {
            pMaterial = mpModel->getMaterial(index);
        }
        break;
    }
    }
    return pMaterial;
}

cBakeModel* cpEquip::cEquipInfo::getBakeModel() {
    if (mBakeType == cpEquip::BAKE_TYPE_SOFT) {
        cBakeModel* pBakeModel = &sBakingJointOrder::getInstance()->mBakeModelQueue[static_cast<u32>(mBakeHandle)].mSoftModels[mBakeIndex];
        return (pBakeModel->getState() & 2u) != 0 ? pBakeModel : nullptr;
    }
    if (mBakeType == cpEquip::BAKE_TYPE_SOLID) {
        cBakeModel* pBakeModel = &sBakingJointOrder::getInstance()->mBakeModelQueue[static_cast<u32>(mBakeHandle)].mSolidModels[mBakeIndex];
        return (pBakeModel->getState() & 2u) != 0 ? pBakeModel : nullptr;
    }
    return nullptr;
}

void cpEquip::cEquipInfo::move(cpEquip* const pCpEquip) {
    if (mpDDMrlCtrl == nullptr && sBakingJointOrder::getInstance()->isBaked(mBakeHandle)) {
        mpDDMrlCtrl = new (16u) cDDMaterialCtrl();
        if (mpDDMrlCtrl != nullptr) {
            mpDDMrlCtrl->setBakeModel(getBakeModel());
            mpDDMrlCtrl->setOwner(static_cast<uBaseModel*>(pCpEquip->getOwner()));
            mpDDMrlCtrl->getToDefaultData()->setForceEquip(true);
            mpDDMrlCtrl->init();
    
            MtObject* pOwner = pCpEquip->getOwner();
            if (pOwner != nullptr) {
                cpDDMrlMgr* pMrlMgr = nullptr;
                bool IsHuman = pOwner->isKindOf(uHuman::DTI);
                if (IsHuman) {
                    uHuman* pHOwner = static_cast<uHuman*>(pOwner);
                    pMrlMgr = pHOwner->mpDDMrlMgr;
                } else {
                    uDDOActorModel* pAOwner = static_cast<uDDOActorModel*>(pOwner);
                    pMrlMgr = pAOwner->getMrlMgr();
                }
                pMrlMgr->setDDMrlCtrlEquip(mpDDMrlCtrl);
    
                if (IsHuman && mWepCategory == nWeapon::GUN) {
                    uHuman* pDDOOwner = static_cast<uHuman*>(pOwner);
                    uControl* pCtrl = pDDOOwner->getCtrl();
                    if (pCtrl != nullptr) {
                        cContextInstHm* pContext = static_cast<cContextInstHm*>(pCtrl->getContextInst());
                        if (pContext != nullptr) {
                            cEquipData EquipData = cContextInterface::getContextEquipConst(pContext);
                            u32 Elem = EquipData.getMainWepElement();
                            if (Elem >= 2) {
                                u32 SetElemType = Elem - 2;
                                u32 SetMaterialType = 13;
                                mpDDMrlCtrl->setDefaultMaterialMode(SetMaterialType + SetElemType);
                                pDDOOwner->mpDDMrlMgr->resetMaterialMode();
                            }
                        }
                    }
                }
            }
        }
    } else if (mpDDMrlCtrl != nullptr && !sBakingJointOrder::getInstance()->isBaked(mBakeHandle)) {
        MtObject* pOwner = pCpEquip->getOwner();
        if (pOwner != nullptr) {
            releaseDDMrlCtrl();
            if (mpDDMrlCtrl != nullptr) {
                delete mpDDMrlCtrl;
                mpDDMrlCtrl = nullptr;
            }
        }
    }
}

void cpEquip::cEquipInfo::clear() {
    releaseDDMrlCtrl();
    mUpdate = false;
    mpModel = nullptr;
    if (mpModelRes != nullptr) {
        mpModelRes->release();
        mpModelRes = nullptr;
    }
    mPartsPatern = 0;
    mpWepResData = nullptr;
    mpOwner = nullptr;
    mColorPatern = -1;
    mWepCategory = nWeapon::HAND;
    mHideInfo = 0;
    mOtherInfo = 0;
    mModelType = nWeapon::OTHER_MODEL_NUM;
    mMontageType = MONTAGE_TYPE_PATTERN;
    if (mpMontage != nullptr) {
        mpMontage->release();
        mpMontage = nullptr;
    }
    mBakeType = BAKE_TYPE_NONE;
    mBakeIndex = 0;
    mBakeHandle = sBakingJointOrder::INVALID_BAKE_HANDLE;
    if (mpDDMrlCtrl != nullptr) {
        delete mpDDMrlCtrl;
        mpDDMrlCtrl = nullptr;
    }
}

cpEquip::cEquipInfo::~cEquipInfo() {
    if (mpModelRes != nullptr) {
        mpModelRes->release();
        mpModelRes = nullptr;
    }
    if (mpMontage != nullptr) {
        mpMontage->release();
        mpMontage = nullptr;
    }
    if (mpModel != nullptr) {
        mpModel->kill();
        mpModel = nullptr;
    }
    releaseDDMrlCtrl();
    if (mpDDMrlCtrl != nullptr) {
        delete mpDDMrlCtrl;
        mpDDMrlCtrl = nullptr;
    }
}

cpEquip::cpEquip() {
    for (u32 i = 0; i < WEAPON_MAX; i++) {
        mWeapon[i].mpModel = nullptr;
        mWeapon[i].mpWepResData = nullptr;
    }
    for (u32 i = 0; i < ARMOR_MAX; i++) {
        mArmor[i].mpModel = nullptr;
        mArmor[i].mpWepResData = nullptr;
    }
    for (u32 i = 0; i < 16; i++) {
        mEquipPartsDisp[i] = 0xffffffffu;
    }
    mHair.mpModel = nullptr;
    mHair.mpWepResData = nullptr;
    mBeard.mpModel = nullptr;
    mBeard.mpWepResData = nullptr;
    mMakeup.mpModel = nullptr;
    mMakeup.mpWepResData = nullptr;
    mUnderwear.mpModel = nullptr;
    mUnderwear.mpWepResData = nullptr;
    mUnderwear2.mpModel = nullptr;
    mUnderwear2.mpWepResData = nullptr;
    mNpcItem.mpModel = nullptr;
    mNpcItem.mpWepResData = nullptr;
    mpEquipPresetRes = nullptr;
    mpItemList = static_cast<rItemList*>(sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId("base"), rArchiveListArray::convSearchId("RES_ID_ITEM_PARAM"), 1u, false));
    mpWeaponResTable = sGame::getInstance()->getWepResTable();
    mpPartsInfo = static_cast<rPlPartsInfo*>(sArchiveManager::getInstance()->createRes("character_edit_common", "RES_ID_PL_PARTS_PSI", 1u, false));
    mpEquipPartsInfo = static_cast<rEquipPartsInfo*>(sArchiveManager::getInstance()->createRes("character_edit_common", "RES_ID_EQUIP_PARTS_EPI", 1u, false));
    mpModel = nullptr;
    mFlag = 0;
    mUpdate = false;
    mUpdateEquipPresetReq = false;
    mPresetOption = 0;
}

cpEquip::~cpEquip() {
    killAllEquip();
    if (mpItemList != nullptr) {
        mpItemList->release();
        mpItemList = nullptr;
    }
    if (mpWeaponResTable != nullptr) {
        mpWeaponResTable->release();
        mpWeaponResTable = nullptr;
    }
    if (mpEquipPresetRes != nullptr) {
        mpEquipPresetRes->release();
        mpEquipPresetRes = nullptr;
    }
    if (mpPartsInfo != nullptr) {
        mpPartsInfo->release();
        mpPartsInfo = nullptr;
    }
    if (mpEquipPartsInfo != nullptr) {
        mpEquipPartsInfo->release();
        mpEquipPartsInfo = nullptr;
    }
}

void cpEquip::killAllEquip() {
    killAllWeapon();
    killAllArmor();
    if (mHair.mpModel != nullptr) {
        mHair.mpModel->kill();
        mHair.mpModel = nullptr;
    }
    mHair.clear();
    if (mBeard.mpModel != nullptr) {
        mBeard.mpModel->kill();
        mBeard.mpModel = nullptr;
    }
    mBeard.clear();
    if (mMakeup.mpModel != nullptr) {
        mMakeup.mpModel->kill();
        mMakeup.mpModel = nullptr;
    }
    mMakeup.clear();
    if (mUnderwear.mpModel != nullptr) {
        mUnderwear.mpModel->kill();
        mUnderwear.mpModel = nullptr;
    }
    mUnderwear.clear();
    if (mUnderwear2.mpModel != nullptr) {
        mUnderwear2.mpModel->kill();
        mUnderwear2.mpModel = nullptr;
    }
    mUnderwear2.clear();
    if (mLantern.mpModel != nullptr) {
        mLantern.mpModel->kill();
        mLantern.mpModel = nullptr;
    }
    mLantern.clear();
    if (mNpcItem.mpModel != nullptr) {
        mNpcItem.mpModel->kill();
        mNpcItem.mpModel = nullptr;
    }
    mNpcItem.clear();
}

void cpEquip::setup() {
    this->cpComponent::setup();
    if (mpModel->isKindOf(uDDOModel::DTI)) {
        uDDOModel* pDDOModel = static_cast<uDDOModel*>(mpModel);
        if (pDDOModel != nullptr) {
            pDDOModel->callbackSetMotion.cDelegateCore<void, void (MtObject::*)(unsigned int, unsigned int, float, float, float, unsigned int)>::add(static_cast<MtObject*>(this), &::cpEquip::callbackSetMotion, "");
        }
    }
    cpRootComponent* pRootComponent = static_cast<cpRootComponent*>(getRootComponent());
    if (pRootComponent == nullptr) {
        return;
    }
    pRootComponent->compMoveAfter.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpEquip::compMoveAfter, "");
}

void cpEquip::callbackSetMotion(u32 src, u32 mot_no, f32 hokan, f32 frame, f32 speed, u32 attr) {
    if (!mActive) {
        return;
    } else {
        if (mpOwner == nullptr) {
            return;
        } else {
            const MtDTI& t0 = mpOwner->getDTI();
            MT_CTSTR v0_1 = uDDOModel::DTI.mName;
            const MtDTI* v0_0 = &t0;
            const MtDTI* v1_0;
            for (;;) {
                if (v0_1 != v0_0->mName) {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        return;
                    }
                } else {
                    if (mWeapon[0].mpModel != nullptr) {
                        const MtDTI& t1 = mWeapon[0].mpModel->getDTI();
                        MT_CTSTR v1_1 = uWeapon::DTI.mName;
                        v1_0 = &t1;
                        for (;;) {
                            if (v1_1 != v1_0->mName) {
                                if (v1_0->mpParent != nullptr) {
                                    v1_0 = v1_0->mpParent;
                                } else {
                                    goto loop_479d39_end;
                                }
                            } else {
                                uWeapon* pWpn = static_cast<uWeapon*>(mWeapon[0].mpModel);
                                if (pWpn != nullptr) {
                                    pWpn->mMode = uWeapon::WPN_MODE_DEFAULT;
                                }
                                goto loop_479d39_end;
                            }
                        }
                    }
                    break;
                }
            }
            loop_479d39_end:;
            if (mWeapon[1].mpModel != nullptr) {
                const MtDTI& t2 = mWeapon[1].mpModel->getDTI();
                MT_CTSTR v3_1 = uWeapon::DTI.mName;
                for (const MtDTI* v3_0 = &t2;;) {
                    if (v3_1 != v3_0->mName) {
                        if (v3_0->mpParent != nullptr) {
                            v3_0 = v3_0->mpParent;
                        } else {
                            break;
                        }
                    } else {
                        uWeapon* pWpn = static_cast<uWeapon*>(mWeapon[1].mpModel);
                        if (pWpn != nullptr) {
                            pWpn->mMode = uWeapon::WPN_MODE_DEFAULT;
                        }
                        break;
                    }
                }
            }
            if (mWeapon[2].mpModel != nullptr) {
                const MtDTI& t3 = mWeapon[2].mpModel->getDTI();
                MT_CTSTR v5_1 = uWeapon::DTI.mName;
                for (const MtDTI* v5_0 = &t3;;) {
                    if (v5_1 != v5_0->mName) {
                        if (v5_0->mpParent != nullptr) {
                            v5_0 = v5_0->mpParent;
                        } else {
                            break;
                        }
                    } else {
                        uWeapon* pWpn = static_cast<uWeapon*>(mWeapon[2].mpModel);
                        if (pWpn != nullptr) {
                            pWpn->mMode = uWeapon::WPN_MODE_DEFAULT;
                        }
                        break;
                    }
                }
            }
            if (mWeapon[3].mpModel != nullptr) {
                const MtDTI& t4 = mWeapon[3].mpModel->getDTI();
                MT_CTSTR v7_1 = uWeapon::DTI.mName;
                for (const MtDTI* v7_0 = &t4;;) {
                    if (v7_1 != v7_0->mName) {
                        if (v7_0->mpParent != nullptr) {
                            v7_0 = v7_0->mpParent;
                        } else {
                            break;
                        }
                    } else {
                        uWeapon* pWpn = static_cast<uWeapon*>(mWeapon[3].mpModel);
                        if (pWpn != nullptr) {
                            pWpn->mMode = uWeapon::WPN_MODE_DEFAULT;
                        }
                        updateWeaponCtrl();
                        return;
                    }
                }
            }
            updateWeaponCtrl();
            return;
        }
    }
}

void cpEquip::compMoveAfter() {
    if (!mActive) {
        return;
    }
    if (checkUpdateArmor()) {
        mUpdate = true;
    }
    if (mUpdate) {
        mUpdate = false;
        updateArmor();
    }
}

void cpEquip::move() {
    if (!mActive) {
        return;
    } else {
        if (mpOwner != nullptr) {
            const MtDTI& t0 = mpOwner->getDTI();
            MT_CTSTR v0_1 = uDDOModel::DTI.mName;
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_1 != v0_0->mName) {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    updateWeaponCtrl();
                    break;
                }
            }
        }
    }
    if (mUpdateEquipPresetReq) {
        mUpdateEquipPresetReq = false;
        updateEquipPreset();
        mPresetOption = 0;
    }
    mWeapon[0].move(this);
    mWeapon[1].move(this);
    mWeapon[2].move(this);
    mWeapon[3].move(this);
    mArmor[0].move(this);
    mArmor[1].move(this);
    mArmor[2].move(this);
    mArmor[3].move(this);
    mArmor[4].move(this);
    mArmor[5].move(this);
    mArmor[6].move(this);
    mHair.move(this);
    mMakeup.move(this);
    mBeard.move(this);
    mUnderwear.move(this);
    mUnderwear2.move(this);
    mLantern.move(this);
    mNpcItem.move(this);
}

void cpEquip::updateWeaponCtrl() {
    if (mFlag & 1) {
        return;
    }
    if (mpModel == nullptr) {
        return;
    }
    u32 seq0 = mpModel->getSequence(2, MOT_BASE);
    u32 seq1 = mpModel->getSequence(2, MOT_BLEND1);
    for (u32 i = 0; i < 2; i++) {
        u32 seq_index = 16 + i;
        u16 work0 = 0;
        u16 work1 = 0;
        bool flag0 = false;
        bool flag1 = false;
        if (mpModel->getMotion(MOT_BASE)->getMotionNo() != 0xffff) {
            work0 = mpModel->getSequenceWork(2, seq_index, MOT_BASE);
            flag0 = (seq0 & (1 << seq_index)) != 0;
        }
        if (mpModel->getMotion(MOT_BLEND1)->getMotionNo() != 0xffff) {
            work1 = mpModel->getSequenceWork(2, seq_index, MOT_BLEND1);
            flag1 = (seq1 & (1 << seq_index)) != 0;
        }
        u16 work = 0;
        bool flag = false;
        if (work0 != 0) {
            work = work0;
            flag = flag0;
        }
        if (work1 != 0) {
            work = work1;
            flag = flag1;
        }
        nWeapon::WPN_CTRL cmd = static_cast<nWeapon::WPN_CTRL>(work / 10);
        nWeapon::WPN_MODEL_INDEX index = static_cast<nWeapon::WPN_MODEL_INDEX>(work % 10);
        if (cmd == nWeapon::WPN_CTRL_DISP) {
            setWeaponDisp(index, flag);
        } else {
            setWeaponCtrl(index, cmd, flag);
        }
    }
}

__attribute__((weak)) void cpEquip::updateEquipPreset() {
    DDON_STUB("cpEquip::updateEquipPreset")
    /* stub */
}

bool cpEquip::checkUpdateArmor() {
    bool b0_0;
    if (mArmor[0].mUpdate) {
        b0_0 = false;
    } else {
        if (mArmor[0].mpWepResData != nullptr) {
            if (mArmor[0].mpModel != nullptr) {
                if (mArmor[0].mpModel->mpModel != nullptr) {
                    mArmor[0].mUpdate = true;
                    b0_0 = true;
                } else {
                    b0_0 = false;
                }
            } else {
                b0_0 = false;
            }
        } else {
            b0_0 = false;
        }
    }
    if (!mArmor[1].mUpdate) {
        if (mArmor[1].mpWepResData != nullptr) {
            if (mArmor[1].mpModel != nullptr) {
                if (mArmor[1].mpModel->mpModel != nullptr) {
                    mArmor[1].mUpdate = true;
                    b0_0 = true;
                }
            }
        }
    }
    if (!mArmor[2].mUpdate) {
        if (mArmor[2].mpWepResData != nullptr) {
            if (mArmor[2].mpModel != nullptr) {
                if (mArmor[2].mpModel->mpModel != nullptr) {
                    mArmor[2].mUpdate = true;
                    b0_0 = true;
                }
            }
        }
    }
    if (!mArmor[3].mUpdate) {
        if (mArmor[3].mpWepResData != nullptr) {
            if (mArmor[3].mpModel != nullptr) {
                if (mArmor[3].mpModel->mpModel != nullptr) {
                    mArmor[3].mUpdate = true;
                    b0_0 = true;
                }
            }
        }
    }
    if (!mArmor[4].mUpdate) {
        if (mArmor[4].mpWepResData != nullptr) {
            if (mArmor[4].mpModel != nullptr) {
                if (mArmor[4].mpModel->mpModel != nullptr) {
                    mArmor[4].mUpdate = true;
                    b0_0 = true;
                }
            }
        }
    }
    if (!mArmor[5].mUpdate) {
        if (mArmor[5].mpWepResData != nullptr) {
            if (mArmor[5].mpModel != nullptr) {
                if (mArmor[5].mpModel->mpModel != nullptr) {
                    mArmor[5].mUpdate = true;
                    b0_0 = true;
                }
            }
        }
    }
    if (!mArmor[6].mUpdate) {
        if (mArmor[6].mpWepResData != nullptr) {
            if (mArmor[6].mpModel != nullptr) {
                if (mArmor[6].mpModel->mpModel != nullptr) {
                    mArmor[6].mUpdate = true;
                    b0_0 = true;
                }
            }
        }
    }
    return b0_0;
}

void cpEquip::kill() {
    killAllEquip();
}

void cpEquip::updatePtr() {
    cpComponent::updatePtr();
    if (mpModel != nullptr && !mpModel->isEnable()) {
        mpModel = nullptr;
    }
    for (u32 i = 0; i < 4; i++) {
        mWeapon[i].updatePtr();
    }
    for (u32 i = 0; i < 7; i++) {
        mArmor[i].updatePtr();
    }
    mHair.updatePtr();
    mBeard.updatePtr();
    mMakeup.updatePtr();
    mUnderwear.updatePtr();
    mUnderwear2.updatePtr();
    mNpcItem.updatePtr();
    mLantern.updatePtr();
}

void cpEquip::createProperty(MtPropertyList& s) {
    this->cpComponent::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mArmor", static_cast<MtObject*>(&mArmor[0]), 32u, 7u);
    s << MtProperty(static_cast<MtObject*>(this), "mWeapon", static_cast<MtObject*>(&mWeapon[0]), 32u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "mHair", static_cast<MtObject*>(&mHair), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBeard", static_cast<MtObject*>(&mBeard), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMakeup", static_cast<MtObject*>(&mMakeup), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUnderwear", static_cast<MtObject*>(&mUnderwear), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUnderwear2", static_cast<MtObject*>(&mUnderwear2), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLantern", static_cast<MtObject*>(&mLantern), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNpcItem", static_cast<MtObject*>(&mNpcItem), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpWeaponResTable", "resource", static_cast<void*>(&mpWeaponResTable), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpPartsInfo", "resource", static_cast<void*>(&mpPartsInfo), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpEquipPresetRes", "resource", reinterpret_cast<MT_MFUNC>(&::cpEquip::getEquipPreset), reinterpret_cast<MT_MFUNC>(&::cpEquip::setEquipPreset), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mFlag", &mFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUpdate", &mUpdate, 0u, 0u);
}

static auto ddon_emit_0x01a59a60 __attribute__((used)) = &cpEquip::getEquipPreset;

void cpEquip::setEquipPreset(rEquipPreset* pEquipPreset, u32 option) {
    if (mpEquipPresetRes != nullptr) {
        mpEquipPresetRes->release();
        mpEquipPresetRes = nullptr;
    }
    if (pEquipPreset != nullptr) {
        mpEquipPresetRes = pEquipPreset;
        pEquipPreset->addRef();
    }
    mUpdateEquipPresetReq = true;
    mPresetOption = option;
}

void cpEquip::setWeapon(u32 index, uWeapon* pWpn) {
    if (index > 3) {
        return;
    }
    bool isGantletOld = false;
    uWeapon* pWpnOld = static_cast<uWeapon*>(mWeapon[index].mpModel);
    if (pWpnOld != nullptr && pWpnOld->getWepCategory() == nWeapon::GUN) {
        isGantletOld = true;
    }
    if (mWeapon[index].mpModel != nullptr) {
        mWeapon[index].mpModel->kill();
        mWeapon[index].mpModel = nullptr;
    }
    mWeapon[index].mpWepResData = nullptr;
    bool isGantlet = false;
    if (pWpn != nullptr && pWpn->mpModel != nullptr) {
        mWeapon[index].mpModel = pWpn;
        mWeapon[index].mpOwner = pWpn->getOwner();
        mWeapon[index].mpWepResData = pWpn->getArchiveInfo();
        mWeapon[index].mWepCategory = pWpn->getWepCategory();
        mWeapon[index].mPartsPatern = pWpn->mPartsPatern;
        mWeapon[index].mColorPatern = pWpn->mColorPatern;
        mWeapon[index].mModelType = pWpn->mModelType;
        mWeapon[index].mHideInfo = pWpn->mHideInfo;
        mWeapon[index].mOtherInfo = pWpn->mOtherInfo;
        if (mWeapon[index].mpModelRes != nullptr) {
            mWeapon[index].mpModelRes->release();
            mWeapon[index].mpModelRes = nullptr;
        }
        mWeapon[index].mpModelRes = pWpn->getModelRes();
        if (mWeapon[index].mpModelRes != nullptr) {
            mWeapon[index].mpModelRes->addRef();
        }
        mWeapon[index].mMontageType = pWpn->mMontageType;
        if (mWeapon[index].mpMontage != nullptr) {
            mWeapon[index].mpMontage->release();
            mWeapon[index].mpMontage = nullptr;
        }
        mWeapon[index].mpMontage = pWpn->mpMontage;
        if (mWeapon[index].mpMontage != nullptr) {
            mWeapon[index].mpMontage->addRef();
        }
        if (pWpn->getWepCategory() == nWeapon::GUN) {
            isGantlet = true;
        }
    }
    if (isGantlet != isGantletOld) {
        mUpdate = true;
    }
}

uWeapon* cpEquip::getWeapon(u32 index) {
    uModel* v2_0;
    if (index > 3u) {
        v2_0 = nullptr;
    } else {
        if (mWeapon[index].mpModel == nullptr) {
            v2_0 = nullptr;
        } else {
            const MtDTI& t0 = mWeapon[index].mpModel->getDTI();
            MT_CTSTR v0_1 = uWeapon::DTI.mName;
            if (v0_1 != t0.mName) {
                for (const MtDTI* v0_0 = &t0;;) {
                    if (v0_0->mpParent == nullptr) {
                        v2_0 = nullptr;
                        return static_cast<uWeapon*>(v2_0);
                    } else {
                        if (v0_1 != v0_0->mpParent->mName) {
                            v0_0 = v0_0->mpParent;
                        } else {
                            break;
                        }
                    }
                }
            }
            v2_0 = mWeapon[index].mpModel;
        }
    }
    return static_cast<uWeapon*>(v2_0);
}

void cpEquip::setArmor(u32 index, uArmor* pArmor) {
    if (pArmor != nullptr && mpEquipPartsInfo != nullptr) {
        mpEquipPartsInfo->setEquipPartsDispFlag((s32)index, true, this);
    }
    if (index <= 6) {
        cEquipInfo* t0 = &mArmor[index];
        if (t0->mpModel != nullptr) {
            t0->mpModel->kill();
            t0->mpModel = nullptr;
        }
        t0->clear();
        if (pArmor != nullptr) {
            t0->mUpdate = false;
            t0->mpModel = pArmor;
            t0->mpOwner = pArmor->getOwner();
            t0->mpWepResData = pArmor->getArchiveInfo();
            t0->mPartsPatern = pArmor->mPartsPatern;
            t0->mColorPatern = pArmor->mColorPatern;
            t0->mModelType = pArmor->mModelType;
            t0->mHideInfo = pArmor->mHideInfo;
            t0->mOtherInfo = pArmor->mOtherInfo;
            if (t0->mpModelRes != nullptr) {
                t0->mpModelRes->release();
                t0->mpModelRes = nullptr;
            }
            t0->mpModelRes = pArmor->getModelRes();
            if (t0->mpModelRes != nullptr) {
                t0->mpModelRes->addRef();
            }
            t0->mMontageType = pArmor->mMontageType;
            if (t0->mpMontage != nullptr) {
                t0->mpMontage->release();
                t0->mpMontage = nullptr;
            }
            t0->mpMontage = pArmor->mpMontage;
            if (t0->mpMontage != nullptr) {
                t0->mpMontage->addRef();
            }
        }
        mUpdate = true;
    }
}

uArmor* cpEquip::getArmor(u32 index) {
    uModel* v2_0;
    if (index > 6u) {
        v2_0 = nullptr;
    } else {
        if (mArmor[index].mpModel == nullptr) {
            v2_0 = nullptr;
        } else {
            const MtDTI& t0 = mArmor[index].mpModel->getDTI();
            MT_CTSTR v0_1 = uArmor::DTI.mName;
            if (v0_1 != t0.mName) {
                for (const MtDTI* v0_0 = &t0;;) {
                    if (v0_0->mpParent == nullptr) {
                        v2_0 = nullptr;
                        return static_cast<uArmor*>(v2_0);
                    } else {
                        if (v0_1 != v0_0->mpParent->mName) {
                            v0_0 = v0_0->mpParent;
                        } else {
                            break;
                        }
                    }
                }
            }
            v2_0 = mArmor[index].mpModel;
        }
    }
    return static_cast<uArmor*>(v2_0);
}

void cpEquip::setHair(uArmor* pHair) {
    if (mHair.mpModel != nullptr) {
        mHair.mpModel->kill();
        mHair.mpModel = nullptr;
    }
    mHair.clear();
    if (pHair != nullptr) {
        mHair.mpWepResData = pHair->getArchiveInfo();
        mHair.mpModel = static_cast<uModel*>(pHair);
        mHair.mpOwner = pHair->getOwner();
        rModel* t0 = pHair->getModelRes();
        mHair.mpModelRes = t0;
        if (mHair.mpModelRes != nullptr) {
            t0->addRef();
        }
        mUpdate = true;
    } else {
        mUpdate = true;
    }
}

uArmor* cpEquip::getHair() {
    uModel* v2_0;
    if (mHair.mpModel == nullptr) {
        v2_0 = nullptr;
    } else {
        const MtDTI& t0 = mHair.mpModel->getDTI();
        MT_CTSTR v0_1 = uArmor::DTI.mName;
        if (v0_1 != t0.mName) {
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_0->mpParent == nullptr) {
                    v2_0 = nullptr;
                    return static_cast<uArmor*>(v2_0);
                } else {
                    if (v0_1 != v0_0->mpParent->mName) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
        }
        v2_0 = mHair.mpModel;
    }
    return static_cast<uArmor*>(v2_0);
}

void cpEquip::setBeard(uArmor* pBeard) {
    if (mBeard.mpModel != nullptr) {
        mBeard.mpModel->kill();
        mBeard.mpModel = nullptr;
    }
    mBeard.clear();
    if (pBeard != nullptr) {
        mBeard.mpWepResData = pBeard->getArchiveInfo();
        mBeard.mpModel = static_cast<uModel*>(pBeard);
        mBeard.mpOwner = pBeard->getOwner();
        rModel* t0 = pBeard->getModelRes();
        mBeard.mpModelRes = t0;
        if (mBeard.mpModelRes != nullptr) {
            t0->addRef();
        }
        mUpdate = true;
    } else {
        mUpdate = true;
    }
}

uArmor* cpEquip::getBeard() {
    uModel* v2_0;
    if (mBeard.mpModel == nullptr) {
        v2_0 = nullptr;
    } else {
        const MtDTI& t0 = mBeard.mpModel->getDTI();
        MT_CTSTR v0_1 = uArmor::DTI.mName;
        if (v0_1 != t0.mName) {
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_0->mpParent == nullptr) {
                    v2_0 = nullptr;
                    return static_cast<uArmor*>(v2_0);
                } else {
                    if (v0_1 != v0_0->mpParent->mName) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
        }
        v2_0 = mBeard.mpModel;
    }
    return static_cast<uArmor*>(v2_0);
}

void cpEquip::setMakeup(uArmor* pMakeup) {
    if (mMakeup.mpModel != nullptr) {
        mMakeup.mpModel->kill();
        mMakeup.mpModel = nullptr;
    }
    mMakeup.clear();
    if (pMakeup != nullptr) {
        mMakeup.mpWepResData = pMakeup->getArchiveInfo();
        mMakeup.mpModel = static_cast<uModel*>(pMakeup);
        mMakeup.mpOwner = pMakeup->getOwner();
        rModel* t0 = pMakeup->getModelRes();
        mMakeup.mpModelRes = t0;
        if (mMakeup.mpModelRes != nullptr) {
            t0->addRef();
        }
        mUpdate = true;
    } else {
        mUpdate = true;
    }
}

uArmor* cpEquip::getMakeup() {
    uModel* v2_0;
    if (mMakeup.mpModel == nullptr) {
        v2_0 = nullptr;
    } else {
        const MtDTI& t0 = mMakeup.mpModel->getDTI();
        MT_CTSTR v0_1 = uArmor::DTI.mName;
        if (v0_1 != t0.mName) {
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_0->mpParent == nullptr) {
                    v2_0 = nullptr;
                    return static_cast<uArmor*>(v2_0);
                } else {
                    if (v0_1 != v0_0->mpParent->mName) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
        }
        v2_0 = mMakeup.mpModel;
    }
    return static_cast<uArmor*>(v2_0);
}

void cpEquip::setUnderwear(uArmor* pUnderwear) {
    if (mUnderwear.mpModel != nullptr) {
        mUnderwear.mpModel->kill();
        mUnderwear.mpModel = nullptr;
    }
    mUnderwear.clear();
    if (pUnderwear != nullptr) {
        mUnderwear.mpWepResData = pUnderwear->getArchiveInfo();
        mUnderwear.mpModel = static_cast<uModel*>(pUnderwear);
        mUnderwear.mpOwner = pUnderwear->getOwner();
        rModel* t0 = pUnderwear->getModelRes();
        mUnderwear.mpModelRes = t0;
        if (mUnderwear.mpModelRes != nullptr) {
            t0->addRef();
        }
        mUpdate = true;
    } else {
        mUpdate = true;
    }
}

uArmor* cpEquip::getUnderwear() {
    uModel* v2_0;
    if (mUnderwear.mpModel == nullptr) {
        v2_0 = nullptr;
    } else {
        const MtDTI& t0 = mUnderwear.mpModel->getDTI();
        MT_CTSTR v0_1 = uArmor::DTI.mName;
        if (v0_1 != t0.mName) {
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_0->mpParent == nullptr) {
                    v2_0 = nullptr;
                    return static_cast<uArmor*>(v2_0);
                } else {
                    if (v0_1 != v0_0->mpParent->mName) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
        }
        v2_0 = mUnderwear.mpModel;
    }
    return static_cast<uArmor*>(v2_0);
}

void cpEquip::setUnderwear2(uArmor* pUnderwear2) {
    if (mUnderwear2.mpModel != nullptr) {
        mUnderwear2.mpModel->kill();
        mUnderwear2.mpModel = nullptr;
    }
    mUnderwear2.clear();
    if (pUnderwear2 != nullptr) {
        mUnderwear2.mpWepResData = pUnderwear2->getArchiveInfo();
        mUnderwear2.mpModel = static_cast<uModel*>(pUnderwear2);
        mUnderwear2.mpOwner = pUnderwear2->getOwner();
        rModel* t0 = pUnderwear2->getModelRes();
        mUnderwear2.mpModelRes = t0;
        if (mUnderwear2.mpModelRes != nullptr) {
            t0->addRef();
        }
        mUpdate = true;
    } else {
        mUpdate = true;
    }
}

uArmor* cpEquip::getUnderwear2() {
    uModel* v2_0;
    if (mUnderwear2.mpModel == nullptr) {
        v2_0 = nullptr;
    } else {
        const MtDTI& t0 = mUnderwear2.mpModel->getDTI();
        MT_CTSTR v0_1 = uArmor::DTI.mName;
        if (v0_1 != t0.mName) {
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_0->mpParent == nullptr) {
                    v2_0 = nullptr;
                    return static_cast<uArmor*>(v2_0);
                } else {
                    if (v0_1 != v0_0->mpParent->mName) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
        }
        v2_0 = mUnderwear2.mpModel;
    }
    return static_cast<uArmor*>(v2_0);
}

void cpEquip::setLantern(uWeapon* pLantern) {
    if (mLantern.mpModel != nullptr) {
        mLantern.mpModel->kill();
        mLantern.mpModel = nullptr;
    }
    mLantern.clear();
    if (pLantern != nullptr) {
        mLantern.mpWepResData = pLantern->getArchiveInfo();
        mLantern.mpModel = static_cast<uModel*>(pLantern);
        mLantern.mpOwner = pLantern->getOwner();
    }
    mUpdate = true;
}

uWeapon* cpEquip::getLantern() {
    uModel* v2_0;
    if (mLantern.mpModel == nullptr) {
        v2_0 = nullptr;
    } else {
        const MtDTI& t0 = mLantern.mpModel->getDTI();
        MT_CTSTR v0_1 = uWeapon::DTI.mName;
        if (v0_1 != t0.mName) {
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_0->mpParent == nullptr) {
                    v2_0 = nullptr;
                    return static_cast<uWeapon*>(v2_0);
                } else {
                    if (v0_1 != v0_0->mpParent->mName) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
        }
        v2_0 = mLantern.mpModel;
    }
    return static_cast<uWeapon*>(v2_0);
}

void cpEquip::setNpcItem(uWeapon* pNpcItem) {
    if (mNpcItem.mpModel != nullptr) {
        mNpcItem.mpModel->kill();
        mNpcItem.mpModel = nullptr;
    }
    mNpcItem.clear();
    if (pNpcItem != nullptr) {
        mNpcItem.mpModel = static_cast<uModel*>(pNpcItem);
        mNpcItem.mpOwner = pNpcItem->getOwner();
    }
    mUpdate = true;
}

uWeapon* cpEquip::getNpcItem() {
    uModel* v2_0;
    if (mNpcItem.mpModel == nullptr) {
        v2_0 = nullptr;
    } else {
        const MtDTI& t0 = mNpcItem.mpModel->getDTI();
        MT_CTSTR v0_1 = uWeapon::DTI.mName;
        if (v0_1 != t0.mName) {
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_0->mpParent == nullptr) {
                    v2_0 = nullptr;
                    return static_cast<uWeapon*>(v2_0);
                } else {
                    if (v0_1 != v0_0->mpParent->mName) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
        }
        v2_0 = mNpcItem.mpModel;
    }
    return static_cast<uWeapon*>(v2_0);
}

void cpEquip::killAllWeapon() {
    if (mWeapon[0].mpModel != nullptr) {
        mWeapon[0].mpModel->kill();
        mWeapon[0].mpModel = nullptr;
    }
    mWeapon[0].mpWepResData = nullptr;
    mWeapon[0].clear();
    if (mWeapon[1].mpModel != nullptr) {
        mWeapon[1].mpModel->kill();
        mWeapon[1].mpModel = nullptr;
    }
    mWeapon[1].mpWepResData = nullptr;
    mWeapon[1].clear();
    if (mWeapon[2].mpModel != nullptr) {
        mWeapon[2].mpModel->kill();
        mWeapon[2].mpModel = nullptr;
    }
    mWeapon[2].mpWepResData = nullptr;
    mWeapon[2].clear();
    if (mWeapon[3].mpModel != nullptr) {
        mWeapon[3].mpModel->kill();
        mWeapon[3].mpModel = nullptr;
    }
    mWeapon[3].mpWepResData = nullptr;
    mWeapon[3].clear();
}

void cpEquip::killWeaponBJ(u32 index) {
    if (mWeapon[index].mpModel == nullptr) {
        return;
    }
    mWeapon[index].mpModel->kill();
    mWeapon[index].mpModel = nullptr;
}

void cpEquip::killAllArmor() {
    if (mArmor[0].mpModel != nullptr) {
        mArmor[0].mpModel->kill();
        mArmor[0].mpModel = nullptr;
    }
    mArmor[0].clear();
    if (mArmor[1].mpModel != nullptr) {
        mArmor[1].mpModel->kill();
        mArmor[1].mpModel = nullptr;
    }
    mArmor[1].clear();
    if (mArmor[2].mpModel != nullptr) {
        mArmor[2].mpModel->kill();
        mArmor[2].mpModel = nullptr;
    }
    mArmor[2].clear();
    if (mArmor[3].mpModel != nullptr) {
        mArmor[3].mpModel->kill();
        mArmor[3].mpModel = nullptr;
    }
    mArmor[3].clear();
    if (mArmor[4].mpModel != nullptr) {
        mArmor[4].mpModel->kill();
        mArmor[4].mpModel = nullptr;
    }
    mArmor[4].clear();
    if (mArmor[5].mpModel != nullptr) {
        mArmor[5].mpModel->kill();
        mArmor[5].mpModel = nullptr;
    }
    mArmor[5].clear();
    if (mArmor[6].mpModel != nullptr) {
        mArmor[6].mpModel->kill();
        mArmor[6].mpModel = nullptr;
    }
    mArmor[6].clear();
}

void cpEquip::killAllArmorBJ() {
    if (mArmor[0].mpModel != nullptr) {
        mArmor[0].mpModel->kill();
        mArmor[0].mpModel = nullptr;
    }
    if (mArmor[1].mpModel != nullptr) {
        mArmor[1].mpModel->kill();
        mArmor[1].mpModel = nullptr;
    }
    if (mArmor[2].mpModel != nullptr) {
        mArmor[2].mpModel->kill();
        mArmor[2].mpModel = nullptr;
    }
    if (mArmor[3].mpModel != nullptr) {
        mArmor[3].mpModel->kill();
        mArmor[3].mpModel = nullptr;
    }
    if (mArmor[4].mpModel != nullptr) {
        mArmor[4].mpModel->kill();
        mArmor[4].mpModel = nullptr;
    }
    if (mArmor[5].mpModel != nullptr) {
        mArmor[5].mpModel->kill();
        mArmor[5].mpModel = nullptr;
    }
    if (mArmor[6].mpModel != nullptr) {
        mArmor[6].mpModel->kill();
        mArmor[6].mpModel = nullptr;
    }
}

void cpEquip::killHairBJ() {
    if (mHair.mpModel == nullptr) {
        return;
    }
    mHair.mpModel->kill();
    mHair.mpModel = nullptr;
}

void cpEquip::killBeardBJ() {
    if (mBeard.mpModel == nullptr) {
        return;
    }
    mBeard.mpModel->kill();
    mBeard.mpModel = nullptr;
}

void cpEquip::killMakeupBJ() {
    if (mMakeup.mpModel == nullptr) {
        return;
    }
    mMakeup.mpModel->kill();
    mMakeup.mpModel = nullptr;
}

void cpEquip::killUnderwearBJ() {
    if (mUnderwear.mpModel == nullptr) {
        return;
    }
    mUnderwear.mpModel->kill();
    mUnderwear.mpModel = nullptr;
}

void cpEquip::killUnderwear2BJ() {
    if (mUnderwear2.mpModel == nullptr) {
        return;
    }
    mUnderwear2.mpModel->kill();
    mUnderwear2.mpModel = nullptr;
}

void cpEquip::setWeaponDisp(nWeapon::WPN_MODEL_INDEX index, bool flag) {
    if (index == nWeapon::WPN_MODEL_ALL) {
        unsigned int i0_3 = 0;
        const MtDTI* v1_0;
        for (;;) {
            if (mWeapon[i0_3].mpModel != nullptr) {
                const MtDTI& t0 = mWeapon[i0_3].mpModel->getDTI();
                MT_CTSTR v1_1 = uWeapon::DTI.mName;
                v1_0 = &t0;
                for (;;) {
                    if (v1_1 != v1_0->mName) {
                        if (v1_0->mpParent != nullptr) {
                            v1_0 = v1_0->mpParent;
                        } else {
                            break;
                        }
                    } else {
                        uModel* t1 = mWeapon[i0_3].mpModel;
                        if (t1 != nullptr) {
                            unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t1) + 16);
                            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t1) + 16) = !flag ? (t2 & 0xFFFFF7FFu) : (t2 | 2048u);
                            if ((t2 & 18439u) == 18434) {
                                if (((!flag ? (t2 & 0xFFFFF7FFu) : (t2 | 2048u)) & 18439u) != 18434) {
                                    t1->callbackChangeVisibleTrueToFalse();
                                }
                            }
                        }
                        break;
                    }
                }
            }
            if ((i0_3 + 1u) != 4) {
                i0_3 = i0_3 + 1u;
            } else {
                break;
            }
        }
    } else {
        unsigned int i4_3 = 0;
        const MtDTI* v5_0;
        for (;;) {
            if (mWeapon[i4_3].mpModel != nullptr) {
                const MtDTI& t3 = mWeapon[i4_3].mpModel->getDTI();
                MT_CTSTR v5_1 = uWeapon::DTI.mName;
                v5_0 = &t3;
                for (;;) {
                    if (v5_1 != v5_0->mName) {
                        if (v5_0->mpParent != nullptr) {
                            v5_0 = v5_0->mpParent;
                        } else {
                            break;
                        }
                    } else {
                        uModel* t4 = mWeapon[i4_3].mpModel;
                        if (t4 != nullptr) {
                            if (static_cast<unsigned int>(index) == i4_3) {
                                unsigned int t5 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t4) + 16);
                                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t4) + 16) = !flag ? (t5 & 0xFFFFF7FFu) : (t5 | 2048u);
                                if ((t5 & 18439u) == 18434) {
                                    if (((!flag ? (t5 & 0xFFFFF7FFu) : (t5 | 2048u)) & 18439u) != 18434) {
                                        t4->callbackChangeVisibleTrueToFalse();
                                    }
                                }
                            }
                        }
                        break;
                    }
                }
            }
            if ((i4_3 + 1u) != 4) {
                i4_3 = i4_3 + 1u;
            } else {
                break;
            }
        }
    }
}

void cpEquip::setWeaponCtrl(nWeapon::WPN_MODEL_INDEX index, nWeapon::WPN_CTRL cmd, bool flag) {
    if (static_cast<u32>(cmd) >= nWeapon::WPN_CTRL_NUM || cmd == nWeapon::WPN_CTRL_DISP || static_cast<u32>(index) > nWeapon::WPN_MODEL_ALL) {
        return;
    }
    bool update = true;
    uWeapon::WPN_MODE mode = uWeapon::WPN_MODE_DEFAULT;
    if (cmd == nWeapon::WPN_CTRL_DEFAULT) {
        if (!flag) {
            update = false;
        }
    } else if (flag) {
        switch (cmd) {
        case nWeapon::WPN_CTRL_HOLD:
            mode = uWeapon::WPN_MODE_HOLD;
            break;
        case nWeapon::WPN_CTRL_USE_DAMAGE_OFFSET:
            mode = uWeapon::WPN_MODE_USE_DAMAGE_OFFSET;
            break;
        case nWeapon::WPN_CTRL_FORCE_DAMAGE_OFFSET:
            mode = uWeapon::WPN_MODE_FORCE_DAMAGE_OFFSET;
            break;
        case nWeapon::WPN_CTRL_SPECIAL_OFFSET:
            mode = uWeapon::WPN_MODE_SPECIAL_OFFSET;
            break;
        default:
            break;
        }
    } else {
        mode = uWeapon::WPN_MODE_NORMAL;
    }
    if (!update) {
        return;
    }
    if (index == nWeapon::WPN_MODEL_ALL) {
        for (u32 i = 0; i < 4; i++) {
            uWeapon* pWpn = static_cast<uWeapon*>(mWeapon[i].mpModel);
            if (pWpn != nullptr) {
                pWpn->setWeaponMode(mode);
            }
        }
    } else if (index == nWeapon::WPN_MODEL_RIGHT || index == nWeapon::WPN_MODEL_LEFT) {
        s32 right_jnt_no[5] = {150, 152, 6, 7, 8};
        s32 left_jnt_no[4] = {151, 10, 11, 12};
        s32* pJntNoTbl;
        u32 JntNoTblNum;
        switch (index) {
        case nWeapon::WPN_MODEL_RIGHT:
            pJntNoTbl = right_jnt_no;
            JntNoTblNum = 5;
            break;
        case nWeapon::WPN_MODEL_LEFT:
            pJntNoTbl = left_jnt_no;
            JntNoTblNum = 4;
            break;
        default:
            return;
        }
        for (u32 i = 0; i < 4; i++) {
            uWeapon* pWpn = static_cast<uWeapon*>(mWeapon[i].mpModel);
            if (pWpn != nullptr) {
                for (u32 j = 0; j < JntNoTblNum; j++) {
                    if (pWpn->mCnsJointNo[1] == pJntNoTbl[j]) {
                        pWpn->setWeaponMode(mode);
                        break;
                    }
                }
            }
        }
    } else if (static_cast<u32>(index) <= nWeapon::WPN_MODEL_SUB1) {
        uWeapon* pWpn = static_cast<uWeapon*>(mWeapon[index].mpModel);
        if (pWpn != nullptr) {
            pWpn->setWeaponMode(mode);
        }
    }
}

__attribute__((weak)) void cpEquip::resetWeaponCtrl() {
    DDON_STUB("cpEquip::resetWeaponCtrl")
    /* stub */
}

void cpEquip::changeWeapon(nWeapon::WEAPON_CATEGORY wepCategory, u64 ResId, u32 index, u8 partsPatern, s8 colorPatern) {
    if (mpModel != nullptr) {
        if (mpWeaponResTable != nullptr) {
            if (mpWeaponResTable->getDataNum() != 0) {
                unsigned int i0_9 = 0;
                cWeaponResTable* pData;
                for (;;) {
                    pData = mpWeaponResTable->getData(i0_9);
                    if (ResId == pData->mpModelRes.mId) {
                        break;
                    } else {
                        if ((i0_9 + 1u) < mpWeaponResTable->getDataNum()) {
                            i0_9 += 1u;
                        } else {
                            break;
                        }
                    }
                }
                if (pData != nullptr) {
                    ARC_TAGID t0 = rArchiveListArray::convTagId(pData->mArcTag.ptr());
                    ARC_SEARCHID t1 = rArchiveListArray::convSearchId("RES_ID_MODEL");
                    if (sArchiveManager::getInstance()->isEnableArcRes(t0, t1)) {
                        uWeapon* t2 = uWeapon::createWeaponModel(wepCategory, pData, mpModel, nWeapon::MODEL_TYPE_PRIMARY, partsPatern, colorPatern);
                        uWeapon* t3 = uWeapon::createWeaponModel(wepCategory, pData, mpModel, nWeapon::MODEL_TYPE_SECONDARY, static_cast<u8>(0), static_cast<s8>(-1));
                        if (t2 != nullptr) {
                            setWeapon(index, t2);
                        }
                        if (t3 != nullptr) {
                            setWeapon(index + 2u, t3);
                            return;
                        }
                    }
                }
            }
        }
    }
}

void cpEquip::changeArmor(u64 ResId, u32 index, u8 partsPatern, s8 colorPatern) {
    if (mpModel == nullptr) {
        return;
    }
    if (mpWeaponResTable == nullptr) {
        return;
    }
    cWeaponResTable* pData = nullptr;
    setArmor(index, nullptr);
    for (u32 i = 0; i < mpWeaponResTable->getDataNum(); i++) {
        pData = mpWeaponResTable->getData(i);
        if (pData->mpModelRes.mId == ResId) {
            break;
        }
    }
    if (pData != nullptr) {
        ARC_TAGID ArcTagId = rArchiveListArray::convTagId(pData->mArcTag);
        ARC_SEARCHID SearchId = rArchiveListArray::convSearchId("RES_ID_MODEL");
        bool result = sArchiveManager::getInstance()->isEnableArcRes(ArcTagId, SearchId);
        if (result) {
            uArmor* pArmor = uArmor::createArmorModel(pData, mpModel, partsPatern, colorPatern);
            setArmor(index, pArmor);
        }
    }
}

void cpEquip::removeEquip(const nCharacterData::EQUIP_SLOT_TYPE category) {
    if (mpModel == nullptr) {
        return;
    }
    const u32 index = cEquipData::convEquipCateToIndex(category);
    if (category < nCharacterData::EQUIP_SLOT_WEP_END) {
        setWeapon(index, nullptr);
        setWeapon(index + 2, nullptr);
    } else if (category != nCharacterData::EQUIP_SLOT_LANTERN) {
        u32 armor_index = convEquipCatgoryToArmorIndex(category);
        if (armor_index < ARMOR_MAX) {
            setArmor(armor_index, nullptr);
        }
    } else {
        setLantern(nullptr);
    }
}

__attribute__((weak)) void cpEquip::applyPrimeFieldParts(MtObject* pObj) {
    DDON_STUB("cpEquip::applyPrimeFieldParts")
    /* stub */
}

void cpEquip::setPrimeFieldParts(uModel* pModel, s32 parts, cpEquip* pEquip) {
    if (pModel == nullptr) {
        return;
    }
    if (pModel->mpModel == nullptr) {
        return;
    }
    if (pEquip->mpPartsInfo == nullptr) {
        return;
    }
    bool partsOn = true;
    for (u32 i = 0; i < ARMOR_MAX; i++) {
        cEquipInfo* pInfo = &pEquip->mArmor[i];
        if (pInfo->mpMontage != nullptr && (pInfo->mHideInfo & (1 << parts)) != 0) {
            partsOn = false;
            break;
        }
    }
    pEquip->mpPartsInfo->setParts(pModel, parts, partsOn, pEquip);
    pEquip->mpPartsInfo->setScar(pModel, parts, partsOn, pEquip);
    for (u32 i = 0; i < ARMOR_MAX; i++) {
        uArmor* pArmor = pEquip->getArmor(i);
        if (pArmor != nullptr) {
            pEquip->mpPartsInfo->setParts(pArmor, parts, partsOn, pEquip);
        }
    }
    uArmor* pHair = pEquip->getHair();
    if (pHair != nullptr) {
        pEquip->mpPartsInfo->setParts(pHair, parts, partsOn, nullptr);
    }
    uArmor* pBeard = pEquip->getBeard();
    if (pBeard != nullptr) {
        pEquip->mpPartsInfo->setParts(pBeard, parts, partsOn, nullptr);
    }
    uArmor* pMakeup = pEquip->getMakeup();
    if (pMakeup != nullptr) {
        pEquip->mpPartsInfo->setParts(pMakeup, parts, partsOn, nullptr);
    }
}

__attribute__((weak)) void cpEquip::applyPrimeFieldPartsBJ(MtObject* pObj) {
    DDON_STUB("cpEquip::applyPrimeFieldPartsBJ")
    /* stub */
}

void cpEquip::resetSimulation() {
    u32 i = 0;
    const MtDTI* v1_0;
    for (;;) {
        if (mArmor[i].mpModel != nullptr) {
            const MtDTI& t0 = mArmor[i].mpModel->getDTI();
            MT_CTSTR v1_1 = uArmor::DTI.mName;
            v1_0 = &t0;
            for (;;) {
                if (v1_1 != v1_0->mName) {
                    if (v1_0->mpParent != nullptr) {
                        v1_0 = v1_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    uArmor* pArmor = static_cast<uArmor*>(mArmor[i].mpModel);
                    if (pArmor != nullptr) {
                        if (pArmor->mpSoftBody != nullptr) {
                            if (pArmor->mpSoftBody->mpSimSoftBody != nullptr) {
                                pArmor->mpSoftBody->mpSimSoftBody->restartSimulation(10u);
                            }
                        }
                    }
                    break;
                }
            }
        }
        if ((i + 1u) != 7) {
            i = i + 1u;
        } else {
            break;
        }
    }
    if (mHair.mpModel != nullptr) {
        const MtDTI& t1 = mHair.mpModel->getDTI();
        MT_CTSTR v4_1 = uArmor::DTI.mName;
        for (const MtDTI* v4_0 = &t1;;) {
            if (v4_1 != v4_0->mName) {
                if (v4_0->mpParent != nullptr) {
                    v4_0 = v4_0->mpParent;
                } else {
                    break;
                }
            } else {
                uArmor* pArmor = static_cast<uArmor*>(mHair.mpModel);
                if (pArmor != nullptr) {
                    if (pArmor->mpSoftBody != nullptr) {
                        if (pArmor->mpSoftBody->mpSimSoftBody != nullptr) {
                            pArmor->mpSoftBody->mpSimSoftBody->restartSimulation(10u);
                        }
                    }
                }
                break;
            }
        }
    }
    if (mBeard.mpModel != nullptr) {
        const MtDTI& t2 = mBeard.mpModel->getDTI();
        MT_CTSTR v6_1 = uArmor::DTI.mName;
        for (const MtDTI* v6_0 = &t2;;) {
            if (v6_1 == v6_0->mName) {
                uArmor* pArmor = static_cast<uArmor*>(mBeard.mpModel);
                if (pArmor != nullptr) {
                    if (pArmor->mpSoftBody != nullptr) {
                        if (pArmor->mpSoftBody->mpSimSoftBody != nullptr) {
                            pArmor->mpSoftBody->mpSimSoftBody->restartSimulation(10u);
                        }
                    }
                }
                return;
            } else {
                if (v6_0->mpParent != nullptr) {
                    v6_0 = v6_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
}

void cpEquip::setGrassWind(bool isGrassWind) {
    u32 i = 0;
    const MtDTI* v1_0;
    for (;;) {
        if (mArmor[i].mpModel != nullptr) {
            const MtDTI& t0 = mArmor[i].mpModel->getDTI();
            MT_CTSTR v1_1 = uArmor::DTI.mName;
            v1_0 = &t0;
            for (;;) {
                if (v1_1 != v1_0->mName) {
                    if (v1_0->mpParent != nullptr) {
                        v1_0 = v1_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    uArmor* pArmor = static_cast<uArmor*>(mArmor[i].mpModel);
                    if (pArmor != nullptr) {
                        cpSoftBody* t1 = pArmor->mpSoftBody;
                        if (t1 != nullptr) {
                            t1->mIsGrassWind = isGrassWind;
                            t1->mIsSimCulling = isGrassWind;
                        }
                    }
                    break;
                }
            }
        }
        if ((i + 1u) != 7) {
            i = i + 1u;
        } else {
            break;
        }
    }
    if (mHair.mpModel != nullptr) {
        const MtDTI& t2 = mHair.mpModel->getDTI();
        MT_CTSTR v4_1 = uArmor::DTI.mName;
        for (const MtDTI* v4_0 = &t2;;) {
            if (v4_1 != v4_0->mName) {
                if (v4_0->mpParent != nullptr) {
                    v4_0 = v4_0->mpParent;
                } else {
                    break;
                }
            } else {
                uArmor* pArmor = static_cast<uArmor*>(mHair.mpModel);
                if (pArmor != nullptr) {
                    cpSoftBody* t3 = pArmor->mpSoftBody;
                    if (t3 != nullptr) {
                        t3->mIsGrassWind = isGrassWind;
                        t3->mIsSimCulling = isGrassWind;
                    }
                }
                break;
            }
        }
    }
    if (mBeard.mpModel != nullptr) {
        const MtDTI& t4 = mBeard.mpModel->getDTI();
        MT_CTSTR v6_1 = uArmor::DTI.mName;
        for (const MtDTI* v6_0 = &t4;;) {
            if (v6_1 != v6_0->mName) {
                if (v6_0->mpParent != nullptr) {
                    v6_0 = v6_0->mpParent;
                } else {
                    break;
                }
            } else {
                uArmor* pArmor = static_cast<uArmor*>(mBeard.mpModel);
                if (pArmor != nullptr) {
                    cpSoftBody* t5 = pArmor->mpSoftBody;
                    if (t5 != nullptr) {
                        t5->mIsGrassWind = isGrassWind;
                        t5->mIsSimCulling = isGrassWind;
                    }
                }
                return;
            }
        }
    }
}

void cpEquip::applyAllArmorMontage() {
    applyPrimeFieldPartsBJ(mpModel);
    
    for (u32 i = 0; i < ARMOR_MAX; ++i) {
        cEquipInfo* pEquipInfo = &mArmor[i];
        if (pEquipInfo->mpMontage != nullptr) {
            cBakeModel* pBakeModel = pEquipInfo->getBakeModel();
            if (pBakeModel != nullptr) {
                if (pEquipInfo->mMontageType == MONTAGE_TYPE_PATTERN_AND_COLOR) {
                    u32 PartsPattern = pEquipInfo->mPartsPatern;
                    pEquipInfo->mpMontage->applyColorBJ_NPC(pBakeModel, PartsPattern);
                } else {
                    s8 ColorPattern = pEquipInfo->mColorPatern;
                    if (ColorPattern >= 0) {
                        pEquipInfo->mpMontage->applyColorBJ(pBakeModel, ColorPattern, false);
                    }
                }
            }
        }
    }
    
    if (mWeapon[WEAPON_MAIN].mWepCategory == nWeapon::GUN) {
        cEquipInfo* pEquipInfo = &mWeapon[WEAPON_MAIN];
        if (pEquipInfo->mpMontage != nullptr) {
            cBakeModel* pBakeModel = pEquipInfo->getBakeModel();
            if (pBakeModel != nullptr) {
                if (pEquipInfo->mMontageType == MONTAGE_TYPE_PATTERN_AND_COLOR) {
                    u32 PartsPattern = pEquipInfo->mPartsPatern;
                    pEquipInfo->mpMontage->applyColorBJ_NPC(pBakeModel, PartsPattern);
                } else {
                    s8 ColorPattern = pEquipInfo->mColorPatern;
                    if (ColorPattern >= 0) {
                        pEquipInfo->mpMontage->applyColorBJ(pBakeModel, ColorPattern, false);
                    }
                }
            }
        }
    }
}

__attribute__((weak)) bool cpEquip::setEquip(u32 itemID, u32 colorNo, u32 sex, const cItemParam* pItemParam, const cItemParam* pPerformanceParam, bool isDefaultDisp) {
    DDON_STUB("cpEquip::setEquip")
    return {};
}

const MtDTI& cpEquip::cEquipInfo::getDTI() const {
    return cpEquip::cEquipInfo::DTI;
}

const MtDTI& cpEquip::getDTI() const {
    return cpEquip::DTI;
}

void cpEquip::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uModel*>(pOwner);
}

