#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../XFramework/cResource.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtStream;
class cpEquip;

// Declarations
class rEquipPartsInfo;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s16 = short;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class rEquipPartsInfo : public cResource
{
public:
    enum
    {
        INVALID_EQUIP_PARTS = -1,
        EQUIP_PARTS_AH = 0,
        EQUIP_PARTS_AB = 1,
        EQUIP_PARTS_AL = 2,
        EQUIP_PARTS_AA = 3,
        EQUIP_PARTS_WB = 4,
        EQUIP_PARTS_WL = 5,
        EQUIP_PARTS_AC = 6,
        EQUIP_PARTS_NUM = 7,
    };
public:
    class MyDTI;
    struct HEADER;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct HEADER
    {
    public:
        u32 magic;  // offset: 0x0
        u32 version;  // offset: 0x4
        u32 parts_num;  // offset: 0x8
        s16* parts;  // offset: 0x10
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
    rEquipPartsInfo();
    virtual ~rEquipPartsInfo();
    virtual void clear();  // vtable slot 15
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    s16 getPartsID(s32 parts, s32 index);
    s32 getPartsNum();
    void setEquipPartsDispFlag(s32 parts, bool flag, cpEquip* pEquip);
protected:
    HEADER* mpHeader;  // offset: 0x70
public:
    static MyDTI DTI;
protected:
    static const u32 DATA_VERSION = 1;
};

inline void* rEquipPartsInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline s16 rEquipPartsInfo::getPartsID(s32 parts, s32 index) {
    s16* pParts = mpHeader->parts;
    pParts += pParts[parts];
    return pParts[index];
}

inline s32 rEquipPartsInfo::getPartsNum() {
    return mpHeader->parts_num;
}

inline MtAllocator* rEquipPartsInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::rEquipPartsInfo::DTI);
}

inline void* rEquipPartsInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rEquipPartsInfo::DTI)->memAlloc(sz, align, ::rEquipPartsInfo::DTI.::MtDTI::getID());
}

inline void rEquipPartsInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rEquipPartsInfo::DTI)->memFree(p_addr);
}

inline rEquipPartsInfo::rEquipPartsInfo() {
    this->::cResource::setAttribute(16u);
    this->mpHeader = nullptr;
}
