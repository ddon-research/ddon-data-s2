#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "nGUI.h"

// Forward declarations
class MtAABB;
class MtAllocator;
class MtColor;
class MtDTI;
struct MtFloat2;
struct MtFloat4;
class MtMatrix;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtRay;
class MtRect;
class MtRectF;
class MtSize;
class MtSizeF;
class MtString;
class MtUI;
class MtVector3;
class MtVector4;
class cGUIFontFilter;
class cGUIInstAnimation;
class cGUIUtility;
namespace nDraw { class VertexBuffer; }
namespace nGUI { struct ANIMATION; }
namespace nGUI { struct BufferObject; }
namespace nGUI { struct DRAW_LIST; }
namespace nGUI { class Draw; }
namespace nGUI { struct MTAG; }
namespace nGUI { struct MessageDrawState; }
namespace nGUI { struct OBJECT; }
namespace nGUI { struct PARAM; }
namespace nGUI { struct PARAM_WORK; }
namespace nGUI { struct SEQUENCE; }
namespace nGUI { struct TEXTURE; }
namespace nGUI { struct TEXT_STATUS; }
class rGUI;
class rGUIFont;
class rGUIMessage;
class uGUI;
class uGUIAnnounce;
class uGUIBase;
class uGUIBrowserBG;
class uGUICharacterEdit;
class uGUIChat;
class uGUIClanEditBase;
class uGUIClanStatus;
class uGUIClanStatusBase;
class uGUIEntryBoardInfo;
class uGUIExHint;
class uGUIGameMenu;
class uGUIGauge;
class uGUIGaugeArts;
class uGUIGaugeNpc;
class uGUIInputText;
class uGUIItem01;
class uGUIKeyConfig;
class uGUIMap;
class uGUIMyRoomPopup;
class uGUIQuestActive;
class uGUIQuestList;
class uGUIQueueAnnouncePawn;
class uGUIQueueAnnounceQuestAllClear;
class uGUISkill;
class uGUITitle;

// Declarations
class cGUIObj2D;
class cGUIObjChildAnimationRoot;
class cGUIObjColorAdjust;
class cGUIObjMessage;
class cGUIObjNull;
class cGUIObjPolygon;
class cGUIObjRoot;
class cGUIObjScissorMask;
class cGUIObjText;
class cGUIObjTexture;
class cGUIObjTextureSet;
class cGUIObject;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cGUIObject : public MtObject
{
    friend class cGUIInstAnimation;
    friend class cGUIObjChildAnimationRoot;
    friend class cGUIObjMessage;
    friend class cGUIObjRoot;
    friend class cGUIObjScissorMask;
    friend class cGUIObjText;
    friend class cGUIObjTexture;
    friend class cGUIUtility;
    friend class uGUIBase;
    friend class uGUIBrowserBG;
    friend class uGUIGauge;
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
    cGUIObject();
    virtual ~cGUIObject();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool isDrawableStatic() const;  // vtable slot 6
    u32 msgCheckHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay);
    const MtMatrix& getMatrix() const;
    void setPriority(u32 prio);
    u32 getPriority() const;
    uGUI* getUnit();
    void setResource(rGUI* pResource);
    rGUI* getResource() const;
    u32 getId() const;
    void setVisible(bool v);
    bool isVisible() const;
    void setLoop(bool v);
    bool isLoop() const;
    void setFixFrame(bool v);
    bool isFixFrame() const;
    bool isPlayable() const;
    bool isAutoClear() const;
    void setAutoClear(bool e);
    bool isMoveFrame() const;
    bool is3D() const;
    bool isAnimate() const;
    void setFrameCount(u32 count);
    u32 getFrameCount() const;
    void setLoopStartFrame(u32 loopFrame);
    u32 getLoopStartFrame() const;
    void setCurrentFrame(f32 frame, bool changeFixFrame);
    f32 getCurrentFrame() const;
    cGUIObject* getChild() const;
    cGUIObject* getNext() const;
    cGUIObject* getParent() const;
    cGUIObjRoot* getRoot();
    u32 getChildNum(bool tree) const;
    cGUIObject* getObjectFromId(u32 id) const;
    const nGUI::PARAM* getPropertyParam(MT_CTSTR pPropertyName) const;
    MtRect getBoundingBox2D() const;
    MtAABB getBoundingBox3D() const;
    virtual MtAABB calcBoundingBox() const;  // vtable slot 7
    virtual u32 getValidResolutionAdjust() const;  // vtable slot 8
    u32 getParentResolutionAdjust() const;
    bool isDeleteChild() const;
    void setDeleteChild(bool IsNewDeleteChild);
protected:
    virtual void init();  // vtable slot 9
    virtual void initProperty();  // vtable slot 10
    virtual void play(f32 delta) {}  // vtable slot 11
    virtual void beginDraw(nGUI::Draw& drawObj) {}  // vtable slot 12
    virtual void draw(nGUI::Draw& drawObj) {}  // vtable slot 13
    virtual void endDraw(nGUI::Draw& drawObj) {}  // vtable slot 14
    virtual void calcMatrix(const MtMatrix& wmat);  // vtable slot 15
    virtual bool checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay) const;  // vtable slot 16
    void sort();
    void msgInvisible();
    virtual void invisible() {}  // vtable slot 17
    void setPlayable(bool v);
    void setMoveFrame(bool v);
    void setUpdateMatrix(bool v);
    bool isUpdateMatrix() const;
    void setUpdateMatrixOld(bool v);
    bool isUpdateMatrixOld() const;
    void setUpdatePriority(bool v);
    bool isUpdatePriority() const;
    void setExecuteMsg(bool v);
    bool isExecuteMsg() const;
    virtual void setUpdateDraw() {}  // vtable slot 18
    virtual void setParentResolutionAdjust(u32 type);  // vtable slot 19
    void setDrawable(bool v);
    bool isDrawable() const;
    virtual void* memAlloc(u32 size);  // vtable slot 20
    virtual void memFree(void* p_addr);  // vtable slot 21
