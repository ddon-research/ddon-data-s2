// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cpFsmItem.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cDelegate.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "../../XFramework/rMotionList.h"
#include "sArchiveManager.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpFsmItem::getDTI() const {
    return cpFsmItem::DTI;
}

void* cpFsmItem::operator new(size_t sz, u32 align) {
    return cpFsmItem::getAllocator()->memAlloc(sz, align, cpFsmItem::DTI.getID());
}

cpFsmItem::cpFsmItem() {
    mHaveItem = 0;
    mpItem = nullptr;
    mpModel = nullptr;
}

cpFsmItem::~cpFsmItem() {
    if (mpItem == nullptr) {
        return;
    }
    mpItem->kill();
    mpItem = nullptr;
}

void cpFsmItem::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

__attribute__((weak)) void cpFsmItem::setup() {
    DDON_STUB("cpFsmItem::setup")
    /* stub */
}

__attribute__((weak)) void cpFsmItem::move() {
}

void cpFsmItem::kill() {
    if (mpItem == nullptr) {
        return;
    }
    mpItem->kill();
    mpItem = nullptr;
}

void cpFsmItem::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel != nullptr) {
        if (!mpModel->isEnable()) {
            mpModel = nullptr;
        }
    }
    if (mpItem == nullptr) {
        return;
    }
    if (mpItem->isEnable()) {
        return;
    }
    mpItem = nullptr;
}

void cpFsmItem::after() {
    // Approximate from the ELF
    if (mpItem != nullptr) {
        const MtDTI& t0 = mpItem->getDTI();
        MT_CTSTR v0_1 = uWeapon::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                if (mpItem != nullptr) {
                    static_cast<uWeapon*>(mpItem)->callbackUpdateMatrix();
                }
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

void cpFsmItem::createProperty(MtPropertyList& s) {
    this->cpComponent::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpItem", reinterpret_cast<MtObject* *>(&mpItem), 0u, 0u);
}

uWeapon* cpFsmItem::getFsmItem() {
    // Approximate from the ELF
    uDDOModel* v2_0;
    if (mpItem == nullptr) {
        v2_0 = nullptr;
    } else {
        const MtDTI& t0 = mpItem->getDTI();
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
        v2_0 = mpItem;
    }
    return static_cast<uWeapon*>(v2_0);
}

void cpFsmItem::setFsmItem(u16 item) {
    // Approximate from the ELF
    if (mpModel == nullptr) {
        return;
    }
    if (mpItem != nullptr) {
        mpItem->kill();
        mpItem = nullptr;
    }
    if (item == 0) {
        return;
    }
    uWeapon* pItem = uWeapon::createWeaponModel(static_cast<nWeapon::NPC_ITEM_INDEX>(item), static_cast<uModel*>(mpModel));
    if (pItem != nullptr) {
        pItem->mDDOModelFlag = 2;
        if (mpItem != nullptr) {
            mpItem->kill();
            mpItem = nullptr;
        }
        mpItem = static_cast<uDDOModel*>(pItem);
    } else {
        if (mpItem != nullptr) {
            mpItem->kill();
            mpItem = nullptr;
        }
    }
}

__attribute__((weak)) void cpFsmItem::setItemMyRoom(u16 item) {
    DDON_STUB("cpFsmItem::setItemMyRoom")
    /* stub */
}

void cpFsmItem::setItemMotion(u16 motion) {
    if (mpItem == nullptr) {
        return;
    }
    mpItem->setMotion(motion, 0.0f, 0.0f, 1.0f, 0u);
}

void cpFsmItem::setDispItem(bool disp) {
    // Approximate from the ELF
    if (mpItem == nullptr) {
        return;
    }
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpItem) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpItem) + 16) = !disp ? (t0 & 0xFFFFF7FFu) : (t0 | 2048u);
    if ((t0 & 18439u) != 18434) {
        return;
    }
    if (((!disp ? (t0 & 0xFFFFF7FFu) : (t0 | 2048u)) & 18439u) == 18434) {
        return;
    }
    mpItem->callbackChangeVisibleTrueToFalse();
}

inline cpFsmItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpFsmItem::MyDTI cpFsmItem::DTI("cpFsmItem", &::cpComponent::DTI, 104ul, 0u, 0u);

MtObject* cpFsmItem::MyDTI::newInstance() const {
    return new (16u) cpFsmItem;
}

