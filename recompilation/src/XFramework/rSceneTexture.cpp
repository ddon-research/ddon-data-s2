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

inline rSceneTexture::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSceneTexture::MyDTI rSceneTexture::DTI("rSceneTexture", &::rTexture::DTI, 312ul, 0u, 0u);

MtObject* rSceneTexture::MyDTI::newInstance() const {
    return new (16u) rSceneTexture;
}

void rSceneTexture::usage() {
}

rSceneTexture::~rSceneTexture() {
    this->rTexture::clear();
    if (mpScene == nullptr) {
        return;
    }
    mpScene->release();
    mpScene = nullptr;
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

MtUI* rSceneTexture::createUI(MtProperty& prop) {
    return this->rTexture::createUI(prop);
}

void rSceneTexture::clear() {
    this->rTexture::clear();
    if (mpScene == nullptr) {
        return;
    }
    mpScene->release();
    mpScene = nullptr;
}

bool rSceneTexture::load(MtStream& in) {
    MtSerializer sz(0x10000);
    bool result = false;
    if (sz.deserializeBinary(in, DATA_VERSION, this, MtSerializer::MODE_STATE) != nullptr) {
        if (mAttributes & 0x100) {
            mWidth = (static_cast<u32>(static_cast<f32>(sRender::getInstance()->getScreenSize().w) * mWidthRate) + 3) & ~3;
            mHeight = (static_cast<u32>(static_cast<f32>(sRender::getInstance()->getScreenSize().h) * mHeightRate) + 3) & ~3;
        }
        apply();
        result = true;
    }
    return result;
}

void rSceneTexture::apply() {
    createScene(mWidth, mHeight, mHDR, mAntiAlias, mAttributes, mClearColor);
}

bool rSceneTexture::save(MtStream& out) {
    if (mAttributes & 0x100) {
        mWidthRate = static_cast<f32>(mWidth) / static_cast<f32>(sRender::getInstance()->getScreenSize().w);
        mHeightRate = static_cast<f32>(mHeight) / static_cast<f32>(sRender::getInstance()->getScreenSize().h);
    }
    MtSerializer sz(0x10000);
    return sz.serializeBinary(out, DATA_VERSION, this, MtSerializer::MODE_STATE, &rSceneTexture::DTI);
}

const MtDTI& rSceneTexture::getDTI() const {
    return rSceneTexture::DTI;
}

MT_CTSTR rSceneTexture::getExt() const {
    return "stex";
}

inline void rSceneTexture::createScene(u32 w, u32 h, nDraw::HDR_TYPE hdr, nDraw::ANTIALIAS_TYPE aa, u32 attr, MtColor clearcolor) {
    if (mpScene != nullptr) {
        mpScene->release();
        mpScene = nullptr;
    }
    nDraw::SCENE_DESC desc;
    desc.width = w;
    desc.height = h;
    desc.hdr_type = hdr;
    desc.aa_type = aa;
    desc.scene_attr = attr;
    desc.clear_color = clearcolor;
    mpScene = new (16u) nDraw::Scene(desc);
    setHandle(mpScene->getTexture(nDraw::PASS_END));
    nDraw::Texture* ptex = mpScene->getTexture(nDraw::PASS_END);
    if (ptex != nullptr) {
        ptex->addRef();
    }
}

inline void* rSceneTexture::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::rSceneTexture::DTI.::MtDTI::getID());
}

inline rSceneTexture::rSceneTexture() {
    setAttribute(ATTR_NATIVE | ATTR_SAVEABLE);
    mpScene = nullptr;
    mHDR = nDraw::HDR_NONE;
    mAntiAlias = nDraw::ANTIALIAS_NONE;
    mAttributes = 0;
    mWidth = 1280;
    mHeight = 720;
    mWidthRate = 1.0f;
    mHeightRate = 1.0f;
    mClearColor = MtColor::Black;
}

