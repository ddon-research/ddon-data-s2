#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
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

// Declarations
class rSoundBossBgm;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;

class rSoundBossBgm : public cResource
{
public:
    class MyDTI;
    class cSoundBossBgm;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cSoundBossBgm : public MtObject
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
        cSoundBossBgm();
        virtual ~cSoundBossBgm();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        void copy(rSoundBossBgm::cSoundBossBgm* pSrc);
        bool load(MtDataReader& in);
        bool save(MtDataWriter& out);
        u32 getBgmNo() const;
        u64 getResId() const;
    public:
        u32 mEnemyId;  // offset: 0x8
        u32 mBgmNo;  // offset: 0xc
        u64 mSrqrId;  // offset: 0x10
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
    rSoundBossBgm();
    virtual ~rSoundBossBgm();
    void releaseWork();
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    u32 getListNum() const;
    cSoundBossBgm* getBossBgmInfo(u32 enemyId);
public:
    cSoundBossBgm* mpArrayData;  // offset: 0x70
    u32 mArrayDataNum;  // offset: 0x78
    static MyDTI DTI;
private:
    static const s32 NativeFileMagic = 4342355;
    static const s32 NativeVersion = 1;
};

inline void* rSoundBossBgm::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 rSoundBossBgm::getListNum() const {
    return this->mArrayDataNum;
}

inline void* rSoundBossBgm::cSoundBossBgm::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rSoundBossBgm::cSoundBossBgm::cSoundBossBgm() {
    this->mEnemyId = 0xFFFFFFFF;
    this->mBgmNo = 0;
    this->mSrqrId = 0;
}

#include "../../MT/MtDataReader.h"

inline bool rSoundBossBgm::cSoundBossBgm::load(MtDataReader& in) {
    this->mEnemyId = in.readU32();
    this->mBgmNo = in.readU32();
    this->mSrqrId = in.readU64();
    return true;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* rSoundBossBgm::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::rSoundBossBgm::DTI);
}

inline void* rSoundBossBgm::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rSoundBossBgm::DTI)->memAlloc(sz, align, ::rSoundBossBgm::DTI.::MtDTI::getID());
}

inline void rSoundBossBgm::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rSoundBossBgm::DTI)->memFree(p_addr);
}

inline rSoundBossBgm::rSoundBossBgm() {
    this->::cResource::setAttribute(22u);
    this->::cResource::clear();
    this->mpArrayData = nullptr;
    this->mArrayDataNum = 0;
}

inline void rSoundBossBgm::releaseWork() {
    unsigned int i0 = 0;
    if (this->mArrayDataNum != 0) {
        do {
            this->mpArrayData[i0].~cSoundBossBgm();
            i0 += 1u;
        } while (i0 < this->mArrayDataNum);
    }
    ::MtMemoryAllocator::getAllocator(::rSoundBossBgm::DTI)->memFree(static_cast<void*>(this->mpArrayData));
    this->mpArrayData = nullptr;
    this->mArrayDataNum = 0;
}

inline void* rSoundBossBgm::cSoundBossBgm::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rSoundBossBgm::cSoundBossBgm::DTI)->memAlloc(sz, align, ::rSoundBossBgm::cSoundBossBgm::DTI.::MtDTI::getID());
}

inline void rSoundBossBgm::cSoundBossBgm::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rSoundBossBgm::cSoundBossBgm::DTI)->memFree(p_addr);
}
