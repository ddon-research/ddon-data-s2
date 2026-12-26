#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "cResource.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtStream;
class MtUI;
class rSoundRequest;
class uSimSoftBody;

// Declarations
class rSoundPhysicsSoftBody;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class rSoundPhysicsSoftBody : public cResource
{
    friend class uSimSoftBody;
public:
    class MyDTI;
    class cSoundPhysicsRequestData;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cSoundPhysicsRequestData : public MtObject
    {
        friend class rSoundPhysicsSoftBody;
    public:
        class MyDTI;
        struct REQUEST_LIST;
    public:
        class MyDTI : public MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        struct REQUEST_LIST
        {
        public:
            u32 Id;  // offset: 0x0
            f32 Distance;  // offset: 0x4
            u32 ReqNo;  // offset: 0x8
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
        cSoundPhysicsRequestData();
        virtual ~cSoundPhysicsRequestData();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        u32 getId() const;
        f32 getDistance() const;
        u32 getReqNo() const;
        REQUEST_LIST* getData();
        rSoundRequest* getSoundRequest();
        void setSoundRequest(rSoundRequest* pRes);
    private:
        REQUEST_LIST mData;  // offset: 0x8
        rSoundRequest* mpSoundRequest;  // offset: 0x18
    public:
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
    rSoundPhysicsSoftBody();
    virtual ~rSoundPhysicsSoftBody();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void clear();  // vtable slot 15
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    void createIndexTable();
    void searchMinDistance();
    f32 getMinDistance() const;
    MtTypedArray<cSoundPhysicsRequestData>& getSoundPhysicsDataArray();
    s32 getIndexTable(u32 id);
    s32 getIdConvTbl(u32 id);
    static bool sortPhysicsRequestIdSpeedFunction(const cSoundPhysicsRequestData* a, const cSoundPhysicsRequestData* b, u32 param);
    static bool sortDistanceFunction(const cSoundPhysicsRequestData* a, const cSoundPhysicsRequestData* b, u32 param);
protected:
    void* memAlloc(u32, u32);
    void memFree(void*);
protected:
    MtTypedArray<cSoundPhysicsRequestData> mSoundPhysicsDataArray;  // offset: 0x70
    s32 mIndexTable[64];  // offset: 0x90
    u32 mIdConvTbl[64];  // offset: 0x190
    f32 mMinDistance;  // offset: 0x290
public:
    static MyDTI DTI;
    static const s32 MAX_ID_NUM = 64;
    static const s32 MAX_ID_NO = 63;
    static const s32 MIN_ID_NO = 0;
    static const f32 MIN_DIST_INIT;
protected:
    static const u32 NativeFileMagic = 1381191763;
    static const s32 NativeFileVersion = 1;
};

inline void* rSoundPhysicsSoftBody::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rSoundPhysicsSoftBody::cSoundPhysicsRequestData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rSoundPhysicsSoftBody::cSoundPhysicsRequestData::cSoundPhysicsRequestData() {
    this->mData.Id = 0;
    this->mData.Distance = 0.0f;
    this->mData.ReqNo = 0;
    this->mpSoundRequest = nullptr;
}

inline rSoundRequest* rSoundPhysicsSoftBody::cSoundPhysicsRequestData::getSoundRequest() {
    return this->mpSoundRequest;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtTypedArray<rSoundPhysicsSoftBody::cSoundPhysicsRequestData>& rSoundPhysicsSoftBody::getSoundPhysicsDataArray() {
    return mSoundPhysicsDataArray;
}

inline f32 rSoundPhysicsSoftBody::cSoundPhysicsRequestData::getDistance() const {
    return mData.Distance;
}

inline u32 rSoundPhysicsSoftBody::cSoundPhysicsRequestData::getId() const {
    return mData.Id;
}

inline u32 rSoundPhysicsSoftBody::cSoundPhysicsRequestData::getReqNo() const {
    return mData.ReqNo;
}

inline void rSoundPhysicsSoftBody::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rSoundPhysicsSoftBody::DTI)->memFree(p_addr);
}

inline void* rSoundPhysicsSoftBody::cSoundPhysicsRequestData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rSoundPhysicsSoftBody::cSoundPhysicsRequestData::DTI)->memAlloc(sz, align, ::rSoundPhysicsSoftBody::cSoundPhysicsRequestData::DTI.::MtDTI::mID);
}

inline void rSoundPhysicsSoftBody::cSoundPhysicsRequestData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rSoundPhysicsSoftBody::cSoundPhysicsRequestData::DTI)->memFree(p_addr);
}
