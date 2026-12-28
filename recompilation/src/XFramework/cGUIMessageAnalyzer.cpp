// Reconstructed from the game's DWARF debug information.
#include <new>
#include <ctype.h>
#include <stdlib.h>
#include "cGUIMessageAnalyzer.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "cGUIInstMessage.h"
#include "cGUIObject.h"
#include "nGUI.h"
#include "rGUIFont.h"
#include "sGUI.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cGUIMessageAnalyzer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIMessageAnalyzer::MyDTI cGUIMessageAnalyzer::DTI("cGUIMessageAnalyzer", &::MtObject::DTI, 184ul, 0u, 0u);

MtObject* cGUIMessageAnalyzer::MyDTI::newInstance() const {
    return new (16u) cGUIMessageAnalyzer;
}

cGUIMessageAnalyzer::cGUIMessageAnalyzer(cGUIInstMessage* pInstance, s32 pageIndex) : mError(0), mpInstance(pInstance), mMsgWidth(0.0f), mMsgHeight(0.0f), mMode(MODE_INSTANCE), mAttr(0), mPageIndex(pageIndex), mLineCharCount(0), mState(STATE_NORMAL), mRubyHeight(0.0f), mpMTagTemp(nullptr), mpMTagRubyRB(nullptr), mpMTagRubyRT(nullptr), mpFontStack(nullptr), mpSizeStack(nullptr), mpColorStack(nullptr), mpRGBStack(nullptr), mpSpeedStack(nullptr), mSpeakerGender(static_cast<nGUI::GENDER>(0)), mListenerGender(static_cast<nGUI::GENDER>(0)), mIsIgnoreMessage(false) {
    if (pInstance->isKindOf(cGUIInstText::DTI)) {
        setText(true);
    }
    init();
}

void cGUIMessageAnalyzer::init() {
    mpMTag = mpMTagTop = allocMTag(nGUI::MTAG::TYPE_PAGE);
    mpMTagLine = connectNewMTAG(mpMTag, nGUI::MTAG::TYPE_LINE, 0);
    pushTagFont(getFont(getFontSlot()));
    MtSize fontSize = getFontSize();
    pushTagSize(static_cast<f32>(fontSize.w), static_cast<f32>(fontSize.h), true);
    if (isText()) {
        pushTagSpeed(getSpeed());
    }
    mLetterSpace = static_cast<f32>(getLetterSpace());
    MtFloat2 size = getSize();
    mWidth = size.x;
    mHeight = size.y;
    if (mPageIndex != -1) {
        setSpecifiedPage(true);
    } else {
        mPageIndex = 0;
    }
}

cGUIMessageAnalyzer::cGUIMessageAnalyzer(cGUIObjMessage* pObject, s32 pageIndex) : mError(0), mpObject(pObject), mMsgWidth(0.0f), mMsgHeight(0.0f), mMode(MODE_OBJECT), mAttr(0), mPageIndex(pageIndex), mLineCharCount(0), mState(STATE_NORMAL), mRubyHeight(0.0f), mpMTagTemp(nullptr), mpMTagRubyRB(nullptr), mpMTagRubyRT(nullptr), mpFontStack(nullptr), mpSizeStack(nullptr), mpColorStack(nullptr), mpRGBStack(nullptr), mpSpeedStack(nullptr), mSpeakerGender(static_cast<nGUI::GENDER>(0)), mListenerGender(static_cast<nGUI::GENDER>(0)), mIsIgnoreMessage(false) {
    if (pObject->isKindOf(cGUIObjText::DTI)) {
        setText(true);
    }
    init();
}

cGUIMessageAnalyzer::~cGUIMessageAnalyzer() {
    (sGUI::mpInstance)->sGUI::freeMTAGList(mpFontStack);
    (sGUI::mpInstance)->sGUI::freeMTAGList(mpSizeStack);
    (sGUI::mpInstance)->sGUI::freeMTAGList(mpColorStack);
    (sGUI::mpInstance)->sGUI::freeMTAGList(mpRGBStack);
    (sGUI::mpInstance)->sGUI::freeMTAGList(mpSpeedStack);
    (sGUI::mpInstance)->sGUI::freeMTAGList(mpMTagTemp);
}

nGUI::MTAG* cGUIMessageAnalyzer::analyze(MT_CTSTR pMessage, u32 length) {
    if ((mError & 16u) == 0) {
        mIsIgnoreMessage = false;
        analyzeMessage(pMessage, length);
        if ((mError & 16u) == 0) {
            calculate();
            return mpMTagTop;
        }
    }
    (sGUI::mpInstance)->sGUI::freeMTAGList(mpMTagTop);
    return nullptr;
}

__attribute__((weak)) void cGUIMessageAnalyzer::analyzeMessage(MT_CTSTR pMessage, u32 length) {
    DDON_STUB("cGUIMessageAnalyzer::analyzeMessage")
    /* stub */
}

void cGUIMessageAnalyzer::calculate() {
    calcSize();
    if (isAutoWrap() && (mError & ERROR_RANGEOVER_W)) {
        executeAutoWrap();
        if (mError & ERROR_MTAG_ALLOC) {
            sGUI::getInstance()->freeMTAGList(mpMTagTop);
            return;
        }
    }
    if (isAutoScale() && (mError & ERROR_RANGEOVER_W)) {
        executeAutoScaling();
    }
    calcPosition();
}

