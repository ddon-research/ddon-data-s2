// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cCraftPlusItem.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cResource.h"
#include "rCraftQuality.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cCraftPlusItem::getDTI() const {
    return cCraftPlusItem::DTI;
}

cCraftPlusItem::cCraftPlusItem() {
    init();
}

cCraftPlusItem::~cCraftPlusItem() {
}

__attribute__((weak)) void cCraftPlusItem::createProperty(MtPropertyList& s) {
}

void cCraftPlusItem::setQualityResource(rCraftQuality* pResource) {
    if (mpQualityResource != nullptr) {
        mpQualityResource->release();
        mpQualityResource = nullptr;
    }
    mpQualityResource = pResource;
}

cCraftQualityData* cCraftPlusItem::getQualityResource(u32 itemID) {
    // Approximate from the ELF
    cCraftQualityData* v2_0;
    if (mpQualityResource == nullptr) {
        v2_0 = nullptr;
    } else {
        u32 v0_9 = mpQualityResource->getDataNum();
        if (v0_9 == 0) {
            v2_0 = nullptr;
        } else {
            for (unsigned int i0_2 = 0;;) {
                cCraftQualityData* t0 = mpQualityResource->getData(i0_2);
                if (t0 != nullptr) {
                    if (t0->mItemNo == itemID) {
                        v2_0 = t0;
                        break;
                    }
                }
                if ((i0_2 + 1u) < v0_9) {
                    i0_2 += 1u;
                } else {
                    v2_0 = nullptr;
                    break;
                }
            }
        }
    }
    return v2_0;
}

void cCraftPlusItem::releaseQualityResource() {
    if (mpQualityResource == nullptr) {
        return;
    }
    mpQualityResource->release();
    mpQualityResource = nullptr;
}

inline cCraftPlusItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCraftPlusItem::MyDTI cCraftPlusItem::DTI("cCraftPlusItem", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* cCraftPlusItem::MyDTI::newInstance() const {
    return new (16u) cCraftPlusItem;
}

