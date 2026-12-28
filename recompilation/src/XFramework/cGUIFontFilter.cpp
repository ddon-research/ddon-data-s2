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

MtObject* cGUIFontFilter::MyDTI::newInstance() const {
    return nullptr;
}

void cGUIFontFilter::usage() {
}

cGUIFontFilter::~cGUIFontFilter() {
}

void cGUIFontFilter::updateDrawMTagDraw(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
    nGUI::MTAG::DRAW& dw = pMTag->draw;
    u16* pIndex = state.pIndex + dw.indexPos;
    u32 vertexPos = dw.vertexPos;
    u32 charNum = dw.charNum * getDrawCharCount();
    for (u32 i = 0; i < charNum; i++, vertexPos += 4) {
        *pIndex++ = vertexPos;
        if (i != 0) {
            *pIndex++ = vertexPos;
        }
        *pIndex++ = vertexPos + 1;
        *pIndex++ = vertexPos + 2;
        *pIndex++ = vertexPos + 3;
        if (i + 1 < charNum) {
            *pIndex++ = vertexPos + 3;
        }
    }
    dw.indexNum = charNum * 6 - 2;
}

MtObject* cGUIFontFilterShadow::MyDTI::newInstance() const {
    // workaround
    return new (cGUIFontFilterShadow::operator new(sizeof(cGUIFontFilterShadow), 16u)) cGUIFontFilterShadow;
}