private:
    void setUnit(uGUI* pUnit);
    void setId(const u32 id);
    void set3D(bool v);
    void setAnimate(bool v);
    void setUpdateParentMatrix(bool v);
    bool isUpdateParentMatrix() const;
    void setChild(cGUIObject* pObject);
    void setNext(cGUIObject* pObject);
    void setParent(cGUIObject* pObject);
    void setObjectInfo(nGUI::OBJECT* pObjectInfo, nGUI::PARAM_WORK* pParamWork);
    nGUI::OBJECT* getObjectInfo() const;
    virtual void setExtendData(void* pData) {}  // vtable slot 22
protected:
    MtMatrix mMat;  // offset: 0x10
private:
    u32 mId;  // offset: 0x50
    u32 mAttr;  // offset: 0x54
    f32 mCurrentFrame;  // offset: 0x58
    u32 mFrameCount : 16;  // offset: 0x5c
    u32 mLoopStartFrame : 16;  // offset: 0x5c
    u32 mPriority : 16;  // offset: 0x60
    u32 mParentResolutionAdjust : 4;  // offset: 0x60
    u32 mAnimateParamNum : 8;  // offset: 0x60
    u32 mDeleteChild : 1;  // offset: 0x60
    nGUI::PARAM_WORK* mpParamWork;  // offset: 0x68
    cGUIObject* mpChild;  // offset: 0x70
    cGUIObject* mpNext;  // offset: 0x78
    cGUIObject* mpParent;  // offset: 0x80
    uGUI* mpUnit;  // offset: 0x88
    rGUI* mpResource;  // offset: 0x90
    nGUI::OBJECT* mpObjectInfo;  // offset: 0x98
public:
    static MyDTI DTI;
private:
    static const u32 ATTR_VISIBLE = 1;
    static const u32 ATTR_LOOP = 4;
    static const u32 ATTR_FIX_FRAME = 8;
    static const u32 ATTR_PLAYABLE = 16;
    static const u32 ATTR_AUTO_CLEAR = 32;
    static const u32 ATTR_MOVE_FRAME = 65536;
    static const u32 ATTR_UPDATE_MATRIX = 131072;
    static const u32 ATTR_UPDATE_MATRIX_OLD = 262144;
    static const u32 ATTR_UPDATE_PRIORITY = 524288;
    static const u32 ATTR_SORT_CHILD = 1048576;
    static const u32 ATTR_EXECUTE_MSG = 2097152;
    static const u32 ATTR_3D = 4194304;
    static const u32 ATTR_ANIMATE = 8388608;
    static const u32 ATTR_UPDATE_PARENT_MATRIX = 16777216;
    static const u32 ATTR_DRAWABLE = 33554432;
};

class cGUIObj2D : public cGUIObject
{
    friend class uGUIBase;
    friend class uGUIBrowserBG;
    friend class uGUIEntryBoardInfo;
    friend class uGUIGaugeArts;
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
    cGUIObj2D();
    virtual ~cGUIObj2D();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setPosition(const MtVector4& pos);
    const MtVector4& getPosition() const;
    void setPositionX(f32 v);
    f32 getPositionX() const;
    void setPositionY(f32 v);
    f32 getPositionY() const;
    void setPositionZ(f32 v);
    f32 getPositionZ() const;
    void setRotation(const MtVector4& rot);
    const MtVector4& getRotation() const;
    void setRotationX(f32 v);
    f32 getRotationX() const;
    void setRotationY(f32 v);
    f32 getRotationY() const;
    void setRotationZ(f32 v);
    f32 getRotationZ() const;
    void setControlPoint(u32 cp);
    u32 getControlPoint() const;
    u32 getControlPointH() const;
    u32 getControlPointV() const;
    void setReferencePosition(bool v);
    bool isReferencePosition() const;
    void setReferenceRotation(bool v);
    bool isReferenceRotation() const;
    void setReferenceScaleX(u32 type);
    u32 getReferenceScaleX() const;
    void setReferenceScaleY(u32 type);
    u32 getReferenceScaleY() const;
    void setReferenceScaleZ(u32 type);
    u32 getReferenceScaleZ() const;
    void getRectFromSize(MtRectF& rect, const MtFloat2& size) const;
protected:
    virtual void calcMatrix(const MtMatrix& wmat);  // vtable slot 15
    void calcBoundingPosition(MtVector3* pPosition, const MtFloat2& size, f32 ratio) const;
    bool checkHitLine(const MtVector3* pLine, u32 lineNum, const MtVector3& pt) const;
protected:
    MtVector4 mPosition;  // offset: 0xa0
    MtVector4 mRotation;  // offset: 0xb0
    u32 mControlPoint : 4;  // offset: 0xc0
    u32 mReferencePosition : 1;  // offset: 0xc0
    u32 mReferenceRotation : 1;  // offset: 0xc0
    u32 mReferenceScaleX : 2;  // offset: 0xc0
    u32 mReferenceScaleY : 2;  // offset: 0xc0
    u32 mReferenceScaleZ : 2;  // offset: 0xc0
    u32 padding : 20;  // offset: 0xc0
public:
    static MyDTI DTI;
    static const u32 CTRLPNT_LEFT = 0;
    static const u32 CTRLPNT_CENTERH = 1;
    static const u32 CTRLPNT_RIGHT = 2;
    static const u32 CTRLPNT_TOP = 0;
    static const u32 CTRLPNT_CENTERV = 4;
    static const u32 CTRLPNT_BOTTOM = 8;
    static const u32 CTRLPNT_LT = 0;
    static const u32 CTRLPNT_H_MASK = 3;
    static const u32 CTRLPNT_V_MASK = 12;
};

class cGUIObjColorAdjust : public cGUIObject
{
    friend class uGUIAnnounce;
    friend class uGUIGaugeNpc;
    friend class uGUIQueueAnnounceQuestAllClear;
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
    cGUIObjColorAdjust();
    virtual ~cGUIObjColorAdjust();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool isDrawableStatic() const;  // vtable slot 6
    void setColorControl(u32 type);
    u32 getColorControl() const;
    void setColorScale(const MtVector4& color);
    MtVector4 getColorScale() const;
    void setAmbientColor(const MtColor& color);
    MtColor getAmbientColor() const;
    void setSaturation(f32 v);
    f32 getSaturation() const;
protected:
    virtual void beginDraw(nGUI::Draw& drawObj);  // vtable slot 12
    virtual void endDraw(nGUI::Draw& drawObj);  // vtable slot 14
private:
    u32 mColorControl : 4;  // offset: 0xa0
    u32 padding : 28;  // offset: 0xa0
    MtColor mAmbientColor;  // offset: 0xa4
    MtVector4 mColorScale;  // offset: 0xb0
public:
    static MyDTI DTI;
};

