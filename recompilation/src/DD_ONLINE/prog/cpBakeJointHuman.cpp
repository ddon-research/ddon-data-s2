// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpBakeJointHuman.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpBakeJoint.h"
#include "cpCharacterEdit.h"
#include "cpComponent.h"
#include "cpEquip.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rBakeJoint.h"
#include "../../XFramework/rModel.h"
#include "../../XFramework/rMotionList.h"
#include "sArchiveManager.h"
#include "sBakingJointOrder.h"
#include "uArmor.h"
#include "../../XFramework/uBaseModel.h"
#include "uDDOActorModel.h"
#include "uDDOActorModelPl.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpBakeJointHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpBakeJointHuman::MyDTI cpBakeJointHuman::DTI("cpBakeJointHuman", &::cpBakeJoint::DTI, 17632ul, 0u, 0u);

MtObject* cpBakeJointHuman::MyDTI::newInstance() const {
    return new (16u) cpBakeJointHuman;
}

void* cpBakeJointHuman::operator new(size_t sz, u32 align) {
    return cpBakeJointHuman::getAllocator()->memAlloc(sz, align, cpBakeJointHuman::DTI.getID());
}

cpBakeJointHuman::cpBakeJointHuman() {
    mBakeType = 0;
    mBakeRequestType = 7;
    mTimer = 0;
}

cpBakeJointHuman::~cpBakeJointHuman() {
    if (mpResource == nullptr) {
        return;
    }
    mpResource->release();
    mpResource = nullptr;
}

void cpBakeJointHuman::setupComponentPtr() {
}

void cpBakeJointHuman::setup() {
    this->cpBakeJoint::setup();
}

void cpBakeJointHuman::setOwner(MtObject* pOwner) {
    this->cpBakeJoint::setOwner(pOwner);
}

void cpBakeJointHuman::upadatePtr() {
    this->cpComponent::updatePtr();
}

void cpBakeJointHuman::createProperty(MtPropertyList& s) {
    this->cpComponent::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mBakeType", &mBakeType, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBakeRequestType", &mBakeRequestType, 0u, 0u);
}

void cpBakeJointHuman::requestBake(u32 type, s32 timer) {
    if (mBakeType != type) {
        mBakeRequestType = type;
        mTimer = timer;
        this->cpBakeJoint::requestBake();
    }
}

bool cpBakeJointHuman::initBake() {
    if (this->cpBakeJointHuman::initBake(mBakeRequestType)) {
        this->cpBakeJoint::initBake();
        return true;
    } else {
        return false;
    }
}

