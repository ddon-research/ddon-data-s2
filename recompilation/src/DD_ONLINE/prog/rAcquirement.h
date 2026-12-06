#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "cUIObject.h"
#include "rTbl2.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtObject;

// Declarations
namespace rAcquirement { class cAbilityAddData; }
namespace rAcquirement { class cAbilityData; }
namespace rAcquirement { class cAbilityLevelData; }
namespace rAcquirement { class cCustomSkillData; }
namespace rAcquirement { class cNormalSkillData; }
namespace rAcquirement { class cSkillLevelData; }
namespace rAcquirement { class rAbilityAddData; }
namespace rAcquirement { class rAbilityData; }
namespace rAcquirement { class rCustomSkillData; }
namespace rAcquirement { class rNormalSkillData; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

namespace rAcquirement {
    class cAbilityData : public ::cUIResource
    {
    public:
        enum
        {
            DATA_VERSION = 3,
        };
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        cAbilityData();
    public:
        u16 mId;  // offset: 0x8
        u16 mMsgNameIndex;  // offset: 0xa
        u16 mMsgExpIndex;  // offset: 0xc
        u16 mIconId;  // offset: 0xe
        u16 mCost;  // offset: 0x10
        u16 mSortNo;  // offset: 0x12
        bool mIsPawnDisable;  // offset: 0x14
        static MyDTI DTI;
    };
}  // namespace rAcquirement

namespace rAcquirement {
    class cAbilityLevelData : public ::cUIResource
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        cAbilityLevelData();
        void load(MtDataReader& r);
    public:
        u16 mNeedLv;  // offset: 0x8
        u32 mNeedJp;  // offset: 0xc
        static MyDTI DTI;
    };
}  // namespace rAcquirement

namespace rAcquirement {
    class cNormalSkillData : public ::cUIResource
    {
    public:
        enum
        {
            DATA_VERSION = 5,
        };
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        cNormalSkillData();
    public:
        u32 mNeedJp;  // offset: 0x8
        u16 mNeedLv;  // offset: 0xc
        u16 mSkillNo;  // offset: 0xe
        u16 mIconId;  // offset: 0x10
        u8 mIndex;  // offset: 0x12
        u8 mMsgIndex;  // offset: 0x13
        u8 mCategory;  // offset: 0x14
        u8 mPreSkillIndex;  // offset: 0x15
        u8 mSlotNo;  // offset: 0x16
        static MyDTI DTI;
    };
}  // namespace rAcquirement

namespace rAcquirement {
    class cSkillLevelData : public ::cUIResource
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        cSkillLevelData();
        void load(MtDataReader& r);
    public:
        u16 mMsgExpIndex;  // offset: 0x8
        u16 mNeedLv;  // offset: 0xa
        u32 mNeedJp;  // offset: 0xc
        static MyDTI DTI;
    };
}  // namespace rAcquirement

namespace rAcquirement {
    class rAbilityData : public ::rTbl2<rAcquirement::cAbilityData>
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        virtual bool loadData(MtDataReader& r, rAcquirement::cAbilityData* pData);  // vtable slot 16
        virtual MT_CTSTR getExt() const;  // vtable slot 7
        virtual u32 getDataVersion() const;  // vtable slot 20
    public:
        static MyDTI DTI;
    };
}  // namespace rAcquirement

namespace rAcquirement {
    class rNormalSkillData : public ::rTbl2<rAcquirement::cNormalSkillData>
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        virtual bool loadData(MtDataReader& r, rAcquirement::cNormalSkillData* pData);  // vtable slot 16
        virtual MT_CTSTR getExt() const;  // vtable slot 7
        virtual u32 getDataVersion() const;  // vtable slot 20
    public:
        static MyDTI DTI;
    };
}  // namespace rAcquirement

namespace rAcquirement {
    class cAbilityAddData : public ::cUIResource
    {
    public:
        enum
        {
            DATA_VERSION = 1,
        };
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        cAbilityAddData();
    public:
        u16 mId;  // offset: 0x8
        u8 mSortCategory;  // offset: 0xa
        MtTypedArray<rAcquirement::cAbilityLevelData> mLvArray;  // offset: 0x10
        static MyDTI DTI;
    };
}  // namespace rAcquirement