void cGUIMessageAnalyzer::recalcFontSize(nGUI::MTAG* pMTagTop) {
    (sGUI::mpInstance)->sGUI::freeMTAGList(mpMTagTop);
    mpMTagTop = pMTagTop;
    calculate();
}

void cGUIMessageAnalyzer::addTagChar(u32 code, nGUI::MTAG::TYPE type) {
    if (mIsIgnoreMessage) {
        return;
    }
    nGUI::MTAG* pMTagFont = mpFontStack;
    if (pMTagFont != nullptr && pMTagFont->font.pFont != nullptr) {
        rGUIFont* pFont = pMTagFont->font.pFont;
        const rGUIFont::CHAR* pChar = pFont->getChar(code);
        if (pChar == nullptr || pFont->getTexture(pChar->textureIndex) == nullptr) {
            if (sGUI::getInstance()->callbackInvalidCharacter(this, pFont, code)) {
                return;
            }
            mError |= ERROR_INVALIDCHAR;
            pChar = nullptr;
        }
        if (connectNewMTAG(mpMTag, type, 0) != nullptr) {
            mpMTag->ch.pt = const_cast<rGUIFont::CHAR*>(pChar);
            if (pChar != nullptr && !pChar->invisible) {
                mpMTag->attr |= nGUI::MTAG::ATTR_DRAW;
            }
        }
    } else {
        mError |= ERROR_INVALIDFONT;
    }
}

__attribute__((weak)) void cGUIMessageAnalyzer::analyzeTag(u32 tag, MT_CTSTR pParam, bool end) {
    DDON_STUB("cGUIMessageAnalyzer::analyzeTag")
    /* stub */
}

void cGUIMessageAnalyzer::pushTagFont(rGUIFont* pFont) {
    addTagFont(pFont);
    if (mError & ERROR_MTAG_ALLOC) {
        return;
    }
    nGUI::MTAG* tag = allocMTag(mpMTag->type);
    if (tag == nullptr) {
        return;
    }
    tag->font = mpMTag->font;
    if (mpFontStack != nullptr) {
        tag->pNext = mpFontStack;
    }
    mpFontStack = tag;
}

void cGUIMessageAnalyzer::pushTagSize(f32 w, f32 h, bool resize) {
    addTagSize(w, h, resize);
    if (mError & ERROR_MTAG_ALLOC) {
        return;
    }
    nGUI::MTAG* tag = allocMTag(mpMTag->type);
    if (tag == nullptr) {
        return;
    }
    tag->size = mpMTag->size;
    if (mpSizeStack != nullptr) {
        tag->pNext = mpSizeStack;
    }
    mpSizeStack = tag;
}

void cGUIMessageAnalyzer::popTagSize() {
    if (mpSizeStack != nullptr) {
        nGUI::MTAG* pTemp = mpSizeStack->pNext;
        if (pTemp != nullptr) {
            sGUI::getInstance()->freeTempMTag(mpSizeStack);
            mpSizeStack = pTemp;
        }
        addTagSize(mpSizeStack->size.fw, mpSizeStack->size.fh, mpSizeStack->size.resize);
        if (mpMTag->type == nGUI::MTAG::TYPE_SIZE) {
            mpMTag->attr |= nGUI::MTAG::ATTR_POP_END;
        }
    }
}

void cGUIMessageAnalyzer::pushTagColor(u32 color) {
    addTagColor(color);
    if (mError & ERROR_MTAG_ALLOC) {
        return;
    }
    nGUI::MTAG* tag = allocMTag(mpMTag->type);
    if (tag == nullptr) {
        return;
    }
    tag->color = mpMTag->color;
    if (mpColorStack != nullptr) {
        tag->pNext = mpColorStack;
    }
    mpColorStack = tag;
}

void cGUIMessageAnalyzer::popTagColor() {
    if (mpColorStack != nullptr) {
        nGUI::MTAG* pTemp = mpColorStack->pNext;
        sGUI::getInstance()->freeTempMTag(mpColorStack);
        mpColorStack = pTemp;
    }
    if (mpColorStack != nullptr) {
        addTagColor(mpColorStack->color.color);
    } else {
        addTagColor(0);
        if (mpMTag != nullptr) {
            mpMTag->attr |= nGUI::MTAG::ATTR_POP_END;
        }
    }
}

void cGUIMessageAnalyzer::pushTagRGB(u32 color) {
    addTagRGB(color);
    if (mError & ERROR_MTAG_ALLOC) {
        return;
    }
    nGUI::MTAG* tag = allocMTag(mpMTag->type);
    if (tag == nullptr) {
        return;
    }
    tag->rgb = mpMTag->rgb;
    if (mpRGBStack != nullptr) {
        tag->pNext = mpRGBStack;
    }
    mpRGBStack = tag;
}

