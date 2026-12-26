#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cResource.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtDataWriter;
class MtObject;
class MtPropertyList;
class MtStream;
class MtString;
class MtVector3;

// Declarations
class rEquipCaptureList;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s8 = signed char;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class rEquipCaptureList : public cResource
{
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
        virtual bool load(MtDataReader& r);  // vtable slot 6
        virtual bool save(MtDataWriter& w);  // vtable slot 7
        virtual void copy(rEquipCaptureList::cData* pSrc, bool isXml);  // vtable slot 8
    public:
        u32 mItemId;  // offset: 0x8
        MtString mName;  // offset: 0x10
        u32 mModelNo;  // offset: 0x18
        u8 mPartsNo;  // offset: 0x1c
        s8 mColorNo;  // offset: 0x1d
        u32 mEqpCtgr;  // offset: 0x20
        MtVector3 mCameraPos;  // offset: 0x30
        MtVector3 mCameraTarget;  // offset: 0x40
        MtVector3 mCameraUp;  // offset: 0x50
        f32 mCameraFov;  // offset: 0x60
        MtVector3 mInfiniteLightDir;  // offset: 0x70
        MtVector3 mInfiniteLightColor;  // offset: 0x80
        MtVector3 mPointLightPos;  // offset: 0x90
        MtVector3 mPointLightColor;  // offset: 0xa0
        MtVector3 mHemiSphereLightColor;  // offset: 0xb0
        bool mIsDrawBlackModel;  // offset: 0xc0
        u8 mSex;  // offset: 0xc1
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
    rEquipCaptureList();
    virtual ~rEquipCaptureList();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual MT_CTSTR getName() const;  // vtable slot 16
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual void clear();  // vtable slot 15
public:
    MtTypedArray<cData> mArray;  // offset: 0x70
    static MyDTI DTI;
    static const u32 DATA_VERSION = 4;
    static const u32 DATA_MAGIC = 5001541;
};

inline void* rEquipCaptureList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rEquipCaptureList::cData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* rEquipCaptureList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rEquipCaptureList::DTI)->memAlloc(sz, align, ::rEquipCaptureList::DTI.::MtDTI::getID());
}

inline void rEquipCaptureList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rEquipCaptureList::DTI)->memFree(p_addr);
}

inline rEquipCaptureList::rEquipCaptureList() {
    this->::cResource::setAttribute(18u);
    this->mArray.::MtArray::mAutoDelete = true;
}

inline void* rEquipCaptureList::cData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rEquipCaptureList::cData::DTI)->memAlloc(sz, align, ::rEquipCaptureList::cData::DTI.::MtDTI::getID());
}

inline void rEquipCaptureList::cData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rEquipCaptureList::cData::DTI)->memFree(p_addr);
}

inline rEquipCaptureList::cData::cData() {
    this->mItemId = 0;
    this->mEqpCtgr = 0;
    this->mPartsNo = 0;
    this->mColorNo = 0;
    this->mModelNo = 0;
    this->mCameraPos = ::MtVector3::Zero;
    this->mCameraTarget = ::MtVector3::Zero;
    this->mCameraUp = ::MtVector3::AxisY;
    this->mCameraFov = 0.0f;
    this->mInfiniteLightDir = ::MtVector3::AxisZ;
    this->mInfiniteLightColor = ::MtVector3::One;
    this->mPointLightPos = ::MtVector3::Zero;
    this->mPointLightColor = ::MtVector3::One;
    this->mHemiSphereLightColor = ::MtVector3::One;
    this->mIsDrawBlackModel = false;
    this->mSex = 0;
}
