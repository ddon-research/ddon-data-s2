// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cGUIFontFilter.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "nDrawConstantTable.h"
#include "nDrawResource.h"
#include "nDrawTexture.h"
#include "nGUI.h"
#include "nGUIDraw.h"
#include "rGUIFont.h"
#include "rTexture.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cGUIFontFilterGradationOverlay::~cGUIFontFilterGradationOverlay() {
    if (mpTexture == nullptr) {
        return;
    }
    mpTexture->release();
    mpTexture = nullptr;
}

cGUIFontFilterTextureBlend::~cGUIFontFilterTextureBlend() {
    if (mpTexture == nullptr) {
        return;
    }
    mpTexture->release();
    mpTexture = nullptr;
}

__attribute__((weak)) void cGUIFontFilter::usage() {
}

cGUIFontFilter::~cGUIFontFilter() {
}

void cGUIFontFilter::calcBufferSize(nGUI::MTAG::DRAW& dw) {
    // Approximate from the ELF
    u32 t0 = dw.totalCharNum;
    u32 t1 = getDrawCharCount();
    dw.totalVertexNum = (t0 * t1) * 4u;
    dw.totalIndexNum = ((t0 * t1) * 6u) + 0xFFFEu;
}

bool cGUIFontFilter::isValid() const {
    return true;
}

__attribute__((weak)) void cGUIFontFilter::updateDrawMTagDraw(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
    DDON_STUB("cGUIFontFilter::updateDrawMTagDraw")
    /* stub */
}

__attribute__((weak)) void cGUIFontFilter::updateDrawMTagLine(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
}

__attribute__((weak)) void cGUIFontFilter::beginDraw(nGUI::Draw& drawObj) {
}

__attribute__((weak)) void cGUIFontFilter::endDraw(nGUI::Draw& drawObj) {
}

__attribute__((weak)) void cGUIFontFilter::executeDrawLine(nGUI::Draw& drawObj, nGUI::MTAG* pDrawMTag) {
}

bool cGUIFontFilter::isDrawFont() const {
    return true;
}

bool cGUIFontFilter::isChangeLine() const {
    return false;
}

u32 cGUIFontFilter::getDrawCharCount() const {
    return 1;
}

inline cGUIFontFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIFontFilter::MyDTI cGUIFontFilter::DTI("cGUIFontFilter", &::MtObject::DTI, 16ul, 0u, 1u);

MtObject* cGUIFontFilter::MyDTI::newInstance() const {
    return nullptr;
}

__attribute__((weak)) void cGUIFontFilterBorder::usage() {
}

const MtDTI& cGUIFontFilterBorder::getDTI() const {
    return cGUIFontFilterBorder::DTI;
}

cGUIFontFilterBorder::~cGUIFontFilterBorder() {
}

MtUI* cGUIFontFilterBorder::createUI(MtProperty& prop) {
    return nullptr;
}

void cGUIFontFilterBorder::createProperty(MtPropertyList& s) {
    createParamProperty(s);
}

void cGUIFontFilterBorder::createParamProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Type", reinterpret_cast<MT_MFUNC>(&::cGUIFontFilterBorder::getType), reinterpret_cast<MT_MFUNC>(&::cGUIFontFilterBorder::setType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "Distance", reinterpret_cast<MT_MFUNC>(&::cGUIFontFilterBorder::getDistance), reinterpret_cast<MT_MFUNC>(&::cGUIFontFilterBorder::setDistance), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_COLOR, "Color", reinterpret_cast<MT_MFUNC>(&::cGUIFontFilterBorder::getColor), reinterpret_cast<MT_MFUNC>(&::cGUIFontFilterBorder::setColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

__attribute__((weak)) void cGUIFontFilterBorder::updateDrawMTagChar(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
    DDON_STUB("cGUIFontFilterBorder::updateDrawMTagChar")
    /* stub */
}

static auto ddon_emit_0x01bd6d00 __attribute__((used)) = &cGUIFontFilterBorder::getType;