void cGUIMessageAnalyzer::popTagRGB() {
    if (mpRGBStack != nullptr) {
        nGUI::MTAG* pTemp = mpRGBStack->pNext;
        sGUI::getInstance()->freeTempMTag(mpRGBStack);
        mpRGBStack = pTemp;
    }
    if (mpRGBStack != nullptr) {
        addTagRGB(mpRGBStack->rgb.color);
    } else {
        addTagRGB(0);
        if (mpMTag != nullptr) {
            mpMTag->attr |= nGUI::MTAG::ATTR_POP_END;
        }
    }
}

void cGUIMessageAnalyzer::pushTagSpeed(f32 speed) {
    addTagSpeed(speed);
    if (mError & ERROR_MTAG_ALLOC) {
        return;
    }
    nGUI::MTAG* tag = allocMTag(mpMTag->type);
    if (tag == nullptr) {
        return;
    }
    tag->speed = mpMTag->speed;
    if (mpSpeedStack != nullptr) {
        tag->pNext = mpSpeedStack;
    }
    mpSpeedStack = tag;
}

void cGUIMessageAnalyzer::addTagIcon(u32 code) {
    rGUIFont* pFont;
    pFont = sGUI::getInstance()->getIconFont();
    if (pFont == nullptr) {
        mError |= ERROR_INVALIDFONT;
        return;
    }
    pushTagFont(pFont);
    if (mError & ERROR_MTAG_ALLOC) {
        return;
    }
    addTagChar(code, nGUI::MTAG::TYPE_ICON);
    if (mError & ERROR_MTAG_ALLOC) {
        return;
    }
    popTagFont();
}

void cGUIMessageAnalyzer::addTagLineAlignment(nGUI::MTAG::TYPE type) {
    if (mpMTag->type == nGUI::MTAG::TYPE_LINE) {
        connectNewMTAG(mpMTag, type, 0);
        return;
    }
    nGUI::MTAG* pNewTag = mpMTagLine;
    nGUI::MTAG* pNext = pNewTag->pNext;
    if (connectNewMTAG(pNewTag, type, 0) != nullptr) {
        pNewTag->pNext = pNext;
        return;
    }
    sGUI::getInstance()->freeMTAGList(pNext);
}

nGUI::MTAG* cGUIMessageAnalyzer::getPage(nGUI::MTAG* pMTag, u32 pageIndex) {
    if (pMTag != nullptr) {
        unsigned int i0_0 = 0;
        nGUI::MTAG* v0_2 = pMTag;
        unsigned int v1_0;
        for (;;) {
            if (v0_2->type == 11) {
                if (pageIndex == i0_0) {
                    return v0_2;
                } else {
                    v1_0 = i0_0 + 1u;
                }
            } else {
                v1_0 = i0_0;
            }
            if (v0_2->pNext != nullptr) {
                i0_0 = v1_0;
                v0_2 = v0_2->pNext;
            } else {
                break;
            }
        }
    }
    return nullptr;
}

nGUI::MTAG* cGUIMessageAnalyzer::getCharMTAG(nGUI::MTAG* pMTag, u32 index, bool countIcon) {
    nGUI::MTAG* pMTagTop = pMTag;
    u32 count = 0;
    while (pMTag != nullptr) {
        switch (pMTag->type) {
            case nGUI::MTAG::TYPE_ICON:
                if (!countIcon) {
                    break;
                }
            case nGUI::MTAG::TYPE_CHAR:
                if (count == index) {
                    return pMTag;
                }
                count++;
                break;
            case nGUI::MTAG::TYPE_PAGE:
                if (pMTag != pMTagTop) {
                    pMTag = nullptr;
                    continue;
                }
                break;
        }
        pMTag = pMTag->pNext;
    }
    return pMTag;
}

u32 cGUIMessageAnalyzer::getLineCharCount(nGUI::MTAG* pMTag, u32 lineIndex, u32 pageIndex, bool countIcon) {
    // Approximate from the ELF
    unsigned int v10_0;
    if (pMTag == nullptr) {
        v10_0 = 0;
    } else {
        nGUI::MTAG* v0_0 = pMTag;
        unsigned int i0_1 = 0;
        unsigned int i4_0;
        nGUI::MTAG* v4_1;
        unsigned int i4_3;
        unsigned int v6_0;
        unsigned int v6_2;
        unsigned int v8_0;
        for (;;) {
            if (v0_0->type != 11) {
                v8_0 = i0_1;
            } else {
                if (pageIndex != i0_1) {
                    v8_0 = i0_1 + 1u;
                } else {
                    if (v0_0 == nullptr) {
                        v10_0 = 0;
                    } else {
                        nGUI::MTAG* v3_0 = v0_0->pNext;
                        if (v3_0 == nullptr) {
                            v10_0 = 0;
                        } else {
                            i4_0 = 0;
                            v4_1 = v3_0;
                            i4_3 = 0;
                            for (;;) {
                                if (i4_3 == (lineIndex + 1u)) {
                                    switch (v4_1->type) {
                                        case 4:
                                        {
                                            v6_0 = i4_0 + 1u;
                                            v6_2 = i4_3;
                                            break;
                                        }
                                        case 5:
                                        {
                                            if (i4_3 != (lineIndex + 1u)) {
                                                v6_0 = i4_0;
                                            } else {
                                                if (!countIcon) {
                                                    v6_0 = i4_0;
                                                } else {
                                                    v6_0 = i4_0 + 1u;
                                                }
                                            }
                                            v6_2 = i4_3;
                                            break;
                                        }
                                        case 11:
                                        {
                                            v10_0 = i4_0;
                                            goto loop_107c210_end;
                                        }
                                        case 21:
                                        {
                                            v10_0 = i4_0;
                                            goto loop_107c210_end;
                                        }
                                        default:
                                        {
                                            v6_0 = i4_0;
                                            v6_2 = i4_3;
                                            break;
                                        }
                                    }
                                } else {
                                    if (v4_1->type == 21) {
                                        v6_0 = i4_0;
                                        v6_2 = i4_3 + 1u;
                                    } else {
                                        if (v4_1->type != 11) {
                                            v6_0 = i4_0;
                                            v6_2 = i4_3;
                                        } else {
                                            v10_0 = i4_0;
                                            goto loop_107c210_end;
                                        }
                                    }
                                }
                                if (v4_1->pNext != nullptr) {
                                    i4_0 = v6_0;
                                    v4_1 = v4_1->pNext;
                                    i4_3 = v6_2;
                                } else {
                                    break;
                                }
                            }
                            v10_0 = v6_0;
                        }
                        break;
                    }
                    break;
                }
            }
            if (v0_0->pNext != nullptr) {
                v0_0 = v0_0->pNext;
                i0_1 = v8_0;
            } else {
                v10_0 = 0;
                break;
            }
        }
        loop_107c210_end:;
    }
    return v10_0;
}

