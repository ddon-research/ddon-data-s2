// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "sRenderExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRegistry.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/nDrawScene.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sApp.h"
#include "../../XFramework/sRender.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sRenderExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sRenderExt::MyDTI sRenderExt::DTI("sRenderExt", &::sRender::DTI, 0x112CCF8ul, 0u, 0u);

MtObject* sRenderExt::MyDTI::newInstance() const {
    return new (16u) sRenderExt(sRender::RM_D2 | sRender::RM_D4 | sRender::RM_ENTRY_NEXTFRAME, 12 * 1024 * 1024, 2 * 1024 * 1024, 2 * 1024 * 1024, 512 * 1024, nDraw::HDR_DEFAULT);
}

void* sRenderExt::operator new(size_t sz, u32 align) {
    return sRenderExt::getAllocator()->memAlloc(sz, align, sRenderExt::DTI.getID());
}

sRenderExt::sRenderExt(u32 rendermode_flags, u32 cmdbufsize, u32 ringbufsize, u32 tempvertexbufsize, u32 tempindexbufsize, nDraw::HDR_TYPE temphdrtype) : sRender(rendermode_flags, cmdbufsize, ringbufsize, tempvertexbufsize, tempindexbufsize, temphdrtype, nDraw::ANTIALIAS_NONE, 574) {
    u32 sattr = getSceneAttribute();
    sattr |= 0x206000;
    sattr &= ~0x20u;
    setSceneAttribute(sattr);
    mDeferredLightingLightType = nDraw::DL_LIGHT_APPROXIMATE_SPECULAR;
    mDeferredLightingHybridLighting = true;
    mDeferredLightingHDRType = nDraw::DL_HDR_INTEGER_LOG;
    mDeferredLightingFadeOutLighting = true;
    mDeferredLightingFadeOutLightingDistance = 4000000.0f;
    setHalfLambertBlendCoeff(0.8f);
    setAntiAliasAltType(nDraw::ANTIALIAS_ALT_FXAA);
    sApp::getInstance()->addFloatItem(sApp::Item::GROUP_GRAPHICS, MtProperty(this, MtProperty::TYPE_F32, "Gamma", reinterpret_cast<MT_MFUNC>(&sRender::getDACGamma), reinterpret_cast<MT_MFUNC>(&sRender::setDACGamma), MtProperty::ATTR_DYNAMIC | 2, nullptr, nullptr), -100.0f, 100.0f, nullptr, 0);
    f32 Gamma = MtRegistry::getInstance()->getFloat("GRAPHICS", "Gamma", 1.0f);
    setDACGamma(Gamma);
    mIsEnablePrioAttrExpand = false;
    mBorderDrawBufferParcentage = 80.0f;
}

void sRenderExt::createProperty(MtPropertyList& s) {
    this->sRender::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mIsEnablePrioAttrExpand", &mIsEnablePrioAttrExpand, 0u, 0u);
}

sRenderExt::~sRenderExt() {
}

void sRenderExt::move() {
    this->sRender::move();
}

void sRenderExt::rsxSyncBackEnd(cDraw* pDraw) {
}

void sRenderExt::setupEnablePrioAttrExpand() {
    mIsEnablePrioAttrExpand = true;
}

bool sRenderExt::isEnablePrioAttrExpand() {
    return mIsEnablePrioAttrExpand;
}

bool sRenderExt::isPossibleDrawFromDrawBuffer() {
    return true;
}

const MtDTI& sRenderExt::getDTI() const {
    return sRenderExt::DTI;
}

