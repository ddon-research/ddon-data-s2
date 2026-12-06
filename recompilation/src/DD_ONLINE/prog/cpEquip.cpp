// Reconstructed from the game's DWARF debug information.
#include <new>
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
#include "../../generated/shared/nWeapon.h"
#include "rArchiveListArray.h"
#include "rCharacterEdit.h"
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

const MtDTI& cpEquip::getDTI() const {
    return cpEquip::DTI;
}

void* cpEquip::operator new(size_t sz, u32 align) {
    return cpEquip::getAllocator()->memAlloc(sz, align, cpEquip::DTI.getID());
}

cpEquip::cpEquip() {
    DDON_STUB("cpEquip::cpEquip")
    /* stub */
}

__attribute__((noinline)) cpEquip::~cpEquip() {
    DDON_STUB("cpEquip::~cpEquip")
    /* stub */
}

void cpEquip::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uModel*>(pOwner);
}

__attribute__((weak)) void cpEquip::setup() {
    DDON_STUB("cpEquip::setup")
    /* stub */
}

void cpEquip::move() {
    // Approximate from the ELF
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

void cpEquip::kill() {
    killAllEquip();
}

void cpEquip::updatePtr() {
    // Approximate from the ELF
    this->cpComponent::updatePtr();
    if (mpModel != nullptr) {
        if (!mpModel->isEnable()) {
            mpModel = nullptr;
        }
    }
    if (mWeapon[0].mpModel != nullptr) {
        if ((mWeapon[0].mpModel->mBeFlag - 1u) > 1u) {
            mWeapon[0].mpModel = nullptr;
        }
    }
    if (mWeapon[0].mpOwner != nullptr) {
        if ((mWeapon[0].mpOwner->mBeFlag - 1u) > 1u) {
            mWeapon[0].mpOwner = nullptr;
        }
    }
    if (mWeapon[1].mpModel != nullptr) {
        if ((mWeapon[1].mpModel->mBeFlag - 1u) > 1u) {
            mWeapon[1].mpModel = nullptr;
        }
    }
    if (mWeapon[1].mpOwner != nullptr) {
        if ((mWeapon[1].mpOwner->mBeFlag - 1u) > 1u) {
            mWeapon[1].mpOwner = nullptr;
        }
    }
    if (mWeapon[2].mpModel != nullptr) {
        if ((mWeapon[2].mpModel->mBeFlag - 1u) > 1u) {
            mWeapon[2].mpModel = nullptr;
        }
    }
    if (mWeapon[2].mpOwner != nullptr) {
        if ((mWeapon[2].mpOwner->mBeFlag - 1u) > 1u) {
            mWeapon[2].mpOwner = nullptr;
        }
    }
    if (mWeapon[3].mpModel != nullptr) {
        if ((mWeapon[3].mpModel->mBeFlag - 1u) > 1u) {
            mWeapon[3].mpModel = nullptr;
        }
    }
    if (mWeapon[3].mpOwner != nullptr) {
        if ((mWeapon[3].mpOwner->mBeFlag - 1u) > 1u) {
            mWeapon[3].mpOwner = nullptr;
        }
    }
    for (unsigned int i9_0 = 0; i9_0 != 672; i9_0 = i9_0 + 96u) {
        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i9_0) + 1096)) != 0) {
            if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i9_0) + 1096)) + 16)) & 7u) - 1u) > 1u) {
                *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i9_0) + 1096) = 0;
            }
        }
        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i9_0) + 1112)) != 0) {
            if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i9_0) + 1112)) + 16)) & 7u) - 1u) > 1u) {
                *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i9_0) + 1112) = 0;
            }
        }
    }
    if (mHair.mpModel != nullptr) {
        if (!mHair.mpModel->isEnable()) {
            mHair.mpModel = nullptr;
        }
    }
    if (mHair.mpOwner != nullptr) {
        if (!mHair.mpOwner->isEnable()) {
            mHair.mpOwner = nullptr;
        }
    }
    if (mBeard.mpModel != nullptr) {
        if (!mBeard.mpModel->isEnable()) {
            mBeard.mpModel = nullptr;
        }
    }
    if (mBeard.mpOwner != nullptr) {
        if (!mBeard.mpOwner->isEnable()) {
            mBeard.mpOwner = nullptr;
        }
    }
    if (mMakeup.mpModel != nullptr) {
        if (!mMakeup.mpModel->isEnable()) {
            mMakeup.mpModel = nullptr;
        }
    }
    if (mMakeup.mpOwner != nullptr) {
        if (!mMakeup.mpOwner->isEnable()) {
            mMakeup.mpOwner = nullptr;
        }
    }
    if (mUnderwear.mpModel != nullptr) {
        if (!mUnderwear.mpModel->isEnable()) {
            mUnderwear.mpModel = nullptr;
        }
    }
    if (mUnderwear.mpOwner != nullptr) {
        if (!mUnderwear.mpOwner->isEnable()) {
            mUnderwear.mpOwner = nullptr;
        }
    }
    if (mUnderwear2.mpModel != nullptr) {
        if (!mUnderwear2.mpModel->isEnable()) {
            mUnderwear2.mpModel = nullptr;
        }
    }
    if (mUnderwear2.mpOwner != nullptr) {
        if (!mUnderwear2.mpOwner->isEnable()) {
            mUnderwear2.mpOwner = nullptr;
        }
    }
    if (mNpcItem.mpModel != nullptr) {
        if (!mNpcItem.mpModel->isEnable()) {
            mNpcItem.mpModel = nullptr;
        }
    }
    if (mNpcItem.mpOwner != nullptr) {
        if (!mNpcItem.mpOwner->isEnable()) {
            mNpcItem.mpOwner = nullptr;
        }
    }
    if (mLantern.mpModel != nullptr) {
        if (!mLantern.mpModel->isEnable()) {
            mLantern.mpModel = nullptr;
        }
    }
    if (mLantern.mpOwner != nullptr) {
        if (!mLantern.mpOwner->isEnable()) {
            mLantern.mpOwner = nullptr;
        }
    }
}