__attribute__((weak)) MtFloat2 cGUIMessageAnalyzer::getCharPos(nGUI::MTAG* pMTag, u32 charIndex, u32 lineIndex, u32 pageIndex, bool countIcon) {
    DDON_STUB("cGUIMessageAnalyzer::getCharPos")
    __builtin_unreachable();
}

__attribute__((weak)) MtSizeF cGUIMessageAnalyzer::getCharSize(nGUI::MTAG* pMTag, u32 charIndex, u32 lineIndex, u32 pageIndex, bool countIcon) {
    DDON_STUB("cGUIMessageAnalyzer::getCharSize")
    __builtin_unreachable();
}

__attribute__((weak)) void cGUIMessageAnalyzer::calcSize() {
    DDON_STUB("cGUIMessageAnalyzer::calcSize")
    /* stub */
}

void cGUIMessageAnalyzer::executeAutoScaling() {
    mError &= ~ERROR_RANGEOVER_W;
    f32 noneScaleWidth = 0.0f;
    f32 minScale = 1.0f;
    mpMTagLine = nullptr;
    nGUI::MTAG* pMTag = mpMTagTop;
    nGUI::MTAG* pMTagScaleStart = pMTag;
    while (pMTag != nullptr) {
        switch (pMTag->type) {
            case nGUI::MTAG::TYPE_ICON:
            case nGUI::MTAG::TYPE_ANIM:
            case nGUI::MTAG::TYPE_EXTEND:
                noneScaleWidth += pMTag->width;
                break;
            case nGUI::MTAG::TYPE_PAGE:
                if (mpMTagLine != nullptr && mpMTagLine->width > 0.0f && mpMTagLine->width != noneScaleWidth) {
                    f32 scale = (mWidth - noneScaleWidth) / (mpMTagLine->width - noneScaleWidth);
                    minScale = scale < minScale ? scale : minScale;
                    minScale = 1.0f < minScale ? 1.0f : minScale;
                    if (minScale < 1.0f) {
                        executeAutoScaling(pMTagScaleStart, pMTag, minScale);
                    }
                }
                noneScaleWidth = 0.0f;
                minScale = 1.0f;
                mpMTagLine = nullptr;
                pMTagScaleStart = pMTag;
                break;
            case nGUI::MTAG::TYPE_LINE:
                if (mpMTagLine != nullptr && mpMTagLine->width > 0.0f && mpMTagLine->width != noneScaleWidth) {
                    f32 scale = (mWidth - noneScaleWidth) / (mpMTagLine->width - noneScaleWidth);
                    minScale = scale < minScale ? scale : minScale;
                    minScale = 1.0f < minScale ? 1.0f : minScale;
                }
                mpMTagLine = pMTag;
                noneScaleWidth = 0.0f;
                break;
        }
        pMTag = pMTag->pNext;
    }
    if (mpMTagLine != nullptr && mpMTagLine->width > 0.0f && mpMTagLine->width != noneScaleWidth) {
        f32 scale = (mWidth - noneScaleWidth) / (mpMTagLine->width - noneScaleWidth);
        minScale = scale < minScale ? scale : minScale;
        minScale = 1.0f < minScale ? 1.0f : minScale;
    }
    if (minScale < 1.0f) {
        mLetterSpace *= minScale;
        executeAutoScaling(pMTagScaleStart, nullptr, minScale);
    }
    pMTag = mpMTagTop;
    while (pMTag != nullptr) {
        if (pMTag->type == nGUI::MTAG::TYPE_LINE) {
            if (pMTag->width - 0.5f > mWidth) {
                mError |= ERROR_RANGEOVER_W;
            }
        }
        pMTag = pMTag->pNext;
    }
}

