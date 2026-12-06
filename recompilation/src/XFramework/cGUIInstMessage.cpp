// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cGUIInstMessage.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtString.h"
#include "cDraw.h"
#include "cGUIFontFilter.h"
#include "cGUIInstance.h"
#include "cGUIMessageAnalyzer.h"
#include "nDrawResource.h"
#include "nDrawTexture.h"
#include "nGUI.h"
#include "nGUIDraw.h"
#include "rGUI.h"
#include "rGUIFont.h"
#include "rGUIMessage.h"
#include "sGUI.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cGUIInstMessage::getDTI() const {
    return cGUIInstMessage::DTI;
}

cGUIInstMessage::~cGUIInstMessage() {
    (sGUI::mpInstance)->sGUI::freeMTAGList(mpMTag);
    clearDrawMTag();
    mpMTag = nullptr;
    mMsgWidth = 0.0f;
    mMsgHeight = 0.0f;
}

MtUI* cGUIInstMessage::createUI(MtProperty& prop) {
    return this->cGUIInstNull::createUI(prop);
}

__attribute__((weak)) void cGUIInstMessage::createProperty(MtPropertyList& s) {
    DDON_STUB("cGUIInstMessage::createProperty")
    /* stub */
}

void cGUIInstMessage::setAutoWrap(u32 wrapMode) {
    mAutoWrap = wrapMode;
}

static auto ddon_emit_0x01b71f60 __attribute__((used)) = &cGUIInstMessage::getAutoWrap;

void cGUIInstMessage::setAutoScale(bool e) {
    mMsgAttr = !e ? (mMsgAttr & 0xFFFFFFFEu) : (mMsgAttr | 1u);
}

bool cGUIInstMessage::isAutoScale() const {
    // Approximate from the ELF
    return static_cast<bool>(mMsgAttr & 1u);
}

void cGUIInstMessage::setMonospace(bool e) {
    mMsgAttr = !e ? (mMsgAttr & 0xFFFFFFFDu) : (mMsgAttr | 2u);
}

bool cGUIInstMessage::isMonospace() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 320)) & 2) >> 1);
}

void cGUIInstMessage::setUseRuby(bool e) {
    mMsgAttr = !e ? (mMsgAttr & 0xFFFFFFFBu) : (mMsgAttr | 4u);
}

bool cGUIInstMessage::isUseRuby() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 320)) & 4) >> 2);
}

void cGUIInstMessage::setBillboard(u32 type) {
    // Approximate from the ELF
    if (((static_cast<unsigned int>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 328)) >> 20) & 15u) == type) {
        return;
    }
    mBillboard = type;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b71ea0 __attribute__((used)) = &cGUIInstMessage::getBillboard;

void cGUIInstMessage::setFontSlot(u32 slot) {
    mFontSlot = slot;
}

static auto ddon_emit_0x01b71ee0 __attribute__((used)) = &cGUIInstMessage::getFontSlot;

static auto ddon_emit_0x01b71f00 __attribute__((used)) = &cGUIInstMessage::setFontFilter0;

static auto ddon_emit_0x01b71ef0 __attribute__((used)) = &cGUIInstMessage::getFontFilter0;

static auto ddon_emit_0x01b71f30 __attribute__((used)) = &cGUIInstMessage::setFontFilter1;

static auto ddon_emit_0x01b71f20 __attribute__((used)) = &cGUIInstMessage::getFontFilter1;

void cGUIInstMessage::setLayout(u32 layout) {
    mLayout = layout;
}

static auto ddon_emit_0x01b71fc0 __attribute__((used)) = &cGUIInstMessage::getLayout;

void cGUIInstMessage::setLetterHAlign(u32 letterHAlign) {
    mLetterHAlign = letterHAlign;
}

static auto ddon_emit_0x01b71fd0 __attribute__((used)) = &cGUIInstMessage::getLetterHAlign;

void cGUIInstMessage::setLetterVAlign(u32 letterVAlign) {
    mLetterVAlign = letterVAlign;
}

static auto ddon_emit_0x01b71fe0 __attribute__((used)) = &cGUIInstMessage::getLetterVAlign;

void cGUIInstMessage::setLineSpace(s32 space) {
    mLineSpace = space;
}

s32 cGUIInstMessage::getLineSpace() const {
    // Approximate from the ELF
    return static_cast<short>(*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 332));
}

void cGUIInstMessage::setLetterSpace(s32 space) {
    mLetterSpace = space;
}

__attribute__((weak)) s32 cGUIInstMessage::getLetterSpace() const {
    DDON_STUB("cGUIInstMessage::getLetterSpace")
    return {};
}

__attribute__((weak)) void cGUIInstMessage::setMessageId(u32 id) {
    DDON_STUB("cGUIInstMessage::setMessageId")
    /* stub */
}

static auto ddon_emit_0x01b72050 __attribute__((used)) = &cGUIInstMessage::getMessageId;

__attribute__((weak)) void cGUIInstMessage::setMessageIndexName(const MtString& name) {
    DDON_STUB("cGUIInstMessage::setMessageIndexName")
    /* stub */
}

