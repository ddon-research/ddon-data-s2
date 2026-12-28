// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uScreenMap.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cResource.h"
#include "cUnit.h"
#include "rRenderTargetTexture.h"
#include "sResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uScreenMap::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uScreenMap::MyDTI uScreenMap::DTI("uScreenMap", &::cUnit::DTI, 88ul, 0u, 0u);

MtObject* uScreenMap::MyDTI::newInstance() const {
    return new (16u) uScreenMap;
}

void uScreenMap::usage() {
}

uScreenMap::~uScreenMap() {
    if (mpScreenMap == nullptr) {
        return;
    }
    mpScreenMap->release();
    mpScreenMap = nullptr;
}

void uScreenMap::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPass", &mPass, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPriority", &mPriority, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpScreenMap", "resource", static_cast<void*>(&mpScreenMap), 0u, 0u);
}

MtUI* uScreenMap::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uScreenMap::move() {
}

const MtDTI& uScreenMap::getDTI() const {
    return uScreenMap::DTI;
}

inline void* uScreenMap::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uScreenMap::DTI.::MtDTI::getID());
}

inline uScreenMap::uScreenMap() {
    setDrawMode(nDraw::MODE_DEFAULT);
    mpScreenMap = static_cast<rRenderTargetTexture*>(sResource::getInstance()->create(rRenderTargetTexture::DTI, "system\\filter\\XfTempSceneTexture", 1));
    mPriority = 0;
}