bool cpBakeJointHuman::initBake(u32 type) {
    if (mpModel) {
        if (!mpModel->getModel()) {
            return false;
        }
        cpCharacterEdit* pEdit = nullptr;
        if (mpModel->isKindOf(uHuman::DTI)) {
            pEdit = static_cast<uHuman*>(mpModel)->mpCharacterEdit;
        } else if (mpModel->isKindOf(uDDOActorModelPl::DTI)) {
            pEdit = static_cast<uDDOActorModelPl*>(mpModel)->mpCharacterEdit;
        }
        if (pEdit && pEdit->isLoading()) {
            return false;
        }
        if (--mTimer > 0) {
            return false;
        }
        mTimer = 0;
    }
    mBakeType = type;
    rBakeJoint* pRes = nullptr;
    switch (mBakeRequestType) {
    case 0:
        releaseBake();
        return false;
    case 7:
        pRes = static_cast<rBakeJoint*>(sArchiveManager::getInstance()->createRes("Human", "RES_ID_BAKE_INGAME_LOW_BJT", 1, false));
        break;
    case 8:
        pRes = static_cast<rBakeJoint*>(sArchiveManager::getInstance()->createRes("Human", "RES_ID_BAKE_INGAME_NPC_BJT", 1, false));
        break;
    case 9:
        pRes = static_cast<rBakeJoint*>(sArchiveManager::getInstance()->createRes("Human", "RES_ID_BAKE_EVENT_LOW_BJT", 1, false));
        break;
    case 10:
        pRes = static_cast<rBakeJoint*>(sArchiveManager::getInstance()->createRes("Human", "RES_ID_BAKE_EVENT_HIGH_BJT", 1, false));
        break;
    }
    if (pRes) {
        setResource(pRes);
        pRes->release();
    }
    if (!getResource()) {
        return false;
    }
    mBakeType = mBakeRequestType;
    sBakingJointOrder::getInstance()->addBakeQueue(mHandle, mpModel, this);
    sBakingJointOrder::getInstance()->setBakeModel(mHandle, mpModel->getModel());
    rModel* armor_model[17];
    u32 armor_model_num = 0;
    cpEquip* pEquip = nullptr;
    if (mpModel->isKindOf(uHuman::DTI)) {
        pEquip = static_cast<uHuman*>(mpModel)->mpEquip;
    } else if (mpModel->isKindOf(uDDOActorModelPl::DTI)) {
        pEquip = static_cast<uDDOActorModelPl*>(mpModel)->mpEquip;
    }
    if (pEquip) {
        rModel* pMod;
        if (pEquip->getHair() && !pEquip->getHair()->mpDwmRes) {
            cpEquip::cEquipInfo* pEquipInfo = &pEquip->mHair;
            pMod = pEquipInfo->mpModelRes;
            if (pMod) {
                pMod->addRef();
                armor_model[armor_model_num] = pMod;
                pEquipInfo->mBakeType = cpEquip::BAKE_TYPE_SOLID;
                pEquipInfo->mBakeIndex = armor_model_num;
                pEquipInfo->mBakeHandle = mHandle;
                armor_model_num++;
            }
        }
        if (pEquip->getBeard() && !pEquip->getBeard()->mpDwmRes) {
            cpEquip::cEquipInfo* pEquipInfo = pEquip->getBeardInfo();
            pMod = pEquipInfo->mpModelRes;
            if (pMod) {
                pMod->addRef();
                armor_model[armor_model_num] = pMod;
                pEquipInfo->mBakeType = cpEquip::BAKE_TYPE_SOLID;
                pEquipInfo->mBakeIndex = armor_model_num;
                pEquipInfo->mBakeHandle = mHandle;
                armor_model_num++;
            }
        }
        for (u32 i = 0; i < 7; i++) {
            if (pEquip->getArmor(i) && !pEquip->getArmor(i)->mpDwmRes) {
                cpEquip::cEquipInfo* pEquipInfo = &pEquip->mArmor[i];
                pMod = pEquipInfo->mpModelRes;
                if (pMod) {
                    pMod->addRef();
                    armor_model[armor_model_num] = pMod;
                    pEquipInfo->mBakeType = cpEquip::BAKE_TYPE_SOLID;
                    pEquipInfo->mBakeIndex = armor_model_num;
                    pEquipInfo->mBakeHandle = mHandle;
                    armor_model_num++;
                }
            }
        }
        if (pEquip->getMakeup()) {
            cpEquip::cEquipInfo* pEquipInfo = pEquip->getMakeupInfo();
            pMod = pEquipInfo->mpModelRes;
            if (pMod) {
                pMod->addRef(); armor_model[armor_model_num] = pMod;
                pEquipInfo->mBakeType = cpEquip::BAKE_TYPE_SOLID; pEquipInfo->mBakeIndex = armor_model_num; pEquipInfo->mBakeHandle = mHandle; armor_model_num++;
            }
        }
        if (pEquip->getUnderwear()) {
            cpEquip::cEquipInfo* pEquipInfo = &pEquip->mUnderwear;
            pMod = pEquipInfo->mpModelRes;
            if (pMod) {
                pMod->addRef(); armor_model[armor_model_num] = pMod;
                pEquipInfo->mBakeType = cpEquip::BAKE_TYPE_SOLID; pEquipInfo->mBakeIndex = armor_model_num; pEquipInfo->mBakeHandle = mHandle; armor_model_num++;
            }
        }
        if (pEquip->getUnderwear2()) {
            cpEquip::cEquipInfo* pEquipInfo = &pEquip->mUnderwear2;
            pMod = pEquipInfo->mpModelRes;
            if (pMod) {
                pMod->addRef(); armor_model[armor_model_num] = pMod;
                pEquipInfo->mBakeType = cpEquip::BAKE_TYPE_SOLID; pEquipInfo->mBakeIndex = armor_model_num; pEquipInfo->mBakeHandle = mHandle; armor_model_num++;
            }
        }
        if (pEquip->getWeapon(0) && pEquip->getWeaponInfo(0)->mWepCategory == nWeapon::GUN) {
            cpEquip::cEquipInfo* pEquipInfo = pEquip->getWeaponInfo(0);
            pMod = pEquipInfo->mpModelRes;
            if (pMod) {
                pMod->addRef(); armor_model[armor_model_num] = pMod;
                pEquipInfo->mBakeType = cpEquip::BAKE_TYPE_SOLID; pEquipInfo->mBakeIndex = armor_model_num; pEquipInfo->mBakeHandle = mHandle; armor_model_num++;
            }
        }
    }
    sBakingJointOrder::getInstance()->setBakeSolidModels(mHandle, mpModel, armor_model, armor_model_num);
    for (u32 i = 0; i < armor_model_num; i++) {
        if (armor_model[i]) { armor_model[i]->release(); armor_model[i] = nullptr; }
    }
    armor_model_num = 0;
    if (pEquip) {
        rModel* pMod;
        if (pEquip->getHair() && pEquip->getHair()->mpDwmRes) {
            cpEquip::cEquipInfo* pEquipInfo = &pEquip->mHair;
            pMod = pEquipInfo->mpModelRes;
            if (pMod) {
                pMod->addRef(); armor_model[armor_model_num] = pMod;
                pEquipInfo->mBakeType = cpEquip::BAKE_TYPE_SOFT; pEquipInfo->mBakeIndex = armor_model_num; pEquipInfo->mBakeHandle = mHandle; armor_model_num++;
            }
        }
        if (pEquip->getBeard() && pEquip->getBeard()->mpDwmRes) {
            cpEquip::cEquipInfo* pEquipInfo = pEquip->getBeardInfo();
            pMod = pEquipInfo->mpModelRes;
            if (pMod) {
                pMod->addRef(); armor_model[armor_model_num] = pMod;
                pEquipInfo->mBakeType = cpEquip::BAKE_TYPE_SOFT; pEquipInfo->mBakeIndex = armor_model_num; pEquipInfo->mBakeHandle = mHandle; armor_model_num++;
            }
        }
        for (u32 i = 0; i < 7; i++) {
            if (pEquip->getArmor(i) && pEquip->getArmor(i)->mpDwmRes) {
                cpEquip::cEquipInfo* pEquipInfo = &pEquip->mArmor[i];
                pMod = pEquipInfo->mpModelRes;
                if (pMod) {
                    pMod->addRef(); armor_model[armor_model_num] = pMod;
                    pEquipInfo->mBakeType = cpEquip::BAKE_TYPE_SOFT; pEquipInfo->mBakeIndex = armor_model_num; pEquipInfo->mBakeHandle = mHandle; armor_model_num++;
                }
            }
        }
    }
    sBakingJointOrder::getInstance()->setBakeSoftModels(mHandle, mpModel, armor_model, armor_model_num);
    for (u32 i = 0; i < armor_model_num; i++) {
        if (armor_model[i]) { armor_model[i]->release(); armor_model[i] = nullptr; }
    }
    return true;
}