class cGUIObjMessage : public cGUIObj2D
{
    friend class uGUIAnnounce;
    friend class uGUIBase;
    friend class uGUICharacterEdit;
    friend class uGUIChat;
    friend class uGUIClanEditBase;
    friend class uGUIClanStatus;
    friend class uGUIClanStatusBase;
    friend class uGUIExHint;
    friend class uGUIGameMenu;
    friend class uGUIInputText;
    friend class uGUIKeyConfig;
    friend class uGUIMap;
    friend class uGUIMyRoomPopup;
    friend class uGUIQuestActive;
    friend class uGUIQuestList;
    friend class uGUISkill;
    friend class uGUITitle;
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
    cGUIObjMessage();
    virtual ~cGUIObjMessage();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool isDrawableStatic() const;  // vtable slot 6
    void setAutoWrap(u32 wrapMode);
    bool isAutoWrap() const;
    u32 getAutoWrap() const;
    void setAutoScale(bool e);
    bool isAutoScale() const;
    void setMonospace(bool e);
    bool isMonospace() const;
    void setUseRuby(bool e);
    bool isUseRuby() const;
    void setAnalyzeTag(bool e);
    bool isAnalyzeTag() const;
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
    void setResolutionAdjust(u32 type);
    u32 getResolutionAdjust() const;
    virtual u32 getValidResolutionAdjust() const;  // vtable slot 8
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
    virtual MtAABB calcBoundingBox() const;  // vtable slot 7
    rGUIMessage* getMessageResource() const;
protected:
    virtual void play(f32 delta);  // vtable slot 11
    void updateSamplerState();
    virtual void draw(nGUI::Draw& drawObj);  // vtable slot 13
    virtual bool checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay) const;  // vtable slot 16
    virtual void invisible();  // vtable slot 17
    virtual void analyzeMessage(MT_CTSTR msg, u32 length, s32 pageIndex);  // vtable slot 23
    virtual void analyzeGenderMessage(MT_CTSTR msg, nGUI::GENDER speakerGender, nGUI::GENDER listenerGender, u32 length);  // vtable slot 24
    virtual void clearMessage();  // vtable slot 25
    void clearDrawMTag();
    virtual void recalcFontSize();  // vtable slot 26
    void setUpdateSize(bool v);
    bool isUpdateSize() const;
    void setCreateDrawInfo(bool v);
    bool isCreateDrawInfo() const;
    void setNotDrawFont(bool v);
    bool isNotDrawFont() const;
    virtual void setUpdateDraw();  // vtable slot 18
    void checkFontFilter();
    cGUIFontFilter* getFontFilterFromId(u32 id) const;
    virtual nGUI::MTAG* getDrawStartMTag() const;  // vtable slot 27
    virtual nGUI::MTAG* getDrawEndMTag() const;  // vtable slot 28
    virtual bool isPageEnd() const;  // vtable slot 29
    void createDrawMTagList(nGUI::MessageDrawState& state);
    void allocBuffer(nGUI::MessageDrawState& state);
    void updateDraw(nGUI::MessageDrawState& state);
    void updateDrawMTagFont(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag);
    void updateDrawMTagColor(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag);
    void updateDrawMTagRGB(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag);
    void updateDrawMTagChar(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag);
    virtual void updateDrawMTagExtend(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag);  // vtable slot 30
    void executeDraw(nGUI::MessageDrawState& state, nGUI::Draw& drawObj);
    virtual void drawMTagExtend(nGUI::Draw& drawObj, nGUI::MTAG* pMTag);  // vtable slot 31
protected:
    nGUI::MTAG* mpMTag;  // offset: 0xc8
    nGUI::MTAG* mpDrawMTag;  // offset: 0xd0
    f32 mMsgWidth;  // offset: 0xd8
    f32 mMsgHeight;  // offset: 0xdc
    u32 mError;  // offset: 0xe0
    MtColor mColor;  // offset: 0xe4
    MtSize mFontSize;  // offset: 0xe8
    MtFloat2 mSize;  // offset: 0xf0
    nGUI::BufferObject mVertexObject;  // offset: 0xf8
    nGUI::BufferObject mIndexObject;  // offset: 0x110
private:
    u32 mMsgAttr;  // offset: 0x128
    u32 mFontSlot;  // offset: 0x12c
    u32 mLayout : 8;  // offset: 0x130
    u32 mLetterHAlign : 2;  // offset: 0x130
    u32 mLetterVAlign : 2;  // offset: 0x130
    u32 mSamplerState : 4;  // offset: 0x130
    u32 mIconColorType : 2;  // offset: 0x130
    u32 mAutoWrap : 2;  // offset: 0x130
    u32 mResolutionAdjust : 4;  // offset: 0x130
    u32 : 8;
    s32 mLineSpace : 16;  // offset: 0x134
    s32 mLetterSpace : 16;  // offset: 0x134
    u32 mMessageId;  // offset: 0x138
    MT_CTSTR mpMessageIndexName;  // offset: 0x140
    u32 mFontFilterId[2];  // offset: 0x148
    nGUI::BufferObject mFFVertexObject[2];  // offset: 0x150
    nGUI::BufferObject mFFIndexObject[2];  // offset: 0x180
    nGUI::MTAG* mpFFDrawMTag[2];  // offset: 0x1b0
    u32 mOldSamplerState : 4;  // offset: 0x1c0
    u32 mSamplerChangeFlag : 1;  // offset: 0x1c0
    u32 mSamplerPadding : 27;  // offset: 0x1c0
public:
    static MyDTI DTI;
    static const u32 ATTR_AUTO_SCALE_W = 1;
    static const u32 ATTR_MONOSPACE = 2;
    static const u32 ATTR_USE_RUBY = 4;
    static const u32 ATTR_ANALYZE_TAG = 8;
    static const u32 ATTR_UPDATE_SIZE = 65536;
    static const u32 ATTR_CREATE_DRAWINFO = 131072;
    static const u32 ATTR_NOT_DRAW_FONT = 262144;
};