__attribute__((weak)) void cGUIMessageAnalyzer::calcPosition() {
    DDON_STUB("cGUIMessageAnalyzer::calcPosition")
    /* stub */
}

void cGUIMessageAnalyzer::executeAutoWrap(nGUI::MTAG* pMTagStart) {
    mpMTagLine = pMTagStart;
    nGUI::MTAG* pMTag = pMTagStart->pNext;
    nGUI::MTAG* pWrapMTag = nullptr;
    nGUI::MTAG* pWrapCharMTag = nullptr;
    f32 width = 0.0f;
    bool isContdWrapPts = false;
    while (pMTag != nullptr && pMTag->type != nGUI::MTAG::TYPE_LINE) {
        f32 newWidth = width;
        if (pMTag->type == nGUI::MTAG::TYPE_CHAR || pMTag->type == nGUI::MTAG::TYPE_SPACE) {
            if (mState != STATE_RUBY_RT) {
                newWidth = pMTag->ch.x + pMTag->width;
            }
        }
        if (newWidth > mWidth) {
            break;
        }
        width = newWidth;
        switch (pMTag->type) {
        case nGUI::MTAG::TYPE_CHAR:
            if (mState == STATE_NORMAL && pMTag->ch.pt != nullptr) {
                if (getAutoWrap() == nGUI::AUTOWRAP_POINT) {
                    const u32 unicode = static_cast<const rGUIFont::CHAR*>(pMTag->ch.pt)->code;
                    nGUI::WrapPoint* pWrapPoint = sGUI::getInstance()->getWrapPointByUnicode(unicode);
                    if (pWrapPoint != nullptr && pWrapPoint->isValid()) {
                        if (pWrapPoint->isStartNewLineAfterContdWrapPts()) {
                            if (!compareMTAGUnicode(unicode, pMTag->pNext)) {
                                pWrapMTag = pMTag;
                            }
                        } else if (compareMTAGUnicode(unicode, pMTag->pNext)) {
                            isContdWrapPts = true;
                        } else if (isContdWrapPts) {
                            isContdWrapPts = false;
                        } else {
                            pWrapMTag = pMTag;
                        }
                    }
                }
                pWrapCharMTag = pMTag;
            }
            break;
        case nGUI::MTAG::TYPE_WORDWRAP:
            pWrapMTag = pMTag;
            break;
        case nGUI::MTAG::TYPE_RUBY:
            setRuby(pMTag);
            break;
        case nGUI::MTAG::TYPE_RUBY_RB:
            setRubyRB(pMTag);
            break;
        case nGUI::MTAG::TYPE_RUBY_RT:
            setRubyRT(pMTag);
            break;
        }
        pMTag = pMTag->pNext;
    }
    if (pWrapMTag == nullptr) {
        pWrapMTag = pWrapCharMTag;
        if (pWrapMTag == nullptr) {
            mError |= ERROR_RANGEOVER_W;
            return;
        }
    }
    if (pWrapMTag->type == nGUI::MTAG::TYPE_WORDWRAP) {
        if (pWrapMTag->wordwrap.hyphen) {
            pWrapMTag->type = nGUI::MTAG::TYPE_CHAR;
            rGUIFont* pFont = pWrapMTag->wordwrap.pt;
            pWrapMTag->ch.pt = const_cast<rGUIFont::CHAR*>(pFont->getChar('-'));
            if (pWrapMTag->ch.pt == nullptr) {
                mError |= ERROR_INVALIDCHAR;
            } else if (!static_cast<rGUIFont::CHAR*>(pWrapMTag->ch.pt)->invisible) {
                pWrapMTag->attr |= nGUI::MTAG::ATTR_DRAW;
            }
        }
    }
    nGUI::MTAG* pNext = pWrapMTag->pNext;
    connectNewMTAG(pWrapMTag, nGUI::MTAG::TYPE_LINE, 0);
    if (pWrapMTag != nullptr) {
        pWrapMTag->pNext = pNext;
    }
}

void cGUIMessageAnalyzer::executeAutoScaling(nGUI::MTAG* pMTagStart, nGUI::MTAG* pMTagEnd, f32 scale) {
    nGUI::MTAG* pMTag = pMTagStart;
    mpMTagLine = nullptr;
    mLineCharCount = 0;
    while (pMTag != pMTagEnd && pMTag != nullptr) {
        switch (pMTag->type) {
        case nGUI::MTAG::TYPE_CHAR:
        case nGUI::MTAG::TYPE_SPACE:
            pMTag->width *= scale;
            pMTag->ch.x = mpMTagLine->width - pMTag->ch.offset * scale;
            pMTag->ch.width *= scale;
            addRect(pMTag);
            break;
        case nGUI::MTAG::TYPE_ICON:
        case nGUI::MTAG::TYPE_ANIM:
            pMTag->ch.x = mpMTagLine->width;
            addRect(pMTag);
            break;
        case nGUI::MTAG::TYPE_EXTEND:
            pMTag->extend.x = mpMTagLine->width;
            addRect(pMTag);
            break;
        case nGUI::MTAG::TYPE_LINE:
            adjustLetterSpace();
            mLineCharCount = 0;
            mpMTagLine = pMTag;
            pMTag->width = 0.0f;
            break;
        case nGUI::MTAG::TYPE_RUBY:
            setRuby(pMTag);
            break;
        case nGUI::MTAG::TYPE_RUBY_RB:
            setRubyRB(pMTag);
            break;
        case nGUI::MTAG::TYPE_RUBY_RT:
            setRubyRT(pMTag);
            break;
        }
        pMTag = pMTag->pNext;
    }
    adjustLetterSpace();
}