void cpBakeJointHuman::setBakeMotion(uModel* pBuildModel) {
    rMotionList* pMotList = nullptr;
    u32 MotNo = 0;
    if (mpModel->isKindOf(uDDOModel::DTI)) {
        uDDOModel* pDDOModel = static_cast<uDDOModel*>(mpModel);
        if (pDDOModel != nullptr) {
            if (pDDOModel->isPlayer() || pDDOModel->isPawn() || pDDOModel->isHumanEnemy()) {
                uHuman* pHuman = static_cast<uHuman*>(pDDOModel);
                pMotList = static_cast<rMotionList*>(sArchiveManager::getInstance()->createRes(rMotionList::DTI, "obj\\pl\\pl000000\\motion\\finger\\m0000_cof", 1, false));
                MotNo = pHuman->getJob() + 230;
            } else if (pDDOModel->isNpc()) {
                pMotList = pDDOModel->getMotionList(12);
                if (pMotList != nullptr) {
                    pMotList->addRef();
                }
                MotNo = pDDOModel->getMotionNo(3);
                MotNo = MotNo != 0xffff ? MotNo & 0xff : 5;
            }
        }
    } else if (mpModel->isKindOf(uDDOActorModelPl::DTI)) {
        uDDOActorModelPl* pActor = static_cast<uDDOActorModelPl*>(mpModel);
        if (pActor != nullptr) {
            switch (pActor->getUnitType()) {
            case 0:
            case 1:
            case 2: {
                pMotList = static_cast<rMotionList*>(sArchiveManager::getInstance()->createRes(rMotionList::DTI, "obj\\pl\\pl000000\\motion\\finger\\m0000_cof", 1, false));
                cContextInstHm* pContext = pActor->getContext();
                if (pContext != nullptr) {
                    MotNo = cContextInterface::getJob(pContext);
                }
                break;
            }
            case 3:
                pMotList = static_cast<rMotionList*>(sArchiveManager::getInstance()->createRes(rMotionList::DTI, "obj\\np\\np400000\\motion\\np400000_finger\\np400000_cof", 1, false));
                MotNo = 5;
                break;
            }
        }
    }
    pBuildModel->setMotionList(pMotList, 0);
    pBuildModel->setMotion(MotNo, 0.0f, 0.0f, 1.0f, 0);
    if (pMotList != nullptr) {
        pMotList->release();
    }
}

