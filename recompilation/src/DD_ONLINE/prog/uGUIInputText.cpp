// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIInputText.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nInputText.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../generated/shared/nUnicode.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIInputText::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIInputText::MyDTI uGUIInputText::DTI("uGUIInputText", &::uGUIBase::DTI, 39344ul, 0u, 0u);

MtObject* uGUIInputText::MyDTI::newInstance() const {
    return new (16u) uGUIInputText;
}

void* uGUIInputText::operator new(size_t sz, u32 align) {
    return uGUIInputText::getAllocator()->memAlloc(sz, align, uGUIInputText::DTI.getID());
}

uGUIInputText::uGUIInputText() : uGUIBase(0u, false), mpGUIRes(nullptr), mpINST_Null_all(nullptr), mpINST_msg_text(nullptr), mpOBJ_msg_text_caret(nullptr), mpOBJ_msg_text_wallpaper(nullptr), mpOBJ_msg_text_mask_center(nullptr), mpOBJ_msg_text_Null_txt(nullptr), mIsCaretDisp(false), mIsVisible(false), mIsVisibleWallpaper(false), mMaskSize(MtFloat2::Zero), mInputModeIconWidth(0.0f), mPos(0.0f, 0.0f), mScale(1.0f) {
    mpOBJ_msg_texts.fill(nullptr);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIInputText"), 0u, false);
}

