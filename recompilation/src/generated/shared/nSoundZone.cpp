// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nSoundZone.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cZoneContents.h"
#include "../../XFramework/cZoneLayout.h"
#include "../../XFramework/nZone.h"
#include "../../DD_ONLINE/prog/uSoundZoneBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

nSoundZoneBase::cSoundZoneContents* nSoundZone::getContentsFromZoneLayout(cZoneLayout* pZone, u32 index, u32 contentsId) {
    if (pZone == nullptr) {
        return nullptr;
    }
    nZone::cLayoutElement* pLayout = pZone->getLayoutElement(index);
    if (pLayout == nullptr) {
        return nullptr;
    }
    return getContentsFromLayout(pLayout, contentsId);
}

nSoundZoneBase::cSoundZoneContents* nSoundZone::getContentsFromLayout(const nZone::cLayoutElement* pLayout, u32 contentsId) {
    if (pLayout != nullptr) {
        cSoundLayoutInfo* pSoundLayoutInfo = static_cast<cSoundLayoutInfo*>(pLayout->getExtendObj());
        if (pSoundLayoutInfo != nullptr) {
            const s32 contentsIndex = pSoundLayoutInfo->getContentsIndex(contentsId);
            if (contentsIndex > -1) {
                return static_cast<nSoundZoneBase::cSoundZoneContents*>(pLayout->getContents(static_cast<u32>(contentsIndex)));
            } else {
                return nullptr;
            }
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

cSoundLayoutInfo* nSoundZone::getLayoutInfoFromZoneLayout(cZoneLayout* pZone, u32 index) {
    if (pZone != nullptr) {
        nZone::cLayoutElement* pLayout = pZone->getLayoutElement(index);
        if (pLayout != nullptr) {
            return static_cast<cSoundLayoutInfo*>(pLayout->getExtendObj());
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

nZone::ShapeInfoBase* nSoundZone::getShapeFromZoneLayout(cZoneLayout* pZone, u32 index) {
    if (pZone != nullptr) {
        const nZone::cLayoutElement* pLayout = pZone->getLayoutElement(index);
        if (pLayout != nullptr) {
            return pLayout->mpShapeInfo;
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

MtVector3 nSoundZone::calcNormal(const MtVector3& pos0, const MtVector3& pos1, const MtVector3& pos2) {
    if (1.1920929e-7f > __builtin_sqrtf((((((pos1.x - pos2.x) * (pos1.z - pos0.z)) - ((pos1.x - pos0.x) * (pos1.z - pos2.z))) * (((pos1.x - pos2.x) * (pos1.z - pos0.z)) - ((pos1.x - pos0.x) * (pos1.z - pos2.z)))) + ((((pos1.y - pos0.y) * (pos1.z - pos2.z)) - ((pos1.y - pos2.y) * (pos1.z - pos0.z))) * (((pos1.y - pos0.y) * (pos1.z - pos2.z)) - ((pos1.y - pos2.y) * (pos1.z - pos0.z))))) + ((((pos1.x - pos0.x) * (pos1.y - pos2.y)) - ((pos1.x - pos2.x) * (pos1.y - pos0.y))) * (((pos1.x - pos0.x) * (pos1.y - pos2.y)) - ((pos1.x - pos2.x) * (pos1.y - pos0.y)))))) {
        return MtVector3(((pos1.y - pos0.y) * (pos1.z - pos2.z)) - ((pos1.y - pos2.y) * (pos1.z - pos0.z)), ((pos1.x - pos2.x) * (pos1.z - pos0.z)) - ((pos1.x - pos0.x) * (pos1.z - pos2.z)), ((pos1.x - pos0.x) * (pos1.y - pos2.y)) - ((pos1.x - pos2.x) * (pos1.y - pos0.y)));
    } else {
        return MtVector3((((pos1.y - pos0.y) * (pos1.z - pos2.z)) - ((pos1.y - pos2.y) * (pos1.z - pos0.z))) * (1.0f / __builtin_sqrtf((((((pos1.x - pos2.x) * (pos1.z - pos0.z)) - ((pos1.x - pos0.x) * (pos1.z - pos2.z))) * (((pos1.x - pos2.x) * (pos1.z - pos0.z)) - ((pos1.x - pos0.x) * (pos1.z - pos2.z)))) + ((((pos1.y - pos0.y) * (pos1.z - pos2.z)) - ((pos1.y - pos2.y) * (pos1.z - pos0.z))) * (((pos1.y - pos0.y) * (pos1.z - pos2.z)) - ((pos1.y - pos2.y) * (pos1.z - pos0.z))))) + ((((pos1.x - pos0.x) * (pos1.y - pos2.y)) - ((pos1.x - pos2.x) * (pos1.y - pos0.y))) * (((pos1.x - pos0.x) * (pos1.y - pos2.y)) - ((pos1.x - pos2.x) * (pos1.y - pos0.y)))))), (((pos1.x - pos2.x) * (pos1.z - pos0.z)) - ((pos1.x - pos0.x) * (pos1.z - pos2.z))) * (1.0f / __builtin_sqrtf((((((pos1.x - pos2.x) * (pos1.z - pos0.z)) - ((pos1.x - pos0.x) * (pos1.z - pos2.z))) * (((pos1.x - pos2.x) * (pos1.z - pos0.z)) - ((pos1.x - pos0.x) * (pos1.z - pos2.z)))) + ((((pos1.y - pos0.y) * (pos1.z - pos2.z)) - ((pos1.y - pos2.y) * (pos1.z - pos0.z))) * (((pos1.y - pos0.y) * (pos1.z - pos2.z)) - ((pos1.y - pos2.y) * (pos1.z - pos0.z))))) + ((((pos1.x - pos0.x) * (pos1.y - pos2.y)) - ((pos1.x - pos2.x) * (pos1.y - pos0.y))) * (((pos1.x - pos0.x) * (pos1.y - pos2.y)) - ((pos1.x - pos2.x) * (pos1.y - pos0.y)))))), (((pos1.x - pos0.x) * (pos1.y - pos2.y)) - ((pos1.x - pos2.x) * (pos1.y - pos0.y))) * (1.0f / __builtin_sqrtf((((((pos1.x - pos2.x) * (pos1.z - pos0.z)) - ((pos1.x - pos0.x) * (pos1.z - pos2.z))) * (((pos1.x - pos2.x) * (pos1.z - pos0.z)) - ((pos1.x - pos0.x) * (pos1.z - pos2.z)))) + ((((pos1.y - pos0.y) * (pos1.z - pos2.z)) - ((pos1.y - pos2.y) * (pos1.z - pos0.z))) * (((pos1.y - pos0.y) * (pos1.z - pos2.z)) - ((pos1.y - pos2.y) * (pos1.z - pos0.z))))) + ((((pos1.x - pos0.x) * (pos1.y - pos2.y)) - ((pos1.x - pos2.x) * (pos1.y - pos0.y))) * (((pos1.x - pos0.x) * (pos1.y - pos2.y)) - ((pos1.x - pos2.x) * (pos1.y - pos0.y)))))));
    }
}

