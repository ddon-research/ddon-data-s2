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
class MtProperty;
class MtPropertyList;
class MtStream;
class MtUI;

// Declarations
class rSoundRangeEqSet;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class rSoundRangeEqSet : public cResource
{
public:
    class MyDTI;
    class RangeEqData;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class RangeEqData : public MtObject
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
        RangeEqData();
        virtual ~RangeEqData();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        void copy(rSoundRangeEqSet::RangeEqData* pSrc);
        bool load(MtDataReader& in);
        bool save(MtDataWriter& out);
    public:
        u32 mId;  // offset: 0x8
        f32 mRange0;  // offset: 0xc
        f32 mRange1;  // offset: 0x10
        f32 mRange2;  // offset: 0x14
        f32 mRange3;  // offset: 0x18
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
    rSoundRangeEqSet();
    virtual ~rSoundRangeEqSet();
    void releaseWork();
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual MT_CTSTR getExt() const;  // vtable slot 7
public:
    RangeEqData* mpArrayData;  // offset: 0x70
    u32 mArrayDataNum;  // offset: 0x78
    static MyDTI DTI;
private:
    static const s32 NativeFileMagic = 1363497555;
    static const s32 NativeFileVersion = 1;
    static const u8 DATA_VERSION = 1;
};

inline void* rSoundRangeEqSet::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rSoundRangeEqSet::RangeEqData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rSoundRangeEqSet::RangeEqData::RangeEqData() {
    this->mRange3 = 0.0f;
    this->mRange1 = 0.0f;
    this->mRange2 = 0.0f;
    this->mId = 0;
    this->mRange0 = 0.0f;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../generated/shared/nDDOIO.h"

inline MtAllocator* rSoundRangeEqSet::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::rSoundRangeEqSet::DTI);
}

inline bool rSoundRangeEqSet::RangeEqData::load(MtDataReader& in) {
    nDDOIO::readData(in, mId);
    nDDOIO::readData(in, mRange0);
    nDDOIO::readData(in, mRange1);
    nDDOIO::readData(in, mRange2);
    nDDOIO::readData(in, mRange3);
    return true;
}

inline void* rSoundRangeEqSet::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rSoundRangeEqSet::DTI)->memAlloc(sz, align, ::rSoundRangeEqSet::DTI.::MtDTI::getID());
}

inline void rSoundRangeEqSet::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rSoundRangeEqSet::DTI)->memFree(p_addr);
}

inline rSoundRangeEqSet::rSoundRangeEqSet() {
    this->::cResource::setAttribute(22u);
    this->::cResource::clear();
    this->mpArrayData = nullptr;
    this->mArrayDataNum = 0;
}

inline void rSoundRangeEqSet::releaseWork() {
    unsigned int i0 = 0;
    if (this->mArrayDataNum != 0) {
        do {
            this->mpArrayData[i0].~RangeEqData();
            i0 += 1u;
        } while (i0 < this->mArrayDataNum);
    }
    ::MtMemoryAllocator::getAllocator(::rSoundRangeEqSet::DTI)->memFree(static_cast<void*>(this->mpArrayData));
    this->mpArrayData = nullptr;
    this->mArrayDataNum = 0;
}

inline void* rSoundRangeEqSet::RangeEqData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rSoundRangeEqSet::RangeEqData::DTI)->memAlloc(sz, align, ::rSoundRangeEqSet::RangeEqData::DTI.::MtDTI::getID());
}

inline void rSoundRangeEqSet::RangeEqData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rSoundRangeEqSet::RangeEqData::DTI)->memFree(p_addr);
}