uGUIInputText::~uGUIInputText() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIInputText::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_INPUT_TEXT_GUI"), 129u, 1430112267l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIInputText::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(14u), true);
    setPlay(true);
    setFlowAndInit(3u, false);
    mpINST_Null_all = static_cast<cGUIInstNull*>(getInstance(4u, false));
    mpINST_msg_text = static_cast<cGUIInstAnimation*>(getInstance(3u, false));
    cGUIObjMessage* obj_msg_text = static_cast<cGUIObjMessage*>(getObjectFromId(3u, 20u));
    if (obj_msg_text != nullptr) {
        obj_msg_text->mMsgAttr = obj_msg_text->mMsgAttr & 0xFFFFFFF7u;
        mpOBJ_msg_texts.elems[0] = obj_msg_text;
        cGUIObject* t0 = getObjectFromId(3u, 29u);
        if (t0 != nullptr) {
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 296) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 296)) & 247;
            mpOBJ_msg_texts.elems[1] = static_cast<cGUIObjMessage*>(t0);
            cGUIObject* t1 = getObjectFromId(3u, 30u);
            if (t1 != nullptr) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 296) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 296)) & 247;
                mpOBJ_msg_texts.elems[2] = static_cast<cGUIObjMessage*>(t1);
                cGUIObject* t2 = getObjectFromId(3u, 31u);
                if (t2 != nullptr) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 296) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 296)) & 247;
                    mpOBJ_msg_texts.elems[3] = static_cast<cGUIObjMessage*>(t2);
                }
                mpOBJ_msg_text_caret = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 34u));
                mpOBJ_msg_text_wallpaper = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 40u));
                mpOBJ_msg_text_mask_center = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 37u));
                mpOBJ_msg_text_Null_txt = static_cast<cGUIObjNull*>(getObjectFromId(3u, 39u));
                if (mpINST_Null_all != nullptr) {
                    mpINST_Null_all->setVisible(false);
                    if (mpINST_Null_all != nullptr) {
                        mpINST_Null_all->setExecute(false);
                    }
                }
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIInputText::updateInit);
            } else {
                cGUIObject* t2 = getObjectFromId(3u, 31u);
                if (t2 != nullptr) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 296) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 296)) & 247;
                    mpOBJ_msg_texts.elems[3] = static_cast<cGUIObjMessage*>(t2);
                }
                mpOBJ_msg_text_caret = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 34u));
                mpOBJ_msg_text_wallpaper = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 40u));
                mpOBJ_msg_text_mask_center = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 37u));
                mpOBJ_msg_text_Null_txt = static_cast<cGUIObjNull*>(getObjectFromId(3u, 39u));
                if (mpINST_Null_all != nullptr) {
                    mpINST_Null_all->setVisible(false);
                    if (mpINST_Null_all != nullptr) {
                        mpINST_Null_all->setExecute(false);
                    }
                }
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIInputText::updateInit);
            }
        } else {
            cGUIObject* t1 = getObjectFromId(3u, 30u);
            if (t1 != nullptr) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 296) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 296)) & 247;
                mpOBJ_msg_texts.elems[2] = static_cast<cGUIObjMessage*>(t1);
                cGUIObject* t2 = getObjectFromId(3u, 31u);
                if (t2 != nullptr) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 296) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 296)) & 247;
                    mpOBJ_msg_texts.elems[3] = static_cast<cGUIObjMessage*>(t2);
                }
                mpOBJ_msg_text_caret = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 34u));
                mpOBJ_msg_text_wallpaper = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 40u));
                mpOBJ_msg_text_mask_center = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 37u));
                mpOBJ_msg_text_Null_txt = static_cast<cGUIObjNull*>(getObjectFromId(3u, 39u));
                if (mpINST_Null_all != nullptr) {
                    mpINST_Null_all->setVisible(false);
                    if (mpINST_Null_all != nullptr) {
                        mpINST_Null_all->setExecute(false);
                    }
                }
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIInputText::updateInit);
            } else {
                cGUIObject* t2 = getObjectFromId(3u, 31u);
                if (t2 != nullptr) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 296) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 296)) & 247;
                    mpOBJ_msg_texts.elems[3] = static_cast<cGUIObjMessage*>(t2);
                }
                mpOBJ_msg_text_caret = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 34u));
                mpOBJ_msg_text_wallpaper = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 40u));
                mpOBJ_msg_text_mask_center = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 37u));
                mpOBJ_msg_text_Null_txt = static_cast<cGUIObjNull*>(getObjectFromId(3u, 39u));
                if (mpINST_Null_all != nullptr) {
                    mpINST_Null_all->setVisible(false);
                    if (mpINST_Null_all != nullptr) {
                        mpINST_Null_all->setExecute(false);
                    }
                }
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIInputText::updateInit);
            }
        }
    } else {
        cGUIObject* t0 = getObjectFromId(3u, 29u);
        if (t0 != nullptr) {
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 296) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 296)) & 247;
            mpOBJ_msg_texts.elems[1] = static_cast<cGUIObjMessage*>(t0);
            cGUIObject* t1 = getObjectFromId(3u, 30u);
            if (t1 != nullptr) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 296) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 296)) & 247;
                mpOBJ_msg_texts.elems[2] = static_cast<cGUIObjMessage*>(t1);
                cGUIObject* t2 = getObjectFromId(3u, 31u);
                if (t2 != nullptr) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 296) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 296)) & 247;
                    mpOBJ_msg_texts.elems[3] = static_cast<cGUIObjMessage*>(t2);
                }
                mpOBJ_msg_text_caret = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 34u));
                mpOBJ_msg_text_wallpaper = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 40u));
                mpOBJ_msg_text_mask_center = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 37u));
                mpOBJ_msg_text_Null_txt = static_cast<cGUIObjNull*>(getObjectFromId(3u, 39u));
                if (mpINST_Null_all != nullptr) {
                    mpINST_Null_all->setVisible(false);
                    if (mpINST_Null_all != nullptr) {
                        mpINST_Null_all->setExecute(false);
                    }
                }
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIInputText::updateInit);
            } else {
                cGUIObject* t2 = getObjectFromId(3u, 31u);
                if (t2 != nullptr) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 296) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 296)) & 247;
                    mpOBJ_msg_texts.elems[3] = static_cast<cGUIObjMessage*>(t2);
                }
                mpOBJ_msg_text_caret = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 34u));
                mpOBJ_msg_text_wallpaper = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 40u));
                mpOBJ_msg_text_mask_center = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 37u));
                mpOBJ_msg_text_Null_txt = static_cast<cGUIObjNull*>(getObjectFromId(3u, 39u));
                if (mpINST_Null_all != nullptr) {
                    mpINST_Null_all->setVisible(false);
                    if (mpINST_Null_all != nullptr) {
                        mpINST_Null_all->setExecute(false);
                    }
                }
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIInputText::updateInit);
            }
        } else {
            cGUIObject* t1 = getObjectFromId(3u, 30u);
            if (t1 != nullptr) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 296) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 296)) & 247;
                mpOBJ_msg_texts.elems[2] = static_cast<cGUIObjMessage*>(t1);
                cGUIObject* t2 = getObjectFromId(3u, 31u);
                if (t2 != nullptr) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 296) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 296)) & 247;
                    mpOBJ_msg_texts.elems[3] = static_cast<cGUIObjMessage*>(t2);
                }
                mpOBJ_msg_text_caret = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 34u));
                mpOBJ_msg_text_wallpaper = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 40u));
                mpOBJ_msg_text_mask_center = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 37u));
                mpOBJ_msg_text_Null_txt = static_cast<cGUIObjNull*>(getObjectFromId(3u, 39u));
                if (mpINST_Null_all != nullptr) {
                    mpINST_Null_all->setVisible(false);
                    if (mpINST_Null_all != nullptr) {
                        mpINST_Null_all->setExecute(false);
                    }
                }
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIInputText::updateInit);
            } else {
                cGUIObject* t2 = getObjectFromId(3u, 31u);
                if (t2 != nullptr) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 296) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 296)) & 247;
                    mpOBJ_msg_texts.elems[3] = static_cast<cGUIObjMessage*>(t2);
                }
                mpOBJ_msg_text_caret = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 34u));
                mpOBJ_msg_text_wallpaper = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 40u));
                mpOBJ_msg_text_mask_center = static_cast<cGUIObjPolygon*>(getObjectFromId(3u, 37u));
                mpOBJ_msg_text_Null_txt = static_cast<cGUIObjNull*>(getObjectFromId(3u, 39u));
                if (mpINST_Null_all != nullptr) {
                    mpINST_Null_all->setVisible(false);
                    if (mpINST_Null_all != nullptr) {
                        mpINST_Null_all->setExecute(false);
                    }
                }
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIInputText::updateInit);
            }
        }
    }
}