class cGUIObjNull : public cGUIObj2D
{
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
    cGUIObjNull();
    virtual ~cGUIObjNull();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setScaleX(f32 v);
    f32 getScaleX() const;
    void setScaleY(f32 v);
    f32 getScaleY() const;
    void setScaleZ(f32 v);
    f32 getScaleZ() const;
protected:
    virtual void calcMatrix(const MtMatrix& wmat);  // vtable slot 15
protected:
    MtVector4 mScale;  // offset: 0xd0
public:
    static MyDTI DTI;
};

class cGUIObjPolygon : public cGUIObj2D
{
    friend class uGUIBase;
    friend class uGUIClanStatus;
    friend class uGUIInputText;
    friend class uGUIItem01;
    friend class uGUIMap;
public:
    enum VERTEX
    {
        VERTEX_LT = 0,
        VERTEX_RT = 1,
        VERTEX_LB = 2,
        VERTEX_RB = 3,
        VERTEX_NUM = 4,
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
    cGUIObjPolygon();
    virtual ~cGUIObjPolygon();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool isDrawableStatic() const;  // vtable slot 6
    void setMaskType(u32 v);
    u32 getMaskType() const;
    void setVertexColorLT(const MtColor& color);
    MtColor getVertexColorLT() const;
    void setVertexColorRT(const MtColor& color);
    MtColor getVertexColorRT() const;
    void setVertexColorLB(const MtColor& color);
    MtColor getVertexColorLB() const;
    void setVertexColorRB(const MtColor& color);
    MtColor getVertexColorRB() const;
    void setVertexColorUp(const MtColor& color);
    MtColor getVertexColorUp() const;
    void setVertexColorDown(const MtColor& color);
    MtColor getVertexColorDown() const;
    void setVertexColorLeft(const MtColor& color);
    MtColor getVertexColorLeft() const;
    void setVertexColorRight(const MtColor& color);
    MtColor getVertexColorRight() const;
    virtual void setVertexColor(const MtColor& color);  // vtable slot 23
    MtColor getVertexColor() const;
    void setColor(const MtColor& color, u32 index);
    MtColor getColor(u32 index) const;
    virtual void setVertexAlpha(u8 alpha);  // vtable slot 24
    u8 getVertexAlpha() const;
    void setAlpha(u8 alpha, u32 index);
    u8 getAlpha(u32 index) const;
    virtual void setVertexRGB(const MtColor& rgb);  // vtable slot 25
    MtColor getVertexRGB() const;
    void setRGB(const MtColor& rgb, u32 index);
    MtColor getRGB(u32 index) const;
    void setBlendState(u32 state);
    u32 getBlendState() const;
    void setReverseClockwise(bool v);
    bool isReverseClockwise() const;
    virtual void setSize(const MtFloat2& size);  // vtable slot 26
    const MtFloat2 getSize() const;
    virtual MtAABB calcBoundingBox() const;  // vtable slot 7
protected:
    virtual void beginDraw(nGUI::Draw& drawObj);  // vtable slot 12
    virtual void draw(nGUI::Draw& drawObj);  // vtable slot 13
    virtual void endDraw(nGUI::Draw& drawObj);  // vtable slot 14
    virtual bool checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay) const;  // vtable slot 16
    void applyMask(nGUI::Draw& drawObj);
    virtual void setUpdateDraw();  // vtable slot 18
    void updateColorState();
protected:
    MtColor mColor[4];  // offset: 0xc4
    MtFloat2 mSize;  // offset: 0xd4
    nGUI::BufferObject mVertexObject;  // offset: 0xe0
private:
    u32 mMaskType : 4;  // offset: 0xf8
    u32 mBlendState : 8;  // offset: 0xf8
    u32 mPolygonAttr : 16;  // offset: 0xf8
public:
    static MyDTI DTI;
protected:
    static const u32 ATTR_RCW = 1;
};

class cGUIObjRoot : public cGUIObject
{
    friend class cGUIInstAnimation;
    friend class cGUIObjChildAnimationRoot;
    friend class cGUIObjMessage;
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
    cGUIObjRoot();
    virtual ~cGUIObjRoot();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void msgInit();  // vtable slot 23
    void msgPlay(f32 delta, bool force);
    void msgDraw(nGUI::Draw& drawObj);
    void msgCalcMatrix(const MtMatrix& wmat, bool update);
    void requestCreateDrawList();
    bool isUpdateRootMatrix() const;
    void setSequenceId(u32 id);
    u32 getSequenceId() const;
    void setSequenceFromName(MT_CTSTR);
    u32 getSequenceIdFromName(MT_CTSTR pName) const;
    u32 getTotalFrameCount() const;
    u32 getObjectNum() const;
    cGUIObject* getObjectFromName(MT_CTSTR name) const;
    virtual void setParentResolutionAdjust(u32 type);  // vtable slot 19
    u32 getInsideAllocateSize() const;
protected:
    virtual void init();  // vtable slot 9
    void triggerEvent(u32 eventNo);
private:
    void setRequestCreateDrawList(bool v);
    bool isRequestCreateDrawList() const;
    void setUpdateRootMatrix(bool v);
    void createDrawList();
    void setAnimationId(u32 animationId);
    void setObject(nGUI::ANIMATION* pAnimation, cGUIObject* * pObject);
    void setSequence(u32 sequenceNum, nGUI::SEQUENCE* pSequence);
    nGUI::PARAM_WORK* getParamWorkTop() const;
    void setInstanceId(u32 id);
    u32 getInstanceId() const;
private:
    nGUI::DRAW_LIST* mpDrawList;  // offset: 0xa0
    u32 mInstanceId;  // offset: 0xa8
    u32 mAnimationId;  // offset: 0xac
    u32 mRootAttr;  // offset: 0xb0
    u32 mSequenceNum;  // offset: 0xb4
    nGUI::SEQUENCE* mpPlayingSequence;  // offset: 0xb8
    nGUI::SEQUENCE* mpSequence;  // offset: 0xc0
    nGUI::ANIMATION* mpAnimation;  // offset: 0xc8
    cGUIObject* * mpObject;  // offset: 0xd0
    nGUI::PARAM_WORK* mpParamWorkTop;  // offset: 0xd8
    bool mIsDeleteParamWorkTop;  // offset: 0xe0
public:
    static MyDTI DTI;
private:
    static const u32 ATTR_CREATE_DRAW_LIST = 1;
    static const u32 ATTR_UPDATE_ROOT_MATRIX = 2;
};