void cGUIMessageAnalyzer::analyzeTagFont(MT_CTSTR pParam, bool end) {
    if (!end) {
        s32 v = atoi(pParam);
        if (v >= 0) {
            rGUIFont* pFont = getFont(v);
            if (pFont != nullptr) {
                pushTagFont(pFont);
            }
        }
    } else {
        popTagFont();
    }
}

void cGUIMessageAnalyzer::analyzeTagColor(MT_CTSTR pParam, bool end) {
    if (!end) {
        MtColor color;
        s32 upper;
        s32 lower;
        upper = tolower(pParam[0]);
        upper = upper >= 'a' ? upper - 'a' + 10 : upper - '0';
        lower = tolower(pParam[1]);
        lower = lower >= 'a' ? lower - 'a' + 10 : lower - '0';
        color.r = (upper << 4) | lower;
        upper = tolower(pParam[2]);
        upper = upper >= 'a' ? upper - 'a' + 10 : upper - '0';
        lower = tolower(pParam[3]);
        lower = lower >= 'a' ? lower - 'a' + 10 : lower - '0';
        color.g = (upper << 4) | lower;
        upper = tolower(pParam[4]);
        upper = upper >= 'a' ? upper - 'a' + 10 : upper - '0';
        lower = tolower(pParam[5]);
        lower = lower >= 'a' ? lower - 'a' + 10 : lower - '0';
        color.b = (upper << 4) | lower;
        upper = tolower(pParam[6]);
        upper = upper >= 'a' ? upper - 'a' + 10 : upper - '0';
        lower = tolower(pParam[7]);
        lower = lower >= 'a' ? lower - 'a' + 10 : lower - '0';
        color.a = (upper << 4) | lower;
        pushTagColor(color.rgba);
    } else {
        popTagColor();
    }
}

void cGUIMessageAnalyzer::analyzeTagRGB(MT_CTSTR pParam, bool end) {
    if (!end) {
        MtColor color;
        s32 upper;
        s32 lower;
        upper = tolower(pParam[0]);
        upper = upper >= 'a' ? upper - 'a' + 10 : upper - '0';
        lower = tolower(pParam[1]);
        lower = lower >= 'a' ? lower - 'a' + 10 : lower - '0';
        color.r = (upper << 4) | lower;
        upper = tolower(pParam[2]);
        upper = upper >= 'a' ? upper - 'a' + 10 : upper - '0';
        lower = tolower(pParam[3]);
        lower = lower >= 'a' ? lower - 'a' + 10 : lower - '0';
        color.g = (upper << 4) | lower;
        upper = tolower(pParam[4]);
        upper = upper >= 'a' ? upper - 'a' + 10 : upper - '0';
        lower = tolower(pParam[5]);
        lower = lower >= 'a' ? lower - 'a' + 10 : lower - '0';
        color.b = (upper << 4) | lower;
        pushTagRGB(color.rgba);
    } else {
        popTagRGB();
    }
}

void cGUIMessageAnalyzer::analyzeTagSpeed(MT_CTSTR pParam, bool end) {
    if (isText()) {
        if (!end) {
            f32 speed = static_cast<f32>(atof(pParam));
            pushTagSpeed(speed);
        } else {
            popTagSpeed();
        }
    } else if (!isSpecifiedPage()) {
        mError |= ERROR_USING_INVALID_TAG;
    }
}

void cGUIMessageAnalyzer::analyzeTagPage(MT_CTSTR pParam) {
    if (mAttr & ATTR_TEXT) {
        connectNewMTAG(mpMTag, nGUI::MTAG::TYPE_PAGE, 0);
        mAttr |= ATTR_PAGE_LINEBREAK;
        if (!mIsIgnoreMessage) {
            mpMTagLine = connectNewMTAG(mpMTag, nGUI::MTAG::TYPE_LINE, 0);
        }
        if (mError & ERROR_MTAG_ALLOC) {
            return;
        }
        nGUI::MTAG* pMTag = mpFontStack;
        addTagFont(pMTag->font.pFont);
        pMTag = mpSizeStack;
        addTagSize(pMTag->size.fw, pMTag->size.fh, pMTag->size.resize);
        pMTag = mpColorStack;
        if (pMTag != nullptr) {
            addTagColor(pMTag->color.color);
        } else {
            addTagColor(0);
            if (mpMTag != nullptr) {
                mpMTag->attr |= nGUI::MTAG::ATTR_POP_END;
            }
        }
        pMTag = mpSpeedStack;
        if (pMTag != nullptr) {
            addTagSpeed(pMTag->speed.speed);
        } else {
            addTagSpeed(getSpeed());
        }
    } else {
        mError |= ERROR_USING_INVALID_TAG;
    }
}