void uGUIInputText::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIInputText::updateIdle);
}

void uGUIInputText::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIInputText::moveAfter() {
    this->uGUIBase::moveAfter();
    if (mpINST_Null_all == nullptr) {
        return;
    }
    mpINST_Null_all->setScaleX(mScale);
    mpINST_Null_all->setScaleY(mScale);
    mpINST_Null_all->setPositionX(mPos.x);
    mpINST_Null_all->setPositionY(mPos.y);
}

f32 uGUIInputText::getCaretWidth() const {
    if (mpOBJ_msg_text_caret != nullptr) {
        return mpOBJ_msg_text_caret->mSize.x;
    } else {
        return MtFloat2::Zero.x;
    }
}

__attribute__((weak)) void uGUIInputText::setPosScale(const cGUIObjMessage* objMessage, const MtVector3& unitPos, f32 scale) {
    DDON_STUB("uGUIInputText::setPosScale")
    /* stub */
}

void uGUIInputText::setProperty(const MtFloat2& pos, const MtSize& fontSize, const MtFloat2& messageSize, u32 autoWrap, u32 layout, u32 controlPoint, f32 instNullScale, f32 inputModeIconWidth, bool isWallpaper, const MtFloat2* maskSize) {
    if (mpOBJ_msg_text_caret != nullptr) {
        MtFloat2 caret_size = mpOBJ_msg_text_caret->getSize();
        caret_size.y = static_cast<f32>(fontSize.h) + 4.0f;
        mpOBJ_msg_text_caret->setSize(caret_size);
    }
    for (u32 i = 0; i < 4; ++i) {
        cGUIObjMessage* const obj_msg_text = mpOBJ_msg_texts[i];
        if (obj_msg_text != nullptr) {
            obj_msg_text->setFontSize(fontSize);
            obj_msg_text->setSize(messageSize);
            obj_msg_text->setAutoWrap(autoWrap);
            obj_msg_text->setLayout(layout);
            obj_msg_text->setControlPoint(controlPoint);
        }
    }
    const MtFloat2 mask_size = maskSize != nullptr ? *maskSize : messageSize;
    cGUIUtility::setSize(mpOBJ_msg_text_wallpaper, mask_size);
    cGUIUtility::setSize(mpOBJ_msg_text_mask_center, mask_size);
    mMaskSize = mask_size;
    if (mpOBJ_msg_text_wallpaper != nullptr) {
        mpOBJ_msg_text_wallpaper->setControlPoint(controlPoint);
    }
    if (mpOBJ_msg_text_mask_center != nullptr) {
        mpOBJ_msg_text_mask_center->setControlPoint(controlPoint);
    }
    mIsVisibleWallpaper = isWallpaper;
    mInputModeIconWidth = inputModeIconWidth;
    setPosScale(pos, instNullScale);
}

