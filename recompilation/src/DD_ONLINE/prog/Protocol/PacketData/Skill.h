#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtString;

// Declarations
class CDataAbilityLevelBaseParam;
class CDataAbilityLevelParam;
class CDataAbilityParam;
class CDataLearnNormalSkillParam;
class CDataLearnedAcquirementParam;
class CDataNormalSkillParam;
class CDataPresetAbilityParam;
class CDataReleaseAcquirementParam;
class CDataSetAbilityParam;
class CDataSetAcquirementParam;
class CDataSkillLevelBaseParam;
class CDataSkillLevelParam;
class CDataSkillParam;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using SetAcquirementParamVec = MtTypedArray<CDataSetAcquirementParam>;
using _Sizet = long unsigned int;
using b8 = bool;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class CDataAbilityLevelBaseParam : public CPacketDataBase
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
    explicit CDataAbilityLevelBaseParam();
    explicit CDataAbilityLevelBaseParam(u32, u8);
public:
    u32 m_unAbilityNo;  // offset: 0x8
    u8 m_ucAbilityLv;  // offset: 0xc
    static MyDTI DTI;
};

class CDataAbilityLevelParam : public CPacketDataBase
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
    explicit CDataAbilityLevelParam();
    explicit CDataAbilityLevelParam(u8, u32, u32, b8);
public:
    u8 m_ucLv;  // offset: 0x8
    u32 m_unRequireJobLevel;  // offset: 0xc
    u32 m_unRequireJobPoint;  // offset: 0x10
    b8 m_bIsRelease;  // offset: 0x14
    static MyDTI DTI;
};

class CDataAbilityParam : public CPacketDataBase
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
    explicit CDataAbilityParam();
    explicit CDataAbilityParam(u32, u8, u8, u8, u8, u32, const MtTypedArray<CDataAbilityLevelParam>&);
public:
    u32 m_unAbilityNo;  // offset: 0x8
    u8 m_ucJob;  // offset: 0xc
    u8 m_ucCategory;  // offset: 0xd
    u8 m_ucSortCategory;  // offset: 0xe
    u8 m_ucType;  // offset: 0xf
    u32 m_unCost;  // offset: 0x10
    MtTypedArray<CDataAbilityLevelParam> m_Param;  // offset: 0x18
    static MyDTI DTI;
};

class CDataLearnNormalSkillParam : public CPacketDataBase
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
    explicit CDataLearnNormalSkillParam();
    explicit CDataLearnNormalSkillParam(u32);
public:
    u32 m_unSkillNo;  // offset: 0x8
    static MyDTI DTI;
};

class CDataLearnedAcquirementParam : public CPacketDataBase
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
    explicit CDataLearnedAcquirementParam();
    explicit CDataLearnedAcquirementParam(u8, u8, u32, u8, u32);
public:
    u8 m_ucJob;  // offset: 0x8
    u8 m_ucType;  // offset: 0x9
    u32 m_unAcquirementNo;  // offset: 0xc
    u8 m_ucAcquirementLv;  // offset: 0x10
    u32 m_unAcquirementParamID;  // offset: 0x14
    static MyDTI DTI;
};

class CDataNormalSkillParam : public CPacketDataBase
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
    explicit CDataNormalSkillParam();
    explicit CDataNormalSkillParam(u8, u32, u32, u32);
public:
    u8 m_ucJob;  // offset: 0x8
    u32 m_unSkillNo;  // offset: 0xc
    u32 m_unIndex;  // offset: 0x10
    u32 m_unPreSkillNo;  // offset: 0x14
    static MyDTI DTI;
};

class CDataReleaseAcquirementParam : public CPacketDataBase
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
    explicit CDataReleaseAcquirementParam();
    explicit CDataReleaseAcquirementParam(u8, u8, u32, u8, u32);
public:
    u8 m_ucJob;  // offset: 0x8
    u8 m_ucType;  // offset: 0x9
    u32 m_unAcquirementNo;  // offset: 0xc
    u8 m_ucAcquirementLv;  // offset: 0x10
    u32 m_unAcquirementParamID;  // offset: 0x14
    static MyDTI DTI;
};

