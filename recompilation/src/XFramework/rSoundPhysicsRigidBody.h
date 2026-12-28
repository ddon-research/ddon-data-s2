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
namespace nPhysics { class System; }
class rSoundRequest;
class uRigidBody;

// Declarations
class rSoundPhysicsRigidBody;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using s8 = signed char;
using size_t = _Sizet;
using u32 = unsigned int;

class rSoundPhysicsRigidBody : public cResource
{
    friend class nPhysics::System;
    friend class uRigidBody;
public:
    enum SOUND_PHYSICAL_TYPE
    {
        FIRST = 0,
        FINISH = 1,
        SLIDE = 2,
        ROLL = 3,
        PHYSICS = 4,
    };
public:
    class MyDTI;
    class cSoundFirstRequestData;
    class cSoundFinishRequestData;
    class cSoundSlideRequestData;
    class cSoundRollRequestData;
    class cSoundPhysicsRequestData;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cSoundFirstRequestData : public MtObject
    {
        friend class rSoundPhysicsRigidBody;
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
            s8 TargetMaterialNo;  // offset: 0x0
            u32 ReqNo;  // offset: 0x4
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
        cSoundFirstRequestData();
        virtual ~cSoundFirstRequestData();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        s8 getMaterialNo() const;
        u32 getReqNo() const;
        REQUEST_LIST* getData();
        rSoundRequest* getSoundRequest();
        void setSoundRequest(rSoundRequest* pRes);
    private:
        REQUEST_LIST mData;  // offset: 0x8
        rSoundRequest* mpSoundRequest;  // offset: 0x10
    public:
        static MyDTI DTI;
    };
public:
    class cSoundFinishRequestData : public MtObject
    {
        friend class rSoundPhysicsRigidBody;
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
            s8 TargetMaterialNo;  // offset: 0x0
            u32 ReqNo;  // offset: 0x4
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
        cSoundFinishRequestData();
        virtual ~cSoundFinishRequestData();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        s8 getMaterialNo() const;
        u32 getReqNo() const;
        REQUEST_LIST* getData();
        rSoundRequest* getSoundRequest();
        void setSoundRequest(rSoundRequest* pRes);
    private:
        REQUEST_LIST mData;  // offset: 0x8
        rSoundRequest* mpSoundRequest;  // offset: 0x10
    public:
        static MyDTI DTI;
    };
public:
    class cSoundSlideRequestData : public MtObject
    {
        friend class rSoundPhysicsRigidBody;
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
            s8 TargetMaterialNo;  // offset: 0x0
            f32 Speed;  // offset: 0x4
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
        cSoundSlideRequestData();
        virtual ~cSoundSlideRequestData();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        s8 getMaterialNo() const;
        f32 getSpeed() const;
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
    class cSoundRollRequestData : public MtObject
    {
        friend class rSoundPhysicsRigidBody;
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
            s8 TargetMaterialNo;  // offset: 0x0
            f32 Revolution;  // offset: 0x4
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
        cSoundRollRequestData();
        virtual ~cSoundRollRequestData();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        s8 getMaterialNo() const;
        f32 getRevolution() const;
        void setRevolution(f32);
        f32 getRevolutionNum() const;
        void setRevolutionNum(f32 rev);
        u32 getReqNo() const;
        REQUEST_LIST* getData();
        rSoundRequest* getSoundRequest();
        void setSoundRequest(rSoundRequest* pRes);
    private:
        REQUEST_LIST mData;  // offset: 0x8
        rSoundRequest* mpSoundRequest;  // offset: 0x18
    public:
        static MyDTI DTI;
        static const s32 MAX_REVOLUTION = 64;
    };
public:
    class cSoundPhysicsRequestData : public MtObject
    {
        friend class rSoundPhysicsRigidBody;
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
            s8 TargetMaterialNo;  // offset: 0x0
            f32 Force;  // offset: 0x4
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
        s8 getMaterialNo() const;
        f32 getForce() const;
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
    rSoundPhysicsRigidBody();
    virtual ~rSoundPhysicsRigidBody();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void clear();  // vtable slot 15
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    void createIndexTable();
    MtTypedArray<cSoundFirstRequestData>& getSoundFirstDataArray();
    MtTypedArray<cSoundFinishRequestData>& getSoundFinishDataArray();
    MtTypedArray<cSoundSlideRequestData>& getSoundSlideDataArray();
    MtTypedArray<cSoundRollRequestData>& getSoundRollDataArray();
    MtTypedArray<cSoundPhysicsRequestData>& getSoundPhysicsDataArray();
    bool* getIsUsingMaterialNo();
    bool getIsUsingMaterialNo(SOUND_PHYSICAL_TYPE type);
    bool getEnableRequestDuringContact(SOUND_PHYSICAL_TYPE type);
    s32 getIndexTable(SOUND_PHYSICAL_TYPE type, s8 materialNo);
    s8 getMaterialNoConvTbl(s8 materialNo);
    static bool sortSlideRequestSpeedFunction(const cSoundSlideRequestData* a, const cSoundSlideRequestData* b, u32 param);
    static bool sortSlideRequestMatNoSpeedFunction(const cSoundSlideRequestData* a, const cSoundSlideRequestData* b, u32 param);
    static bool sortRollRequestRevolutionFunction(const cSoundRollRequestData* a, const cSoundRollRequestData* b, u32 param);
    static bool sortRollRequestMatNoRevolutionFunction(const cSoundRollRequestData* a, const cSoundRollRequestData* b, u32 param);
    static bool sortPhysicsRequestForceFunction(const cSoundPhysicsRequestData* a, const cSoundPhysicsRequestData* b, u32 param);
    static bool sortPhysicsRequestTarMatNoForceFunction(const cSoundPhysicsRequestData* a, const cSoundPhysicsRequestData* b, u32 param);
protected:
    void* memAlloc(u32, u32);
    void memFree(void*);
protected:
    MtTypedArray<cSoundFirstRequestData> mSoundFirstDataArray;  // offset: 0x70
    MtTypedArray<cSoundFinishRequestData> mSoundFinishDataArray;  // offset: 0x90
    MtTypedArray<cSoundSlideRequestData> mSoundSlideDataArray;  // offset: 0xb0
    MtTypedArray<cSoundRollRequestData> mSoundRollDataArray;  // offset: 0xd0
    MtTypedArray<cSoundPhysicsRequestData> mSoundPhysicsDataArray;  // offset: 0xf0
    s32 mIndexTable[5][65];  // offset: 0x110
    bool mIsUsingMaterialNo[5];  // offset: 0x624
    bool mEnableRequestDuringContact[5];  // offset: 0x629
    s8 mMaterialNoConvTbl[64];  // offset: 0x62e
public:
    static MyDTI DTI;
    static const s32 PHYSICS_TYPE_NUM = 5;
    static const s32 MAX_MATERIAL_NUM = 64;
    static const s32 EXTRA_MAT_NO = -1;
    static const s32 MAX_MATERIAL_NO = 63;
    static const s32 MIN_MATERIAL_NO = -1;
    static const s32 EXTRA_MAT_INDEX = 64;
protected:
    static const u32 NativeFileMagic = 1381126227;
    static const s32 NativeFileVersion = 1;
};

inline void* rSoundPhysicsRigidBody::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rSoundPhysicsRigidBody::cSoundFirstRequestData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rSoundPhysicsRigidBody::cSoundFirstRequestData::cSoundFirstRequestData() {
    this->mData.TargetMaterialNo = 0;
    this->mData.ReqNo = 0;
    this->mpSoundRequest = nullptr;
}

inline rSoundRequest* rSoundPhysicsRigidBody::cSoundFirstRequestData::getSoundRequest() {
    return this->mpSoundRequest;
}

inline void* rSoundPhysicsRigidBody::cSoundFinishRequestData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rSoundPhysicsRigidBody::cSoundFinishRequestData::cSoundFinishRequestData() {
    this->mData.TargetMaterialNo = 0;
    this->mData.ReqNo = 0;
    this->mpSoundRequest = nullptr;
}

inline rSoundRequest* rSoundPhysicsRigidBody::cSoundFinishRequestData::getSoundRequest() {
    return this->mpSoundRequest;
}

inline void* rSoundPhysicsRigidBody::cSoundSlideRequestData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rSoundPhysicsRigidBody::cSoundSlideRequestData::cSoundSlideRequestData() {
    this->mData.TargetMaterialNo = 0;
    this->mData.Speed = 0.0f;
    this->mData.ReqNo = 0;
    this->mpSoundRequest = nullptr;
}

inline rSoundRequest* rSoundPhysicsRigidBody::cSoundSlideRequestData::getSoundRequest() {
    return this->mpSoundRequest;
}

inline void* rSoundPhysicsRigidBody::cSoundRollRequestData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rSoundPhysicsRigidBody::cSoundRollRequestData::cSoundRollRequestData() {
    this->mData.TargetMaterialNo = 0;
    this->mData.Revolution = 0.0f;
    this->mData.ReqNo = 0;
    this->mpSoundRequest = nullptr;
}

inline f32 rSoundPhysicsRigidBody::cSoundRollRequestData::getRevolutionNum() const {
    return this->mData.Revolution / 6.2831855f;
}

inline void rSoundPhysicsRigidBody::cSoundRollRequestData::setRevolutionNum(f32 rev) {
    this->mData.Revolution = 6.2831855f * rev;
}

inline rSoundRequest* rSoundPhysicsRigidBody::cSoundRollRequestData::getSoundRequest() {
    return this->mpSoundRequest;
}

inline void* rSoundPhysicsRigidBody::cSoundPhysicsRequestData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rSoundPhysicsRigidBody::cSoundPhysicsRequestData::cSoundPhysicsRequestData() {
    this->mData.TargetMaterialNo = 0;
    this->mData.Force = 0.0f;
    this->mData.ReqNo = 0;
    this->mpSoundRequest = nullptr;
}

inline rSoundRequest* rSoundPhysicsRigidBody::cSoundPhysicsRequestData::getSoundRequest() {
    return this->mpSoundRequest;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* rSoundPhysicsRigidBody::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rSoundPhysicsRigidBody::DTI);
}

inline bool rSoundPhysicsRigidBody::getIsUsingMaterialNo(rSoundPhysicsRigidBody::SOUND_PHYSICAL_TYPE type) {
    // unproven
    return mIsUsingMaterialNo[type];
}

inline MtTypedArray<rSoundPhysicsRigidBody::cSoundFinishRequestData>& rSoundPhysicsRigidBody::getSoundFinishDataArray() {
    // unproven
    return mSoundFinishDataArray;
}

inline MtTypedArray<rSoundPhysicsRigidBody::cSoundFirstRequestData>& rSoundPhysicsRigidBody::getSoundFirstDataArray() {
    // unproven
    return mSoundFirstDataArray;
}

inline MtTypedArray<rSoundPhysicsRigidBody::cSoundPhysicsRequestData>& rSoundPhysicsRigidBody::getSoundPhysicsDataArray() {
    // unproven
    return mSoundPhysicsDataArray;
}

inline MtTypedArray<rSoundPhysicsRigidBody::cSoundRollRequestData>& rSoundPhysicsRigidBody::getSoundRollDataArray() {
    // unproven
    return mSoundRollDataArray;
}

inline MtTypedArray<rSoundPhysicsRigidBody::cSoundSlideRequestData>& rSoundPhysicsRigidBody::getSoundSlideDataArray() {
    // unproven
    return mSoundSlideDataArray;
}

inline u32 rSoundPhysicsRigidBody::cSoundFinishRequestData::getReqNo() const {
    // unproven
    return mData.ReqNo;
}

inline u32 rSoundPhysicsRigidBody::cSoundFirstRequestData::getReqNo() const {
    // unproven
    return mData.ReqNo;
}

inline f32 rSoundPhysicsRigidBody::cSoundPhysicsRequestData::getForce() const {
    // unproven
    return mData.Force;
}

inline s8 rSoundPhysicsRigidBody::cSoundPhysicsRequestData::getMaterialNo() const {
    // unproven
    return mData.TargetMaterialNo;
}

inline u32 rSoundPhysicsRigidBody::cSoundPhysicsRequestData::getReqNo() const {
    // unproven
    return mData.ReqNo;
}

inline s8 rSoundPhysicsRigidBody::cSoundRollRequestData::getMaterialNo() const {
    // unproven
    return mData.TargetMaterialNo;
}

inline u32 rSoundPhysicsRigidBody::cSoundRollRequestData::getReqNo() const {
    // unproven
    return mData.ReqNo;
}

inline f32 rSoundPhysicsRigidBody::cSoundRollRequestData::getRevolution() const {
    // unproven
    return mData.Revolution;
}

inline s8 rSoundPhysicsRigidBody::cSoundSlideRequestData::getMaterialNo() const {
    // unproven
    return mData.TargetMaterialNo;
}

inline u32 rSoundPhysicsRigidBody::cSoundSlideRequestData::getReqNo() const {
    // unproven
    return mData.ReqNo;
}

inline f32 rSoundPhysicsRigidBody::cSoundSlideRequestData::getSpeed() const {
    // unproven
    return mData.Speed;
}

inline void rSoundPhysicsRigidBody::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rSoundPhysicsRigidBody::DTI)->memFree(p_addr);
}

