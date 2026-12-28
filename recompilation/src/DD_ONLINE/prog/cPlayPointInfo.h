#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;

// Declarations
class cPlayPointInfo;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cPlayPointInfo : public MtObject
{
public:
    class MyDTI;
    class cPlayPoint;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cPlayPoint : public MtObject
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
        cPlayPoint(u8 jobId, u8 expMode, u32 playpoint);
        cPlayPoint();
    public:
        u8 mJobId;  // offset: 0x8
        u8 mExpMode;  // offset: 0x9
        u32 mPlayPoint;  // offset: 0xc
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
    cPlayPointInfo();
    virtual ~cPlayPointInfo();
    cPlayPoint* getPlayPoint(u8 jobId);
    cPlayPoint* getMyPlayPoint();
    MtTypedArray<cPlayPoint>& getPlayPointList();
    void addPlayPoint(u8 jobId, u8 mode, u32 playpoint);
    void updatePlayPoint(u8 jobId, u8 mode, u32 playpoint);
    void updatePlayPointMode(u8 jobId, u8 mode);
    void updaptePlayPointValue(u8 jobId, u32 playpoint);
    void setPlayPointLimit(u32 limit);
    u32 getPlayPointLimit();
    void setPlayPointJobLevel(u32 jobLevel);
    u32 getPlayPointJobLevel();
private:
    MtTypedArray<cPlayPoint> mJobPlayPointList;  // offset: 0x8
    u32 mPlayPointLimit;  // offset: 0x28
    u32 mPlayPointJobLevel;  // offset: 0x2c
public:
    static MyDTI DTI;
};

inline void* cPlayPointInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void cPlayPointInfo::setPlayPointLimit(u32 limit) {
    this->mPlayPointLimit = limit;
}

inline u32 cPlayPointInfo::getPlayPointLimit() {
    return this->mPlayPointLimit;
}

inline void cPlayPointInfo::setPlayPointJobLevel(u32 jobLevel) {
    this->mPlayPointJobLevel = jobLevel;
}

inline u32 cPlayPointInfo::getPlayPointJobLevel() {
    return this->mPlayPointJobLevel;
}

inline void* cPlayPointInfo::cPlayPoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cPlayPointInfo::cPlayPoint::cPlayPoint() {
    this->mJobId = 0;
    this->mExpMode = 0;
    this->mPlayPoint = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline cPlayPointInfo::cPlayPoint::cPlayPoint(u8 jobId, u8 expMode, u32 playpoint) : mJobId(jobId), mExpMode(expMode), mPlayPoint(playpoint) {
}

inline MtAllocator* cPlayPointInfo::cPlayPoint::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cPlayPointInfo::cPlayPoint::DTI);
}

inline MtAllocator* cPlayPointInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cPlayPointInfo::DTI);
}

inline void cPlayPointInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cPlayPointInfo::DTI)->memFree(p_addr);
}

inline void* cPlayPointInfo::cPlayPoint::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cPlayPointInfo::cPlayPoint::DTI)->memAlloc(sz, align, ::cPlayPointInfo::cPlayPoint::DTI.::MtDTI::getID());
}

inline void cPlayPointInfo::cPlayPoint::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cPlayPointInfo::cPlayPoint::DTI)->memFree(p_addr);
}