void cGUIFontFilterShadow::usage() {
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

static auto ddon_emit_0x01bd6bd0 __attribute__((used)) = &cGUIFontFilterShadow::getDistance;

void cGUIFontFilterShadow::setDistance(u32 v) {
    mDistance = v;
    // workaround
    mPosition.x = static_cast<f32>(mDistance) * MtMath::cosI(static_cast<s32>(static_cast<f32>(mRotation) * (4096.0f / 360.0f)));
    mPosition.y = static_cast<f32>(mDistance) * MtMath::sinI(static_cast<s32>(static_cast<f32>(mRotation) * (4096.0f / 360.0f)));
}

static auto ddon_emit_0x01bd6c50 __attribute__((used)) = &cGUIFontFilterShadow::getRotation;

void cGUIFontFilterShadow::setRotation(u32 v) {
    mRotation = v;
    calcPosition();
}

MtColor cGUIFontFilterShadow::getColor() const {
    MtColor result;
    result.rgba = mColor.rgba;
    return result;
}

void cGUIFontFilterShadow::setColor(const MtColor& v) {
    mColor.rgba = v.rgba;
}

void cGUIFontFilterShadow::updateDrawMTagChar(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
    nGUI::MTAG::CHAR& ch = pMTag->ch;
    if (ch.pt == nullptr) {
        return;
    }
    rGUIFont::CHAR* pChar = static_cast<rGUIFont::CHAR*>(ch.pt);
    nDraw::Texture* pTexture = state.pFont->getTexture(pChar->textureIndex);
    nGUI::MTAG* pDrawMTag = state.searchDrawMTag(state.pDrawSearchTopMTag, pTexture);
    if (pDrawMTag == nullptr) {
        return;
    }
    MtColor baseColor = (pMTag->type == nGUI::MTAG::TYPE_ICON) ? state.iconColor : state.color;
    MtColor col(mColor.r, mColor.g, mColor.b, mColor.a * baseColor.a / 255);
    f32 axis = state.is3D ? -1.0f : 1.0f;
    f32 ratioW = 1.0f;
    f32 ratioH = 1.0f;
    if (state.fontWidth > 0.0f) {
        ratioW = ratioH = state.fontWidth / state.pFont->getFontSize();
    }
    f32 x = mPosition.x * ratioW;
    f32 y = mPosition.y * ratioH;
    nGUI::MTAG::DRAW& dw = pDrawMTag->draw;
    nGUI::VERTEX* pVertex = state.pVertex + dw.vertexPos + dw.vertexNum;
    u32 zbias = state.zbiasOffset;
    writeCharVertices(pVertex, ch.x + x, (ch.y + y) * axis, ch.x + ch.width + x, (ch.y + pMTag->height + y) * axis, zbias, col, *pChar);
    dw.charNum++;
    dw.vertexNum = dw.charNum * 4;
}

MtObject* cGUIFontFilterBorder::MyDTI::newInstance() const {
    // workaround
    return new (cGUIFontFilterBorder::operator new(sizeof(cGUIFontFilterBorder), 16u)) cGUIFontFilterBorder;
}

void cGUIFontFilterBorder::usage() {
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

static auto ddon_emit_0x01bd6d00 __attribute__((used)) = &cGUIFontFilterBorder::getType;

void cGUIFontFilterBorder::setType(cGUIFontFilterBorder::TYPE type) {
    mType = type;
}

s32 cGUIFontFilterBorder::getDistance() const {
    return static_cast<int>((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 16)) * 0x10000u) >> 20;
}

void cGUIFontFilterBorder::setDistance(s32 v) {
    mDistance = v;
}

MtColor cGUIFontFilterBorder::getColor() const {
    MtColor result;
    result.rgba = mColor.rgba;
    return result;
}

void cGUIFontFilterBorder::setColor(const MtColor& v) {
    mColor.rgba = v.rgba;
}

__attribute__((weak)) void cGUIFontFilterBorder::updateDrawMTagChar(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
    DDON_STUB("cGUIFontFilterBorder::updateDrawMTagChar")
    /* stub */
}

MtObject* cGUIFontFilterShading::MyDTI::newInstance() const {
    return new (16u) cGUIFontFilterShading;
}

cGUIFontFilterShading::~cGUIFontFilterShading() {
}

MtUI* cGUIFontFilterShading::createUI(MtProperty& prop) {
    return nullptr;
}

void cGUIFontFilterShading::createProperty(MtPropertyList& s) {
    createParamProperty(s);
}

void cGUIFontFilterShading::createParamProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_COLOR, "Color", reinterpret_cast<MT_MFUNC>(&::cGUIFontFilterShading::getColor), reinterpret_cast<MT_MFUNC>(&::cGUIFontFilterShading::setColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MtColor cGUIFontFilterShading::getColor() const {
    MtColor result;
    result.rgba = mColor.rgba;
    return result;
}

void cGUIFontFilterShading::setColor(const MtColor& v) {
    mColor.rgba = v.rgba;
}

void cGUIFontFilterShading::updateDrawMTagChar(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
}

MtObject* cGUIFontFilterGradationOverlay::MyDTI::newInstance() const {
    return new (16u) cGUIFontFilterGradationOverlay;
}

void cGUIFontFilterGradationOverlay::usage() {
}

cGUIFontFilterGradationOverlay::~cGUIFontFilterGradationOverlay() {
    if (mpTexture == nullptr) {
        return;
    }
    mpTexture->release();
    mpTexture = nullptr;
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

void cGUIFontFilterGradationOverlay::updateDrawMTagChar(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
    nGUI::MTAG::CHAR& ch = pMTag->ch;
    if (ch.pt == nullptr) {
        return;
    }
    rGUIFont::CHAR* pChar = static_cast<rGUIFont::CHAR*>(ch.pt);
    nDraw::Texture* pTexture = state.pFont->getTexture(pChar->textureIndex);
    nGUI::MTAG* pDrawMTag = state.searchDrawMTag(state.pDrawSearchTopMTag, pTexture);
    if (pDrawMTag == nullptr) {
        return;
    }
    MtColor col = (pMTag->type == nGUI::MTAG::TYPE_ICON) ? state.iconColor : state.color;
    f32 axis = state.is3D ? -1.0f : 1.0f;
    nGUI::MTAG::DRAW& dw = pDrawMTag->draw;
    nGUI::VERTEX* pVertex = state.pVertex + dw.vertexPos + dw.vertexNum;
    u32 zbias = state.zbiasOffset;
    writeCharVertices(pVertex, ch.x, ch.y * axis, ch.x + ch.width, (ch.y + pMTag->height) * axis, zbias, col, *pChar);
    dw.charNum++;
    dw.vertexNum = dw.charNum * 4;
}

void cGUIFontFilterGradationOverlay::updateDrawMTagLine(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
    nGUI::MTAG* pMTagLine = pMTag->ffLine.pLine;
    nGUI::MTAG::FFLINE& ffLine = pMTag->ffLine;
    f32 lineHeight = pMTagLine->height < 1.1920929e-07f ? 1.0f : 1.0f / pMTagLine->height;
    f32 axis = state.is3D ? -1.0f : 1.0f;
    ffLine.param[0] = 0.0f;
    ffLine.param[1] = 0.0f;
    ffLine.param[2] = axis * pMTagLine->line.y;
    ffLine.param[3] = lineHeight * axis;
}

void cGUIFontFilterGradationOverlay::beginDraw(nGUI::Draw& drawObj) {
    cDraw* pDraw = drawObj.getDraw();
    drawObj.setTechnique(2);
    pDraw->setTexture(0x996fe3c2u, mpTexture->getHandle());
}

void cGUIFontFilterGradationOverlay::endDraw(nGUI::Draw& drawObj) {
    drawObj.setTechnique(1);
}

void cGUIFontFilterGradationOverlay::executeDrawLine(nGUI::Draw& drawObj, nGUI::MTAG* pDrawMTag) {
    cDraw* pDraw = drawObj.getDraw();
    nDraw::ConstantTable* pct = pDraw->beginConstantBuffer(0x2d7u, false);
    if (pct != nullptr) {
        pct->setVectorF(0xc00u, pDrawMTag->ffLine.param);
        pDraw->endConstantBuffer(0x2d7u);
    }
}

MtObject* cGUIFontFilterTextureBlend::MyDTI::newInstance() const {
    return new (16u) cGUIFontFilterTextureBlend;
}

void cGUIFontFilterTextureBlend::usage() {
}

cGUIFontFilterTextureBlend::~cGUIFontFilterTextureBlend() {
    if (mpTexture == nullptr) {
        return;
    }
    mpTexture->release();
    mpTexture = nullptr;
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

static auto ddon_emit_0x01bd6e20 __attribute__((used)) = &cGUIFontFilterTextureBlend::getType;

void cGUIFontFilterTextureBlend::setType(u32 type) {
    mType = type;
}

static auto ddon_emit_0x01bd6e40 __attribute__((used)) = &cGUIFontFilterTextureBlend::getTexture;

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

void cGUIFontFilterTextureBlend::updateDrawMTagChar(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
    nGUI::MTAG::CHAR& ch = pMTag->ch;
    if (ch.pt == nullptr) {
        return;
    }
    rGUIFont::CHAR* pChar = static_cast<rGUIFont::CHAR*>(ch.pt);
    nDraw::Texture* pTexture = state.pFont->getTexture(pChar->textureIndex);
    nGUI::MTAG* pDrawMTag = state.searchDrawMTag(state.pDrawSearchTopMTag, pTexture);
    if (pDrawMTag == nullptr) {
        return;
    }
    MtColor col = (pMTag->type == nGUI::MTAG::TYPE_ICON) ? state.iconColor : state.color;
    f32 axis = state.is3D ? -1.0f : 1.0f;
    nGUI::MTAG::DRAW& dw = pDrawMTag->draw;
    nGUI::VERTEX* pVertex = state.pVertex + dw.vertexPos + dw.vertexNum;
    u32 zbias = state.zbiasOffset;
    writeCharVertices(pVertex, ch.x, ch.y * axis, ch.x + ch.width, (ch.y + pMTag->height) * axis, zbias, col, *pChar);
    dw.charNum++;
    dw.vertexNum = dw.charNum * 4;
}

void cGUIFontFilterTextureBlend::updateDrawMTagLine(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
    nGUI::MTAG* pMTagLine = pMTag->ffLine.pLine;
    nGUI::MTAG::FFLINE& ffLine = pMTag->ffLine;
    f32 axis = state.is3D ? -1.0f : 1.0f;
    switch (mType) {
        case TYPE_LINE:
            ffLine.param[0] = 0.0f;
            ffLine.param[1] = axis * pMTagLine->height;
            break;
        case TYPE_TEXTURE:
            ffLine.param[0] = 1.0f;
            ffLine.param[1] = 1.0f;
            ffLine.param[2] = mpTexture->getInvWidth();
            ffLine.param[3] = axis * mpTexture->getInvHeight();
            break;
    }
}

void cGUIFontFilterTextureBlend::beginDraw(nGUI::Draw& drawObj) {
    cDraw* pDraw = drawObj.getDraw();
    drawObj.setTechnique(2);
    pDraw->setTexture(0x996fe3c2u, mpTexture->getHandle());
}

void cGUIFontFilterTextureBlend::endDraw(nGUI::Draw& drawObj) {
    drawObj.setTechnique(1);
}

void cGUIFontFilterTextureBlend::executeDrawLine(nGUI::Draw& drawObj, nGUI::MTAG* pDrawMTag) {
    cDraw* pDraw = drawObj.getDraw();
    nDraw::ConstantTable* pct = pDraw->beginConstantBuffer(0x2d7u, false);
    if (pct != nullptr) {
        switch (mType) {
            case TYPE_LINE: {
                f32 param[4] = {
                    2.0f,
                    2.0f,
                    mpTexture->getInvWidth(),
                    drawObj.is3D() ? -mpTexture->getInvHeight() : mpTexture->getInvHeight(),
                };
                pct->setVectorF(0xc00u, param);
                pct->setVectorF(0x4c00u, pDrawMTag->ffLine.param);
                break;
            }
            case TYPE_TEXTURE:
                pct->setVectorF(0xc00u, pDrawMTag->ffLine.param);
                break;
        }
        pDraw->endConstantBuffer(0x2d7u);
    }
}

void cGUIFontFilter::calcBufferSize(nGUI::MTAG::DRAW& dw) {
    u32 t0 = dw.totalCharNum;
    u32 t1 = getDrawCharCount();
    dw.totalVertexNum = (t0 * t1) * 4u;
    dw.totalIndexNum = ((t0 * t1) * 6u) + 0xFFFEu;
}

bool cGUIFontFilter::isValid() const {
    return true;
}

void cGUIFontFilter::updateDrawMTagLine(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
}

void cGUIFontFilter::beginDraw(nGUI::Draw& drawObj) {
}

void cGUIFontFilter::endDraw(nGUI::Draw& drawObj) {
}

void cGUIFontFilter::executeDrawLine(nGUI::Draw& drawObj, nGUI::MTAG* pDrawMTag) {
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

const MtDTI& cGUIFontFilterShadow::getDTI() const {
    return cGUIFontFilterShadow::DTI;
}

const MtDTI& cGUIFontFilterBorder::getDTI() const {
    return cGUIFontFilterBorder::DTI;
}

u32 cGUIFontFilterBorder::getDrawCharCount() const {
    switch (mType) {
        case 0:
        {
            return 4;
        }
        case 1:
        {
            return 4;
        }
        case 2:
        {
            return 8;
        }
        case 3:
        {
            return 8;
        }
        default:
        {
            return 0;
        }
    }
}

const MtDTI& cGUIFontFilterShading::getDTI() const {
    return cGUIFontFilterShading::DTI;
}

const MtDTI& cGUIFontFilterGradationOverlay::getDTI() const {
    return cGUIFontFilterGradationOverlay::DTI;
}

bool cGUIFontFilterGradationOverlay::isValid() const {
    return mpTexture != nullptr;
}

bool cGUIFontFilterGradationOverlay::isDrawFont() const {
    return mpTexture == nullptr;
}

bool cGUIFontFilterGradationOverlay::isChangeLine() const {
    return true;
}

const MtDTI& cGUIFontFilterTextureBlend::getDTI() const {
    return cGUIFontFilterTextureBlend::DTI;
}

bool cGUIFontFilterTextureBlend::isValid() const {
    return mpTexture != nullptr;
}

bool cGUIFontFilterTextureBlend::isDrawFont() const {
    return mpTexture == nullptr;
}

bool cGUIFontFilterTextureBlend::isChangeLine() const {
    return true;
}

inline cGUIFontFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIFontFilter::MyDTI cGUIFontFilter::DTI("cGUIFontFilter", &::MtObject::DTI, 16ul, 0u, 1u);

inline cGUIFontFilterShadow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIFontFilterShadow::MyDTI cGUIFontFilterShadow::DTI("cGUIFontFilterShadow", &::cGUIFontFilter::DTI, 32ul, 0u, 0u);

inline cGUIFontFilterBorder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIFontFilterBorder::MyDTI cGUIFontFilterBorder::DTI("cGUIFontFilterBorder", &::cGUIFontFilter::DTI, 24ul, 0u, 0u);

inline cGUIFontFilterShading::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIFontFilterShading::MyDTI cGUIFontFilterShading::DTI("cGUIFontFilterShading", &::cGUIFontFilter::DTI, 24ul, 0u, 0u);

inline cGUIFontFilterGradationOverlay::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIFontFilterGradationOverlay::MyDTI cGUIFontFilterGradationOverlay::DTI("cGUIFontFilterGradationOverlay", &::cGUIFontFilter::DTI, 24ul, 0u, 0u);

inline cGUIFontFilterTextureBlend::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIFontFilterTextureBlend::MyDTI cGUIFontFilterTextureBlend::DTI("cGUIFontFilterTextureBlend", &::cGUIFontFilter::DTI, 32ul, 0u, 0u);

inline cGUIFontFilterBorder::cGUIFontFilterBorder() {
    mType = TYPE_0;
    mDistance = 1;
    mColor.rgba = MtColor::Black.rgba;
}

inline void* cGUIFontFilterBorder::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cGUIFontFilterBorder::DTI)->memAlloc(sz, align, ::cGUIFontFilterBorder::DTI.getID());
}

inline cGUIFontFilterShading::cGUIFontFilterShading() {
    mColor = MtColor::Black;
}

inline void* cGUIFontFilterShading::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::cGUIFontFilterShading::DTI.::MtDTI::getID());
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