void uGUIInputText::setProperty(const cGUIObjMessage* objMessage, const MtVector3& unitPos, f32 instNullScale, f32 inputModeIconWidth, const cGUIObjPolygon* objMask) {
    if (objMessage == nullptr) {
        return;
    }
    
    __m128 t1;
    __builtin_memcpy(&t1, &objMessage->mMat.m[3], sizeof(t1));
    const auto t2 = decltype(t1){unitPos.x, unitPos.y} + t1;
    MtFloat2 pos;
    __builtin_memcpy(&pos, &t2, sizeof(pos));
    
    const MtSize font_size = objMessage->mFontSize;
    const MtFloat2 message_size = objMessage->getSize();
    const u32 auto_wrap = objMessage->getAutoWrap();
    const u32 layout = objMessage->getLayout();
    const u32 control_point = objMessage->getControlPoint();
    
    const MtFloat2* mask_size_ptr = nullptr;
    MtFloat2 mask_size;
    if (objMask != nullptr) {
        mask_size = objMask->getSize();
        mask_size_ptr = &mask_size;
    }
    
    setProperty(pos, font_size, message_size, auto_wrap, layout, control_point,
                instNullScale, inputModeIconWidth, false, mask_size_ptr);
}

const MtRectF& uGUIInputText::applyInputTextContext(const nInputText::Context& inputTextContext) {
    auto GetCharLinePos = [](u32& lineCharIndex, u32& lineIndex, const cGUIObjMessage* objMessage, u32 charIndex) {
        u32 line_char_index = charIndex;
        u32 line_index = 0;
        const u32 line_num = objMessage->getLineNum(0u);
        for (; line_index < line_num; line_index++) {
            const u32 line_char_count = objMessage->getLineCharCount(line_index, 0u, true);
            if (line_char_index < line_char_count) {
                break;
            }
            line_char_index -= line_char_count;
        }
        lineCharIndex = line_char_index;
        lineIndex = line_index;
    };
    MtRectF comp_rect;
    
    mInputString.copy(inputTextContext.mInputString);
    mDispString.copy(inputTextContext.mInputString);
    mConvertInfo.copy(inputTextContext.mConvertInfo);
    
    const u32 comp_char_count = mConvertInfo.mString.getCharacterCount();
    if (comp_char_count != 0) {
        mDispString.insert(static_cast<wchar_t*>(mConvertInfo.mString));
    }
    
    mIsCaretDisp = inputTextContext.mCaretDisp;
    mIsVisible = true;
    replacePriority(14u);
    
    if (mInputModeIconWidth > 0.0f) {
        MtFloat2 mask_size = mMaskSize;
        if (inputTextContext.mIsImeOn) {
            mask_size.x -= mInputModeIconWidth;
        }
        cGUIUtility::setSize(mpOBJ_msg_text_mask_center, mask_size);
    }
    
    cGUIObjMessage* const obj_msg_fixed = mpOBJ_msg_texts[0];
    if (obj_msg_fixed != nullptr) {
        mText = mDispString.getUtf8();
        if (mText.length() == 0) {
            mText += " ";
        }
        obj_msg_fixed->setMessage(mText);
    
        const u32 input_char_index = mInputString.getCharacterIndex();
        const u32 disp_char_count = mDispString.getCharacterCount();
        const u32 comp_caret_pos = comp_char_count != 0 ? mConvertInfo.getCaretPos() : 0;
        const u32 caret_char_index = input_char_index + comp_caret_pos;
        updateCaretPosition(caret_char_index, disp_char_count, obj_msg_fixed);
        const MtPointF text_offset = updateTextPosition();
    
        if (comp_char_count != 0) {
            u32 comp_target_start_char_index = comp_char_count;
            u32 comp_target_end_char_index = comp_char_count;
            mConvertInfo.mString.moveTop();
            for (u32 i = 0; i < comp_char_count; i++) {
                const nInputText::CHARACTER_ATTRIBUTE char_attr = mConvertInfo.getCharacterAttribute(i);
                if (char_attr == nInputText::CHARACTER_ATTRIBUTE_CONVERTING) {
                    comp_target_start_char_index = mConvertInfo.mString.getCharacterIndex();
                    break;
                }
                mConvertInfo.mString.forward();
            }
            if (comp_target_start_char_index < comp_char_count) {
                for (u32 i = comp_target_start_char_index + 1; i < comp_char_count; i++) {
                    mConvertInfo.mString.forward();
                    const nInputText::CHARACTER_ATTRIBUTE char_attr = mConvertInfo.getCharacterAttribute(i);
                    if (char_attr != nInputText::CHARACTER_ATTRIBUTE_CONVERTING) {
                        comp_target_end_char_index = mConvertInfo.mString.getCharacterIndex();
                        break;
                    }
                }
            }
    
            if (comp_target_start_char_index < comp_target_end_char_index) {
                const u32 comp_target_char_count = comp_target_end_char_index - comp_target_start_char_index;
                const u32 comp_start_char_index = input_char_index + comp_target_start_char_index;
                const u32 comp_end_char_index = comp_start_char_index + comp_target_char_count - 1;
    
                u32 comp_start_line_index = 0;
                u32 comp_start_line_char_index = 0;
                GetCharLinePos(comp_start_line_char_index, comp_start_line_index, obj_msg_fixed, comp_start_char_index);
                u32 comp_end_line_index = 0;
                u32 comp_end_line_char_index = 0;
                GetCharLinePos(comp_end_line_char_index, comp_end_line_index, obj_msg_fixed, comp_end_char_index);
    
                const MtFloat2 comp_start_pos = obj_msg_fixed->getCharPos(comp_start_line_char_index, comp_start_line_index, 0u, true);
                const MtFloat2 comp_end_pos = obj_msg_fixed->getCharPos(comp_end_line_char_index, comp_end_line_index, 0u, true);
                const MtSizeF comp_end_size = obj_msg_fixed->getCharSize(comp_end_line_char_index, comp_end_line_index, 0u, true);
    
                if (comp_start_line_index == comp_end_line_index) {
                    comp_rect.l = comp_start_pos.x;
                    comp_rect.r = comp_end_pos.x + comp_end_size.w;
                } else {
                    comp_rect.l = 0.0f;
                    comp_rect.r = obj_msg_fixed->getMessageWidth();
                }
                comp_rect.t = comp_start_pos.y;
                comp_rect.b = comp_end_pos.y + comp_end_size.h;
                comp_rect += text_offset;
                comp_rect *= mScale;
                comp_rect += mPos;
            }
        }
    }
    
    mCompositionRect = comp_rect;
    return mCompositionRect;
}

