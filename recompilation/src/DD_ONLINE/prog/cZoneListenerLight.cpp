// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cZoneListenerLight.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cZoneCategoryLight.h"
#include "../../XFramework/cZoneContents.h"
#include "../../XFramework/cZoneListener.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/nZone.h"
#include "sWeatherManager.h"
#include "uSkyFog.h"
#include "uSkyLight.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cZoneListenerLight::getDTI() const {
    return cZoneListenerLight::DTI;
}

cZoneListenerLight::cZoneListenerLight() {
    mCheckPos.x = MtVector3::Zero.x;
    mCheckPos.y = MtVector3::Zero.y;
    mCheckPos.z = MtVector3::Zero.z;
    mCheckPos.pad_ = 0.0f;
    mDayNightLighId = -1;
    mDayNightColorFogId = -1;
}

cZoneListenerLight::~cZoneListenerLight() {
}

__attribute__((weak)) void cZoneListenerLight::notified(const nZone::cLayoutElement& e) {
    DDON_STUB("cZoneListenerLight::notified")
    /* stub */
}

void cZoneListenerLight::resetHitParam() {
    mDayNightLighId = -1;
    mDayNightColorFogId = -1;
}

s32 cZoneListenerLight::getHitZoneID(u32 type) const {
    if (type == 2) {
        return mDayNightColorFogId;
    } else {
        if (type == 1) {
            return mDayNightLighId;
        } else {
            return 0;
        }
    }
}

MtVector3 cZoneListenerLight::myPos() {
    return mCheckPos;
}

inline cZoneListenerLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cZoneListenerLight::MyDTI cZoneListenerLight::DTI("cZoneListenerLight", &::cZoneListener::DTI, 272ul, 0u, 0u);

MtObject* cZoneListenerLight::MyDTI::newInstance() const {
    return new (16u) cZoneListenerLight;
}

