#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive2D.h"
#include "cGUIInstance.h"
#include "nGUI.h"

// Forward declarations
class MtAABB;
class MtAllocator;
class MtColor;
class MtDTI;
struct MtFloat2;
class MtMatrix;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtRay;
class MtSize;
class MtSizeF;
class MtString;
class MtUI;
class MtVector3;
class cGUIFontFilter;
namespace nGUI { struct BufferObject; }
namespace nGUI { class Draw; }
namespace nGUI { struct MTAG; }
namespace nGUI { struct MessageDrawState; }
namespace nGUI { struct TEXT_STATUS; }
class rGUIFont;
class rGUIMessage;
class uGUI;

// Declarations
class cGUIInstMessage;
class cGUIInstText;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cGUIInstMessage : public cGUIInstNull
{
    friend class cGUIInstText;
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cGUIInstMessage();
    virtual ~cGUIInstMessage();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setAutoWrap(u32 wrapMode);
    bool isAutoWrap() const;
    u32 getAutoWrap() const;
    void setAutoScale(bool e);
    bool isAutoScale() const;
    void setMonospace(bool e);
    bool isMonospace() const;
    void setUseRuby(bool e);
    bool isUseRuby() const;
    void setAnalyzeTag(bool);
    bool isAnalyzeTag() const;
    void setBillboard(u32 type);
    u32 getBillboard() const;
    void setFontSlot(u32 slot);
    u32 getFontSlot() const;
    void setFontFilter0(u32 id);
    u32 getFontFilter0() const;
    void setFontFilter1(u32 id);
    u32 getFontFilter1() const;
    void setFontFilter(u32 id, u32 index);
    u32 getFontFilter(u32 index) const;
    void setLayout(u32 layout);
    u32 getLayout() const;
    void setLetterHAlign(u32 letterHAlign);
    u32 getLetterHAlign() const;
    void setLetterVAlign(u32 letterVAlign);
    u32 getLetterVAlign() const;
    void setLineSpace(s32 space);
    s32 getLineSpace() const;
    void setLetterSpace(s32 space);
    s32 getLetterSpace() const;
    void setMessageId(u32 id);
    u32 getMessageId() const;
    void setMessageIndexName(const MtString& name);
    MT_CTSTR getMessageIndexName() const;
    void setFontSize(const MtSize& size);
    MtSize getFontSize() const;
    void setSize(const MtFloat2& size);
    const MtFloat2 getSize() const;
    void setColor(const MtColor& color);
    MtColor getColor() const;
    void setAlpha(u8 alpha);
    u8 getAlpha() const;
    void setRGB(const MtColor& rgb);
    MtColor getRGB() const;
    void setSamplerState(u32 state);
    u32 getSamplerState() const;
    void setIconColorType(u32 type);
    u32 getIconColorType() const;
    void setMessage(MT_CTSTR msg, u32 length);
    void setMessage(MT_CTSTR msg);
    void setSpecifiedPageMessage(MT_CTSTR, u32);
    void setGenderMessage(MT_CTSTR msg, nGUI::GENDER speakerGender, nGUI::GENDER listenerGender, u32 length);
    void setGenderMessage(MT_CTSTR, nGUI::GENDER, nGUI::GENDER);
    void setDrawChar(bool v, u32 start, u32 end);
    bool isValidMessage(MT_CTSTR msg) const;
    rGUIFont* getFont(u32 index) const;
    bool hasTagDisp() const;
    f32 getMessageWidth() const;
    f32 getMessageHeight() const;
    u32 getLineNum(u32 pageIndex) const;
    f32 getLineHeight(u32 lineIndex, u32 pageIndex) const;
    u32 getPageNum() const;
    u32 getDrawingCharPos() const;
    MtFloat2 getPageSize(u32 pageIndex) const;
    u32 getPageCharCount(u32 pageIndex, bool countIcon) const;
    u32 getLineCharCount(u32 lineIndex, u32 pageIndex, bool countIcon) const;
    MtFloat2 getLinePos(u32 lineIndex, u32 pageIndex) const;
    MtFloat2 getCharPos(u32 charIndex, u32 lineIndex, u32 pageIndex, bool countIcon) const;
    MtSizeF getCharSize(u32 charIndex, u32 lineIndex, u32 pageIndex, bool countIcon) const;
    rGUIMessage* getMessageResource() const;
protected:
    virtual void play(f32 delta);  // vtable slot 11
    virtual void draw(nGUI::Draw& drawObj);  // vtable slot 13
    virtual bool checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay, const MtMatrix* const pInvViewMat) const;  // vtable slot 16
    virtual void invisible();  // vtable slot 17
    virtual void analyzeMessage(MT_CTSTR msg, u32 length, s32 pageIndex);  // vtable slot 24
    virtual void analyzeGenderMessage(MT_CTSTR msg, nGUI::GENDER speakerGender, nGUI::GENDER listenerGender, u32 length);  // vtable slot 25
    virtual void clearMessage();  // vtable slot 26
    void clearDrawMTag();
    virtual void recalcFontSize();  // vtable slot 27
    void setUpdateSize(bool v);
    bool isUpdateSize() const;
    void setCreateDrawInfo(bool v);
    bool isCreateDrawInfo() const;
    void setNotDrawFont(bool v);
    bool isNotDrawFont() const;
    virtual void setUpdateDraw();  // vtable slot 28
    void checkFontFilter();
    cGUIFontFilter* getFontFilterFromId(u32 id) const;
    virtual nGUI::MTAG* getDrawStartMTag() const;  // vtable slot 29
    virtual nGUI::MTAG* getDrawEndMTag() const;  // vtable slot 30
    virtual bool isPageEnd() const;  // vtable slot 31
    void createDrawMTagList(nGUI::MessageDrawState& state);
    void allocBuffer(nGUI::MessageDrawState& state);
    void updateDraw(nGUI::MessageDrawState& state);
    void updateDrawMTagFont(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag);
    void updateDrawMTagColor(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag);
    void updateDrawMTagRGB(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag);
    void updateDrawMTagChar(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag);
    virtual void updateDrawMTagExtend(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag);  // vtable slot 32
    void executeDraw(nGUI::MessageDrawState& state, nGUI::Draw& drawObj);
    virtual void drawMTagExtend(nGUI::Draw& drawObj, nGUI::MTAG* pMTag);  // vtable slot 33
    virtual void calcBillboardMatrix2(MtMatrix& mat, const MtMatrix* invViewMat) const;  // vtable slot 34
    virtual MtAABB calcBoundingBox(const MtMatrix* invViewMat) const;  // vtable slot 18