class CDataSetAbilityParam : public CPacketDataBase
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
    explicit CDataSetAbilityParam();
    explicit CDataSetAbilityParam(u8, u32);
public:
    u8 m_ucSlotNo;  // offset: 0x8
    u32 m_unAcquirementID;  // offset: 0xc
    static MyDTI DTI;
};

class CDataSetAcquirementParam : public CPacketDataBase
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
    explicit CDataSetAcquirementParam();
    explicit CDataSetAcquirementParam(u8, u8, u8, u32, u8);
public:
    u8 m_ucJob;  // offset: 0x8
    u8 m_ucType;  // offset: 0x9
    u8 m_ucSlotNo;  // offset: 0xa
    u32 m_unAcquirementNo;  // offset: 0xc
    u8 m_ucAcquirementLv;  // offset: 0x10
    static MyDTI DTI;
};

class CDataSkillLevelBaseParam : public CPacketDataBase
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
    explicit CDataSkillLevelBaseParam();
    explicit CDataSkillLevelBaseParam(u8, u32, u8);
public:
    u8 m_ucJob;  // offset: 0x8
    u32 m_unSkillNo;  // offset: 0xc
    u8 m_ucSkillLv;  // offset: 0x10
    static MyDTI DTI;
};

class CDataSkillLevelParam : public CPacketDataBase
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
    explicit CDataSkillLevelParam();
    explicit CDataSkillLevelParam(u8, u32, u32, b8);
public:
    u8 m_ucLv;  // offset: 0x8
    u32 m_unRequireJobLevel;  // offset: 0xc
    u32 m_unRequireJobPoint;  // offset: 0x10
    b8 m_bIsRelease;  // offset: 0x14
    static MyDTI DTI;
};

class CDataSkillParam : public CPacketDataBase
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
    explicit CDataSkillParam();
    explicit CDataSkillParam(u32, u8, u8, const MtTypedArray<CDataSkillLevelParam>&);
public:
    u32 m_unSkillNo;  // offset: 0x8
    u8 m_ucJob;  // offset: 0xc
    u8 m_ucType;  // offset: 0xd
    MtTypedArray<CDataSkillLevelParam> m_Param;  // offset: 0x10
    static MyDTI DTI;
};

class CDataPresetAbilityParam : public CPacketDataBase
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
    explicit CDataPresetAbilityParam();
    explicit CDataPresetAbilityParam(u8, const char*, const SetAcquirementParamVec&);
public:
    u8 m_ucPresetNo;  // offset: 0x8
    MtString m_wstrPresetName;  // offset: 0x10
    SetAcquirementParamVec m_AbilityList;  // offset: 0x18
    static MyDTI DTI;
};

inline void* CDataAbilityLevelBaseParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAbilityLevelBaseParam::CDataAbilityLevelBaseParam() {
    this->m_unAbilityNo = 0;
    this->m_ucAbilityLv = 0;
}

inline void* CDataAbilityLevelParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAbilityLevelParam::CDataAbilityLevelParam() {
    this->m_ucLv = 0;
    this->m_unRequireJobLevel = 0;
    this->m_unRequireJobPoint = 0;
    this->m_bIsRelease = false;
}

inline void* CDataAbilityParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAbilityParam::CDataAbilityParam() : m_unCost(0u), m_unAbilityNo(0u), m_ucJob(static_cast<u8>(0)), m_ucCategory(static_cast<u8>(0)), m_ucSortCategory(static_cast<u8>(0)), m_ucType(static_cast<u8>(0)) {
}

inline void* CDataLearnNormalSkillParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataLearnNormalSkillParam::CDataLearnNormalSkillParam() {
    this->m_unSkillNo = 0;
}

inline void* CDataLearnedAcquirementParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataLearnedAcquirementParam::CDataLearnedAcquirementParam() {
    this->m_ucJob = 0;
    this->m_ucType = 0;
    this->m_unAcquirementNo = 0;
    this->m_ucAcquirementLv = 0;
    this->m_unAcquirementParamID = 0;
}

inline void* CDataNormalSkillParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataNormalSkillParam::CDataNormalSkillParam() {
    this->m_ucJob = 0;
    this->m_unSkillNo = 0;
    this->m_unIndex = 0;
    this->m_unPreSkillNo = 0;
}

