// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uSkyShadow.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "sWeatherManager.h"
#include "../../XFramework/uShadow.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uSkyStableShadow::getDTI() const {
    return uSkyStableShadow::DTI;
}

uSkyStableShadow::~uSkyStableShadow() {
}

__attribute__((weak)) void uSkyStableShadow::move() {
    DDON_STUB("uSkyStableShadow::move")
    /* stub */
}

void uSkyStableShadow::draw(cDraw* pdraw) {
    if (!isPossibleDrawFromDrawBuffer()) {
        return;
    }
    this->uShadow::draw(pdraw);
}

void uSkyStableShadow::createProperty(MtPropertyList& s) {
    this->uStableShadow::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mShadowViewDistanceEx", &mShadowViewDistanceEx, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShadowDepthBiasEx", &mShadowDepthBiasEx, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShadowSlopeScaledDepthBiasEx", &mShadowSlopeScaledDepthBiasEx, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShadowDistanceScaledDepthBiasEx", &mShadowDistanceScaledDepthBiasEx, 0u, 0u);
}

inline uSkyStableShadow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSkyStableShadow::MyDTI uSkyStableShadow::DTI("uSkyStableShadow", &::uStableShadow::DTI, 496ul, 0u, 0u);

MtObject* uSkyStableShadow::MyDTI::newInstance() const {
    return new (16u) uSkyStableShadow;
}

