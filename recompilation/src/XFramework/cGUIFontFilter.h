#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "nGUI.h"
#include "rGUIFont.h"

// Forward declarations
class MtAllocator;
class MtColor;
class MtDTI;
struct MtFloat2;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
namespace nGUI { class Draw; }
namespace nGUI { struct MTAG; }
namespace nGUI { struct MessageDrawState; }
namespace nGUI { struct VERTEX; }
class rGUI;
class rTexture;

// Declarations
class cGUIFontFilter;
class cGUIFontFilterBorder;
class cGUIFontFilterGradationOverlay;
class cGUIFontFilterShading;
class cGUIFontFilterShadow;
class cGUIFontFilterTextureBlend;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cGUIFontFilter : public MtObject
{
    friend class rGUI;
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
    cGUIFontFilter();
    virtual ~cGUIFontFilter();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createParamProperty(MtPropertyList&) = 0;  // vtable slot 6
    virtual void calcBufferSize(nGUI::MTAG::DRAW& dw);  // vtable slot 7
    virtual bool isValid() const;  // vtable slot 8
    virtual void updateDrawMTagChar(nGUI::MessageDrawState&, nGUI::MTAG*) = 0;  // vtable slot 9
    virtual void updateDrawMTagDraw(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag);  // vtable slot 10
    virtual void updateDrawMTagLine(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag);  // vtable slot 11
    virtual void beginDraw(nGUI::Draw& drawObj);  // vtable slot 12
    virtual void endDraw(nGUI::Draw& drawObj);  // vtable slot 13
    virtual void executeDrawLine(nGUI::Draw& drawObj, nGUI::MTAG* pDrawMTag);  // vtable slot 14
    u32 getId() const;
    virtual bool isDrawFont() const;  // vtable slot 15
    virtual bool isChangeLine() const;  // vtable slot 16
    virtual u32 getDrawCharCount() const;  // vtable slot 17
protected:
    u32 getCharVertexCount() const;
    nGUI::VERTEX* writeCharVertices(nGUI::VERTEX* pVertex, f32 l, f32 t, f32 r, f32 b, f32 z, MtColor color, const rGUIFont::CHAR& ch) const;
private:
    void setId(u32 id);
private:
    u32 mId;  // offset: 0x8
    u32 mType : 4;  // offset: 0xc
public:
    static MyDTI DTI;
};

class cGUIFontFilterBorder : public cGUIFontFilter
{
public:
    enum TYPE
    {
        TYPE_0 = 0,
        TYPE_1 = 1,
        TYPE_8WAY_GOTHIC = 2,
        TYPE_8WAY_ROMAN = 3,
        TYPE_NUM = 4,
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
    cGUIFontFilterBorder();
    virtual ~cGUIFontFilterBorder();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void createParamProperty(MtPropertyList& s);  // vtable slot 6
    virtual void updateDrawMTagChar(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag);  // vtable slot 9
    TYPE getType() const;
    s32 getDistance() const;
    MtColor getColor() const;
    virtual u32 getDrawCharCount() const;  // vtable slot 17
private:
    void setType(TYPE type);
    void setDistance(s32 v);
    void setColor(const MtColor& v);
private:
    u32 : 0;
    u32 mType : 4;  // offset: 0x10
    s32 mDistance : 12;  // offset: 0x10
    u32 padding : 16;  // offset: 0x10
    MtColor mColor;  // offset: 0x14
public:
    static MyDTI DTI;
};

class cGUIFontFilterGradationOverlay : public cGUIFontFilter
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
    cGUIFontFilterGradationOverlay();
    virtual ~cGUIFontFilterGradationOverlay();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void createParamProperty(MtPropertyList& s);  // vtable slot 6
    virtual bool isValid() const;  // vtable slot 8
    virtual void updateDrawMTagChar(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag);  // vtable slot 9
    virtual void updateDrawMTagLine(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag);  // vtable slot 11
    virtual void beginDraw(nGUI::Draw& drawObj);  // vtable slot 12
    virtual void endDraw(nGUI::Draw& drawObj);  // vtable slot 13
    virtual void executeDrawLine(nGUI::Draw& drawObj, nGUI::MTAG* pDrawMTag);  // vtable slot 14
    virtual bool isDrawFont() const;  // vtable slot 15
    virtual bool isChangeLine() const;  // vtable slot 16
    rTexture* getTexture();
private:
    void setTexture(rTexture* pTexture);
private:
    rTexture* mpTexture;  // offset: 0x10
public:
    static MyDTI DTI;
};

class cGUIFontFilterShading : public cGUIFontFilter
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
    cGUIFontFilterShading();
    virtual ~cGUIFontFilterShading();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void createParamProperty(MtPropertyList& s);  // vtable slot 6
    virtual void updateDrawMTagChar(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag);  // vtable slot 9
    MtColor getColor() const;
private:
    void setColor(const MtColor& v);
private:
    MtColor mColor;  // offset: 0x10
public:
    static MyDTI DTI;
};

class cGUIFontFilterShadow : public cGUIFontFilter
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
    cGUIFontFilterShadow();
    virtual ~cGUIFontFilterShadow();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void createParamProperty(MtPropertyList& s);  // vtable slot 6
    virtual void updateDrawMTagChar(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag);  // vtable slot 9
    u32 getDistance() const;
    u32 getRotation() const;
    MtColor getColor() const;
private:
    void setDistance(u32 v);
    void setRotation(u32 v);
    void setColor(const MtColor& v);
    void calcPosition();
private:
    u32 : 0;
    u32 mDistance : 12;  // offset: 0x10
    u32 mRotation : 10;  // offset: 0x10
    u32 padding : 10;  // offset: 0x10
    MtFloat2 mPosition;  // offset: 0x14
    MtColor mColor;  // offset: 0x1c