void cGUIMessageAnalyzer::analyzeTagRuby(MT_CTSTR pParam, bool end) {
    if (!end) {
        if (connectNewMTAG(mpMTag, nGUI::MTAG::TYPE_RUBY, 0) != nullptr) {
            mState = STATE_RUBY;
            if (*pParam != 0) {
                mpMTag->ruby.fontSize = static_cast<f32>(atoi(pParam));
            } else {
                mpMTag->ruby.fontSize = 0.0f;
            }
        }
    } else {
        if (mState == STATE_RUBY) {
            connectNewMTAG(mpMTag, nGUI::MTAG::TYPE_RUBY, nGUI::MTAG::ATTR_POP_END);
            mState = STATE_NORMAL;
        }
    }
}

void cGUIMessageAnalyzer::analyzeTagRubyRB(MT_CTSTR pParam, bool end) {
    if (!end) {
        if (mState == STATE_RUBY) {
            connectNewMTAG(mpMTag, nGUI::MTAG::TYPE_RUBY_RB, 0);
            mState = STATE_RUBY_RB;
        }
    } else {
        if (mState == STATE_RUBY_RB) {
            connectNewMTAG(mpMTag, nGUI::MTAG::TYPE_RUBY_RB, nGUI::MTAG::ATTR_POP_END);
            mState = STATE_RUBY;
        }
    }
}

void cGUIMessageAnalyzer::analyzeTagRubyRT(MT_CTSTR pParam, bool end) {
    if (!end) {
        if (mState == STATE_RUBY) {
            connectNewMTAG(mpMTag, nGUI::MTAG::TYPE_RUBY_RT, 0);
            mState = STATE_RUBY_RT;
            rGUIFont* pFont = sGUI::getInstance()->getRubyFont();
            if (pFont != nullptr) {
                pushTagFont(pFont);
            }
            pushTagSize(0.0f, 0.0f, false);
        }
    } else {
        if (mState == STATE_RUBY_RT) {
            rGUIFont* pFont = sGUI::getInstance()->getRubyFont();
            if (pFont != nullptr) {
                popTagFont();
            }
            popTagSize();
            connectNewMTAG(mpMTag, nGUI::MTAG::TYPE_RUBY_RT, nGUI::MTAG::ATTR_POP_END);
        }
        mState = STATE_RUBY;
    }
}

void cGUIMessageAnalyzer::analyzeTagGender(MT_CTSTR pParam, nGUI::GENDER gender) {
    switch (gender) {
        case nGUI::GENDER_UNSPECIFIED:
        case nGUI::GENDER_MALE:
        {
            MT_CTSTR p = pParam;
            {
                u32 code = 0;
                do {
                    nGUI::popToUnicode(code, p);
                    if (code == 0) {
                        return;
                    }
                } while (code != '{');
            }
            {
                u32 code = 0;
                while (nGUI::popToUnicode(code, p), code != 0 && code != '}') {
                    addTagChar(code, nGUI::MTAG::TYPE_CHAR);
                }
            }
            break;
        }
        case nGUI::GENDER_FEMALE:
        {
            MT_CTSTR p = pParam;
            {
                u32 code = 0;
                do {
                    nGUI::popToUnicode(code, p);
                    if (code == 0) {
                        return;
                    }
                } while (code != '{');
            }
            {
                u32 code = 0;
                do {
                    nGUI::popToUnicode(code, p);
                    if (code == 0) {
                        return;
                    }
                } while (code != '{');
            }
            {
                u32 code = 0;
                while (nGUI::popToUnicode(code, p), code != 0 && code != '}') {
                    addTagChar(code, nGUI::MTAG::TYPE_CHAR);
                }
            }
            break;
        }
    }
}

const MtDTI& cGUIMessageAnalyzer::getDTI() const {
    return cGUIMessageAnalyzer::DTI;
}

void* cGUIMessageAnalyzer::memAlloc(u32 size) {
    return MtMemoryAllocator::getAllocator(cGUIMessageAnalyzer::DTI)->memAlloc(size, 16u);
}

bool cGUIMessageAnalyzer::analyzeTagAdditional(u32 tag, MT_CTSTR pParam, bool end) {
    return false;
}

inline void cGUIMessageAnalyzer::addRect(nGUI::MTAG* pMTag) {
    // unproven
    if (mState == STATE_RUBY_RT) {
        const f32 height = sGUI::getInstance()->getRubyLineSpace() + pMTag->height;
        mpMTagLine->line.rubyHeight = (height > mpMTagLine->line.rubyHeight) ? height : mpMTagLine->line.rubyHeight;
        mRubyHeight = (height > mRubyHeight) ? height : mRubyHeight;
    } else {
        mpMTagLine->width += pMTag->width + mLetterSpace;
        mLineCharCount++;
    }
}

inline void cGUIMessageAnalyzer::addTagColor(u32 color) {
    nGUI::MTAG* pTag = connectNewMTAG(mpMTag, nGUI::MTAG::TYPE_COLOR, 0);
    if (pTag != nullptr) {
        pTag->color.color = color;
    }
}