inline void* CDataPresetAbilityParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPresetAbilityParam::CDataPresetAbilityParam() : m_ucPresetNo(static_cast<u8>(0)) {
}

inline void* CDataReleaseAcquirementParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataReleaseAcquirementParam::CDataReleaseAcquirementParam() {
    this->m_ucJob = 0;
    this->m_ucType = 0;
    this->m_unAcquirementNo = 0;
    this->m_ucAcquirementLv = 0;
    this->m_unAcquirementParamID = 0;
}

inline void* CDataSetAbilityParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataSetAbilityParam::CDataSetAbilityParam() {
    this->m_ucSlotNo = 0;
    this->m_unAcquirementID = 0;
}

inline void* CDataSetAcquirementParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataSetAcquirementParam::CDataSetAcquirementParam() {
    this->m_ucJob = 0;
    this->m_ucType = 0;
    this->m_ucSlotNo = 0;
    this->m_unAcquirementNo = 0;
    this->m_ucAcquirementLv = 0;
}

inline void* CDataSkillLevelBaseParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataSkillLevelBaseParam::CDataSkillLevelBaseParam() {
    this->m_ucJob = 0;
    this->m_unSkillNo = 0;
    this->m_ucSkillLv = 0;
}

inline void* CDataSkillLevelParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataSkillLevelParam::CDataSkillLevelParam() {
    this->m_ucLv = 0;
    this->m_unRequireJobLevel = 0;
    this->m_unRequireJobPoint = 0;
    this->m_bIsRelease = false;
}

inline void* CDataSkillParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataSkillParam::CDataSkillParam() : m_unSkillNo(0u), m_ucJob(static_cast<u8>(0)), m_ucType(static_cast<u8>(0)) {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline MtAllocator* CDataAbilityLevelBaseParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataAbilityLevelBaseParam::DTI);
}

inline MtAllocator* CDataAbilityLevelParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataAbilityLevelParam::DTI);
}

inline MtAllocator* CDataAbilityParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataAbilityParam::DTI);
}

inline MtAllocator* CDataLearnNormalSkillParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataLearnNormalSkillParam::DTI);
}

inline MtAllocator* CDataLearnedAcquirementParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataLearnedAcquirementParam::DTI);
}

inline MtAllocator* CDataNormalSkillParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataNormalSkillParam::DTI);
}

inline MtAllocator* CDataPresetAbilityParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPresetAbilityParam::DTI);
}

inline MtAllocator* CDataReleaseAcquirementParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataReleaseAcquirementParam::DTI);
}

inline void* CDataSetAbilityParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataSetAbilityParam::DTI)->memAlloc(sz, align, ::CDataSetAbilityParam::DTI.::MtDTI::getID());
}

inline void CDataSetAbilityParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataSetAbilityParam::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataSetAcquirementParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataSetAcquirementParam::DTI);
}

inline MtAllocator* CDataSkillLevelBaseParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataSkillLevelBaseParam::DTI);
}

inline MtAllocator* CDataSkillLevelParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataSkillLevelParam::DTI);
}

inline MtAllocator* CDataSkillParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataSkillParam::DTI);
}