inline void* rSoundPhysicsRigidBody::cSoundFirstRequestData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rSoundPhysicsRigidBody::cSoundFirstRequestData::DTI)->memAlloc(sz, align, ::rSoundPhysicsRigidBody::cSoundFirstRequestData::DTI.::MtDTI::mID);
}

inline void rSoundPhysicsRigidBody::cSoundFirstRequestData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rSoundPhysicsRigidBody::cSoundFirstRequestData::DTI)->memFree(p_addr);
}

inline void* rSoundPhysicsRigidBody::cSoundFinishRequestData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rSoundPhysicsRigidBody::cSoundFinishRequestData::DTI)->memAlloc(sz, align, ::rSoundPhysicsRigidBody::cSoundFinishRequestData::DTI.::MtDTI::mID);
}

inline void rSoundPhysicsRigidBody::cSoundFinishRequestData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rSoundPhysicsRigidBody::cSoundFinishRequestData::DTI)->memFree(p_addr);
}

inline void* rSoundPhysicsRigidBody::cSoundSlideRequestData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rSoundPhysicsRigidBody::cSoundSlideRequestData::DTI)->memAlloc(sz, align, ::rSoundPhysicsRigidBody::cSoundSlideRequestData::DTI.::MtDTI::mID);
}

inline void rSoundPhysicsRigidBody::cSoundSlideRequestData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rSoundPhysicsRigidBody::cSoundSlideRequestData::DTI)->memFree(p_addr);
}

inline void* rSoundPhysicsRigidBody::cSoundRollRequestData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rSoundPhysicsRigidBody::cSoundRollRequestData::DTI)->memAlloc(sz, align, ::rSoundPhysicsRigidBody::cSoundRollRequestData::DTI.::MtDTI::mID);
}

inline void rSoundPhysicsRigidBody::cSoundRollRequestData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rSoundPhysicsRigidBody::cSoundRollRequestData::DTI)->memFree(p_addr);
}

inline void* rSoundPhysicsRigidBody::cSoundPhysicsRequestData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rSoundPhysicsRigidBody::cSoundPhysicsRequestData::DTI)->memAlloc(sz, align, ::rSoundPhysicsRigidBody::cSoundPhysicsRequestData::DTI.::MtDTI::mID);
}

inline void rSoundPhysicsRigidBody::cSoundPhysicsRequestData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rSoundPhysicsRigidBody::cSoundPhysicsRequestData::DTI)->memFree(p_addr);
}