__attribute__((weak)) void cpEquip::compMoveAfter() {
    DDON_STUB("cpEquip::compMoveAfter")
    /* stub */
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

void cpEquip::callbackSetMotion(u32 src, u32 mot_no, f32 hokan, f32 frame, f32 speed, u32 attr) {
    // Approximate from the ELF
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
                                if (mWeapon[0].mpModel != nullptr) {
                                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mWeapon[0].mpModel) + 9324) = 0;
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
                        if (mWeapon[1].mpModel != nullptr) {
                            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mWeapon[1].mpModel) + 9324) = 0;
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
                        if (mWeapon[2].mpModel != nullptr) {
                            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mWeapon[2].mpModel) + 9324) = 0;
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
                        if (mWeapon[3].mpModel != nullptr) {
                            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mWeapon[3].mpModel) + 9324) = 0;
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

__attribute__((weak)) void cpEquip::setWeapon(u32 index, uWeapon* pWpn) {
    DDON_STUB("cpEquip::setWeapon")
    /* stub */
}

uWeapon* cpEquip::getWeapon(u32 index) {
    // Approximate from the ELF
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

__attribute__((weak)) void cpEquip::setArmor(u32 index, uArmor* pArmor) {
    DDON_STUB("cpEquip::setArmor")
    /* stub */
}

uArmor* cpEquip::getArmor(u32 index) {
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void cpEquip::killAllWeapon() {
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

__attribute__((weak)) void cpEquip::killAllArmor() {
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

__attribute__((weak)) void cpEquip::killAllEquip() {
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

__attribute__((weak)) void cpEquip::updateWeaponCtrl() {
    DDON_STUB("cpEquip::updateWeaponCtrl")
    /* stub */
}

__attribute__((weak)) void cpEquip::resetWeaponCtrl() {
    DDON_STUB("cpEquip::resetWeaponCtrl")
    /* stub */
}

bool cpEquip::checkUpdateArmor() {
    // Approximate from the ELF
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

__attribute__((weak)) void cpEquip::updateEquipPreset() {
    DDON_STUB("cpEquip::updateEquipPreset")
    /* stub */
}

__attribute__((weak)) void cpEquip::removeEquip(const nCharacterData::EQUIP_SLOT_TYPE category) {
    DDON_STUB("cpEquip::removeEquip")
    /* stub */
}

__attribute__((weak)) bool cpEquip::setEquip(u32 itemID, u32 colorNo, u32 sex, const cItemParam* pItemParam, const cItemParam* pPerformanceParam, bool isDefaultDisp) {
    DDON_STUB("cpEquip::setEquip")
    return {};
}

static auto ddon_emit_0x01a59a60 __attribute__((used)) = &cpEquip::getEquipPreset;

__attribute__((weak)) void cpEquip::changeArmor(u64 ResId, u32 index, u8 partsPatern, s8 colorPatern) {
    DDON_STUB("cpEquip::changeArmor")
    /* stub */
}

void cpEquip::changeWeapon(nWeapon::WEAPON_CATEGORY wepCategory, u64 ResId, u32 index, u8 partsPatern, s8 colorPatern) {
    // Approximate from the ELF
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

__attribute__((weak)) void cpEquip::resetSimulation() {
    DDON_STUB("cpEquip::resetSimulation")
    /* stub */
}

__attribute__((weak)) void cpEquip::setGrassWind(bool isGrassWind) {
    DDON_STUB("cpEquip::setGrassWind")
    /* stub */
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

void cpEquip::killWeaponBJ(u32 index) {
    if (mWeapon[index].mpModel == nullptr) {
        return;
    }
    mWeapon[index].mpModel->kill();
    mWeapon[index].mpModel = nullptr;
}

__attribute__((weak)) void cpEquip::applyAllArmorMontage() {
    DDON_STUB("cpEquip::applyAllArmorMontage")
    /* stub */
}

__attribute__((weak)) void cpEquip::setWeaponCtrl(nWeapon::WPN_MODEL_INDEX index, nWeapon::WPN_CTRL cmd, bool flag) {
    DDON_STUB("cpEquip::setWeaponCtrl")
    /* stub */
}

__attribute__((weak)) void cpEquip::setWeaponDisp(nWeapon::WPN_MODEL_INDEX index, bool flag) {
    DDON_STUB("cpEquip::setWeaponDisp")
    /* stub */
}

__attribute__((weak)) void cpEquip::applyPrimeFieldParts(MtObject* pObj) {
    DDON_STUB("cpEquip::applyPrimeFieldParts")
    /* stub */
}

__attribute__((weak)) void cpEquip::setPrimeFieldParts(uModel* pModel, s32 parts, cpEquip* pEquip) {
    DDON_STUB("cpEquip::setPrimeFieldParts")
    /* stub */
}

__attribute__((weak)) void cpEquip::applyPrimeFieldPartsBJ(MtObject* pObj) {
    DDON_STUB("cpEquip::applyPrimeFieldPartsBJ")
    /* stub */
}

inline cpEquip::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpEquip::MyDTI cpEquip::DTI("cpEquip", &::cpComponent::DTI, 2536ul, 0u, 0u);

__attribute__((weak)) MtObject* cpEquip::MyDTI::newInstance() const {
    return new (16u) cpEquip;
}

const MtDTI& cpEquip::cEquipInfo::getDTI() const {
    return cpEquip::cEquipInfo::DTI;
}

__attribute__((noinline)) cpEquip::cEquipInfo::~cEquipInfo() {
    DDON_STUB("cpEquip::cEquipInfo::~cEquipInfo")
    /* stub */
}

__attribute__((weak)) void cpEquip::cEquipInfo::clear() {
    DDON_STUB("cpEquip::cEquipInfo::clear")
    /* stub */
}

__attribute__((weak)) u32 cpEquip::cEquipInfo::getMaterialNum() {
    DDON_STUB("cpEquip::cEquipInfo::getMaterialNum")
    return {};
}

__attribute__((weak)) nDraw::Material* cpEquip::cEquipInfo::getMaterial(u32 index) {
    DDON_STUB("cpEquip::cEquipInfo::getMaterial")
    return nullptr;
}

__attribute__((weak)) cBakeModel* cpEquip::cEquipInfo::getBakeModel() {
    DDON_STUB("cpEquip::cEquipInfo::getBakeModel")
    return nullptr;
}

__attribute__((weak)) void cpEquip::cEquipInfo::move(cpEquip* const pCpEquip) {
    DDON_STUB("cpEquip::cEquipInfo::move")
    /* stub */
}

inline cpEquip::cEquipInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpEquip::cEquipInfo::MyDTI cpEquip::cEquipInfo::DTI("cpEquip::cEquipInfo", &::MtObject::DTI, 96ul, 0u, 0u);

__attribute__((weak)) MtObject* cpEquip::cEquipInfo::MyDTI::newInstance() const {
    DDON_STUB("cpEquip::cEquipInfo::MyDTI::newInstance")
    return nullptr;
}