s32 cGUIFontFilterBorder::getDistance() const {
    // Approximate from the ELF
    return static_cast<int>((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 16)) * 0x10000u) >> 20;
}

MtColor cGUIFontFilterBorder::getColor() const {
    MtColor result;
    result.rgba = mColor.rgba;
    return result;
}

__attribute__((weak)) u32 cGUIFontFilterBorder::getDrawCharCount() const {
    DDON_STUB("cGUIFontFilterBorder::getDrawCharCount")
    return {};
}

void cGUIFontFilterBorder::setType(cGUIFontFilterBorder::TYPE type) {
    mType = type;
}

void cGUIFontFilterBorder::setDistance(s32 v) {
    mDistance = v;
}

void cGUIFontFilterBorder::setColor(const MtColor& v) {
    mColor.rgba = v.rgba;
}

inline cGUIFontFilterBorder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIFontFilterBorder::MyDTI cGUIFontFilterBorder::DTI("cGUIFontFilterBorder", &::cGUIFontFilter::DTI, 24ul, 0u, 0u);

__attribute__((weak)) MtObject* cGUIFontFilterBorder::MyDTI::newInstance() const {
    // workaround
    return new (cGUIFontFilterBorder::operator new(sizeof(cGUIFontFilterBorder), 16u)) cGUIFontFilterBorder;
}

__attribute__((weak)) void cGUIFontFilterGradationOverlay::usage() {
}

const MtDTI& cGUIFontFilterGradationOverlay::getDTI() const {
    return cGUIFontFilterGradationOverlay::DTI;
}

MtUI* cGUIFontFilterGradationOverlay::createUI(MtProperty& prop) {
    return nullptr;
}

void cGUIFontFilterGradationOverlay::createProperty(MtPropertyList& s) {
    createParamProperty(s);
}

void cGUIFontFilterGradationOverlay::createParamProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "Texture", "resource", reinterpret_cast<MT_MFUNC>(&::cGUIFontFilterGradationOverlay::getTexture), reinterpret_cast<MT_MFUNC>(&::cGUIFontFilterGradationOverlay::setTexture), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

bool cGUIFontFilterGradationOverlay::isValid() const {
    return mpTexture != nullptr;
}

__attribute__((weak)) void cGUIFontFilterGradationOverlay::updateDrawMTagChar(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
    DDON_STUB("cGUIFontFilterGradationOverlay::updateDrawMTagChar")
    /* stub */
}

__attribute__((weak)) void cGUIFontFilterGradationOverlay::updateDrawMTagLine(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
    DDON_STUB("cGUIFontFilterGradationOverlay::updateDrawMTagLine")
    /* stub */
}

__attribute__((weak)) void cGUIFontFilterGradationOverlay::beginDraw(nGUI::Draw& drawObj) {
    DDON_STUB("cGUIFontFilterGradationOverlay::beginDraw")
    /* stub */
}

__attribute__((weak)) void cGUIFontFilterGradationOverlay::endDraw(nGUI::Draw& drawObj) {
    DDON_STUB("cGUIFontFilterGradationOverlay::endDraw")
    /* stub */
}

__attribute__((weak)) void cGUIFontFilterGradationOverlay::executeDrawLine(nGUI::Draw& drawObj, nGUI::MTAG* pDrawMTag) {
    DDON_STUB("cGUIFontFilterGradationOverlay::executeDrawLine")
    /* stub */
}

bool cGUIFontFilterGradationOverlay::isDrawFont() const {
    return mpTexture == nullptr;
}

bool cGUIFontFilterGradationOverlay::isChangeLine() const {
    return true;
}

static auto ddon_emit_0x01bd6db0 __attribute__((used)) = &cGUIFontFilterGradationOverlay::getTexture;

void cGUIFontFilterGradationOverlay::setTexture(rTexture* pTexture) {
    if (pTexture == mpTexture) {
        return;
    }
    if (mpTexture != nullptr) {
        mpTexture->release();
        mpTexture = nullptr;
    }
    mpTexture = pTexture;
    if (pTexture == nullptr) {
        return;
    }
    pTexture->addRef();
}