class cGUIObjScissorMask : public cGUIObj2D
{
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
    cGUIObjScissorMask();
    virtual ~cGUIObjScissorMask();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool isDrawableStatic() const;  // vtable slot 6
    void setEnableScissor(bool v);
    bool isEnableScissor() const;
    void setSize(const MtSize& size);
    MtSize getSize() const;
protected:
    virtual void calcMatrix(const MtMatrix& wmat);  // vtable slot 15
    virtual void beginDraw(nGUI::Draw& drawObj);  // vtable slot 12
    virtual void endDraw(nGUI::Draw& drawObj);  // vtable slot 14
    virtual bool checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay) const;  // vtable slot 16
private:
    void setUpdateSize(bool v);
    bool isUpdateSize() const;
    void setEnabledScissor(bool v);
    bool isEnabledScissor() const;
    void calcScissorMask(MtRect& rect) const;
private:
    u32 mEnableScissor : 1;  // offset: 0xc4
    u32 mUpdateSize : 1;  // offset: 0xc4
    u32 mEnabledScissor : 1;  // offset: 0xc4
    u32 : 29;
    MtSize mSize;  // offset: 0xc8
    MtRect mScissorRect;  // offset: 0xd0
    MtRect mParentScissorRect;  // offset: 0xe0
public:
    static MyDTI DTI;
};

