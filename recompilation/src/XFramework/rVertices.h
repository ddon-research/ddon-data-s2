#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "cResource.h"

// Forward declarations
class MtAllocator;
class MtDTI;
struct MtFloat3x4;
class MtMatrix;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtQuaternion;
class MtStream;
class MtUI;
class MtVector3;

// Declarations
class rNulls;
class rVertices;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class rNulls : public cResource
{
public:
    enum TYPE
    {
        TYPE_FLOAT4X3 = 0,
        TYPE_COORD_QUAT = 1,
        TYPE_COORD_XYZ = 2,
    };
public:
    class MyDTI;
    struct Null;
    struct HEADER;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct Null
    {
    public:
        const MtVector3 getPos();
        const MtVector3 getScl();
        const MtVector3 getRot();
        const MtQuaternion getQuat();
    public:
        MT_CHAR name[176];  // offset: 0x0
        u32 param[4];  // offset: 0xb0
        MtFloat3x4 t3x4;  // offset: 0xc0
    };
public:
    struct HEADER
    {
    public:
        u32 magic;  // offset: 0x0
        u16 version;  // offset: 0x4
        u16 num;  // offset: 0x6
        u32 type;  // offset: 0x8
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
protected:
    virtual ~rNulls();
public:
    rNulls();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual void clear();  // vtable slot 15
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    u32 getNullCount() const;
    Null* getNull(u32 i);
    void setNullCount(u32 n);
    void setNull(u32 i);
    TYPE getType();
    const MtMatrix getMatrix(u32 i);
    const MtVector3 getScale(u32 i);
    const MtQuaternion getQuaternion(u32 i);
    const MtVector3 getRotation(u32 i);
    const MtVector3 getPosition(u32 i);
protected:
    Null* mpNulls;  // offset: 0x70
    u32 mCount;  // offset: 0x78
    u32 mType;  // offset: 0x7c
public:
    static MyDTI DTI;
    static const s32 DATA_VERSION = 5;
};

class rVertices : public cResource
{
public:
    class MyDTI;
    struct VTS_HEADER;
public:
    using VTS_HEADER = rVertices::VTS_HEADER;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct VTS_HEADER
    {
    public:
        u32 Magic;  // offset: 0x0
        u32 Version;  // offset: 0x4
        u32 ParamBuffSize;  // offset: 0x8
        u32 VertexNum;  // offset: 0xc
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
    rVertices();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual void clear();  // vtable slot 15
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    u32 getVertexNum() const;
    MtVector3 getVertex(u32 No);
    u32 getResourceSize() const;
    void setDummyU32(u32);
    void setDummyF32(f32);
protected:
    virtual ~rVertices();
    bool allocMemory(u32 ParamBuffSize);
private:
    void constructParam();
    void destructParam();
    void freeMemory();
protected:
    u8* mpParamBuff;  // offset: 0x70
    u32 mParamBuffSize;  // offset: 0x78
    u32 mVertexNum;  // offset: 0x7c
public:
    static MyDTI DTI;
protected:
    static const u32 VTS_MAGIC = 5461078;
    static const u32 VTS_VERSION;
};

inline void* rNulls::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rNulls::rNulls() {
    this->mpNulls = nullptr;
    this->mCount = 0;
    this->mType = 1;
    this->::cResource::mAttr = 18;
}

inline void* rVertices::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rVertices::rVertices() {
    this->mParamBuffSize = 0;
    this->mVertexNum = 0;
    this->mpParamBuff = nullptr;
    this->::cResource::mAttr = 22;
}

inline u32 rVertices::getVertexNum() const {
    return this->mVertexNum;
}

inline u32 rVertices::getResourceSize() const {
    return this->mParamBuffSize + 128u;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline const MtVector3 rNulls::Null::getPos() {
    // unproven
    return MtVector3(t3x4.m[0][0], t3x4.m[0][1], t3x4.m[0][2]);
}

inline const MtQuaternion rNulls::Null::getQuat() {
    // unproven
    return MtQuaternion(t3x4.m[2][0], t3x4.m[2][1], t3x4.m[2][2], t3x4.m[2][3]);
}

inline MtVector3 rVertices::getVertex(u32 No) {
    return reinterpret_cast<MtVector3*>(mpParamBuff)[No];
}

inline void* rNulls::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rNulls::DTI)->memAlloc(sz, align, ::rNulls::DTI.::MtDTI::mID);
}

inline void rNulls::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rNulls::DTI)->memFree(p_addr);
}

inline void* rVertices::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rVertices::DTI)->memAlloc(sz, align, ::rVertices::DTI.::MtDTI::mID);
}

inline void rVertices::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rVertices::DTI)->memFree(p_addr);
}