bool cpBakeJointHuman::setRenewalEnvelope() {
    if (cpBakeJoint::setRenewalEnvelope()) {
        mBakeType = mBakeRequestType;
        if (mpModel != nullptr) {
            cpEquip* pEquip = nullptr;
            cpCharacterEdit* pCharacterEdit = nullptr;
            if (mpModel->isKindOf(uDDOModel::DTI)) {
                pEquip = static_cast<cpEquip*>(static_cast<uDDOModel*>(mpModel)->mComponentMgr.find(cpEquip::DTI, true));
                pCharacterEdit = static_cast<cpCharacterEdit*>(static_cast<uDDOModel*>(mpModel)->mComponentMgr.find(cpCharacterEdit::DTI, true));
            }
            if (mpModel != nullptr && mpModel->isKindOf(uDDOActorModel::DTI)) {
                pEquip = static_cast<cpEquip*>(static_cast<uDDOActorModel*>(mpModel)->mComponentMgr.find(cpEquip::DTI, true));
                pCharacterEdit = static_cast<cpCharacterEdit*>(static_cast<uDDOActorModel*>(mpModel)->mComponentMgr.find(cpCharacterEdit::DTI, true));
            }
            if (pEquip != nullptr) {
                pEquip->killAllArmorBJ();
                pEquip->killHairBJ();
                pEquip->killBeardBJ();
                pEquip->killMakeupBJ();
                pEquip->killUnderwearBJ();
                pEquip->killUnderwear2BJ();
                if (pEquip->getWeaponInfo(0)->mWepCategory == 8) {
                    pEquip->killWeaponBJ(0);
                }
            }
            if (pCharacterEdit != nullptr) {
                pCharacterEdit->setSleep(false);
                pCharacterEdit->move();
            }
            if (pEquip != nullptr) {
                pEquip->applyAllArmorMontage();
            }
        }
        return true;
    }
    return false;
}

bool cpBakeJointHuman::setOriginalEnvelope() {
    if (this->cpBakeJoint::setOriginalEnvelope()) {
        mIsBaked = false;
        mBakeType = 0;
        if (mpModel->isEnable()) {
            if (!mpModel->isKindOf(uHuman::DTI)) {
                if (!mpModel->isKindOf(uDDOActorModelPl::DTI)) {
                    return true;
                } else {
                    uDDOActorModelPl* pActor = static_cast<uDDOActorModelPl*>(mpModel);
                    if (pActor != nullptr) {
                        pActor->initEquip();
                        if (pActor->mpEquip != nullptr) {
                            if (pActor->mpEquip->mWeapon[0].mWepCategory == nWeapon::GUN) {
                                pActor->createGunUnit();
                            }
                        }
                        if (pActor->mpCharacterEdit != nullptr) {
                            pActor->mpCharacterEdit->mSleepRno = 0;
                            pActor->mpCharacterEdit->mSleep = false;
                            pActor->mpCharacterEdit->updateAll();
                            pActor->mpCharacterEdit->move();
                        }
                    }
                    return true;
                }
            } else {
                uHuman* pHuman = static_cast<uHuman*>(mpModel);
                if (pHuman != nullptr) {
                    pHuman->createArmorUnit();
                    pHuman->createGunUnit();
                    if (pHuman->mpCharacterEdit != nullptr) {
                        pHuman->mpCharacterEdit->mSleepRno = 0;
                        pHuman->mpCharacterEdit->mSleep = false;
                        pHuman->mpCharacterEdit->updateAll();
                        pHuman->mpCharacterEdit->move();
                    }
                    mpModel->setMotionEx(3u, static_cast<u32>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpModel) + 5768)) | 3072), 10.0f, 0.0f, 1.0f, 0u);
                }
                return true;
            }
        } else {
            return true;
        }
    } else {
        return false;
    }
}

const MtDTI& cpBakeJointHuman::getDTI() const {
    return cpBakeJointHuman::DTI;
}