namespace rAcquirement {
    class cCustomSkillData : public ::cUIResource
    {
    public:
        enum
        {
            DATA_VERSION = 1,
        };
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        cCustomSkillData();
    public:
        u16 mId;  // offset: 0x8
        u16 mMsgNameIndex;  // offset: 0xa
        u16 mIconId;  // offset: 0xc
        MtTypedArray<rAcquirement::cSkillLevelData> mLvArray;  // offset: 0x10
        static MyDTI DTI;
    };
}  // namespace rAcquirement

namespace rAcquirement {
    class rAbilityAddData : public ::rTbl2<rAcquirement::cAbilityAddData>
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        virtual bool loadData(MtDataReader& r, rAcquirement::cAbilityAddData* pData);  // vtable slot 16
        virtual MT_CTSTR getExt() const;  // vtable slot 7
        virtual u32 getDataVersion() const;  // vtable slot 20
    public:
        static MyDTI DTI;
    };
}  // namespace rAcquirement

namespace rAcquirement {
    class rCustomSkillData : public ::rTbl2<rAcquirement::cCustomSkillData>
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        virtual bool loadData(MtDataReader& r, rAcquirement::cCustomSkillData* pData);  // vtable slot 16
        virtual MT_CTSTR getExt() const;  // vtable slot 7
        virtual u32 getDataVersion() const;  // vtable slot 20
    public:
        static MyDTI DTI;
    };
}  // namespace rAcquirement

inline void* rAcquirement::cAbilityAddData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rAcquirement::cAbilityAddData::cAbilityAddData() : mId(static_cast<u16>(0)), mSortCategory(static_cast<u8>(0)) {
    this->mLvArray.::MtArray::mAutoDelete = true;
}

inline void* rAcquirement::cAbilityData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rAcquirement::cAbilityData::cAbilityData() {
    this->mIsPawnDisable = false;
    this->mCost = 0;
    this->mSortNo = 0;
    this->mId = 0;
    this->mMsgNameIndex = 0;
    this->mMsgExpIndex = 0;
    this->mIconId = 0;
}

inline void* rAcquirement::cAbilityLevelData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rAcquirement::cAbilityLevelData::cAbilityLevelData() {
    this->mNeedLv = 0;
    this->mNeedJp = 0;
}

inline void* rAcquirement::cCustomSkillData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rAcquirement::cCustomSkillData::cCustomSkillData() : mId(static_cast<u16>(0)), mMsgNameIndex(static_cast<u16>(0)), mIconId(static_cast<u16>(0)) {
    this->mLvArray.::MtArray::mAutoDelete = true;
}

inline void* rAcquirement::cNormalSkillData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rAcquirement::cNormalSkillData::cNormalSkillData() {
    this->mSlotNo = 0;
    this->mCategory = 0;
    this->mPreSkillIndex = 0;
    this->mIconId = 0;
    this->mIndex = 0;
    this->mMsgIndex = 0;
    this->mNeedJp = 0;
    this->mNeedLv = 0;
    this->mSkillNo = 0;
}

inline void* rAcquirement::cSkillLevelData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rAcquirement::cSkillLevelData::cSkillLevelData() {
    this->mMsgExpIndex = 0;
    this->mNeedLv = 0;
    this->mNeedJp = 0;
}

inline void* rAcquirement::rAbilityAddData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rAcquirement::rAbilityData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rAcquirement::rCustomSkillData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rAcquirement::rNormalSkillData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMemoryAllocator.h"

inline void rAcquirement::cAbilityAddData::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAcquirement::cAbilityAddData::DTI)->memFree(p_addr);
}

inline void* rAcquirement::cAbilityAddData::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAcquirement::cAbilityAddData::DTI)->memAlloc(sz, align, ::rAcquirement::cAbilityAddData::DTI.::MtDTI::getID());
}

inline void rAcquirement::cAbilityData::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAcquirement::cAbilityData::DTI)->memFree(p_addr);
}

inline void* rAcquirement::cAbilityData::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAcquirement::cAbilityData::DTI)->memAlloc(sz, align, ::rAcquirement::cAbilityData::DTI.::MtDTI::getID());
}

inline void rAcquirement::cCustomSkillData::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAcquirement::cCustomSkillData::DTI)->memFree(p_addr);
}