static auto ddon_emit_0x01b72060 __attribute__((used)) = &cGUIInstMessage::getMessageIndexName;

void cGUIInstMessage::setFontSize(const MtSize& size) {
    if (size.wh == mFontSize.wh) {
        return;
    }
    mFontSize.w = static_cast<s32>(static_cast<unsigned int>(size.wh));
    mFontSize.h = size.h;
    mMsgAttr = mMsgAttr | 0x10000u;
}

MtSize cGUIInstMessage::getFontSize() const {
    MtSize result;
    result.wh = mFontSize.wh;
    return result;
}

__attribute__((weak)) void cGUIInstMessage::setSize(const MtFloat2& size) {
    DDON_STUB("cGUIInstMessage::setSize")
    /* stub */
}

static auto ddon_emit_0x01b72040 __attribute__((used)) = &cGUIInstMessage::getSize;

void cGUIInstMessage::setColor(const MtColor& color) {
    if (color.rgba != mColor.rgba) {
        mColor.rgba = color.rgba;
        setUpdateDraw();
    }
}

MtColor cGUIInstMessage::getColor() const {
    MtColor result;
    result.rgba = mColor.rgba;
    return result;
}

__attribute__((weak)) void cGUIInstMessage::setAlpha(u8 alpha) {
    DDON_STUB("cGUIInstMessage::setAlpha")
    /* stub */
}

u8 cGUIInstMessage::getAlpha() const {
    // Approximate from the ELF
    return *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 255);
}

void cGUIInstMessage::setRGB(const MtColor& rgb) {
    // Approximate from the ELF
    u32 t0 = mColor.rgba;
    const u32 t1 = rgb.rgba;
    if (((t0 ^ t1) & 0xFFFFFFu) == 0) {
        return;
    }
    mColor.rgba = static_cast<u32>(static_cast<unsigned long>(t0 & 0xFFFFFF00u) | static_cast<unsigned long>(static_cast<unsigned char>(t1)));
    const u32 t2 = rgb.rgba;
    mColor.rgba = static_cast<u32>(static_cast<unsigned long>(t2 & 0xFF00u) | ((static_cast<unsigned long>(t0 & 0xFFFFFF00u) | static_cast<unsigned long>(static_cast<unsigned char>(t1))) & 0xFFFF00FFul));
    mColor.rgba = static_cast<u32>(static_cast<unsigned long>(rgb.rgba & 0xFF0000u) | ((static_cast<unsigned long>(t2 & 0xFF00u) | ((static_cast<unsigned long>(t0 & 0xFFFFFF00u) | static_cast<unsigned long>(static_cast<unsigned char>(t1))) & 0xFFFF00FFul)) & 0xFF00FFFFul));
    setUpdateDraw();
}

MtColor cGUIInstMessage::getRGB() const {
    MtColor result;
    result.rgba = mColor.rgba;
    return result;
}

__attribute__((weak)) void cGUIInstMessage::setSamplerState(u32 state) {
    DDON_STUB("cGUIInstMessage::setSamplerState")
    /* stub */
}

static auto ddon_emit_0x01b71f50 __attribute__((used)) = &cGUIInstMessage::getSamplerState;

static auto ddon_emit_0x01b72000 __attribute__((used)) = &cGUIInstMessage::setIconColorType;

__attribute__((weak)) u32 cGUIInstMessage::getIconColorType() const {
    DDON_STUB("cGUIInstMessage::getIconColorType")
    return {};
}

void cGUIInstMessage::setMessage(MT_CTSTR msg, u32 length) {
    analyzeMessage(msg, length, -1);
}

rGUIFont* cGUIInstMessage::getFont(u32 index) const {
    rGUI* pResource = mpResource;
    if (pResource != nullptr) {
        if (((sGUI::mpInstance)->mAttr & 2u) != 0) {
            return (sGUI::mpInstance)->sGUI::getFont(index);
        } else {
            nGUI::FONT* pFONT = pResource->getFontFromId(index);
            if (pFONT != nullptr) {
                return pFONT->pFont;
            } else {
                return nullptr;
            }
        }
    } else {
        return (sGUI::mpInstance)->sGUI::getFont(index);
    }
}

void cGUIInstMessage::play(f32 delta) {
    if ((mMsgAttr & 0x10000u) == 0) {
        return;
    }
    recalcFontSize();
    mMsgAttr = mMsgAttr & 0xFFFEFFFFu;
}

__attribute__((weak)) void cGUIInstMessage::draw(nGUI::Draw& drawObj) {
    DDON_STUB("cGUIInstMessage::draw")
    /* stub */
}

__attribute__((weak)) bool cGUIInstMessage::checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay, const MtMatrix* const pInvViewMat) const {
    DDON_STUB("cGUIInstMessage::checkHit")
    return {};
}

void cGUIInstMessage::invisible() {
    if ((mAttr & 64u) == 0) {
        return;
    }
    clearMessage();
}