class cGUIObjText : public cGUIObjMessage
{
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
    cGUIObjText();
    virtual ~cGUIObjText();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void setTypingSpeed(f32 speed);  // vtable slot 32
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
    virtual void analyzeMessage(MT_CTSTR msg, u32 length, s32 pageIndex);  // vtable slot 23
    virtual void analyzeGenderMessage(MT_CTSTR msg, nGUI::GENDER speakerGender, nGUI::GENDER listenerGender, u32 length);  // vtable slot 24
    virtual void clearMessage();  // vtable slot 25
    void executeMTag();
    virtual void executeMTagExtend(void* pData);  // vtable slot 33
    virtual nGUI::MTAG* getDrawStartMTag() const;  // vtable slot 27
    virtual nGUI::MTAG* getDrawEndMTag() const;  // vtable slot 28
    virtual bool isPageEnd() const;  // vtable slot 29
    void resetRequest();
private:
    u32 mTextAttr;  // offset: 0x1c4
    f32 mTypingSpeed;  // offset: 0x1c8
    u32 mCondition;  // offset: 0x1cc
    f32 mTextCurrentFrame;  // offset: 0x1d0
    f32 mNowTypingSpeed;  // offset: 0x1d4
    u32 mDrawCharNum;  // offset: 0x1d8
    nGUI::MTAG* mpStartMTag;  // offset: 0x1e0
    nGUI::MTAG* mpNowMTag;  // offset: 0x1e8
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

class cGUIObjTexture : public cGUIObjPolygon
{
public:
    enum TILING
    {
        TILING_NONE = 0,
        TILING_SCALE = 1,
        TILING_NO_SCALE = 2,
        TILING_NUM = 3,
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
    cGUIObjTexture();
    virtual ~cGUIObjTexture();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setSamplerState(u32 state);
    u32 getSamplerState() const;
    virtual void setSize(const MtFloat2& size);  // vtable slot 26
    void setTiling(u32 mode);
    u32 getTiling() const;
    void setTextureId(u32 id);
    u32 getTextureId() const;
    void setTextureRect(const MtFloat4& rect);
    MtFloat4 getTextureRect() const;
protected:
    virtual void setUpdateDraw();  // vtable slot 18
    void updateSamplerState();
    virtual void draw(nGUI::Draw& drawObj);  // vtable slot 13
    bool drawWithTiling(nGUI::Draw& drawObj, nGUI::SamplerState::SAMPLER_MODE& sampler);
    bool drawWithoutTiling(nGUI::Draw& drawObj, nGUI::SamplerState::SAMPLER_MODE& sampler);
protected:
    u32 mTextureId;  // offset: 0xfc
    nGUI::TEXTURE* mpTexture;  // offset: 0x100
private:
    u32 mSamplerState : 4;  // offset: 0x108
    u32 mTiling : 2;  // offset: 0x108
    u32 mPadding : 26;  // offset: 0x108
    MtFloat4 mTextureRect;  // offset: 0x10c
    nGUI::BufferObject mIndexObject;  // offset: 0x120
    u32 mOldSamplerState : 4;  // offset: 0x138
    u32 mSamplerChangeFlag : 1;  // offset: 0x138
    u32 mSamplerPadding : 27;  // offset: 0x138
public:
    static MyDTI DTI;
};

class cGUIObjTextureSet : public cGUIObjTexture
{
public:
    class MyDTI;
    struct DATA;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct DATA
    {
    public:
        MtFloat4 rect;  // offset: 0x0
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
    cGUIObjTextureSet();
    virtual ~cGUIObjTextureSet();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void setVertexColor(const MtColor& color);  // vtable slot 23
    u32 getDataNum() const;
    const DATA* getData(u32 index) const;
    virtual MtAABB calcBoundingBox() const;  // vtable slot 7
protected:
    virtual void draw(nGUI::Draw& drawObj);  // vtable slot 13
    void calcBoundingPosition(MtVector3* pPosition, DATA* pData, f32 ratio) const;
    virtual bool checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay) const;  // vtable slot 16
private:
    virtual void setExtendData(void* pData);  // vtable slot 22
private:
    u32 mDataNum;  // offset: 0x13c
    DATA* mpData;  // offset: 0x140
    u32 mVertexBufferOffset;  // offset: 0x148
    nDraw::VertexBuffer* mpVertexBuffer;  // offset: 0x150
public:
    static MyDTI DTI;
};

class cGUIObjChildAnimationRoot : public cGUIObjNull
{
    friend class cGUIObjRoot;
    friend class uGUIGauge;
    friend class uGUIQueueAnnouncePawn;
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
    cGUIObjChildAnimationRoot();
    virtual ~cGUIObjChildAnimationRoot();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool isDrawableStatic() const;  // vtable slot 6
    void setChildSequenceId(u32 id);
    u32 getChildSequenceId() const;
    void setChildAnimationCurrentFrameForProperty(s32 frame);
    void setChildAnimationCurrentFrame(f32 frame);
    f32 getChildAnimationCurrentFrame() const;
    void setChildAnimationPlay(bool v);
    bool isChildAnimationPlay() const;
    virtual MtAABB calcBoundingBox() const;  // vtable slot 7
    cGUIObject* getChildAnimationObjectFromId(u32 id) const;
    cGUIObject* getChildAnimationObjectFromName(MT_CTSTR) const;
    bool isChildAnimationEnd() const;
    u32 getInsideAllocateSize() const;
protected:
    virtual void init();  // vtable slot 9
    virtual void initProperty();  // vtable slot 10
    virtual void play(f32 delta);  // vtable slot 11
    virtual void draw(nGUI::Draw& drawObj);  // vtable slot 13
    virtual void calcMatrix(const MtMatrix& wmat);  // vtable slot 15
    virtual bool checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay) const;  // vtable slot 16
    virtual void setParentResolutionAdjust(u32 type);  // vtable slot 19
    void setChildAnimationCurrentFrame2(cGUIObject* pObject, f32 frame);
    void setInstanceId(u32 id);
private:
    virtual void setExtendData(void* pData);  // vtable slot 22
    bool isDeleteObjectBuffer() const;
    void setDeleteObjectBuffer(bool IsDelete);
private:
    u32 mChildAnimPlay : 1;  // offset: 0xe0
    u32 mDelete_pObjectBuffer : 1;  // offset: 0xe0
    u32 padding : 30;  // offset: 0xe0
    u32 mSequenceId;  // offset: 0xe4
    cGUIObject* * mpObject;  // offset: 0xe8
    cGUIObjRoot* mpChildRoot;  // offset: 0xf0
    f32 mChildAnimCurrentFrame;  // offset: 0xf8
public:
    static MyDTI DTI;
};

inline void* cGUIObj2D::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cGUIObj2D::~cGUIObj2D() {
}

inline f32 cGUIObj2D::getPositionX() const {
    return this->mPosition.x;
}

inline f32 cGUIObj2D::getPositionY() const {
    return this->mPosition.y;
}

inline f32 cGUIObj2D::getPositionZ() const {
    return this->mPosition.z;
}

inline f32 cGUIObj2D::getRotationX() const {
    return this->mRotation.x * 57.295776f;
}

inline f32 cGUIObj2D::getRotationY() const {
    return this->mRotation.y * 57.295776f;
}

inline f32 cGUIObj2D::getRotationZ() const {
    return this->mRotation.z * 57.295776f;
}

inline u32 cGUIObj2D::getControlPoint() const {
    return this->mControlPoint;
}

inline bool cGUIObj2D::isReferencePosition() const {
    return this->mReferencePosition;
}

inline bool cGUIObj2D::isReferenceRotation() const {
    return this->mReferenceRotation;
}

inline u32 cGUIObj2D::getReferenceScaleX() const {
    return this->mReferenceScaleX;
}

inline u32 cGUIObj2D::getReferenceScaleY() const {
    return this->mReferenceScaleY;
}

inline u32 cGUIObj2D::getReferenceScaleZ() const {
    return this->mReferenceScaleZ;
}

inline f32 cGUIObjChildAnimationRoot::getChildAnimationCurrentFrame() const {
    return this->mChildAnimCurrentFrame;
}

inline void cGUIObjChildAnimationRoot::setChildAnimationPlay(bool v) {
    this->mChildAnimPlay = v;
}

inline bool cGUIObjChildAnimationRoot::isChildAnimationPlay() const {
    return this->mChildAnimPlay;
}

inline u32 cGUIObjColorAdjust::getColorControl() const {
    return this->mColorControl;
}

inline MtVector4 cGUIObjColorAdjust::getColorScale() const {
    return this->mColorScale;
}

inline void cGUIObjColorAdjust::setSaturation(f32 v) {
    this->mColorScale.w = v;
}

inline f32 cGUIObjColorAdjust::getSaturation() const {
    return this->mColorScale.w;
}

inline u32 cGUIObjMessage::getAutoWrap() const {
    return this->mAutoWrap;
}

inline u32 cGUIObjMessage::getFontSlot() const {
    return this->mFontSlot;
}

inline void cGUIObjMessage::setFontFilter0(u32 id) {
    if (this->mFontFilterId[0] != id) {
        this->mFontFilterId[0] = id;
        this->::cGUIObjMessage::checkFontFilter();
    }
}

inline u32 cGUIObjMessage::getFontFilter0() const {
    return this->mFontFilterId[0];
}

inline void cGUIObjMessage::setFontFilter1(u32 id) {
    if (this->mFontFilterId[1] != id) {
        this->mFontFilterId[1] = id;
        this->::cGUIObjMessage::checkFontFilter();
    }
}

inline u32 cGUIObjMessage::getFontFilter1() const {
    return this->mFontFilterId[1];
}

inline u32 cGUIObjMessage::getLayout() const {
    return this->mLayout;
}

inline u32 cGUIObjMessage::getLetterHAlign() const {
    return this->mLetterHAlign;
}

inline u32 cGUIObjMessage::getLetterVAlign() const {
    return this->mLetterVAlign;
}

inline s32 cGUIObjMessage::getLineSpace() const {
    return this->mLineSpace;
}

inline u32 cGUIObjMessage::getMessageId() const {
    return this->mMessageId;
}

inline MT_CTSTR cGUIObjMessage::getMessageIndexName() const {
    return this->mpMessageIndexName;
}

inline MtSize cGUIObjMessage::getFontSize() const {
    return this->mFontSize;
}

inline const MtFloat2 cGUIObjMessage::getSize() const {
    return this->mSize;
}

inline u32 cGUIObjMessage::getSamplerState() const {
    return this->mSamplerState;
}

inline u32 cGUIObjMessage::getResolutionAdjust() const {
    return this->mResolutionAdjust;
}

inline f32 cGUIObjMessage::getMessageWidth() const {
    return this->mMsgWidth;
}

inline f32 cGUIObjMessage::getMessageHeight() const {
    return this->mMsgHeight;
}

inline cGUIObjNull::~cGUIObjNull() {
}

inline f32 cGUIObjNull::getScaleX() const {
    return this->mScale.x;
}

inline f32 cGUIObjNull::getScaleY() const {
    return this->mScale.y;
}

inline f32 cGUIObjNull::getScaleZ() const {
    return this->mScale.z;
}

inline void cGUIObjPolygon::setMaskType(u32 v) {
    this->mMaskType = v;
}

inline u32 cGUIObjPolygon::getMaskType() const {
    return this->mMaskType;
}

inline void cGUIObjPolygon::setBlendState(u32 state) {
    this->mBlendState = state;
}

inline u32 cGUIObjPolygon::getBlendState() const {
    return this->mBlendState;
}

inline const MtFloat2 cGUIObjPolygon::getSize() const {
    return this->mSize;
}

inline cGUIObjScissorMask::~cGUIObjScissorMask() {
}

inline MtSize cGUIObjScissorMask::getSize() const {
    return this->mSize;
}

inline f32 cGUIObjText::getTypingSpeed() const {
    return this->mTypingSpeed;
}

inline void cGUIObjText::setTypingEvent(bool v) {
    this->mTextAttr = !v ? (this->mTextAttr & 0xFFFFFFFEu) : (this->mTextAttr | 1u);
}

inline u32 cGUIObjTexture::getSamplerState() const {
    return this->mSamplerState;
}

inline u32 cGUIObjTexture::getTiling() const {
    return this->mTiling;
}

inline u32 cGUIObjTexture::getTextureId() const {
    return this->mTextureId;
}

inline MtFloat4 cGUIObjTexture::getTextureRect() const {
    return this->mTextureRect;
}

inline void* cGUIObject::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cGUIObject::getPriority() const {
    return this->mPriority;
}

inline rGUI* cGUIObject::getResource() const {
    return this->mpResource;
}

inline void cGUIObject::setLoop(bool v) {
    this->mAttr = !v ? (this->mAttr & 0xFFFFFFFBu) : (this->mAttr | 4u);
}

inline void cGUIObject::setFixFrame(bool v) {
    this->mAttr = !v ? (this->mAttr & 0xFFFFFFF7u) : (this->mAttr | 8u);
}

inline void cGUIObject::setLoopStartFrame(u32 loopFrame) {
    this->mLoopStartFrame = loopFrame;
}

inline u32 cGUIObject::getLoopStartFrame() const {
    return this->mLoopStartFrame;
}

inline cGUIObject* cGUIObject::getNext() const {
    return this->mpNext;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"
#include "nGUIDraw.h"

#include <string.h>
inline u32 cGUIObj2D::getControlPointH() const {
    return mControlPoint & CTRLPNT_H_MASK;
}

inline u32 cGUIObj2D::getControlPointV() const {
    return mControlPoint & CTRLPNT_V_MASK;
}

inline const MtVector4& cGUIObj2D::getPosition() const {
    // unproven
    return mPosition;
}

inline cGUIObject* cGUIObjChildAnimationRoot::getChildAnimationObjectFromId(u32 id) const {
    return mpChildRoot != nullptr ? mpChildRoot->getObjectFromId(id) : nullptr;
}

inline bool cGUIObjChildAnimationRoot::isDeleteObjectBuffer() const {
    return mDelete_pObjectBuffer;
}

inline void cGUIObjChildAnimationRoot::setDeleteObjectBuffer(bool IsDelete) {
    mDelete_pObjectBuffer = IsDelete;
}

inline void cGUIObjChildAnimationRoot::setInstanceId(u32 id) {
    if (mpChildRoot != nullptr) {
        mpChildRoot->setInstanceId(id);
    }
}

__attribute__((used)) inline void cGUIObjColorAdjust::setAmbientColor(const MtColor& color) {
    mAmbientColor.rgba = color.rgba;
}

__attribute__((used)) inline MtColor cGUIObjMessage::getColor() const {
    // unproven
    return mColor;
}

__attribute__((used)) inline s32 cGUIObjMessage::getLetterSpace() const {
    // unproven
    return mLetterSpace;
}

__attribute__((used)) inline bool cGUIObjMessage::isAutoScale() const {
    // unproven
    return (mMsgAttr & ATTR_AUTO_SCALE_W) != 0;
}

inline bool cGUIObjMessage::isAutoWrap() const {
    return mAutoWrap != 0;
}

inline void cGUIObjMessage::setAnalyzeTag(bool e) {
    if (e) {
        mMsgAttr |= ATTR_ANALYZE_TAG;
    } else {
        mMsgAttr &= ~ATTR_ANALYZE_TAG;
    }
}

inline void cGUIObjMessage::setMessage(MT_CTSTR msg) {
    if (msg == nullptr) {
        clearMessage();
    } else {
        setMessage(msg, strlen(msg));
    }
}

inline void cGUIObjPolygon::applyMask(nGUI::Draw& drawObj) {
    drawObj.applyMask(mMaskType);
}

inline nGUI::PARAM_WORK* cGUIObjRoot::getParamWorkTop() const {
    return mpParamWorkTop;
}

inline bool cGUIObjRoot::isRequestCreateDrawList() const {
    return (mRootAttr & ATTR_CREATE_DRAW_LIST) != 0;
}

inline bool cGUIObjRoot::isUpdateRootMatrix() const {
    return (mRootAttr & ATTR_UPDATE_ROOT_MATRIX) != 0;
}

inline void cGUIObjRoot::requestCreateDrawList() {
    mRootAttr |= ATTR_CREATE_DRAW_LIST;
}

inline void cGUIObjRoot::setAnimationId(u32 animationId) {
    mAnimationId = animationId;
}

inline void cGUIObjRoot::setRequestCreateDrawList(bool v) {
    if (v) {
        mRootAttr |= ATTR_CREATE_DRAW_LIST;
    } else {
        mRootAttr &= ~ATTR_CREATE_DRAW_LIST;
    }
}

inline void cGUIObjRoot::setUpdateRootMatrix(bool v) {
    if (v) {
        mRootAttr |= ATTR_UPDATE_ROOT_MATRIX;
    } else {
        mRootAttr &= ~ATTR_UPDATE_ROOT_MATRIX;
    }
}

inline bool cGUIObjScissorMask::isUpdateSize() const {
    return mUpdateSize;
}

inline void cGUIObjScissorMask::setUpdateSize(bool v) {
    mUpdateSize = v;
}

inline bool cGUIObjText::isTypingCodeEvent() const {
    return (mTextAttr & ATTR_TYPING_CODE_EVENT) != 0;
}

inline void cGUIObjText::resetRequest() {
    mTextAttr &= ~ATTR_REQUEST_MASK;
}

inline MtAllocator* cGUIObjTextureSet::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cGUIObjTextureSet::DTI);
}