void uGUIInputText::updateCaretPosition(u32 characterIndex, u32 characterCount, const cGUIObjMessage* objMessage) {
    if (objMessage == nullptr) {
        return;
    }
    MtFloat2 char_pos;
    if (characterIndex == 0 || characterIndex < characterCount) {
        u32 line_char_index = characterIndex;
        u32 line_index = 0;
        const u32 line_num = objMessage->getLineNum(0);
        for (; line_index < line_num; ++line_index) {
            const u32 line_char_count = objMessage->getLineCharCount(line_index, 0, true);
            if (line_char_index < line_char_count) {
                break;
            }
            line_char_index -= line_char_count;
        }
        char_pos = objMessage->getCharPos(line_char_index, line_index, 0, true);
    } else {
        u32 line_char_index = characterCount - 1;
        u32 line_index = 0;
        const u32 line_num = objMessage->getLineNum(0);
        for (; line_index < line_num; ++line_index) {
            const u32 line_char_count = objMessage->getLineCharCount(line_index, 0, true);
            if (line_char_index < line_char_count) {
                break;
            }
            line_char_index -= line_char_count;
        }
        char_pos = objMessage->getCharPos(line_char_index, line_index, 0, true);
        const MtSizeF char_size = objMessage->getCharSize(line_char_index, line_index, 0, true);
        char_pos.x += char_size.w;
    }
        MtFloat2 q = char_pos;
    const f32 caret_x = objMessage->getPosition().x + q.x;
    const f32 caret_y = objMessage->getPosition().y + q.y;
    const f32 last_caret_x = cGUIUtility::getPosX(mpOBJ_msg_text_caret);
    const f32 last_caret_y = cGUIUtility::getPosY(mpOBJ_msg_text_caret);
    if (caret_x != last_caret_x || caret_y != last_caret_y) {
        cGUIUtility::setPosX(mpOBJ_msg_text_caret, caret_x);
        cGUIUtility::setPosY(mpOBJ_msg_text_caret, caret_y);
    }
}

