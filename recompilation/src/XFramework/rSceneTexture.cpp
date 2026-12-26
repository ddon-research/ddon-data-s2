// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rSceneTexture.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSerializer.h"
#include "../MT/MtStream.h"
#include "nDrawResource.h"
#include "nDrawScene.h"
#include "rTexture.h"
#include "sRender.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void rSceneTexture::usage() {
}

const MtDTI& rSceneTexture::getDTI() const {
    return rSceneTexture::DTI;
}

void rSceneTexture::clear() {
    this->rTexture::clear();
    if (mpScene == nullptr) {
        return;
    }
    mpScene->release();
    mpScene = nullptr;
}

__attribute__((weak)) bool rSceneTexture::load(MtStream& in) {
    DDON_STUB("rSceneTexture::load")
    return {};
}

__attribute__((weak)) bool rSceneTexture::save(MtStream& out) {
    DDON_STUB("rSceneTexture::save")
    return {};
}

MtUI* rSceneTexture::createUI(MtProperty& prop) {
    return this->rTexture::createUI(prop);
}

MT_CTSTR rSceneTexture::getExt() const {
    return "stex";
}

void rSceneTexture::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mHDR", reinterpret_cast<s32*>(&mHDR), 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAntiAlias", reinterpret_cast<s32*>(&mAntiAlias), 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAttributes", &mAttributes, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWidth", &mWidth, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeight", &mHeight, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWidthRate", &mWidthRate, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeightRate", &mHeightRate, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mClearColor", &mClearColor, 1u, 0u);
    this->rTexture::createProperty(s);
}

rSceneTexture::~rSceneTexture() {
    this->rTexture::clear();
    if (mpScene == nullptr) {
        return;
    }
    mpScene->release();
    mpScene = nullptr;
}

__attribute__((weak)) void rSceneTexture::apply() {
    DDON_STUB("rSceneTexture::apply")
    /* stub */
}

inline rSceneTexture::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSceneTexture::MyDTI rSceneTexture::DTI("rSceneTexture", &::rTexture::DTI, 312ul, 0u, 0u);

__attribute__((weak)) MtObject* rSceneTexture::MyDTI::newInstance() const {
    DDON_STUB("rSceneTexture::MyDTI::newInstance")
    return nullptr;
}