inline cGUIFontFilterGradationOverlay::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIFontFilterGradationOverlay::MyDTI cGUIFontFilterGradationOverlay::DTI("cGUIFontFilterGradationOverlay", &::cGUIFontFilter::DTI, 24ul, 0u, 0u);

MtObject* cGUIFontFilterGradationOverlay::MyDTI::newInstance() const {
    return new (16u) cGUIFontFilterGradationOverlay;
}

__attribute__((weak)) void cGUIFontFilterShadow::usage() {
}

const MtDTI& cGUIFontFilterShadow::getDTI() const {
    return cGUIFontFilterShadow::DTI;
}

cGUIFontFilterShadow::~cGUIFontFilterShadow() {
}

MtUI* cGUIFontFilterShadow::createUI(MtProperty& prop) {
    return nullptr;
}

void cGUIFontFilterShadow::createProperty(MtPropertyList& s) {
    createParamProperty(s);
}

void cGUIFontFilterShadow::createParamProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Distance", reinterpret_cast<MT_MFUNC>(&::cGUIFontFilterShadow::getDistance), reinterpret_cast<MT_MFUNC>(&::cGUIFontFilterShadow::setDistance), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Rotation", reinterpret_cast<MT_MFUNC>(&::cGUIFontFilterShadow::getRotation), reinterpret_cast<MT_MFUNC>(&::cGUIFontFilterShadow::setRotation), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_COLOR, "Color", reinterpret_cast<MT_MFUNC>(&::cGUIFontFilterShadow::getColor), reinterpret_cast<MT_MFUNC>(&::cGUIFontFilterShadow::setColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

__attribute__((weak)) void cGUIFontFilterShadow::updateDrawMTagChar(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
    DDON_STUB("cGUIFontFilterShadow::updateDrawMTagChar")
    /* stub */
}

static auto ddon_emit_0x01bd6bd0 __attribute__((used)) = &cGUIFontFilterShadow::getDistance;

static auto ddon_emit_0x01bd6c50 __attribute__((used)) = &cGUIFontFilterShadow::getRotation;

MtColor cGUIFontFilterShadow::getColor() const {
    MtColor result;
    result.rgba = mColor.rgba;
    return result;
}

__attribute__((weak)) void cGUIFontFilterShadow::setDistance(u32 v) {
    mDistance = v;
    // workaround
    mPosition.x = static_cast<f32>(mDistance) * MtMath::cosI(static_cast<s32>(static_cast<f32>(mRotation) * (4096.0f / 360.0f)));
    mPosition.y = static_cast<f32>(mDistance) * MtMath::sinI(static_cast<s32>(static_cast<f32>(mRotation) * (4096.0f / 360.0f)));
}

__attribute__((weak)) void cGUIFontFilterShadow::setRotation(u32 v) {
    mRotation = v;
    calcPosition();
}

void cGUIFontFilterShadow::setColor(const MtColor& v) {
    mColor.rgba = v.rgba;
}

inline cGUIFontFilterShadow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIFontFilterShadow::MyDTI cGUIFontFilterShadow::DTI("cGUIFontFilterShadow", &::cGUIFontFilter::DTI, 32ul, 0u, 0u);

__attribute__((weak)) MtObject* cGUIFontFilterShadow::MyDTI::newInstance() const {
    // workaround
    return new (cGUIFontFilterShadow::operator new(sizeof(cGUIFontFilterShadow), 16u)) cGUIFontFilterShadow;
}

__attribute__((weak)) void cGUIFontFilterTextureBlend::usage() {
}

const MtDTI& cGUIFontFilterTextureBlend::getDTI() const {
    return cGUIFontFilterTextureBlend::DTI;
}

MtUI* cGUIFontFilterTextureBlend::createUI(MtProperty& prop) {
    return nullptr;
}

void cGUIFontFilterTextureBlend::createProperty(MtPropertyList& s) {
    createParamProperty(s);
}

void cGUIFontFilterTextureBlend::createParamProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Type", reinterpret_cast<MT_MFUNC>(&::cGUIFontFilterTextureBlend::getType), reinterpret_cast<MT_MFUNC>(&::cGUIFontFilterTextureBlend::setType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "Texture", "resource", reinterpret_cast<MT_MFUNC>(&::cGUIFontFilterTextureBlend::getTexture), reinterpret_cast<MT_MFUNC>(&::cGUIFontFilterTextureBlend::setTexture), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

bool cGUIFontFilterTextureBlend::isValid() const {
    return mpTexture != nullptr;
}

__attribute__((weak)) void cGUIFontFilterTextureBlend::updateDrawMTagChar(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
    DDON_STUB("cGUIFontFilterTextureBlend::updateDrawMTagChar")
    /* stub */
}

__attribute__((weak)) void cGUIFontFilterTextureBlend::updateDrawMTagLine(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
    DDON_STUB("cGUIFontFilterTextureBlend::updateDrawMTagLine")
    /* stub */
}

__attribute__((weak)) void cGUIFontFilterTextureBlend::beginDraw(nGUI::Draw& drawObj) {
    DDON_STUB("cGUIFontFilterTextureBlend::beginDraw")
    /* stub */
}

__attribute__((weak)) void cGUIFontFilterTextureBlend::endDraw(nGUI::Draw& drawObj) {
    DDON_STUB("cGUIFontFilterTextureBlend::endDraw")
    /* stub */
}

__attribute__((weak)) void cGUIFontFilterTextureBlend::executeDrawLine(nGUI::Draw& drawObj, nGUI::MTAG* pDrawMTag) {
    DDON_STUB("cGUIFontFilterTextureBlend::executeDrawLine")
    /* stub */
}

bool cGUIFontFilterTextureBlend::isDrawFont() const {
    return mpTexture == nullptr;
}

bool cGUIFontFilterTextureBlend::isChangeLine() const {
    return true;
}

static auto ddon_emit_0x01bd6e20 __attribute__((used)) = &cGUIFontFilterTextureBlend::getType;

static auto ddon_emit_0x01bd6e40 __attribute__((used)) = &cGUIFontFilterTextureBlend::getTexture;

void cGUIFontFilterTextureBlend::setType(u32 type) {
    mType = type;
}

void cGUIFontFilterTextureBlend::setTexture(rTexture* pTexture) {
    if (pTexture == mpTexture) {
        return;
    }
    if (mpTexture != nullptr) {
        mpTexture->release();
        mpTexture = nullptr;
    }
    mpTexture = pTexture;
    if (pTexture == nullptr) {
        return;
    }
    pTexture->addRef();
}

inline cGUIFontFilterTextureBlend::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIFontFilterTextureBlend::MyDTI cGUIFontFilterTextureBlend::DTI("cGUIFontFilterTextureBlend", &::cGUIFontFilter::DTI, 32ul, 0u, 0u);

MtObject* cGUIFontFilterTextureBlend::MyDTI::newInstance() const {
    return new (16u) cGUIFontFilterTextureBlend;
}

inline cGUIFontFilterBorder::cGUIFontFilterBorder() {
    mType = TYPE_0;
    mDistance = 1;
    mColor.rgba = MtColor::Black.rgba;
}

inline void* cGUIFontFilterBorder::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cGUIFontFilterBorder::DTI)->memAlloc(sz, align, ::cGUIFontFilterBorder::DTI.getID());
}

inline cGUIFontFilterShadow::cGUIFontFilterShadow() {
    mDistance = 5;
    mRotation = 45;
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mColor.rgba = MtColor::Black.rgba;
    calcPosition();
}

inline void* cGUIFontFilterShadow::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cGUIFontFilterShadow::DTI)->memAlloc(sz, align, ::cGUIFontFilterShadow::DTI.getID());
}

