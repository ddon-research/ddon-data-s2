#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "uGUIBase.h"

// Forward declarations
class MtAllocator;
class MtColor;
class MtDTI;
class MtObject;
class MtRect;
class cGUIInstance;
class cGUIObjPolygon;
class cGUIObject;
class rGUI;

// Declarations
class uGUIDbgRect;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUIDbgRect : public uGUIBase
{
public:
    class MyDTI;
    struct stRectInfo;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stRectInfo : public MtObject
    {
    public:
        bool mEnable;  // offset: 0x8
        bool modify;  // offset: 0x9
        cGUIInstance* mpInst;  // offset: 0x10
        cGUIObject* mpObj;  // offset: 0x18
        cGUIObjPolygon* mpObjFrame[9];  // offset: 0x20
        MtRect mRect;  // offset: 0x68
        MtColor mColor;  // offset: 0x78
        bool mFrame;  // offset: 0x7c
        MtColor mFColor;  // offset: 0x80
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
    uGUIDbgRect();
    virtual ~uGUIDbgRect();
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    void fillRect(const MtRect& r, MtColor c);
    void drawRect(const MtRect& r, MtColor c, MtColor cf);
    void updateDisp();
private:
    void updateInit();
    void updateWait();
    void updateExit();
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    cGUIInstance* mpINST_Null;  // offset: 0x8d0
    stRectInfo mRectInfo[1024];  // offset: 0x8d8
    bool mUpdate;  // offset: 0x228d8
public:
    static MyDTI DTI;
private:
    static const u32 INST_MAX = 1024;
    static const u32 STRBUF_MAX = 1024;
};

inline void* uGUIDbgRect::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "rArchiveListArray.h"

#include <string.h>
inline MtAllocator* uGUIDbgRect::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIDbgRect::DTI);
}

inline void* uGUIDbgRect::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uGUIDbgRect::DTI.::MtDTI::getID());
}

inline uGUIDbgRect::uGUIDbgRect() : uGUIBase(0, false) {
    mpGUIRes = nullptr;
    mpINST_Null = nullptr;
    memset(mRectInfo, 0, sizeof(mRectInfo));
    mUpdate = true;
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIDbgRect"), 0, false);
}

inline void uGUIDbgRect::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIDbgRect::DTI)->memFree(p_addr);
}
