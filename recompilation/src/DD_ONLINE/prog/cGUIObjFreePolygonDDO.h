#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../XFramework/cGUIObject.h"
#include "../../XFramework/nGUI.h"

// Forward declarations
class MtAABB;
class MtAllocator;
class MtColor;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtRay;
class MtUI;
class MtVector3;
namespace nGUI { struct BufferObject; }
namespace nGUI { class Draw; }
namespace nGUI { struct FreePolygonPoint; }
namespace nGUI { struct VERTEX; }

// Declarations
class cGUIObjFreePolygonDDO;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cGUIObjFreePolygonDDO : public cGUIObj2D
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
    cGUIObjFreePolygonDDO();
    virtual ~cGUIObjFreePolygonDDO();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool isDrawableStatic() const;  // vtable slot 6
    void setBlendState(u32 value);
    u32 getBlendState() const;
    void setColor(const MtColor& value);
    const MtColor getColor() const;
    void setAlpha(u8 value);
    u8 getAlpha() const;
    void setRGB(const MtColor& value);
    MtColor getRGB() const;
    nGUI::FreePolygonPoint* createPolygon(u32 num);
    nGUI::FreePolygonPoint* getPoints() const;
    void updatePolygon();
    u32 getPointNum() const;
    virtual MtAABB calcBoundingBox() const;  // vtable slot 7
protected:
    virtual void draw(nGUI::Draw& drawObj);  // vtable slot 13
    virtual bool checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay) const;  // vtable slot 16
    virtual void setUpdateDraw();  // vtable slot 18
private:
    void updateDrawBuffer();
    void setupVertex(nGUI::VERTEX* pVertex, const nGUI::FreePolygonPoint& point, const MtColor& color) const;
    void freeDrawBuffer();
    void updateDrawable();
private:
    nGUI::BufferObject mVertexObject;  // offset: 0xc8
    MtColor mColor;  // offset: 0xe0
    nGUI::FreePolygonPoint* mPoints;  // offset: 0xe8
    u32 mPointNum : 8;  // offset: 0xf0
    u32 mBlendState : 8;  // offset: 0xf0
    u32 : 16;
public:
    static MyDTI DTI;
};

inline void* cGUIObjFreePolygonDDO::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void cGUIObjFreePolygonDDO::setBlendState(u32 value) {
    this->mBlendState = value;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../XFramework/sGUI.h"

inline cGUIObjFreePolygonDDO::cGUIObjFreePolygonDDO() : mColor(MtColor::White), mPoints(nullptr), mPointNum(0), mBlendState(0) {
}

inline MtAllocator* cGUIObjFreePolygonDDO::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cGUIObjFreePolygonDDO::DTI);
}

inline void* cGUIObjFreePolygonDDO::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cGUIObjFreePolygonDDO::DTI.::MtDTI::getID());
}

inline void cGUIObjFreePolygonDDO::setupVertex(nGUI::VERTEX* pVertex, const nGUI::FreePolygonPoint& point, const MtColor& color) const {
    pVertex->x = point.pos.x;
    pVertex->y = point.pos.y;
    pVertex->z = point.pos.z;
    pVertex->color = color;
}

inline void cGUIObjFreePolygonDDO::updateDrawBuffer() {
    nGUI::VERTEX* pVertex = static_cast<nGUI::VERTEX*>(sGUI::getInstance()->getVertexBuffer(mVertexObject));
    sGUI::getInstance()->resetUpdateBuffer(mVertexObject);
    for (u32 i = 0; i < mPointNum; i++) {
        setupVertex(&pVertex[i], mPoints[i], mColor);
    }
}

inline void cGUIObjFreePolygonDDO::updateDrawable() {
    if (mColor.a != 0 && mPointNum != 0 && mPoints != nullptr) {
        setDrawable(true);
    } else {
        setDrawable(false);
    }
}

inline void cGUIObjFreePolygonDDO::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIObjFreePolygonDDO::DTI)->memFree(p_addr);
}

inline void cGUIObjFreePolygonDDO::freeDrawBuffer() {
    (::sGUI::mpInstance)->::sGUI::freeVertexBuffer(this->mVertexObject);
}
