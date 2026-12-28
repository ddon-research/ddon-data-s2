// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpEfcWeaponAfterimage.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cComponentManager.h"
#include "cEfcHandle.h"
#include "cEquipData.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpEquip.h"
#include "cpSequenceCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uDDOModel.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpEfcWeaponAfterimage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpEfcWeaponAfterimage::MyDTI cpEfcWeaponAfterimage::DTI("cpEfcWeaponAfterimage", &::cpComponent::DTI, 160ul, 0u, 0u);

MtObject* cpEfcWeaponAfterimage::MyDTI::newInstance() const {
    return new (16u) cpEfcWeaponAfterimage;
}

void* cpEfcWeaponAfterimage::operator new(size_t sz, u32 align) {
    return cpEfcWeaponAfterimage::getAllocator()->memAlloc(sz, align, cpEfcWeaponAfterimage::DTI.getID());
}

void cpEfcWeaponAfterimage::callbackSequenceTrigger(cpSequenceCtrl* pSeqCtrl, u32 page, u32 bit, u16 work) {
    if (page == 2) {
        uDDOModel* pParent = static_cast<uDDOModel*>(getOwner());
        cpEquip* pCpEquip = static_cast<cpEquip*>(pParent->getRootComponent()->find(cpEquip::DTI, true, true));
        if (pCpEquip != nullptr) {
            switch (bit) {
            case 0: {
                mpWeaponRight = pCpEquip->getWeapon(0);
                const u32 EnchantElemType = static_cast<sEffectExt*>(sEffect::getInstance())->getEnchantAttributeBit(pParent);
                static_cast<sEffectExt*>(sEffect::getInstance())->setWeaponAfterImageEffect(pParent, mpWeaponRight, 0, EnchantElemType, &mEfcHandleRight);
                const cpEquip::cEquipInfo* pEquipInfo = pCpEquip->getWeaponInfo(cEquipData::convEquipCateToIndex(nCharacterData::EQUIP_SLOT_WEP_MAIN));
                const u32 ElemType = static_cast<sEffectExt*>(sEffect::getInstance())->convertEpvMaterialGroupToElementType(EnchantElemType);
                static_cast<sSoundExt*>(sSound::getInstance())->requestEnchantSe(ElemType, pEquipInfo->mWepCategory, pParent, false, 0);
                for (u32 i = 0; i < mEfcHandleRight.length(); i++) {
                    mEfcHandleRight[i]->setOwner(mpWeaponRight);
                }
                break;
            }
            case 1:
                mpWeaponLeft = pCpEquip->getWeapon(2);
                if (mpWeaponLeft != nullptr && mpWeaponLeft->mWepCategory == nWeapon::DAGGER) {
                    const u32 EnchantElemType = static_cast<sEffectExt*>(sEffect::getInstance())->getEnchantAttributeBit(pParent);
                    static_cast<sEffectExt*>(sEffect::getInstance())->setWeaponAfterImageEffect(pParent, mpWeaponLeft, 0, EnchantElemType, &mEfcHandleLeft);
                    bool isDagger = false;
                    const cpEquip::cEquipInfo* pEquipInfo = pCpEquip->getWeaponInfo(cEquipData::convEquipCateToIndex(nCharacterData::EQUIP_SLOT_WEP_MAIN));
                    if (pEquipInfo->mWepCategory == nWeapon::DAGGER) {
                        isDagger = true;
                    }
                    u32 index = cEquipData::convEquipCateToIndex(nCharacterData::EQUIP_SLOT_WEP_SUB);
                    if (isDagger) {
                        index++;
                    }
                    const u32 ElemType = static_cast<sEffectExt*>(sEffect::getInstance())->convertEpvMaterialGroupToElementType(EnchantElemType);
                    static_cast<sSoundExt*>(sSound::getInstance())->requestEnchantSe(ElemType, pCpEquip->getWeaponInfo(index)->mWepCategory, pParent, false, 1);
                    for (u32 i = 0; i < mEfcHandleLeft.length(); i++) {
                        mEfcHandleLeft[i]->setOwner(mpWeaponLeft);
                    }
                }
                break;
            }
        }
    }
}

