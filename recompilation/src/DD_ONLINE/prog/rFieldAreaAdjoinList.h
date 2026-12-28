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
class MtDTI;
class MtDataReader;
class MtDataWriter;
class MtObject;
class MtPropertyList;
class MtStream;
class MtVector3;

// Declarations
class rFieldAreaAdjoinList;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s16 = short;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class rFieldAreaAdjoinList : public cResource
{
public:
    class MyDTI;
    class cAdjoinInfo;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cAdjoinInfo : public MtObject
    {
    public:
        class MyDTI;
        class cVector3;
    public:
        class MyDTI : public MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        class cVector3 : public MtObject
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
            virtual void createProperty(MtPropertyList& s);  // vtable slot 4
            void load(MtDataReader& r);
            void save(MtDataWriter& w);
        public:
            MtVector3 mPos;  // offset: 0x10
            u32 mQuestId;  // offset: 0x20
            u32 mFlagId;  // offset: 0x24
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
        cAdjoinInfo();
        virtual ~cAdjoinInfo();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    public:
        MtTypedArray<cVector3> mPositions;  // offset: 0x8
        s16 mDestinationStageNo;  // offset: 0x28
        s16 mNextStageNo;  // offset: 0x2a
        u8 mPriority;  // offset: 0x2c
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
    s16 getFieldAreaId() const;
    cAdjoinInfo* getNextStageAdjoinInfo(s32 destinationStageNo) const;
    cAdjoinInfo* getNextStageAdjoinInfo(s32 destinationStageNo, u8 priority) const;
    u32 getNextStageAdjoinInfoNum(s32 destinationStageNo) const;
    u32 getMagicHeader() const;
    u32 getDataVersion() const;
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    rFieldAreaAdjoinList();
    virtual ~rFieldAreaAdjoinList();
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
protected:
    void destruct();
protected:
    cAdjoinInfo* mpArray;  // offset: 0x70
    u32 mArrayNum;  // offset: 0x78
    s16 mFieldAreaId;  // offset: 0x7c
public:
    static MyDTI DTI;
};

inline void* rFieldAreaAdjoinList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rFieldAreaAdjoinList::cAdjoinInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rFieldAreaAdjoinList::cAdjoinInfo::cAdjoinInfo() {
    this->mDestinationStageNo = -1;
    this->mNextStageNo = -1;
    this->mPriority = 0;
    this->mPositions.::MtArray::mAutoDelete = true;
}

inline void* rFieldAreaAdjoinList::cAdjoinInfo::cVector3::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMemoryAllocator.h"

inline void rFieldAreaAdjoinList::destruct() {
    if (mpArray != nullptr) {
        for (u32 i = 0; i < mArrayNum; i++) {
            mpArray[i].~cAdjoinInfo();
        }
        getAllocator()->memFree(mpArray);
        mpArray = nullptr;
        mArrayNum = 0;
    }
}

inline MtAllocator* rFieldAreaAdjoinList::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rFieldAreaAdjoinList::DTI);
}

inline void rFieldAreaAdjoinList::cAdjoinInfo::cVector3::load(MtDataReader& r) {
    mPos = r.readV3();
    mQuestId = r.readU32();
    mFlagId = r.readU32();
}

#include "../../MT/MtDataWriter.h"
#include "../../generated/shared/nDDOIO.h"

inline void rFieldAreaAdjoinList::cAdjoinInfo::cVector3::save(MtDataWriter& w) {
    MtFloat3 ft3;
    ft3.x = mPos.x;
    ft3.y = mPos.y;
    ft3.z = mPos.z;
    w.writeV3(ft3);
    w.writeU32(mQuestId);
    w.writeU32(mFlagId);
}

template <>
inline void nDDOIO::writeMtArray<rFieldAreaAdjoinList::cAdjoinInfo::cVector3>(MtDataWriter& w, MtTypedArray<rFieldAreaAdjoinList::cAdjoinInfo::cVector3>& ar) {
    w.writeU32(ar.length());
    for (s32 i = 0; i < ar.length(); i++) {
        static_cast<rFieldAreaAdjoinList::cAdjoinInfo::cVector3*>(ar.getBuffer()[i])->save(w);
    }
}

inline void* rFieldAreaAdjoinList::cAdjoinInfo::cVector3::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(rFieldAreaAdjoinList::cAdjoinInfo::cVector3::DTI)->memAlloc(sz, align, rFieldAreaAdjoinList::cAdjoinInfo::cVector3::DTI.getID());
}

inline void* rFieldAreaAdjoinList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rFieldAreaAdjoinList::DTI)->memAlloc(sz, align, ::rFieldAreaAdjoinList::DTI.::MtDTI::getID());
}

inline void rFieldAreaAdjoinList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rFieldAreaAdjoinList::DTI)->memFree(p_addr);
}

inline rFieldAreaAdjoinList::rFieldAreaAdjoinList() {
    this->mpArray = nullptr;
    this->mArrayNum = 0;
    this->mFieldAreaId = -1;
    this->::cResource::setAttribute(22u);
}

inline void* rFieldAreaAdjoinList::cAdjoinInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rFieldAreaAdjoinList::cAdjoinInfo::DTI)->memAlloc(sz, align, ::rFieldAreaAdjoinList::cAdjoinInfo::DTI.::MtDTI::getID());
}

inline void rFieldAreaAdjoinList::cAdjoinInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rFieldAreaAdjoinList::cAdjoinInfo::DTI)->memFree(p_addr);
}

inline void rFieldAreaAdjoinList::cAdjoinInfo::cVector3::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rFieldAreaAdjoinList::cAdjoinInfo::cVector3::DTI)->memFree(p_addr);
}