protected:
    nGUI::MTAG* mpMTag;  // offset: 0xe0
    nGUI::MTAG* mpDrawMTag;  // offset: 0xe8
    f32 mMsgWidth;  // offset: 0xf0
    f32 mMsgHeight;  // offset: 0xf4
    u32 mError;  // offset: 0xf8
    MtColor mColor;  // offset: 0xfc
    MtSize mFontSize;  // offset: 0x100
    MtFloat2 mSize;  // offset: 0x108
    nGUI::BufferObject mVertexObject;  // offset: 0x110
    nGUI::BufferObject mIndexObject;  // offset: 0x128
private:
    u32 mMsgAttr;  // offset: 0x140
    u32 mFontSlot;  // offset: 0x144
    u32 mLayout : 8;  // offset: 0x148
    u32 mLetterHAlign : 2;  // offset: 0x148
    u32 mLetterVAlign : 2;  // offset: 0x148
    u32 mSamplerState : 4;  // offset: 0x148
    u32 mIconColorType : 2;  // offset: 0x148
    u32 mAutoWrap : 2;  // offset: 0x148
    u32 mBillboard : 4;  // offset: 0x148
    u32 padding : 8;  // offset: 0x148
    s32 mLineSpace : 16;  // offset: 0x14c
    s32 mLetterSpace : 16;  // offset: 0x14c
    u32 mMessageId;  // offset: 0x150
    MT_CTSTR mpMessageIndexName;  // offset: 0x158
    u32 mFontFilterId[2];  // offset: 0x160
    nGUI::BufferObject mFFVertexObject[2];  // offset: 0x168
    nGUI::BufferObject mFFIndexObject[2];  // offset: 0x198
    nGUI::MTAG* mpFFDrawMTag[2];  // offset: 0x1c8