template <> inline int nPacket::Read<CDataSkillLevelParam>(CPacket& packet, CDataSkillLevelParam& d) {
    if (::nPacket::Read(packet, d.m_ucLv) != 0) {
        if (::nPacket::Read(packet, d.m_unRequireJobLevel) != 0) {
            if (::nPacket::Read(packet, d.m_unRequireJobPoint) != 0) {
                return ::nPacket::Read(packet, d.m_bIsRelease) != 0;
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataAbilityLevelParam>(CPacket& packet, CDataAbilityLevelParam& d) {
    if (::nPacket::Read(packet, d.m_ucLv) != 0) {
        if (::nPacket::Read(packet, d.m_unRequireJobLevel) != 0) {
            if (::nPacket::Read(packet, d.m_unRequireJobPoint) != 0) {
                return ::nPacket::Read(packet, d.m_bIsRelease) != 0;
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataNormalSkillParam>(CPacket& packet, CDataNormalSkillParam& d) {
    if (::nPacket::Read(packet, d.m_ucJob) != 0) {
        if (::nPacket::Read(packet, d.m_unSkillNo) != 0) {
            if (::nPacket::Read(packet, d.m_unIndex) != 0) {
                return ::nPacket::Read(packet, d.m_unPreSkillNo) != 0;
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataSkillParam>(CPacket& packet, CDataSkillParam& d) {
    if (::nPacket::Read(packet, d.m_unSkillNo) != 0) {
        if (::nPacket::Read(packet, d.m_ucJob) != 0) {
            if (::nPacket::Read(packet, d.m_ucType) != 0) {
                return ::nPacket::Read(packet, d.m_Param) != 0;
            }
        }
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataAbilityParam>(CPacket& packet, CDataAbilityParam& d) {
    if (::nPacket::Read(packet, d.m_unAbilityNo) != 0) {
        if (::nPacket::Read(packet, d.m_ucJob) != 0) {
            if (::nPacket::Read(packet, d.m_ucCategory) != 0) {
                if (::nPacket::Read(packet, d.m_ucSortCategory) != 0) {
                    if (::nPacket::Read(packet, d.m_ucType) != 0) {
                        if (::nPacket::Read(packet, d.m_unCost) != 0) {
                            return ::nPacket::Read(packet, d.m_Param) != 0;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataLearnedAcquirementParam>(CPacket& packet, CDataLearnedAcquirementParam& d) {
    if (::nPacket::Read(packet, d.m_ucJob) != 0) {
        if (::nPacket::Read(packet, d.m_ucType) != 0) {
            if (::nPacket::Read(packet, d.m_unAcquirementNo) != 0) {
                if (::nPacket::Read(packet, d.m_ucAcquirementLv) != 0) {
                    return ::nPacket::Read(packet, d.m_unAcquirementParamID) != 0;
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataReleaseAcquirementParam>(CPacket& packet, CDataReleaseAcquirementParam& d) {
    if (::nPacket::Read(packet, d.m_ucJob) != 0) {
        if (::nPacket::Read(packet, d.m_ucType) != 0) {
            if (::nPacket::Read(packet, d.m_unAcquirementNo) != 0) {
                if (::nPacket::Read(packet, d.m_ucAcquirementLv) != 0) {
                    return ::nPacket::Read(packet, d.m_unAcquirementParamID) != 0;
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataSetAcquirementParam>(CPacket& packet, CDataSetAcquirementParam& d) {
    if (::nPacket::Read(packet, d.m_ucJob) != 0) {
        if (::nPacket::Read(packet, d.m_ucType) != 0) {
            if (::nPacket::Read(packet, d.m_ucSlotNo) != 0) {
                if (::nPacket::Read(packet, d.m_unAcquirementNo) != 0) {
                    return ::nPacket::Read(packet, d.m_ucAcquirementLv) != 0;
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataPresetAbilityParam>(CPacket& packet, CDataPresetAbilityParam& d) {
    if (::nPacket::Read(packet, d.m_ucPresetNo) != 0) {
        if (::nPacket::Read(packet, d.m_wstrPresetName) != 0) {
            return ::nPacket::Read(packet, d.m_AbilityList) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataLearnNormalSkillParam>(CPacket& packet, CDataLearnNormalSkillParam& d) {
    return ::nPacket::Read(packet, d.m_unSkillNo) != 0;
}

template <> inline int nPacket::Read<CDataSkillLevelBaseParam>(CPacket& packet, CDataSkillLevelBaseParam& d) {
    if (::nPacket::Read(packet, d.m_ucJob) != 0) {
        if (::nPacket::Read(packet, d.m_unSkillNo) != 0) {
            return ::nPacket::Read(packet, d.m_ucSkillLv) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataAbilityLevelBaseParam>(CPacket& packet, CDataAbilityLevelBaseParam& d) {
    if (::nPacket::Read(packet, d.m_unAbilityNo) != 0) {
        return ::nPacket::Read(packet, d.m_ucAbilityLv) != 0;
    }
    return 0;
}
