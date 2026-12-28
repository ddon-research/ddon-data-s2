#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "cResource.h"
#include "rCollision.h"

// Forward declarations
class MtAABB;
class MtAllocator;
class MtArray;
class MtDTI;
class MtDataReader;
class MtDataWriter;
class MtGeomConvex;
class MtObject;
class MtPropertyList;
class MtStream;
class MtVector3;

// Declarations
class rCollisionObj;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class rCollisionObj : public cResource
{
public:
    class MyDTI;
    class cPartsData;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cPartsData : public MtObject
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
        cPartsData();
        virtual ~cPartsData();
        void clear();
        bool load(MtDataReader& fin);
        bool save(MtDataWriter& fout);
        bool updateBVH();
        MtGeomConvex& getConvex(u32 id);
        const MtGeomConvex& getConvexConst(u32);
        u32 getConvexNum();
        u32 getConnectID();
        u32 getMaterialID(u32 id);
        void* memAlloc(size_t s);
        void memFree(void* padr);
        size_t memSize(void*);
        const MtAABB& getAABB();
        const MtAABB& getConvexAABB(u32);
        const MtVector3& getConvexGCenter(u32);
    public:
        u32 mConnectPartsID;  // offset: 0x8
        MtAABB mAABB;  // offset: 0x10
        MtArray mConvexArray;  // offset: 0x30
        u32* mpMaterialID;  // offset: 0x50
        MtAABB* mpConvexAABB;  // offset: 0x58
        MtVector3* mpConvexGCenter;  // offset: 0x60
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
    rCollisionObj();
    virtual ~rCollisionObj();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool loadCore(MtDataReader& fin);  // vtable slot 16
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual bool saveCore(MtDataWriter& fout);  // vtable slot 17
    u32 getMaterialNum();
    u32 getPartsNum();
    const MtAABB& getPartsAABB(u32);
    cPartsData* getParts(u32 PartsIndex);
    cPartsData* getPartsByConnectID(u32 PartsID);
    rCollision::MaterialInfo& getPartsConvexMaterial(u32 PartsIndex, u32 ConvexID);
    MtGeomConvex& getPartsConvex(u32 PartsIndex, u32 ConvexID);
    u32 getPartsConvexNum(u32 PartsIndex);
    u32 getPartsConnectID(u32 PartsIndex);
    void* memAlloc(u32 s);
    void memFree(void* padr);
    size_t memSize(void*);
protected:
    u32 mMagic;  // offset: 0x70
    u32 mVersion;  // offset: 0x74
    cPartsData* mpPartsData;  // offset: 0x78
    u32 mPartsNum;  // offset: 0x80
    rCollision::MaterialInfo* mpMaterial;  // offset: 0x88
    u32 mMaterialNum;  // offset: 0x90
public:
    static MyDTI DTI;
    static const u32 RCOLLISION_OBC_VERSION;
};

inline void* rCollisionObj::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rCollisionObj::rCollisionObj() {
    this->::cResource::mAttr = 22;
    this->mpMaterial = nullptr;
    this->mMaterialNum = 0;
    this->mPartsNum = 0;
    this->mpPartsData = nullptr;
    this->mMagic = 0;
    this->mVersion = 0;
}

inline void* rCollisionObj::cPartsData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* rCollisionObj::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline MtGeomConvex& rCollisionObj::getPartsConvex(u32 PartsIndex, u32 ConvexID) {
    // unproven
    return mpPartsData[PartsIndex].getConvex(ConvexID);
}

inline u32 rCollisionObj::getPartsConvexNum(u32 PartsIndex) {
    // unproven
    return mpPartsData[PartsIndex].getConvexNum();
}

inline void* rCollisionObj::memAlloc(u32 s) {
    return getAllocator()->memAlloc(s, 16u);
}

inline void rCollisionObj::memFree(void* padr) {
    getAllocator()->memFree(padr);
}

inline MtGeomConvex& rCollisionObj::cPartsData::getConvex(u32 id) {
    // unproven
    return *static_cast<MtGeomConvex*>(mConvexArray.at(id));
}

inline u32 rCollisionObj::cPartsData::getConvexNum() {
    // unproven
    return mConvexArray.size();
}

inline void* rCollisionObj::cPartsData::memAlloc(size_t s) {
    return MtMemoryAllocator::getAllocator(DTI)->memAlloc(s, 16u);
}

inline void* rCollisionObj::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rCollisionObj::DTI)->memAlloc(sz, align, ::rCollisionObj::DTI.::MtDTI::mID);
}

inline void rCollisionObj::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rCollisionObj::DTI)->memFree(p_addr);
}

inline void rCollisionObj::cPartsData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rCollisionObj::cPartsData::DTI)->memFree(p_addr);
}
