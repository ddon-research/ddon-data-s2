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

// Declarations
class rSoundPhysicsJoint;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class rSoundPhysicsJoint : public cResource
{
public:
    class MyDTI;
    class cSoundJointRequestData;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cSoundJointRequestData : public MtObject
    {
        friend class rSoundPhysicsJoint;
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
            u32 JointNo;  // offset: 0x0
            f32 Speed;  // offset: 0x4
            s32 SoundJointNo;  // offset: 0x8
            u32 ReqNo;  // offset: 0xc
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
        cSoundJointRequestData();
        virtual ~cSoundJointRequestData();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        u32 getJointNo() const;
        f32 getSpeed() const;
        s32 getSoundJointNo() const;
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
    rSoundPhysicsJoint();
    virtual ~rSoundPhysicsJoint();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void clear();  // vtable slot 15
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    void createIndexTable();
    MtTypedArray<cSoundJointRequestData>& getSoundJointDataArray();
    s32 getIndexTable(u32 jointNo);
    s32 getJointNoConvTbl(u32 jointNo);
    static bool sortJointRequestJointNoSpeedFunction(const cSoundJointRequestData* a, const cSoundJointRequestData* b, u32 param);
protected:
    void* memAlloc(u32, u32);
    void memFree(void*);
protected:
    MtTypedArray<cSoundJointRequestData> mSoundJointDataArray;  // offset: 0x70
    s32 mIndexTable[500];  // offset: 0x90
    u32 mJointNoConvTbl[500];  // offset: 0x860
public:
    static MyDTI DTI;
    static const s32 MAX_JOINT_NUM = 500;
    static const s32 MAX_JOINT_NO = 499;
    static const s32 MIN_JOINT_NO = 0;
    static const s32 MAX_SOUND_JOINT_NO = 499;
    static const s32 MIN_SOUND_JOINT_NO = -1;
protected:
    static const u32 NativeFileMagic = 1380601939;
    static const s32 NativeFileVersion = 1;
};

inline void* rSoundPhysicsJoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rSoundPhysicsJoint::cSoundJointRequestData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rSoundPhysicsJoint::cSoundJointRequestData::cSoundJointRequestData() {
    this->mData.JointNo = 0;
    this->mData.Speed = 0.0f;
    this->mData.SoundJointNo = -1;
    this->mData.ReqNo = 0;
    this->mpSoundRequest = nullptr;
}

inline rSoundRequest* rSoundPhysicsJoint::cSoundJointRequestData::getSoundRequest() {
    return this->mpSoundRequest;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtTypedArray<rSoundPhysicsJoint::cSoundJointRequestData>& rSoundPhysicsJoint::getSoundJointDataArray() {
    // unproven
    return mSoundJointDataArray;
}

inline u32 rSoundPhysicsJoint::cSoundJointRequestData::getJointNo() const {
    // unproven
    return mData.JointNo;
}

inline u32 rSoundPhysicsJoint::cSoundJointRequestData::getReqNo() const {
    // unproven
    return mData.ReqNo;
}

inline s32 rSoundPhysicsJoint::cSoundJointRequestData::getSoundJointNo() const {
    // unproven
    return mData.SoundJointNo;
}

inline f32 rSoundPhysicsJoint::cSoundJointRequestData::getSpeed() const {
    // unproven
    return mData.Speed;
}

inline void rSoundPhysicsJoint::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rSoundPhysicsJoint::DTI)->memFree(p_addr);
}

inline void* rSoundPhysicsJoint::cSoundJointRequestData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rSoundPhysicsJoint::cSoundJointRequestData::DTI)->memAlloc(sz, align, ::rSoundPhysicsJoint::cSoundJointRequestData::DTI.::MtDTI::mID);
}

inline void rSoundPhysicsJoint::cSoundJointRequestData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rSoundPhysicsJoint::cSoundJointRequestData::DTI)->memFree(p_addr);
}