inline void cGUIMessageAnalyzer::addTagFont(rGUIFont* pFont) {
    nGUI::MTAG* pTag = connectNewMTAG(mpMTag, nGUI::MTAG::TYPE_FONT, 0);
    if (pTag != nullptr) {
        pTag->font.pFont = pFont;
    }
}

inline void cGUIMessageAnalyzer::addTagRGB(u32 color) {
    nGUI::MTAG* pTag = connectNewMTAG(mpMTag, nGUI::MTAG::TYPE_RGB, 0);
    if (pTag != nullptr) {
        pTag->rgb.color = color;
    }
}

inline void cGUIMessageAnalyzer::addTagSize(f32 w, f32 h, bool resize) {
    nGUI::MTAG* pTag = connectNewMTAG(mpMTag, nGUI::MTAG::TYPE_SIZE, 0);
    if (pTag != nullptr) {
        pTag->size.fw = w;
        pTag->size.fh = h;
        pTag->size.resize = resize;
    }
}

inline void cGUIMessageAnalyzer::addTagSpeed(f32 speed) {
    nGUI::MTAG* pTag = connectNewMTAG(mpMTag, nGUI::MTAG::TYPE_SPEED, 0);
    if (pTag != nullptr) {
        pTag->speed.speed = speed;
    }
}

inline nGUI::MTAG* cGUIMessageAnalyzer::allocMTag(u32 type) {
    if (mpMTagTemp == nullptr) {
        mpMTagTemp = sGUI::getInstance()->allocTempMTagArray(16);
        if (mpMTagTemp == nullptr) {
            mError |= ERROR_MTAG_ALLOC;
            return nullptr;
        }
    }
    nGUI::MTAG* pTag = mpMTagTemp;
    mpMTagTemp = pTag->pNext;
    pTag->type = type;
    pTag->pNext = nullptr;
    return pTag;
}

inline bool cGUIMessageAnalyzer::compareMTAGUnicode(u32 unicode, nGUI::MTAG* pMTag) {
    // unproven
    if (pMTag == nullptr || pMTag->type != nGUI::MTAG::TYPE_CHAR || pMTag->ch.pt == nullptr) {
        return false;
    }
    return static_cast<const rGUIFont::CHAR*>(pMTag->ch.pt)->code == unicode;
}

inline nGUI::MTAG* cGUIMessageAnalyzer::connectNewMTAG(nGUI::MTAG* & pMTag, nGUI::MTAG::TYPE type, u32 attr) {
    if (pMTag == nullptr) {
        return nullptr;
    }
    pMTag->pNext = allocMTag(type);
    pMTag = pMTag->pNext;
    if (pMTag != nullptr) {
        pMTag->attr |= attr;
    }
    return pMTag;
}

inline void cGUIMessageAnalyzer::executeAutoWrap() {
    // unproven
    for (nGUI::MTAG* pTag = mpMTagTop; pTag != nullptr; pTag = pTag->pNext) {
        if (pTag->type == nGUI::MTAG::TYPE_LINE && pTag->width > mWidth) {
            executeAutoWrap(pTag);
            if (mError & ERROR_MTAG_ALLOC) {
                return;
            }
            mError &= ~ERROR_RANGEOVER_W;
            calcSize();
        }
    }
}

inline void cGUIMessageAnalyzer::popTagFont() {
    if (mpFontStack != nullptr) {
        nGUI::MTAG* pNext = mpFontStack->pNext;
        if (pNext != nullptr) {
            sGUI::getInstance()->freeTempMTag(mpFontStack);
            mpFontStack = pNext;
        }
        addTagFont(mpFontStack->font.pFont);
    }
}

inline void cGUIMessageAnalyzer::popTagSpeed() {
    if (mpSpeedStack != nullptr) {
        nGUI::MTAG* pNext = mpSpeedStack->pNext;
        if (pNext != nullptr) {
            sGUI::getInstance()->freeTempMTag(mpSpeedStack);
            mpSpeedStack = pNext;
        }
        addTagSpeed(mpSpeedStack->speed.speed);
    }
}

inline void cGUIMessageAnalyzer::setRuby(nGUI::MTAG* pMTag) {
    if (!(pMTag->attr & nGUI::MTAG::ATTR_POP_END)) {
        mState = STATE_RUBY;
        mpMTagRuby = pMTag;
    } else {
        mState = STATE_NORMAL;
        mpMTagRuby = mpMTagRubyRB = mpMTagRubyRT = nullptr;
    }
}

inline void cGUIMessageAnalyzer::setRubyRB(nGUI::MTAG* pMTag) {
    if (!(pMTag->attr & nGUI::MTAG::ATTR_POP_END)) {
        mState = STATE_RUBY_RB;
        mpMTagRubyRB = pMTag;
    } else {
        mState = STATE_RUBY;
    }
}

inline void cGUIMessageAnalyzer::setRubyRT(nGUI::MTAG* pMTag) {
    if (!(pMTag->attr & nGUI::MTAG::ATTR_POP_END)) {
        mState = STATE_RUBY_RT;
        mpMTagRubyRT = pMTag;
    } else {
        mState = STATE_RUBY;
    }
}

