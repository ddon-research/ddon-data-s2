#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cResource.h"

// Forward declarations
class MtAllocator;
class MtArray;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtStream;
class MtUI;
class MtVector3;

// Declarations
class cStartPos;
class rStartPos;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;

class rStartPos : public cResource
{
public:
    class MyDTI;
    class Info;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class Info : public MtObject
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
        Info();
        virtual ~Info();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        MtVector3 getOfsPos(u32 idx) const;
        void setOfsPos(MtVector3& ofs, u32 idx);
        u32 getOfsPosNum();
        void setOfsPosNum(u32 num);
        f32 getOfsAng(u32 idx) const;
        void setOfsAng(f32 ang, u32 idx);
        u32 getOfsAngNum();
        void setOfsAngNum(u32 num);
    public:
        MtVector3 mPos;  // offset: 0x10
        f32 mAng;  // offset: 0x20
        MtVector3 mOfsPos[7];  // offset: 0x30
        f32 mOfsAng[7];  // offset: 0xa0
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
    rStartPos();
    virtual ~rStartPos();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual MT_CTSTR getName() const;  // vtable slot 16
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    void getData(cStartPos& data, u32 posNo);
    u32 getInfoNum();
public:
    MtArray mInfoList;  // offset: 0x70
    static MyDTI DTI;
    static const u16 DATA_VERSION = 2;
};

class cStartPos
{
public:
    cStartPos();
    MtVector3 getPos(u32 no) const;
    MtVector3 getAng(u32 no) const;
    void setPos(MtVector3& ps);
    void setAng(f32 ag);
    void setOfsPos(u32 index, MtVector3& ps);
    void setOfsAng(u32 index, f32 ag);
    void copy(rStartPos::Info* pinfo);
protected:
    MtVector3 pos;  // offset: 0x0
    MtVector3 ang;  // offset: 0x10
    MtVector3 ofspos[7];  // offset: 0x20
    MtVector3 ofsang[7];  // offset: 0x90
};

inline void cStartPos::setAng(f32 ag) {
    this->ang.x = 0.0f;
    this->ang.y = ag;
    this->ang.z = 0.0f;
    this->ang.pad_ = 0.0f;
}

inline void* rStartPos::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rStartPos::Info::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 rStartPos::Info::getOfsPosNum() {
    return 7;
}

inline f32 rStartPos::Info::getOfsAng(u32 idx) const {
    return this->mOfsAng[idx];
}

inline void rStartPos::Info::setOfsAng(f32 ang, u32 idx) {
    this->mOfsAng[idx] = ang;
}

inline u32 rStartPos::Info::getOfsAngNum() {
    return 7;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline cStartPos::cStartPos() {
    pos = ang = MtVector3::Zero;
    for (s32 i = 0; i < 7; ++i) {
        ofspos[i] = MtVector3(static_cast<f32>(i), 0.0f, static_cast<f32>(2 - i));
        ofsang[i] = MtVector3::Zero;
    }
}

inline void cStartPos::copy(rStartPos::Info* pinfo) {
    setPos(pinfo->mPos);
    setAng(pinfo->mAng);
    for (u32 i = 0; i < 7; i++) {
        setOfsPos(i, pinfo->mOfsPos[i]);
        setOfsAng(i, pinfo->mOfsAng[i]);
    }
}

inline void cStartPos::setOfsAng(u32 index, f32 ag) {
    ofsang[index] = MtVector3(0.0f, ag, 0.0f);
}

inline void cStartPos::setOfsPos(u32 index, MtVector3& ps) {
    ofspos[index] = ps;
}

inline void cStartPos::setPos(MtVector3& ps) {
    pos = ps;
}

inline u32 rStartPos::getInfoNum() {
    return mInfoList.mLength;
}

inline void* rStartPos::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rStartPos::DTI)->memAlloc(sz, align, ::rStartPos::DTI.::MtDTI::getID());
}

inline void rStartPos::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rStartPos::DTI)->memFree(p_addr);
}

inline rStartPos::rStartPos() {
    this->::cResource::setAttribute(22u);
}

inline void* rStartPos::Info::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rStartPos::Info::DTI)->memAlloc(sz, align, ::rStartPos::Info::DTI.::MtDTI::getID());
}

inline void rStartPos::Info::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rStartPos::Info::DTI)->memFree(p_addr);
}

inline rStartPos::Info::Info() {
    this->mPos = ::MtVector3::Zero;
    this->mAng = 0.0f;
    this->mOfsPos[0].x = ::MtVector3::Zero.x;
    this->mOfsPos[0].y = ::MtVector3::Zero.y;
    this->mOfsPos[0].z = ::MtVector3::Zero.z;
    this->mOfsPos[0].pad_ = 0.0f;
    this->mOfsAng[0] = 0.0f;
    this->mOfsPos[1].x = ::MtVector3::Zero.x;
    this->mOfsPos[1].y = ::MtVector3::Zero.y;
    this->mOfsPos[1].z = ::MtVector3::Zero.z;
    this->mOfsPos[1].pad_ = 0.0f;
    this->mOfsAng[1] = 0.0f;
    this->mOfsPos[2].x = ::MtVector3::Zero.x;
    this->mOfsPos[2].y = ::MtVector3::Zero.y;
    this->mOfsPos[2].z = ::MtVector3::Zero.z;
    this->mOfsPos[2].pad_ = 0.0f;
    this->mOfsAng[2] = 0.0f;
    this->mOfsPos[3].x = ::MtVector3::Zero.x;
    this->mOfsPos[3].y = ::MtVector3::Zero.y;
    this->mOfsPos[3].z = ::MtVector3::Zero.z;
    this->mOfsPos[3].pad_ = 0.0f;
    this->mOfsAng[3] = 0.0f;
    this->mOfsPos[4].x = ::MtVector3::Zero.x;
    this->mOfsPos[4].y = ::MtVector3::Zero.y;
    this->mOfsPos[4].z = ::MtVector3::Zero.z;
    this->mOfsPos[4].pad_ = 0.0f;
    this->mOfsAng[4] = 0.0f;
    this->mOfsPos[5].x = ::MtVector3::Zero.x;
    this->mOfsPos[5].y = ::MtVector3::Zero.y;
    this->mOfsPos[5].z = ::MtVector3::Zero.z;
    this->mOfsPos[5].pad_ = 0.0f;
    this->mOfsAng[5] = 0.0f;
    this->mOfsPos[6].x = ::MtVector3::Zero.x;
    this->mOfsPos[6].y = ::MtVector3::Zero.y;
    this->mOfsPos[6].z = ::MtVector3::Zero.z;
    this->mOfsPos[6].pad_ = 0.0f;
    this->mOfsAng[6] = 0.0f;
}