public:
    static MyDTI DTI;
private:
    static const u32 ATTR_AUTO_SCALE_W = 1;
    static const u32 ATTR_MONOSPACE = 2;
    static const u32 ATTR_USE_RUBY = 4;
    static const u32 ATTR_ANALYZE_TAG = 8;
    static const u32 ATTR_UPDATE_SIZE = 65536;
    static const u32 ATTR_CREATE_DRAWINFO = 131072;
    static const u32 ATTR_NOT_DRAW_FONT = 262144;
};

class cGUIInstText : public cGUIInstMessage
{
    friend class uGUI;
public:
    enum CONDITION
    {
        CONDITION_STOP = 0,
        CONDITION_NORMAL = 1,
        CONDITION_TIME = 2,
        CONDITION_STAY = 3,
        CONDITION_PAGE = 4,
        CONDITION_DISP = 5,
        CONDITION_NUM = 6,
    };
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cGUIInstText();
    virtual ~cGUIInstText();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void createEventProperty(MtPropertyList& s);  // vtable slot 7
    virtual void setTypingSpeed(f32 speed);  // vtable slot 35
    f32 getTypingSpeed() const;
    u32 getCondition() const;
    void setTextStatus(const nGUI::TEXT_STATUS& status);
    nGUI::TEXT_STATUS getTextStatus() const;
    void requestStay();
    void requestStayCancel();
    void requestNextPage();
    void requestPlaySkip(bool);
    void setTypingEvent(bool v);
    bool isTypingEvent() const;
    void setTypingCodeEvent(bool);
    bool isTypingCodeEvent() const;
    void setPlayingPage(u32 pageIndex, bool play);
    u32 getPlayingPageIndex() const;
protected:
    void setCondition(u32 v);
    void skipPage();
    virtual void play(f32 delta);  // vtable slot 11
    virtual void analyzeMessage(MT_CTSTR msg, u32 length, s32 pageIndex);  // vtable slot 24
    virtual void analyzeGenderMessage(MT_CTSTR msg, nGUI::GENDER speakerGender, nGUI::GENDER listenerGender, u32 length);  // vtable slot 25
    virtual void clearMessage();  // vtable slot 26
    void executeMTag();
    virtual void executeMTagExtend(void* pData);  // vtable slot 36
    virtual nGUI::MTAG* getDrawStartMTag() const;  // vtable slot 29
    virtual nGUI::MTAG* getDrawEndMTag() const;  // vtable slot 30
    virtual bool isPageEnd() const;  // vtable slot 31
    void resetRequest();
private:
    u32 mTextAttr;  // offset: 0x1d8
    f32 mTypingSpeed;  // offset: 0x1dc
    u32 mCondition;  // offset: 0x1e0
    f32 mTextCurrentFrame;  // offset: 0x1e4
    f32 mNowTypingSpeed;  // offset: 0x1e8
    u32 mDrawCharNum;  // offset: 0x1ec
    nGUI::MTAG* mpStartMTag;  // offset: 0x1f0
    nGUI::MTAG* mpNowMTag;  // offset: 0x1f8
public:
    static MyDTI DTI;
private:
    static const u32 ATTR_TYPING_EVENT = 1;
    static const u32 ATTR_TYPING_CODE_EVENT = 2;
    static const u32 ATTR_REQ_STAY_CANCEL = 256;
    static const u32 ATTR_REQ_NEXT_PAGE = 512;
    static const u32 ATTR_REQ_PLAY_SKIP = 1024;
    static const u32 ATTR_REQ_PLAY_SKIP2 = 2048;
    static const u32 ATTR_REQUEST_MASK = 3840;
};

