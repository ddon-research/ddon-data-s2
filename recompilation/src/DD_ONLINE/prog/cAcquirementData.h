#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "cUIObject.h"

// Forward declarations
class MtAllocator;
class MtCriticalSection;
class MtDTI;
class MtObject;
class MtString;
class cArcLoaderBase;
namespace rAcquirement { class cCustomSkillData; }
namespace rAcquirement { class cNormalSkillData; }
namespace rAcquirement { class rCustomSkillData; }
namespace rAcquirement { class rNormalSkillData; }
class rGUIMessage;

// Declarations
namespace cAcquirement { class cCustomSkillData; }
namespace cAcquirement { class cNormalSkillData; }
namespace cAcquirement { class cSkillDataBase; }

// Type aliases from DWARF
using u32 = unsigned int;
using ARC_TAGID = u32;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using TICKET = cArcLoaderBase*;
using _Sizet = long unsigned int;
using size_t = _Sizet;

namespace cAcquirement {
    class cSkillDataBase : public ::cUIObject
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
        cSkillDataBase();
        virtual ~cSkillDataBase();
        void release();
        void load(u32 job_id);
        bool updateLoad();
        virtual bool isComplete() const;  // vtable slot 6
        u32 getJobId() const;
    protected:
        virtual void releaseResource() {}  // vtable slot 7
        virtual void loadResource() {}  // vtable slot 8
        MT_CTSTR getMsg(rGUIMessage* pRes, u32 index) const;
    private:
        TICKET mTicket;  // offset: 0x8
        u32 mJobId;  // offset: 0x10
        MtCriticalSection mCS;  // offset: 0x18
    protected:
        ARC_TAGID mTag;  // offset: 0x20
        MtString mTagStr;  // offset: 0x28
    public:
        static MyDTI DTI;
    };
}  // namespace cAcquirement

namespace cAcquirement {
    class cCustomSkillData : public cAcquirement::cSkillDataBase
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
        cCustomSkillData();
        virtual ~cCustomSkillData();
        virtual bool isComplete() const;  // vtable slot 6
        const rAcquirement::cCustomSkillData* getDataFromId(u32 skill_id) const;
        const rAcquirement::cCustomSkillData* getData(u32 index) const;
        u32 length() const;
        u32 getIconId(u32 skill_id) const;
        u32 getNameIndex(u32 skill_id) const;
        MT_CTSTR getInfoMsg(u32 skill_id, u32 lv) const;
        MT_CTSTR getCommandMsg(u32 skill_id, u32 lv) const;
        MT_CTSTR getInfo(u32 index) const;
        MT_CTSTR getCommand(u32 index) const;
    private:
        virtual void releaseResource();  // vtable slot 7
        virtual void loadResource();  // vtable slot 8
    private:
        rAcquirement::rCustomSkillData* mpData;  // offset: 0x30
        rGUIMessage* mpMsgInfo;  // offset: 0x38
        rGUIMessage* mpMsgCommand;  // offset: 0x40
    public:
        static MyDTI DTI;
    };
}  // namespace cAcquirement

namespace cAcquirement {
    class cNormalSkillData : public cAcquirement::cSkillDataBase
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
        cNormalSkillData();
        virtual ~cNormalSkillData();
        virtual bool isComplete() const;  // vtable slot 6
        const rAcquirement::cNormalSkillData* getDataFromSkillIndex(u32 skill_index) const;
        const rAcquirement::cNormalSkillData* getDataFromPreIndex(u32 pre_index) const;
        const rAcquirement::cNormalSkillData* getData(u32 index) const;
        u32 length() const;
        u32 getSkillIndex(u32 index) const;
        u32 getMsgIndex(u32 skill_index) const;
        u32 getIconId(u32 skill_index) const;
        MT_CTSTR getInfoMsg(u32 skill_index) const;
        MT_CTSTR getCommandMsg(u32 skill_index) const;
        MT_CTSTR getInfo(u32 index) const;
        MT_CTSTR getCommand(u32 index) const;
    private:
        virtual void releaseResource();  // vtable slot 7
        virtual void loadResource();  // vtable slot 8
    private:
        rAcquirement::rNormalSkillData* mpData;  // offset: 0x30
        rGUIMessage* mpMsgInfo;  // offset: 0x38
        rGUIMessage* mpMsgCommand;  // offset: 0x40
    public:
        static MyDTI DTI;
    };
}  // namespace cAcquirement

inline void* cAcquirement::cCustomSkillData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cAcquirement::cNormalSkillData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cAcquirement::cSkillDataBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "sArchiveManager.h"

inline cAcquirement::cSkillDataBase::cSkillDataBase() : mTicket(sArchiveManager::INVALID_TICKET), mJobId(0), mTag() {
}

inline u32 cAcquirement::cSkillDataBase::getJobId() const {
    return mJobId;
}

inline void* cAcquirement::cSkillDataBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cAcquirement::cSkillDataBase::DTI)->memAlloc(sz, align, ::cAcquirement::cSkillDataBase::DTI.::MtDTI::getID());
}

inline MtAllocator* cAcquirement::cCustomSkillData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cAcquirement::cCustomSkillData::DTI);
}

inline void cAcquirement::cCustomSkillData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAcquirement::cCustomSkillData::DTI)->memFree(p_addr);
}

inline MtAllocator* cAcquirement::cNormalSkillData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cAcquirement::cNormalSkillData::DTI);
}

inline void cAcquirement::cNormalSkillData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAcquirement::cNormalSkillData::DTI)->memFree(p_addr);
}

inline void cAcquirement::cSkillDataBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAcquirement::cSkillDataBase::DTI)->memFree(p_addr);
}