inline cGUIObject* cGUIObject::getChild() const {
    return mpChild;
}

inline f32 cGUIObject::getCurrentFrame() const {
    // unproven
    return mCurrentFrame;
}

inline u32 cGUIObject::getFrameCount() const {
    return mFrameCount;
}

inline const MtMatrix& cGUIObject::getMatrix() const {
    return mMat;
}

inline nGUI::OBJECT* cGUIObject::getObjectInfo() const {
    return mpObjectInfo;
}

inline u32 cGUIObject::getParentResolutionAdjust() const {
    return mParentResolutionAdjust;
}

inline uGUI* cGUIObject::getUnit() {
    return mpUnit;
}

inline bool cGUIObject::is3D() const {
    // unproven
    return (mAttr & ATTR_3D) != 0;
}

inline bool cGUIObject::isAnimate() const {
    // unproven
    return (mAttr & 0x800000u) != 0;
}

inline bool cGUIObject::isDeleteChild() const {
    return mDeleteChild;
}

inline bool cGUIObject::isDrawable() const {
    return (mAttr & ATTR_DRAWABLE) != 0;
}

inline bool cGUIObject::isExecuteMsg() const {
    return (mAttr & ATTR_EXECUTE_MSG) != 0;
}

__attribute__((used)) inline bool cGUIObject::isFixFrame() const {
    // unproven
    return (mAttr & 8u) != 0;
}

