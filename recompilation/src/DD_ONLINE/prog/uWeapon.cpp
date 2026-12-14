// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <ymath.h>
#include "uWeapon.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cDelegate.h"
#include "cOcdBase.h"
#include "cOcdEnchant.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpCharacterEdit.h"
#include "cpOcdCtrl.h"
#include "../../generated/shared/nWeapon.h"
#include "rArchiveListArray.h"
#include "rDDOModelMontage.h"
#include "../../XFramework/rModel.h"
#include "rNpcConstItem.h"
#include "rWeaponOffset.h"
#include "rWeaponResTable.h"
#include "sArchiveManager.h"
#include "sGame.h"
#include "sNpcManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uCnsWeapon.h"
#include "uDDOActorModelPl.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uWeapon::getDTI() const {
    return uWeapon::DTI;
}

__attribute__((noinline)) uWeapon::~uWeapon() {
    // Approximate from the ELF
    if (mCnsWeapon.mLength != 0) {
        u32 v0_0 = mCnsWeapon.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mCnsWeapon.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mCnsWeapon.mpArray[i0_3];
                v1_0 = mCnsWeapon.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mCnsWeapon.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCnsWeapon.mpArray));
    }
    mCnsWeapon.mpArray = nullptr;
    mCnsWeapon.mBufsiz = 0;
    mCnsWeapon.mLength = 0;
    if (mpModelRes != nullptr) {
        mpModelRes->release();
        mpModelRes = nullptr;
    }
    if (mpMontage != nullptr) {
        mpMontage->release();
        mpMontage = nullptr;
    }
}

uWeapon* uWeapon::createWeaponModel(nWeapon::WEAPON_CATEGORY wepCategory, cWeaponResTable* pWepResData, uModel* pParent, nWeapon::MODEL_TYPE model_type, u8 partsPatern, s8 colorPatern) {
    // Approximate from the ELF
    uWeapon* pWpn = uWeapon::createWeaponModelCore(static_cast<u32>(wepCategory), pWepResData, pParent, model_type, partsPatern, static_cast<s8>(static_cast<unsigned int>(colorPatern)));
    if (pWpn != nullptr) {
        pWpn->mWepCategory = wepCategory;
    }
    return pWpn;
}

uWeapon* uWeapon::createWeaponModel(nWeapon::OTHER_MODEL_INDEX index, cWeaponResTable* pWepResData, uModel* pParent, u8 partsPatern, s8 colorPatern) {
    // Approximate from the ELF
    return uWeapon::createWeaponModelCore(static_cast<u32>(index), pWepResData, pParent, nWeapon::MODEL_TYPE_OTHER, partsPatern, static_cast<s8>(static_cast<unsigned int>(colorPatern)));
}

uWeapon* uWeapon::createWeaponModel(nWeapon::NPC_ITEM_INDEX index, uModel* pParent) {
    cNpcConstItem* pConstItem = sNpcManager::getInstance()->getNpcConstItem(static_cast<u32>(index));
    u32 mtag = pConstItem->getMTag();
    u32 offset = pConstItem->getOffset();
    uWeapon* pWpn = uWeapon::createWeaponModelCore(offset, sGame::getInstance()->getWepResData(mtag, 0u), pParent, nWeapon::MODEL_TYPE_OTHER, static_cast<u8>(0), static_cast<s8>(-1));
    return pWpn;
}

__attribute__((weak)) uWeapon* uWeapon::createWeaponModelCore(u32 index, cWeaponResTable* pWepResData, uModel* pParent, nWeapon::MODEL_TYPE model_type, u8 partsPatern, s8 colorPatern) {
    DDON_STUB("uWeapon::createWeaponModelCore")
    return nullptr;
}

__attribute__((weak)) void uWeapon::setup() {
    DDON_STUB("uWeapon::setup")
    /* stub */
}

void uWeapon::createProperty(MtPropertyList& s) {
    this->uDDOModel::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpOwner", reinterpret_cast<MtObject* *>(&mpOwner), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMode", reinterpret_cast<s32*>(&mMode), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStatus", reinterpret_cast<s32*>(&mStatus), 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWepCategory", reinterpret_cast<s32*>(&mWepCategory), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCnsJointNo", &mCnsJointNo[0], 32u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "mCnsRot", &mCnsRot[0], 32u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "mCnsTrans", &mCnsTrans[0], 32u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "mCnsFat", &mCnsFat[0], 32u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "mWeaponScale", &mWeaponScale, 0u, 0u);
}

void uWeapon::move() {
    // Approximate from the ELF
    if (mpOwner == nullptr) {
        unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t1 & 0xFFFFF7FFu;
        if ((t1 & 18439u) == 18434) {
            callbackChangeVisibleTrueToFalse();
            return;
        }
    } else {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpOwner) + 16)) & 0x3FF0000u) | ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFC00FFFFu);
        this->uDDOModel::move();
        moveMotion();
        const MtDTI& t0 = mpOwner->getDTI();
        MT_CTSTR v0_1 = uDDOActorModelPl::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                static_cast<uDDOActorModelPl*>(mpOwner)->setWeaponDisp(this);
                return;
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
}

void uWeapon::moveAfter() {
    this->uDDOModel::moveAfter();
    if (mpOwner == nullptr) {
        return;
    }
    mTransparency = mpOwner->getTransparency();
    mDrawMode = mpOwner->mDrawMode;
}

void uWeapon::kill() {
    this->uDDOModel::kill();
}

void uWeapon::updatePtr() {
    if (mpOwner == nullptr) {
        return;
    }
    if (mpOwner->isEnable()) {
        return;
    }
    mpOwner = nullptr;
}

__attribute__((weak)) void uWeapon::updateOffset() {
    DDON_STUB("uWeapon::updateOffset")
    /* stub */
}

__attribute__((weak)) void uWeapon::callbackUpdateMatrix() {
    DDON_STUB("uWeapon::callbackUpdateMatrix")
    /* stub */
}

__attribute__((weak)) void uWeapon::callbackSetMotion(u32 src, u32 mot_no, f32 hokan, f32 frame, f32 speed, u32 attr) {
}

u32 uWeapon::getNpcItemArcTag(u32 index) {
    cNpcConstItem* pConstItem = sNpcManager::getInstance()->getNpcConstItem(index);
    u32 mtag = pConstItem->getMTag();
    cWeaponResTable* pWepResData = sGame::getInstance()->getWepResData(mtag, 0u);
    if (pWepResData != nullptr) {
        return rArchiveListArray::convTagId(pWepResData->mArcTag.ptr());
    } else {
        return 0;
    }
}

__attribute__((weak)) void uWeapon::setParts(u8 partsPatern) {
    DDON_STUB("uWeapon::setParts")
    /* stub */
}

__attribute__((weak)) void uWeapon::setColor(s8 colorPatern) {
    DDON_STUB("uWeapon::setColor")
    /* stub */
}

inline uWeapon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uWeapon::MyDTI uWeapon::DTI("uWeapon", &::uDDOModel::DTI, 9696ul, 0u, 0u);

MtObject* uWeapon::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) uWeapon;
}

template MtTypedArray<uCnsWeapon>::~MtTypedArray();