void cpEfcWeaponAfterimage::callbackSequenceRelease(cpSequenceCtrl* pSeqCtrl, u32 page, u32 bit, u16 work) {
    if (page != nMotion::SEQ_PAGE02) {
        return;
    }
    uDDOModel* pParent = static_cast<uDDOModel*>(getOwner());
    cpEquip* pCpEquip = static_cast<cpEquip*>(pParent->getRootComponent()->find(cpEquip::DTI, true, true));
    if (pCpEquip == nullptr) {
        return;
    }
    switch (bit) {
    case nMotion::SEQ_WORK00: {
        const cpEquip::cEquipInfo* pEquipInfo = pCpEquip->getWeaponInfo(cEquipData::convEquipCateToIndex(nCharacterData::EQUIP_SLOT_WEP_SUB));
        u32 EnchantElemType = static_cast<sEffectExt*>(sEffect::getInstance())->getEnchantAttributeBit(pParent);
        u32 ElemType = static_cast<sEffectExt*>(sEffect::getInstance())->convertEpvMaterialGroupToElementType(EnchantElemType);
        static_cast<sSoundExt*>(sSound::getInstance())->requestEnchantSe(ElemType, pEquipInfo->mWepCategory, pParent, true, 0);
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(&mEfcHandleRight, 1);
        break;
    }
    case nMotion::SEQ_WORK01: {
        bool isDagger = false;
        const cpEquip::cEquipInfo* pEquipInfo = pCpEquip->getWeaponInfo(cEquipData::convEquipCateToIndex(nCharacterData::EQUIP_SLOT_WEP_MAIN));
        isDagger = pEquipInfo->mWepCategory == nWeapon::DAGGER;
        u32 index = cEquipData::convEquipCateToIndex(nCharacterData::EQUIP_SLOT_WEP_SUB) + isDagger;
        pEquipInfo = pCpEquip->getWeaponInfo(index);
        u32 EnchantElemType = static_cast<sEffectExt*>(sEffect::getInstance())->getEnchantAttributeBit(pParent);
        u32 ElemType = static_cast<sEffectExt*>(sEffect::getInstance())->convertEpvMaterialGroupToElementType(EnchantElemType);
        static_cast<sSoundExt*>(sSound::getInstance())->requestEnchantSe(ElemType, pEquipInfo->mWepCategory, pParent, true, 1);
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(&mEfcHandleLeft, 1);
        break;
    }
    }
}

void cpEfcWeaponAfterimage::callbackSetMotion(u32 blend, u32 mot_no, f32 hokan, f32 frame, f32 speed, u32 attr) {
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(&mEfcHandleRight, 1u);
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(&mEfcHandleLeft, 1u);
}

void cpEfcWeaponAfterimage::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpWeaponRight != nullptr) {
        if (!mpWeaponRight->isEnable()) {
            mpWeaponRight = nullptr;
        }
    }
    if (mpWeaponLeft == nullptr) {
        return;
    }
    if (mpWeaponLeft->isEnable()) {
        return;
    }
    mpWeaponLeft = nullptr;
}

void cpEfcWeaponAfterimage::updateEfcHandle() {
    static_cast<sEffectExt*>(sEffect::getInstance())->updateEffectHandlePtrArray(&mEfcHandleRight);
    static_cast<sEffectExt*>(sEffect::getInstance())->updateEffectHandlePtrArray(&mEfcHandleLeft);
}

void cpEfcWeaponAfterimage::move() {
    if (mpWeaponRight == nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(&mEfcHandleRight, 3u);
    }
    if (mpWeaponLeft == nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(&mEfcHandleLeft, 3u);
    }
}

cpEfcWeaponAfterimage::cpEfcWeaponAfterimage() {
    mpWeaponRight = nullptr;
    mpWeaponLeft = nullptr;
    mEfcHandleRight.deleteAll(true);
    mEfcHandleLeft.deleteAll(true);
}

cpEfcWeaponAfterimage::~cpEfcWeaponAfterimage() {
}

const MtDTI& cpEfcWeaponAfterimage::getDTI() const {
    return cpEfcWeaponAfterimage::DTI;
}