MtPointF uGUIInputText::updateTextPosition() {
    f32 offset_x = 0.0f;
    f32 offset_y = 0.0f;
    MtSizeF mask_size = cGUIUtility::getSize(mpOBJ_msg_text_mask_center);
    cGUIObjMessage* const obj_message = mpOBJ_msg_texts[0];
    if (obj_message != nullptr) {
        const f32 caret_x = cGUIUtility::getPosX(mpOBJ_msg_text_caret);
        const f32 caret_y = cGUIUtility::getPosY(mpOBJ_msg_text_caret);
        MtRectF caret_rect(MtSizeF(cGUIUtility::getSize(mpOBJ_msg_text_caret)));
        caret_rect.move(MtPointF(caret_x, caret_y));
        if (obj_message->isAutoWrap()) {
            if (caret_rect.t < 0.0f) {
                offset_y = -caret_rect.t;
            } else if (caret_rect.b > mask_size.h) {
                offset_y = mask_size.h - caret_rect.b;
            }
        } else {
            if (caret_rect.l < 0.0f) {
                offset_x = -caret_rect.l;
            } else if (caret_rect.r > mask_size.w) {
                offset_x = mask_size.w - caret_rect.r;
            }
        }
    }
    cGUIUtility::setPosX(mpOBJ_msg_text_Null_txt, offset_x);
    cGUIUtility::setPosY(mpOBJ_msg_text_Null_txt, offset_y);
    return MtPointF(offset_x, offset_y);
}

bool uGUIInputText::isTextVisible() const {
    if (!mIsVisible) {
        if (mpINST_Null_all != nullptr) {
            return static_cast<bool>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpINST_Null_all) + 88)) & 1);
        } else {
            return false;
        }
    } else {
        return true;
    }
}

__attribute__((weak)) void uGUIInputText::updateIdle() {
    DDON_STUB("uGUIInputText::updateIdle")
    /* stub */
}

const MtDTI& uGUIInputText::getDTI() const {
    return uGUIInputText::DTI;
}