inline bool cGUIObject::isUpdateMatrix() const {
    return (mAttr & ATTR_UPDATE_MATRIX) != 0;
}

inline bool cGUIObject::isUpdateParentMatrix() const {
    return (mAttr & ATTR_UPDATE_PARENT_MATRIX) != 0;
}

__attribute__((used)) inline bool cGUIObject::isVisible() const {
    return (mAttr & 1u) != 0;
}

inline void cGUIObject::set3D(bool v) {
    if (v) {
        mAttr |= ATTR_3D;
    } else {
        mAttr &= ~ATTR_3D;
    }
}

inline void cGUIObject::setAutoClear(bool e) {
    if (e) {
        mAttr |= 32u;
    } else {
        mAttr &= ~32u;
    }
}

inline void cGUIObject::setExecuteMsg(bool v) {
    if (v) {
        mAttr |= ATTR_EXECUTE_MSG;
    } else {
        mAttr &= ~ATTR_EXECUTE_MSG;
    }
}

inline void cGUIObject::setId(const u32 id) {
    mId = id;
}

inline void cGUIObject::setPlayable(bool v) {
    // unproven
    if (v) {
        mAttr |= ATTR_PLAYABLE;
    } else {
        mAttr &= ~ATTR_PLAYABLE;
    }
}

inline void cGUIObject::setResource(rGUI* pResource) {
    mpResource = pResource;
}

inline void cGUIObject::setUnit(uGUI* pUnit) {
    mpUnit = pUnit;
}

inline void cGUIObject::setUpdateMatrix(bool v) {
    if (v) {
        mAttr |= ATTR_UPDATE_MATRIX;
    } else {
        mAttr &= ~ATTR_UPDATE_MATRIX;
    }
}

inline void cGUIObject::setUpdateMatrixOld(bool v) {
    if (v) {
        mAttr |= ATTR_UPDATE_MATRIX_OLD;
    } else {
        mAttr &= ~ATTR_UPDATE_MATRIX_OLD;
    }
}

inline void cGUIObject::setUpdateParentMatrix(bool v) {
    if (v) {
        mAttr |= ATTR_UPDATE_PARENT_MATRIX;
    } else {
        mAttr &= ~ATTR_UPDATE_PARENT_MATRIX;
    }
}

inline void cGUIObj2D::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIObj2D::DTI)->memFree(p_addr);
}

inline void* cGUIObjChildAnimationRoot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cGUIObjChildAnimationRoot::DTI)->memAlloc(sz, align, ::cGUIObjChildAnimationRoot::DTI.::MtDTI::mID);
}

inline void cGUIObjChildAnimationRoot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIObjChildAnimationRoot::DTI)->memFree(p_addr);
}

inline void cGUIObjColorAdjust::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIObjColorAdjust::DTI)->memFree(p_addr);
}

inline void cGUIObjMessage::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIObjMessage::DTI)->memFree(p_addr);
}

inline void cGUIObjNull::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIObjNull::DTI)->memFree(p_addr);
}

inline void* cGUIObjPolygon::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cGUIObjPolygon::DTI)->memAlloc(sz, align, ::cGUIObjPolygon::DTI.::MtDTI::mID);
}

inline void cGUIObjPolygon::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIObjPolygon::DTI)->memFree(p_addr);
}

inline void cGUIObjRoot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIObjRoot::DTI)->memFree(p_addr);
}

inline void* cGUIObjScissorMask::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cGUIObjScissorMask::DTI)->memAlloc(sz, align, ::cGUIObjScissorMask::DTI.::MtDTI::mID);
}

inline void cGUIObjScissorMask::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIObjScissorMask::DTI)->memFree(p_addr);
}

inline void cGUIObjText::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIObjText::DTI)->memFree(p_addr);
}

inline void cGUIObjTexture::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIObjTexture::DTI)->memFree(p_addr);
}

inline MtAllocator* cGUIObject::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cGUIObject::DTI);
}

inline void cGUIObject::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIObject::DTI)->memFree(p_addr);
}
