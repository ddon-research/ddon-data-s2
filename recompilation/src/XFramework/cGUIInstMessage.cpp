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
#include "uGUI.h"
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

void cGUIInstMessage::setMonospace(bool e) {
    mMsgAttr = !e ? (mMsgAttr & 0xFFFFFFFDu) : (mMsgAttr | 2u);
}

bool cGUIInstMessage::isMonospace() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 320)) & 2) >> 1);
}

void cGUIInstMessage::setUseRuby(bool e) {
    mMsgAttr = !e ? (mMsgAttr & 0xFFFFFFFBu) : (mMsgAttr | 4u);
}

bool cGUIInstMessage::isUseRuby() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 320)) & 4) >> 2);
}

void cGUIInstMessage::setBillboard(u32 type) {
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

static auto ddon_emit_0x01b71fa0 __attribute__((used)) = &cGUIInstMessage::getLineSpace;

void cGUIInstMessage::setLetterSpace(s32 space) {
    mLetterSpace = space;
}

static auto ddon_emit_0x01b71fb0 __attribute__((used)) = &cGUIInstMessage::getLetterSpace;

void cGUIInstMessage::setMessageId(u32 id) {
    if (mMessageId != id) {
        mMessageId = id;
        // workaround
        MT_CTSTR t0 = nullptr;
        setMessageIndexName(reinterpret_cast<const MtString&>(t0));
    }
}

static auto ddon_emit_0x01b72050 __attribute__((used)) = &cGUIInstMessage::getMessageId;

void cGUIInstMessage::setMessageIndexName(const MtString& name) {
    rGUIMessage* pResource = getMessageResource();
    if (pResource != nullptr) {
        const rGUIMessage::INDEX* pIndex = pResource->getIndex(name.ptr());
        if (pIndex != nullptr) {
            if (mpMessageIndexName == nullptr || strcmp(mpMessageIndexName, name.ptr()) != 0) {
                mpMessageIndexName = pIndex->pName;
                setMessage(pResource->getMessage(pIndex->index));
            }
        }
    }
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

static auto ddon_emit_0x01b72030 __attribute__((used)) = &cGUIInstMessage::getFontSize;

void cGUIInstMessage::setSize(const MtFloat2& size) {
    mSize = size;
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

void cGUIInstMessage::setAlpha(u8 alpha) {
    if (mColor.a != alpha) {
        mColor.a = alpha;
        setUpdateDraw();
    }
}

u8 cGUIInstMessage::getAlpha() const {
    return static_cast<u8>(mColor.a);
}

void cGUIInstMessage::setRGB(const MtColor& rgb) {
    u32 t0 = mColor.rgba;
    const u32 t1 = rgb.rgba;
    if (((t0 ^ t1) & 0xFFFFFFu) == 0) {
        return;
    }
    mColor.rgba = (t0 & 0xFFFFFF00u) | static_cast<unsigned char>(t1);
    const u32 t2 = rgb.rgba;
    mColor.rgba = (t2 & 0xFF00u) | (((t0 & 0xFFFFFF00u) | static_cast<unsigned char>(t1)) & 0xFFFF00FFu);
    mColor.rgba = (rgb.rgba & 0xFF0000u) | (((t2 & 0xFF00u) | (((t0 & 0xFFFFFF00u) | static_cast<unsigned char>(t1)) & 0xFFFF00FFu)) & 0xFF00FFFFu);
    setUpdateDraw();
}

MtColor cGUIInstMessage::getRGB() const {
    MtColor result;
    result.rgba = mColor.rgba;
    return result;
}

void cGUIInstMessage::setSamplerState(u32 state) {
    if (((static_cast<unsigned int>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 328)) >> 12) & 15u) != state) {
        mSamplerState = state;
        setUpdateDraw();
    }
}

static auto ddon_emit_0x01b71f50 __attribute__((used)) = &cGUIInstMessage::getSamplerState;

static auto ddon_emit_0x01b72000 __attribute__((used)) = &cGUIInstMessage::setIconColorType;

static auto ddon_emit_0x01b71ff0 __attribute__((used)) = &cGUIInstMessage::getIconColorType;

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

void cGUIInstMessage::analyzeGenderMessage(MT_CTSTR msg, nGUI::GENDER speakerGender, nGUI::GENDER listenerGender, u32 length) {
    clearMessage();
    if (msg == nullptr) {
        return;
    }
    cGUIMessageAnalyzer analyzer(this, -1);
    analyzer.mSpeakerGender = speakerGender;
    analyzer.mListenerGender = listenerGender;
    mpMTag = analyzer.analyze(msg, length);
    mMsgWidth = analyzer.mMsgWidth;
    mMsgHeight = analyzer.mMsgHeight;
}

void cGUIInstMessage::clearMessage() {
    (sGUI::mpInstance)->sGUI::freeMTAGList(mpMTag);
    clearDrawMTag();
    mpMTag = nullptr;
    mMsgWidth = 0.0f;
    mMsgHeight = 0.0f;
}

void cGUIInstMessage::clearDrawMTag() {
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

void cGUIInstMessage::setUpdateDraw() {
    mVertexObject.update = (sGUI::mpInstance)->mBufferBit;
    mFFVertexObject[0].update = (sGUI::mpInstance)->mBufferBit;
    mFFVertexObject[1].update = (sGUI::mpInstance)->mBufferBit;
}

void cGUIInstMessage::checkFontFilter() {
    mMsgAttr = mMsgAttr & 0xFFFBFFFFu;
    unsigned int v0_1 = mFontFilterId[0];
    cGUIFontFilter* pFontFilter;
    if ((mFontFilterId[0] & 0x1000000u) != 0) {
        pFontFilter = (sGUI::mpInstance)->sGUI::getFontFilter(v0_1 & 0xFEFFFFFFu);
    } else {
        rGUI* v0_2 = mpResource;
        if (v0_2 != nullptr) {
            pFontFilter = v0_2->getFontFilterFromId(v0_1);
        } else {
            goto region_10768b3;
        }
    }
    if (pFontFilter != nullptr) {
        if (!pFontFilter->isDrawFont()) {
            mMsgAttr = mMsgAttr | 0x40000u;
        }
    }
    region_10768b3:;
    unsigned int v3_3 = mFontFilterId[1];
    cGUIFontFilter* v4_0;
    if ((mFontFilterId[1] & 0x1000000u) != 0) {
        v4_0 = (sGUI::mpInstance)->sGUI::getFontFilter(v3_3 & 0xFEFFFFFFu);
    } else {
        rGUI* v3_4 = mpResource;
        if (v3_4 != nullptr) {
            v4_0 = v3_4->getFontFilterFromId(v3_3);
        } else {
            return;
        }
    }
    if (v4_0 != nullptr) {
        if (!v4_0->isDrawFont()) {
            mMsgAttr = mMsgAttr | 0x40000u;
        }
    }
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

void cGUIInstMessage::allocBuffer(nGUI::MessageDrawState& state) {
    u32 vertexCount = 0;
    u32 indexCount = 0;
    for (nGUI::MTAG* pMTag = *state.ppDrawMTagTop; pMTag != nullptr; pMTag = pMTag->pNext) {
        if (pMTag->type == nGUI::MTAG::TYPE_DRAW) {
            if (state.pFontFilter != nullptr) {
                state.pFontFilter->calcBufferSize(pMTag->draw);
            } else {
                pMTag->draw.totalVertexNum = pMTag->draw.totalCharNum * 4;
                pMTag->draw.totalIndexNum = pMTag->draw.totalCharNum * 6 - 2;
            }
            vertexCount += pMTag->draw.totalVertexNum;
            indexCount += pMTag->draw.totalIndexNum;
        }
    }
    u32 vertexSize = vertexCount * static_cast<u32>(sizeof(nGUI::VERTEX));
    if (vertexSize == 0) {
        return;
    }
    if (!sGUI::getInstance()->allocVertexBuffer(*state.pVertexObject, vertexSize)) {
        return;
    }
    u32 indexSize = indexCount * static_cast<u32>(sizeof(u16));
    if (indexSize == 0) {
        return;
    }
    if (!sGUI::getInstance()->allocIndexBuffer(*state.pIndexObject, indexSize)) {
        sGUI::getInstance()->freeVertexBuffer(*state.pVertexObject);
        return;
    }
    u32 vertexPos = 0;
    u32 indexPos = 0;
    for (nGUI::MTAG* pMTag = *state.ppDrawMTagTop; pMTag != nullptr; pMTag = pMTag->pNext) {
        if (pMTag->type == nGUI::MTAG::TYPE_DRAW) {
            pMTag->draw.vertexPos = vertexPos;
            vertexPos += pMTag->draw.totalVertexNum;
            pMTag->draw.indexPos = indexPos;
            indexPos += pMTag->draw.totalIndexNum;
        }
    }
}

void cGUIInstMessage::updateDraw(nGUI::MessageDrawState& state) {
    nGUI::MTAG* pMTag;
    for (pMTag = *state.ppDrawMTagTop; pMTag != nullptr; pMTag = pMTag->pNext) {
        switch (pMTag->type) {
        case nGUI::MTAG::TYPE_DRAW:
            pMTag->draw.charNum = 0;
            pMTag->draw.vertexNum = 0;
            pMTag->draw.indexNum = 0;
            break;
        case nGUI::MTAG::TYPE_EXTEND:
            pMTag->attr &= ~nGUI::MTAG::ATTR_DRAW;
            break;
        }
    }
    pMTag = state.pDrawStartMTag;
    state.pDrawSearchTopMTag = *state.ppDrawMTagTop;
    nGUI::MTAG* pEndMTag = state.pDrawEndMTag;
    bool pageEnd = state.pageEnd;
    bool end = false;
    while (pMTag != pEndMTag && !end) {
        switch (pMTag->type) {
        case nGUI::MTAG::TYPE_FONT:
            state.pFont = pMTag->font.pFont;
            break;
        case nGUI::MTAG::TYPE_COLOR:
            if (pMTag->attr & nGUI::MTAG::ATTR_POP_END) {
                state.setColor(mColor, mIconColorType);
            } else {
                state.setColor(pMTag->color.color, mIconColorType);
            }
            break;
        case nGUI::MTAG::TYPE_RGB:
            if (pMTag->attr & nGUI::MTAG::ATTR_POP_END) {
                state.setColor(mColor, mIconColorType);
            } else {
                state.setColor((state.color & 0xff000000) | (pMTag->rgb.color & 0xffffff), mIconColorType);
            }
            break;
        case nGUI::MTAG::TYPE_SIZE:
            state.fontWidth = pMTag->size.fw;
            state.fontHeight = pMTag->size.fh;
            break;
        case nGUI::MTAG::TYPE_CHAR:
        case nGUI::MTAG::TYPE_ICON:
            if (pMTag->attr & nGUI::MTAG::ATTR_DRAW) {
                if (state.pFontFilter == nullptr) {
                    updateDrawMTagChar(state, pMTag);
                } else {
                    if (pMTag->type == nGUI::MTAG::TYPE_ICON && !(sGUI::getInstance()->mAttr & sGUI::ATTR_USE_ICONFONTFILTER) && state.pFontFilter->isDrawFont()) {
                        break;
                    }
                    state.pFontFilter->updateDrawMTagChar(state, pMTag);
                }
            }
            break;
        case nGUI::MTAG::TYPE_EXTEND: {
            nGUI::MTAG* pExntedMTag = state.searchDrawExtendMTag(state.pDrawSearchTopMTag, pMTag);
            if (pExntedMTag != nullptr) {
                pExntedMTag->attr |= nGUI::MTAG::ATTR_DRAW;
            }
            updateDrawMTagExtend(state, pMTag);
            break;
        }
        case nGUI::MTAG::TYPE_PAGE:
            if (pageEnd && pMTag != getDrawStartMTag()) {
                end = true;
            }
            break;
        case nGUI::MTAG::TYPE_LINE:
            if (state.pFontFilter != nullptr && state.pFontFilter->isChangeLine()) {
                nGUI::MTAG* pLineMTag = state.searchDrawLineMTag(state.pDrawSearchTopMTag, pMTag);
                if (pLineMTag != nullptr) {
                    state.pDrawSearchTopMTag = pLineMTag;
                }
            }
            break;
        }
        pMTag = pMTag->pNext;
    }
    for (pMTag = *state.ppDrawMTagTop; pMTag != nullptr; pMTag = pMTag->pNext) {
        switch (pMTag->type) {
        case nGUI::MTAG::TYPE_DRAW:
            if (state.pFontFilter == nullptr) {
                nGUI::MTAG::DRAW& dw = pMTag->draw;
                u16* pIndex = state.pIndex + dw.indexPos;
                u32 vertexPos = dw.vertexPos;
                for (u32 i = 0; i < dw.charNum; i++) {
                    *pIndex++ = vertexPos;
                    if (i != 0) {
                        *pIndex++ = vertexPos;
                    }
                    *pIndex++ = vertexPos + 1;
                    *pIndex++ = vertexPos + 2;
                    *pIndex++ = vertexPos + 3;
                    if (i + 1 < dw.charNum) {
                        *pIndex++ = vertexPos + 3;
                    }
                    vertexPos += 4;
                }
                dw.indexNum = dw.charNum * 6 - 2;
            } else {
                state.pFontFilter->updateDrawMTagDraw(state, pMTag);
            }
            break;
        case nGUI::MTAG::TYPE_FFLINE:
            state.pFontFilter->updateDrawMTagLine(state, pMTag);
            break;
        }
    }
}

void cGUIInstMessage::updateDrawMTagChar(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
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
    nGUI::MTAG::DRAW& dw = pDrawMTag->draw;
    u32 col = (pMTag->type == nGUI::MTAG::TYPE_ICON) ? state.iconColor : state.color;
    nGUI::VERTEX* pVertex = state.pVertex + dw.vertexPos + dw.vertexNum;
    if ((mAttr & ATTR_3D) != 0) {
        pVertex[0].x = ch.x;
        pVertex[0].y = -ch.y;
        pVertex[0].z = 0.0f;
        pVertex[0].u = pChar->u + 0.5f;
        pVertex[0].v = pChar->v + 0.5f;
        pVertex[0].color = col;
        pVertex[1].x = ch.x + ch.width;
        pVertex[1].y = -ch.y;
        pVertex[1].z = 0.0f;
        pVertex[1].u = pChar->u + pChar->tw - 0.5f;
        pVertex[1].v = pChar->v + 0.5f;
        pVertex[1].color = col;
        pVertex[2].x = ch.x;
        pVertex[2].y = -(ch.y + pMTag->height);
        pVertex[2].z = 0.0f;
        pVertex[2].u = pChar->u + 0.5f;
        pVertex[2].v = pChar->v + pChar->th - 0.5f;
        pVertex[2].color = col;
        pVertex[3].x = ch.x + ch.width;
        pVertex[3].y = -(ch.y + pMTag->height);
        pVertex[3].z = 0.0f;
        pVertex[3].u = pChar->u + pChar->tw - 0.5f;
        pVertex[3].v = pChar->v + pChar->th - 0.5f;
        pVertex[3].color = col;
    } else {
        pVertex[0].x = ch.x;
        pVertex[0].y = ch.y;
        pVertex[0].z = 0.0f;
        pVertex[0].u = pChar->u + 0.5f;
        pVertex[0].v = pChar->v + 0.5f;
        pVertex[0].color = col;
        pVertex[1].x = ch.x + ch.width;
        pVertex[1].y = ch.y;
        pVertex[1].z = 0.0f;
        pVertex[1].u = pChar->u + pChar->tw - 0.5f;
        pVertex[1].v = pChar->v + 0.5f;
        pVertex[1].color = col;
        pVertex[2].x = ch.x;
        pVertex[2].y = ch.y + pMTag->height;
        pVertex[2].z = 0.0f;
        pVertex[2].u = pChar->u + 0.5f;
        pVertex[2].v = pChar->v + pChar->th - 0.5f;
        pVertex[2].color = col;
        pVertex[3].x = ch.x + ch.width;
        pVertex[3].y = ch.y + pMTag->height;
        pVertex[3].z = 0.0f;
        pVertex[3].u = pChar->u + pChar->tw - 0.5f;
        pVertex[3].v = pChar->v + pChar->th - 0.5f;
        pVertex[3].color = col;
    }
    dw.charNum++;
    dw.vertexNum = dw.charNum * 4;
}

void cGUIInstMessage::updateDrawMTagExtend(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
}

void cGUIInstMessage::executeDraw(nGUI::MessageDrawState& state, nGUI::Draw& drawObj) {
    drawObj.setVertexBuffer(sGUI::getInstance()->getVertexBuffer(), state.pVertexObject->pos);
    drawObj.setIndexBuffer(sGUI::getInstance()->getIndexBuffer(), 0);
    nGUI::MTAG* pMTag = *state.ppDrawMTagTop;
    cDraw* pDraw = drawObj.getDraw();
    while (pMTag != nullptr) {
        switch (pMTag->type) {
            case nGUI::MTAG::TYPE_DRAW:
                if (pMTag->draw.vertexNum != 0) {
                    drawObj.setFontTexture(pMTag->draw.pTexture);
                    pDraw->beginDraw();
                    pDraw->drawIndexed(pMTag->draw.indexNum, pMTag->draw.indexPos + state.pIndexObject->pos / 2, 0);
                    pDraw->endDraw();
                }
                break;
            case nGUI::MTAG::TYPE_EXTEND:
                if (pMTag->attr & nGUI::MTAG::ATTR_DRAW) {
                    drawMTagExtend(drawObj, pMTag->draw.pExtend);
                }
                break;
            case nGUI::MTAG::TYPE_FFLINE:
                state.pFontFilter->executeDrawLine(drawObj, pMTag);
                break;
        }
        pMTag = pMTag->pNext;
    }
}

void cGUIInstMessage::drawMTagExtend(nGUI::Draw& drawObj, nGUI::MTAG* pMTag) {
}

void cGUIInstMessage::calcBillboardMatrix2(MtMatrix& mat, const MtMatrix* invViewMat) const {
    switch (mBillboard) {
        case nGUI::BILLBOARD_NONE:
            mat = mMat * getUnit()->getWorldMatrix(0);
            break;
        case nGUI::BILLBOARD_XYZ:
        case nGUI::BILLBOARD_Y:
            calcBillboardMatrix(mat, mBillboard, invViewMat);
            break;
    }
}

__attribute__((weak)) MtAABB cGUIInstMessage::calcBoundingBox(const MtMatrix* invViewMat) const {
    DDON_STUB("cGUIInstMessage::calcBoundingBox")
    __builtin_unreachable();
}

inline cGUIInstMessage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIInstMessage::MyDTI cGUIInstMessage::DTI("cGUIInstMessage", &::cGUIInstNull::DTI, 480ul, 0u, 0u);

MtObject* cGUIInstMessage::MyDTI::newInstance() const {
    return new (16u) cGUIInstMessage;
}

const MtDTI& cGUIInstText::getDTI() const {
    return cGUIInstText::DTI;
}

cGUIInstText::~cGUIInstText() {
}

MtUI* cGUIInstText::createUI(MtProperty& prop) {
    return this->cGUIInstNull::createUI(prop);
}

void cGUIInstText::createProperty(MtPropertyList& s) {
    this->cGUIInstMessage::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "TypingSpeed", reinterpret_cast<MT_MFUNC>(&::cGUIInstText::getTypingSpeed), reinterpret_cast<MT_MFUNC>(&::cGUIInstText::setTypingSpeed), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "TypingEvent", reinterpret_cast<MT_MFUNC>(&::cGUIInstText::isTypingEvent), reinterpret_cast<MT_MFUNC>(&::cGUIInstText::setTypingEvent), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

void cGUIInstText::createEventProperty(MtPropertyList& s) {
    this->cGUIInstance::createEventProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "StayCancel", static_cast<MT_MFUNC>(&::cGUIInstText::requestStayCancel), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "NextPage", static_cast<MT_MFUNC>(&::cGUIInstText::requestNextPage), 10u);
}

void cGUIInstText::setTypingSpeed(f32 speed) {
    mTypingSpeed = speed;
    mNowTypingSpeed = speed;
}

static auto ddon_emit_0x01b723c0 __attribute__((used)) = &cGUIInstText::getTypingSpeed;

static auto ddon_emit_0x01b72400 __attribute__((used)) = &cGUIInstText::requestStayCancel;

static auto ddon_emit_0x01b72410 __attribute__((used)) = &cGUIInstText::requestNextPage;

static auto ddon_emit_0x01b723e0 __attribute__((used)) = &cGUIInstText::setTypingEvent;

bool cGUIInstText::isTypingEvent() const {
    return static_cast<bool>(mTextAttr & 1u);
}

__attribute__((weak)) void cGUIInstText::play(f32 delta) {
    DDON_STUB("cGUIInstText::play")
    /* stub */
}

void cGUIInstText::analyzeMessage(MT_CTSTR msg, u32 length, s32 pageIndex) {
    clearMessage();
    if (msg == nullptr) {
        return;
    }
    cGUIMessageAnalyzer analyzer(static_cast<cGUIInstMessage*>(this), pageIndex);
    nGUI::MTAG* t0 = analyzer.analyze(msg, length);
    mpMTag = t0;
    mMsgWidth = analyzer.mMsgWidth;
    mMsgHeight = analyzer.mMsgHeight;
    mpStartMTag = mpMTag;
    mpNowMTag = mpStartMTag;
    u32 t1 = mCondition;
    if (t1 != 1) {
        mCondition = 1;
        if (mpUnit != nullptr) {
            mpUnit->callbackTextCondition(static_cast<cGUIInstance*>(this), 1u, t1);
        }
    }
    mTextAttr = mTextAttr & 0xFFFFF0FFu;
    mTextCurrentFrame = 0.0f;
    mDrawCharNum = 0;
}

__attribute__((weak)) void cGUIInstText::analyzeGenderMessage(MT_CTSTR msg, nGUI::GENDER speakerGender, nGUI::GENDER listenerGender, u32 length) {
    DDON_STUB("cGUIInstText::analyzeGenderMessage")
    /* stub */
}

void cGUIInstText::clearMessage() {
    (sGUI::mpInstance)->sGUI::freeMTAGList(mpMTag);
    clearDrawMTag();
    mpMTag = nullptr;
    mMsgWidth = 0.0f;
    mMsgHeight = 0.0f;
    mpNowMTag = nullptr;
    mpStartMTag = nullptr;
    u32 t0 = mCondition;
    if (t0 != 0) {
        mCondition = 0;
        if (mpUnit != nullptr) {
            mpUnit->callbackTextCondition(static_cast<cGUIInstance*>(this), 0u, t0);
        }
    }
    mTextAttr = mTextAttr & 0xFFFFF0FFu;
    mTextCurrentFrame = 0.0f;
    mDrawCharNum = 0;
}

__attribute__((weak)) void cGUIInstText::executeMTag() {
    DDON_STUB("cGUIInstText::executeMTag")
    /* stub */
}

void cGUIInstText::executeMTagExtend(void* pData) {
}

nGUI::MTAG* cGUIInstText::getDrawStartMTag() const {
    return mpStartMTag;
}

nGUI::MTAG* cGUIInstText::getDrawEndMTag() const {
    return mpNowMTag;
}

bool cGUIInstText::isPageEnd() const {
    return true;
}

inline cGUIInstText::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIInstText::MyDTI cGUIInstText::DTI("cGUIInstText", &::cGUIInstMessage::DTI, 512ul, 0u, 0u);

MtObject* cGUIInstText::MyDTI::newInstance() const {
    return new (16u) cGUIInstText;
}

inline cGUIInstMessage::cGUIInstMessage() : mpMTag(nullptr), mpDrawMTag(nullptr), mMsgWidth(0.0f), mMsgHeight(0.0f), mColor(MtColor::White), mFontSize(16, 16), mSize(0.0f, 0.0f), mMsgAttr(ATTR_ANALYZE_TAG), mFontSlot(0u), mLayout(0u), mLetterHAlign(0u), mLetterVAlign(3u), mSamplerState(0u), mIconColorType(2u), mAutoWrap(0u), mBillboard(0u), mLineSpace(0), mLetterSpace(0), mMessageId(0xFFFFFFFFu), mpMessageIndexName(nullptr) {
    mAttr |= 0x10u;
    for (u32 i = 0; i < 2; i++) {
        mFontFilterId[i] = 0xFFFFFFFFu;
        mpFFDrawMTag[i] = nullptr;
    }
}

inline rGUIMessage* cGUIInstMessage::getMessageResource() const {
    if (getResource() == nullptr) {
        return nullptr;
    }
    nGUI::MESSAGE* pMessage = getResource()->getMessageFromId(mMessageId);
    return pMessage != nullptr ? static_cast<rGUIMessage*>(pMessage->pMessage) : nullptr;
}

inline void* cGUIInstMessage::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::cGUIInstMessage::DTI.getID());
}

inline cGUIInstText::cGUIInstText() : mTextAttr(0u), mTypingSpeed(10.0f), mCondition(CONDITION_STOP), mTextCurrentFrame(0.0f), mDrawCharNum(0u), mpStartMTag(nullptr), mpNowMTag(nullptr) {
    // unproven
}

inline void* cGUIInstText::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cGUIInstText::DTI)->memAlloc(sz, align, ::cGUIInstText::DTI.getID());
}

