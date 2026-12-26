#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cResource.h"
#include "rStageCustomParts.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtDataWriter;
class MtObject;
class MtPropertyList;
class MtStream;
class MtString;
class rStageCustomParts;

// Declarations
class rStageCustom;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using s8 = signed char;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class rStageCustom : public cResource
{
public:
    class MyDTI;
    class Area;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class Area : public MtObject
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
        Area();
        virtual ~Area() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        void copy(rStageCustom::Area* src);
        bool load(MtDataReader& r);
        bool save(MtDataWriter& w);
        void clear();
    public:
        s8 mAreaNo;  // offset: 0x8
        u8 mFilterNo;  // offset: 0x9
        s32 mGroupNo;  // offset: 0xc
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
    rStageCustom();
    virtual ~rStageCustom();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    u32 getMagicHeader() const;
    u32 getDataVersion() const;
    void destruct();
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual Area* getArea(u32 index) const;  // vtable slot 16
    virtual u32 getAreaNum() const;  // vtable slot 17
    rStageCustomParts* getParts() const;
    void setParts(rStageCustomParts* pRes);
    rStageCustomParts::Info* getAreaInfo(s32 areaNo) const;
    u32 getAreaInfoNum() const;
    rStageCustomParts::Info* getAreaInfoFromIndex(s32 index) const;
    s32 getAreaNo(s32 index) const;
    s32 getPartsDataNo() const;
    void getPartsName(MtString& fname) const;
protected:
    void setPartsResNumber();
protected:
    rStageCustomParts* mprParts;  // offset: 0x70
    Area* mpArrayArea;  // offset: 0x78
    u32 mArrayAreaNum;  // offset: 0x80
    s32 mPartsDataNo;  // offset: 0x84
    static const u8 DATA_VERSION = 9;
public:
    static MyDTI DTI;
};

inline void* rStageCustom::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline s32 rStageCustom::getPartsDataNo() const {
    return this->mPartsDataNo;
}

inline void* rStageCustom::Area::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rStageCustom::Area::Area() {
    this->mAreaNo = -1;
    this->mFilterNo = 0;
    this->mGroupNo = -1;
}

#include "../../MT/MtDataReader.h"
#include "../../MT/MtDataWriter.h"
#include "../../MT/MtFilePath.h"
#include <cstdlib>

inline bool rStageCustom::Area::load(MtDataReader& r) {
    this->mAreaNo = static_cast<s8>(r.readU8());
    this->mFilterNo = r.readU8();
    this->mGroupNo = r.readS32();
    return true;
}

inline bool rStageCustom::Area::save(MtDataWriter& w) {
    w.writeU8(static_cast<u8>(this->mAreaNo));
    w.writeU8(this->mFilterNo);
    w.writeS32(this->mGroupNo);
    return true;
}

inline void rStageCustom::setPartsResNumber() {
    if (this->mprParts != nullptr) {
        MtFilePath filePath(this->mprParts->getPath());
        this->mPartsDataNo = static_cast<s32>(std::strtoul(filePath.getFileTitle() + 2, nullptr, 10));
    }
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline rStageCustomParts* rStageCustom::getParts() const {
    return mprParts;
}

inline void* rStageCustom::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rStageCustom::DTI)->memAlloc(sz, align, ::rStageCustom::DTI.::MtDTI::getID());
}

inline void rStageCustom::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rStageCustom::DTI)->memFree(p_addr);
}

inline rStageCustom::rStageCustom() {
    this->mprParts = nullptr;
    this->mPartsDataNo = -1;
    this->::cResource::setAttribute(18u);
    this->mpArrayArea = nullptr;
    this->mArrayAreaNum = 0;
}

inline void rStageCustom::destruct() {
    unsigned int i0 = 0;
    if (this->mArrayAreaNum != 0) {
        do {
            this->mpArrayArea[i0].~Area();
            i0 += 1u;
        } while (i0 < this->mArrayAreaNum);
    }
    ::MtMemoryAllocator::getAllocator(::rStageCustom::DTI)->memFree(static_cast<void*>(this->mpArrayArea));
    this->mpArrayArea = nullptr;
    this->mArrayAreaNum = 0;
}

inline void* rStageCustom::Area::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rStageCustom::Area::DTI)->memAlloc(sz, align, ::rStageCustom::Area::DTI.::MtDTI::getID());
}

inline void rStageCustom::Area::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rStageCustom::Area::DTI)->memFree(p_addr);
}