inline void* rAcquirement::cCustomSkillData::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAcquirement::cCustomSkillData::DTI)->memAlloc(sz, align, ::rAcquirement::cCustomSkillData::DTI.::MtDTI::getID());
}

inline void rAcquirement::cNormalSkillData::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAcquirement::cNormalSkillData::DTI)->memFree(p_addr);
}

inline void* rAcquirement::cNormalSkillData::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAcquirement::cNormalSkillData::DTI)->memAlloc(sz, align, ::rAcquirement::cNormalSkillData::DTI.::MtDTI::getID());
}

inline void* rAcquirement::cAbilityAddData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAcquirement::cAbilityAddData::DTI)->memAlloc(sz, align, ::rAcquirement::cAbilityAddData::DTI.::MtDTI::getID());
}

inline void rAcquirement::cAbilityAddData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAcquirement::cAbilityAddData::DTI)->memFree(p_addr);
}

inline void* rAcquirement::cAbilityData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAcquirement::cAbilityData::DTI)->memAlloc(sz, align, ::rAcquirement::cAbilityData::DTI.::MtDTI::getID());
}

inline void rAcquirement::cAbilityData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAcquirement::cAbilityData::DTI)->memFree(p_addr);
}

inline void* rAcquirement::cAbilityLevelData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAcquirement::cAbilityLevelData::DTI)->memAlloc(sz, align, ::rAcquirement::cAbilityLevelData::DTI.::MtDTI::getID());
}

inline void rAcquirement::cAbilityLevelData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAcquirement::cAbilityLevelData::DTI)->memFree(p_addr);
}

inline void rAcquirement::cAbilityLevelData::load(MtDataReader& r) {
    this->mNeedLv = r.readU16();
    this->mNeedJp = r.readU32();
}

inline void* rAcquirement::cCustomSkillData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAcquirement::cCustomSkillData::DTI)->memAlloc(sz, align, ::rAcquirement::cCustomSkillData::DTI.::MtDTI::getID());
}

inline void rAcquirement::cCustomSkillData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAcquirement::cCustomSkillData::DTI)->memFree(p_addr);
}

inline void* rAcquirement::cNormalSkillData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAcquirement::cNormalSkillData::DTI)->memAlloc(sz, align, ::rAcquirement::cNormalSkillData::DTI.::MtDTI::getID());
}

inline void rAcquirement::cNormalSkillData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAcquirement::cNormalSkillData::DTI)->memFree(p_addr);
}

inline void* rAcquirement::cSkillLevelData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAcquirement::cSkillLevelData::DTI)->memAlloc(sz, align, ::rAcquirement::cSkillLevelData::DTI.::MtDTI::getID());
}

inline void rAcquirement::cSkillLevelData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAcquirement::cSkillLevelData::DTI)->memFree(p_addr);
}

inline void rAcquirement::cSkillLevelData::load(MtDataReader& r) {
    this->mMsgExpIndex = r.readU16();
    this->mNeedLv = r.readU16();
    this->mNeedJp = r.readU32();
}

inline void* rAcquirement::rAbilityAddData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAcquirement::rAbilityAddData::DTI)->memAlloc(sz, align, ::rAcquirement::rAbilityAddData::DTI.::MtDTI::getID());
}

inline void rAcquirement::rAbilityAddData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAcquirement::rAbilityAddData::DTI)->memFree(p_addr);
}

inline void* rAcquirement::rAbilityData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAcquirement::rAbilityData::DTI)->memAlloc(sz, align, ::rAcquirement::rAbilityData::DTI.::MtDTI::getID());
}

inline void rAcquirement::rAbilityData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAcquirement::rAbilityData::DTI)->memFree(p_addr);
}

inline void* rAcquirement::rCustomSkillData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAcquirement::rCustomSkillData::DTI)->memAlloc(sz, align, ::rAcquirement::rCustomSkillData::DTI.::MtDTI::getID());
}

inline void rAcquirement::rCustomSkillData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAcquirement::rCustomSkillData::DTI)->memFree(p_addr);
}

inline void* rAcquirement::rNormalSkillData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAcquirement::rNormalSkillData::DTI)->memAlloc(sz, align, ::rAcquirement::rNormalSkillData::DTI.::MtDTI::getID());
}

inline void rAcquirement::rNormalSkillData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAcquirement::rNormalSkillData::DTI)->memFree(p_addr);
}