inline void* cGUIInstMessage::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cGUIInstMessage::getAutoWrap() const {
    return this->mAutoWrap;
}

inline u32 cGUIInstMessage::getBillboard() const {
    return this->mBillboard;
}

inline u32 cGUIInstMessage::getFontSlot() const {
    return this->mFontSlot;
}

inline void cGUIInstMessage::setFontFilter0(u32 id) {
    if (this->mFontFilterId[0] != id) {
        this->mFontFilterId[0] = id;
        this->::cGUIInstMessage::checkFontFilter();
    }
}

inline u32 cGUIInstMessage::getFontFilter0() const {
    return this->mFontFilterId[0];
}

inline void cGUIInstMessage::setFontFilter1(u32 id) {
    if (this->mFontFilterId[1] != id) {
        this->mFontFilterId[1] = id;
        this->::cGUIInstMessage::checkFontFilter();
    }
}

inline u32 cGUIInstMessage::getFontFilter1() const {
    return this->mFontFilterId[1];
}

inline u32 cGUIInstMessage::getLayout() const {
    return this->mLayout;
}

inline u32 cGUIInstMessage::getLetterHAlign() const {
    return this->mLetterHAlign;
}

inline u32 cGUIInstMessage::getLetterVAlign() const {
    return this->mLetterVAlign;
}

inline s32 cGUIInstMessage::getLineSpace() const {
    return this->mLineSpace;
}

inline s32 cGUIInstMessage::getLetterSpace() const {
    return this->mLetterSpace;
}

inline u32 cGUIInstMessage::getMessageId() const {
    return this->mMessageId;
}

inline MT_CTSTR cGUIInstMessage::getMessageIndexName() const {
    return this->mpMessageIndexName;
}

inline MtSize cGUIInstMessage::getFontSize() const {
    return this->mFontSize;
}

inline const MtFloat2 cGUIInstMessage::getSize() const {
    return this->mSize;
}

inline u32 cGUIInstMessage::getSamplerState() const {
    return this->mSamplerState;
}

inline void cGUIInstMessage::setIconColorType(u32 type) {
    this->mIconColorType = type;
}

inline u32 cGUIInstMessage::getIconColorType() const {
    return this->mIconColorType;
}

inline void* cGUIInstText::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline f32 cGUIInstText::getTypingSpeed() const {
    return this->mTypingSpeed;
}

inline void cGUIInstText::requestStayCancel() {
    this->mTextAttr = this->mTextAttr | 256u;
}

inline void cGUIInstText::requestNextPage() {
    this->mTextAttr = this->mTextAttr | 512u;
}

inline void cGUIInstText::setTypingEvent(bool v) {
    this->mTextAttr = !v ? (this->mTextAttr & 0xFFFFFFFEu) : (this->mTextAttr | 1u);
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

#include <string.h>
inline MtAllocator* cGUIInstMessage::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cGUIInstMessage::DTI);
}

__attribute__((used)) inline bool cGUIInstMessage::isAutoScale() const {
    // unproven
    return (mMsgAttr & ATTR_AUTO_SCALE_W) != 0;
}

inline void cGUIInstMessage::setMessage(MT_CTSTR msg) {
    if (msg != nullptr) {
        setMessage(msg, strlen(msg));
    } else {
        clearMessage();
    }
}

inline void cGUIInstText::resetRequest() {
    mTextAttr &= ~ATTR_REQUEST_MASK;
}

inline void cGUIInstMessage::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIInstMessage::DTI)->memFree(p_addr);
}

inline void cGUIInstText::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIInstText::DTI)->memFree(p_addr);
}