void cGUIInstMessage::analyzeMessage(MT_CTSTR msg, u32 length, s32 pageIndex) {
    clearMessage();
    if (msg == nullptr) {
        return;
    }
    cGUIMessageAnalyzer analyzer(this, pageIndex);
    mpMTag = analyzer.analyze(msg, length);
    mMsgWidth = analyzer.mMsgWidth;
    mMsgHeight = analyzer.mMsgHeight;
}

__attribute__((weak)) void cGUIInstMessage::analyzeGenderMessage(MT_CTSTR msg, nGUI::GENDER speakerGender, nGUI::GENDER listenerGender, u32 length) {
    DDON_STUB("cGUIInstMessage::analyzeGenderMessage")
    /* stub */
}

void cGUIInstMessage::clearMessage() {
    (sGUI::mpInstance)->sGUI::freeMTAGList(mpMTag);
    clearDrawMTag();
    mpMTag = nullptr;
    mMsgWidth = 0.0f;
    mMsgHeight = 0.0f;
}

__attribute__((weak)) void cGUIInstMessage::clearDrawMTag() {
    (sGUI::mpInstance)->sGUI::freeVertexBuffer(mVertexObject);
    (sGUI::mpInstance)->sGUI::freeIndexBuffer(mIndexObject);
    (sGUI::mpInstance)->sGUI::freeMTAGList(mpDrawMTag);
    (sGUI::mpInstance)->sGUI::freeVertexBuffer(mFFVertexObject[0]);
    (sGUI::mpInstance)->sGUI::freeIndexBuffer(mFFIndexObject[0]);
    (sGUI::mpInstance)->sGUI::freeMTAGList(mpFFDrawMTag[0]);
    (sGUI::mpInstance)->sGUI::freeVertexBuffer(mFFVertexObject[1]);
    (sGUI::mpInstance)->sGUI::freeIndexBuffer(mFFIndexObject[1]);
    (sGUI::mpInstance)->sGUI::freeMTAGList(mpFFDrawMTag[1]);
    mMsgAttr = mMsgAttr & 0xFFFDFFFFu;
}

void cGUIInstMessage::recalcFontSize() {
    if (mpMTag == nullptr) {
        return;
    }
    cGUIMessageAnalyzer analyzer(this, -1);
    analyzer.recalcFontSize(mpMTag);
    setUpdateDraw();
}

__attribute__((weak)) void cGUIInstMessage::setUpdateDraw() {
    DDON_STUB("cGUIInstMessage::setUpdateDraw")
    /* stub */
}

__attribute__((weak)) void cGUIInstMessage::checkFontFilter() {
    DDON_STUB("cGUIInstMessage::checkFontFilter")
    /* stub */
}

nGUI::MTAG* cGUIInstMessage::getDrawStartMTag() const {
    return mpMTag;
}

nGUI::MTAG* cGUIInstMessage::getDrawEndMTag() const {
    return nullptr;
}

bool cGUIInstMessage::isPageEnd() const {
    return false;
}

__attribute__((weak)) void cGUIInstMessage::createDrawMTagList(nGUI::MessageDrawState& state) {
    DDON_STUB("cGUIInstMessage::createDrawMTagList")
    /* stub */
}

__attribute__((weak)) void cGUIInstMessage::allocBuffer(nGUI::MessageDrawState& state) {
    DDON_STUB("cGUIInstMessage::allocBuffer")
    /* stub */
}

__attribute__((weak)) void cGUIInstMessage::updateDraw(nGUI::MessageDrawState& state) {
    DDON_STUB("cGUIInstMessage::updateDraw")
    /* stub */
}

__attribute__((weak)) void cGUIInstMessage::updateDrawMTagChar(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
    DDON_STUB("cGUIInstMessage::updateDrawMTagChar")
    /* stub */
}

__attribute__((weak)) void cGUIInstMessage::updateDrawMTagExtend(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
}

__attribute__((weak)) void cGUIInstMessage::executeDraw(nGUI::MessageDrawState& state, nGUI::Draw& drawObj) {
    DDON_STUB("cGUIInstMessage::executeDraw")
    /* stub */
}

__attribute__((weak)) void cGUIInstMessage::drawMTagExtend(nGUI::Draw& drawObj, nGUI::MTAG* pMTag) {
}

__attribute__((weak)) void cGUIInstMessage::calcBillboardMatrix2(MtMatrix& mat, const MtMatrix* invViewMat) const {
    DDON_STUB("cGUIInstMessage::calcBillboardMatrix2")
    /* stub */
}

__attribute__((weak)) MtAABB cGUIInstMessage::calcBoundingBox(const MtMatrix* invViewMat) const {
    DDON_STUB("cGUIInstMessage::calcBoundingBox")
    __builtin_unreachable();
}

inline cGUIInstMessage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIInstMessage::MyDTI cGUIInstMessage::DTI("cGUIInstMessage", &::cGUIInstNull::DTI, 480ul, 0u, 0u);

__attribute__((weak)) MtObject* cGUIInstMessage::MyDTI::newInstance() const {
    DDON_STUB("cGUIInstMessage::MyDTI::newInstance")
    return nullptr;
}

