#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../XFramework/cResource.h"

// Forward declarations
class AreaHitShape;
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtDataWriter;
struct MtFloat2;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtRect;
class MtStream;
class MtUI;
class cGUIFloorManager;

// Declarations
class rGUIMapSetting;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class rGUIMapSetting : public cResource
{
    friend class cGUIFloorManager;
public:
    class MyDTI;
    class cData;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cData : public MtObject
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
        cData();
        virtual ~cData();
        void release();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        void setShapeType(s32 n);
        s32 getShapeType();
        virtual bool load(MtDataReader& r);  // vtable slot 6
        virtual bool save(MtDataWriter& w);  // vtable slot 7
    public:
        AreaHitShape* mpShape;  // offset: 0x8
        s32 mShapeType;  // offset: 0x10
        u32 mFloorId;  // offset: 0x14
        bool mVisible;  // offset: 0x18
        static MyDTI DTI;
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
    rGUIMapSetting();
    virtual ~rGUIMapSetting();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual MT_CTSTR getName() const;  // vtable slot 16
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual void clear();  // vtable slot 15
    u32 getHouseTopNum();
    bool getUseIdTex();
protected:
    MtTypedArray<cData> mArray;  // offset: 0x70
    MtFloat2 mCenter;  // offset: 0x90
    MtRect mRect;  // offset: 0x98
    s32 mFloorBaseId;  // offset: 0xa8
    u32 mFloorBaseSizeId;  // offset: 0xac
    u32 mTextureNumX;  // offset: 0xb0
    u32 mTextureNumY;  // offset: 0xb4
    f32 mFoundationScale;  // offset: 0xb8
    f32 mOffsetPosX;  // offset: 0xbc
    f32 mOffsetPosY;  // offset: 0xc0
    bool mUseIdTex;  // offset: 0xc4
public:
    static MyDTI DTI;
    static const u32 DATA_VERSION = 4;
    static const u32 DATA_MAGIC = 5262663;
};

inline void* rGUIMapSetting::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rGUIMapSetting::cData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rGUIMapSetting::cData::cData() {
    this->mpShape = nullptr;
    this->mFloorId = 0;
    this->mShapeType = 9;
    this->mVisible = true;
}

inline s32 rGUIMapSetting::cData::getShapeType() {
    return this->mShapeType;
}

inline MtAllocator* rGUIMapSetting::getAllocator() {
    return MtMemoryAllocator::getAllocator(rGUIMapSetting::DTI);
}

inline void* rGUIMapSetting::operator new(size_t sz, u32 align) {
    return rGUIMapSetting::getAllocator()->memAlloc(sz, align, rGUIMapSetting::DTI.getID());
}

inline rGUIMapSetting::rGUIMapSetting()
    : mRect(0, 0, 0, 0) {
    setAttribute(ATTR_SAVEABLE | ATTR_NATIVE);
    mArray.setAutoDelete(true);
    mCenter.x = 0.0f;
    mCenter.y = 0.0f;
    mFloorBaseId = 0;
    mFloorBaseSizeId = 0;
    mTextureNumX = 3;
    mTextureNumY = 4;
    mUseIdTex = false;
    mOffsetPosY = 0.0f;
    mOffsetPosX = 0.0f;
    mFoundationScale = 0.0f;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline bool rGUIMapSetting::getUseIdTex() {
    return this->mUseIdTex;
}

inline void rGUIMapSetting::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rGUIMapSetting::DTI)->memFree(p_addr);
}

inline void* rGUIMapSetting::cData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rGUIMapSetting::cData::DTI)->memAlloc(sz, align, ::rGUIMapSetting::cData::DTI.::MtDTI::getID());
}

inline void rGUIMapSetting::cData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rGUIMapSetting::cData::DTI)->memFree(p_addr);
}