public:
    static MyDTI DTI;
};

class cGUIFontFilterTextureBlend : public cGUIFontFilter
{
public:
    enum TYPE
    {
        TYPE_LINE = 0,
        TYPE_TEXTURE = 1,
        TYPE_NUM = 2,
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
    cGUIFontFilterTextureBlend();
    virtual ~cGUIFontFilterTextureBlend();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void createParamProperty(MtPropertyList& s);  // vtable slot 6
    virtual bool isValid() const;  // vtable slot 8
    virtual void updateDrawMTagChar(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag);  // vtable slot 9
    virtual void updateDrawMTagLine(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag);  // vtable slot 11
    virtual void beginDraw(nGUI::Draw& drawObj);  // vtable slot 12
    virtual void endDraw(nGUI::Draw& drawObj);  // vtable slot 13
    virtual void executeDrawLine(nGUI::Draw& drawObj, nGUI::MTAG* pDrawMTag);  // vtable slot 14
    virtual bool isDrawFont() const;  // vtable slot 15
    virtual bool isChangeLine() const;  // vtable slot 16
    u32 getType() const;
    rTexture* getTexture();
private:
    void setType(u32 type);
    void setTexture(rTexture* pTexture);
private:
    u32 : 0;
    u32 mType : 4;  // offset: 0x10
    u32 padding : 28;  // offset: 0x10
    rTexture* mpTexture;  // offset: 0x18
public:
    static MyDTI DTI;
};

inline void* cGUIFontFilter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cGUIFontFilter::cGUIFontFilter() {
}

inline void* cGUIFontFilterBorder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cGUIFontFilterBorder::TYPE cGUIFontFilterBorder::getType() const {
    return static_cast<cGUIFontFilterBorder::TYPE>(this->mType);
}

inline void* cGUIFontFilterGradationOverlay::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cGUIFontFilterGradationOverlay::cGUIFontFilterGradationOverlay() {
    this->mpTexture = nullptr;
}

inline rTexture* cGUIFontFilterGradationOverlay::getTexture() {
    return this->mpTexture;
}

inline void* cGUIFontFilterShading::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cGUIFontFilterShadow::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cGUIFontFilterShadow::getDistance() const {
    return this->mDistance;
}

inline u32 cGUIFontFilterShadow::getRotation() const {
    return this->mRotation;
}

inline void* cGUIFontFilterTextureBlend::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cGUIFontFilterTextureBlend::cGUIFontFilterTextureBlend() {
    this->mType = 1;
    this->mpTexture = nullptr;
}

inline u32 cGUIFontFilterTextureBlend::getType() const {
    return this->mType;
}

inline rTexture* cGUIFontFilterTextureBlend::getTexture() {
    return this->mpTexture;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline nGUI::VERTEX* cGUIFontFilter::writeCharVertices(nGUI::VERTEX* pVertex, f32 l, f32 t, f32 r, f32 b, f32 z, MtColor color, const rGUIFont::CHAR& ch) const {
    // unproven
    pVertex[0].x = l;
    pVertex[0].y = t;
    pVertex[0].z = z;
    pVertex[0].u = ch.u + 0.5f;
    pVertex[0].v = ch.v + 0.5f;
    pVertex[0].color = color.rgba;
    pVertex[1].x = r;
    pVertex[1].y = t;
    pVertex[1].z = z;
    pVertex[1].u = ch.u + ch.tw - 0.5f;
    pVertex[1].v = ch.v + 0.5f;
    pVertex[1].color = color.rgba;
    pVertex[2].x = l;
    pVertex[2].y = b;
    pVertex[2].z = z;
    pVertex[2].u = ch.u + 0.5f;
    pVertex[2].v = ch.v + ch.th - 0.5f;
    pVertex[2].color = color.rgba;
    pVertex[3].x = r;
    pVertex[3].y = b;
    pVertex[3].z = z;
    pVertex[3].u = ch.u + ch.tw - 0.5f;
    pVertex[3].v = ch.v + ch.th - 0.5f;
    pVertex[3].color = color.rgba;
    return pVertex + 4;
}

inline MtAllocator* cGUIFontFilterShading::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cGUIFontFilterShading::DTI);
}

inline void cGUIFontFilterShadow::calcPosition() {
    mPosition.x = static_cast<f32>(mDistance) * MtMath::cosI(static_cast<s32>(static_cast<f32>(mRotation) * (4096.0f / 360.0f)));
    mPosition.y = static_cast<f32>(mDistance) * MtMath::sinI(static_cast<s32>(static_cast<f32>(mRotation) * (4096.0f / 360.0f)));
}

inline void cGUIFontFilterBorder::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIFontFilterBorder::DTI)->memFree(p_addr);
}

inline void* cGUIFontFilterGradationOverlay::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cGUIFontFilterGradationOverlay::DTI)->memAlloc(sz, align, ::cGUIFontFilterGradationOverlay::DTI.::MtDTI::mID);
}

inline void cGUIFontFilterGradationOverlay::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIFontFilterGradationOverlay::DTI)->memFree(p_addr);
}

inline void cGUIFontFilterShading::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIFontFilterShading::DTI)->memFree(p_addr);
}

inline void cGUIFontFilterShadow::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIFontFilterShadow::DTI)->memFree(p_addr);
}

inline void* cGUIFontFilterTextureBlend::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cGUIFontFilterTextureBlend::DTI)->memAlloc(sz, align, ::cGUIFontFilterTextureBlend::DTI.::MtDTI::mID);
}

inline void cGUIFontFilterTextureBlend::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIFontFilterTextureBlend::DTI)->memFree(p_addr);
}
